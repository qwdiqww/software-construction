#include "Generation.h"
#include <cstdio>
#include <vector>
#include <string>
#define ASM(g, code)       emit(g, code)
#define ASM_LABEL(g, name) emitLabel(g, name)
#define PUSH(g, reg)       ASM(g, "push " #reg)
#define POP(g, reg)        ASM(g, "pop " #reg)


namespace CG
{
    struct GenState
    {
        LT::LexTable* lt;
        IT::IdTable* it;
        std::ostream* out;
        int pos, label;
    };
    static char cur(GenState& g)
    {
        return g.pos < g.lt->size ? g.lt->table[g.pos].lexema[0] : '\0';
    }
    static void emit(GenState& g, const std::string& s)
    {
        *g.out << "    " << s << '\n';
    }
    static void emitLabel(GenState& g, const std::string& n)
    {
        *g.out << n << ":\n";
    }
    static std::string newLabel(GenState& g, const char* p)
    {
        return std::string(p) + std::to_string(g.label++);
    }
    static bool ok(GenState& g, int i)
    {
        return i >= 0 && i < g.it->size;
    }
    static int kind(GenState& g, int i)
    {
        return ok(g, i) && g.it->table[i].iddatatype == IT::PERO
            ? IT::PERO : IT::KUBIT;
    }
    static void load(GenState& g, int i)
    {
        if (!ok(g, i))
        {
            ASM(g, "mov eax, 0");
            return;
        }
        IT::Entry e = g.it->table[i];
        if (e.idtype == IT::V)
            ASM(g, "mov eax, DWORD PTR [g_" + std::to_string(i) + "]");
        else if (e.iddatatype == IT::PERO)
            ASM(g, "mov eax, OFFSET lit_" + std::to_string(i));
        else
            ASM(g, "mov eax, " + std::to_string(e.value.vint));
    }
    static int close(GenState& g, int open, int end)
    {
        int d = 0;
        for (int i = open; i < end; ++i)
        {
            char c = g.lt->table[i].lexema[0];
            if (c == '(')
                ++d;
            else if (c == ')' && --d == 0)
                return i;
        }
        return -1;
    }
    static int exprKind(GenState& g, int a, int b)
    {
        for (int i = a; i < b; ++i)
        {
            char c = g.lt->table[i].lexema[0];
            if (c == LEX_FETCH || c == LEX_SIGNAL)
                return IT::KUBIT;
            if (c == LEX_INPUT || c == LEX_OSMOTRET)
                return IT::PERO;
            int idx = g.lt->table[i].idxTI;
            if ((c == LEX_ID || c == LEX_LITERAL) && ok(g, idx))
                return kind(g, idx);
        }
        return IT::KUBIT;
    }
    static void checkKubitRange(GenState& g)
    {
        std::string negative = newLabel(g, "kubit_neg_");
        std::string valid = newLabel(g, "kubit_valid_");
        ASM(g, "test eax, eax");
        ASM(g, "js " + negative);
        ASM(g, "cmp eax, 127");
        ASM(g, "jg kubit_overflow");
        ASM(g, "jmp " + valid);
        ASM_LABEL(g, negative);
        ASM(g, "cmp eax, -128");
        ASM(g, "jl kubit_overflow");
        ASM_LABEL(g, valid);
    }
    static void evalExpr(GenState& g, int a, int b)
    {
        int n = 0;
        std::vector<int> ks;
        for (int i = a; i < b; ++i)
        {
            LT::Entry t = g.lt->table[i];
            char c = t.lexema[0];
            if (c == '#' || (c == LEX_OSMOTRET && i + 1 < b && g.lt->table[i + 1].lexema[0] == '('))
            {
                int cl = close(g, i + 1, b);
                if (cl < 0)
                    continue;
                ASM(g, "invoke idd_inspect, " +
                    std::to_string(exprKind(g, i + 2, cl)));
                PUSH(g, eax);
                ks.push_back(IT::PERO);
                ++n;
                i = cl;
            }
            else if (c == LEX_ID || c == LEX_LITERAL)
            {
                load(g, t.idxTI);
                PUSH(g, eax);
                ks.push_back(kind(g, t.idxTI));
                ++n;
            }
            else if (c == FUNCTION)
            {
                char f = t.op;
                if (f == LEX_INPUT)
                {
                    ASM(g, "invoke idd_input");
                    PUSH(g, eax);
                    ks.push_back(IT::PERO);
                    ++n;
                }
                else if ((f == LEX_FETCH || f == LEX_SIGNAL) && n >= 1)
                {
                    POP(g, eax);
                    if (f == LEX_FETCH)
                        ASM(g, "invoke idd_melt, eax");
                    else
                        ASM(g, "invoke idd_signal, eax");
                    PUSH(g, eax);
                    ks.pop_back();
                    ks.push_back(IT::KUBIT);
                }
                else if (f == LEX_OSMOTRET && n >= 1)
                {
                    int k = ks.back();
                    POP(g, eax);
                    ASM(g, "invoke idd_inspect, " + std::to_string(k));
                    PUSH(g, eax);
                    ks.pop_back();
                    ks.push_back(IT::PERO);
                }
            }
            else if (c == LEX_PLUS && n >= 2)
            {
                POP(g, ebx);
                POP(g, eax);
                switch (t.op)
                {
                case '+':
                    ASM(g, "add eax, ebx");
                    break;
                case '-':
                    ASM(g, "sub eax, ebx");
                    break;
                case '*':
                    ASM(g, "imul eax, ebx");
                    break;
                case '/':
                    ASM(g, "cdq");
                    ASM(g, "idiv ebx");
                    break;
                }
                checkKubitRange(g);
                PUSH(g, eax);
                ks.pop_back();
                ks.pop_back();
                ks.push_back(IT::KUBIT);
                --n;
            }
            else if (c == 'u' && n >= 1)
            {
                POP(g, eax);
                if (t.op == 'P')
                    ASM(g, "inc eax");
                else if (t.op == 'M')
                    ASM(g, "dec eax");
                else if (t.op == 'I')
                    ASM(g, "neg eax");
                checkKubitRange(g);
                PUSH(g, eax);
            }
        }
        if (n > 0)
        {
            POP(g, eax);
            if (n > 1)
                ASM(g, "add esp, " + std::to_string((n - 1) * 4));
        }
        else
            ASM(g, "mov eax, 0");
    }
    static void skipToSemicolon(GenState& g)
    {
        while (g.pos < g.lt->size && cur(g) != ';')
            ++g.pos;
        if (cur(g) == ';')
            ++g.pos;
    }
    static void genBody(GenState& g, bool stopAtStop);
    static void assignCommon(GenState& g, int varIdx, bool decl)
    {
        if (decl)
        {
            ++g.pos;
            if (cur(g) == LEX_KUBIT || cur(g) == LEX_PERO)
                ++g.pos;
        }
        if (cur(g) != LEX_ID)
        {
            skipToSemicolon(g);
            return;
        }
        int v = g.lt->table[g.pos].idxTI;
        ++g.pos;
        if (cur(g) == '=')
        {
            ++g.pos;
            int a = g.pos;
            while (g.pos < g.lt->size && cur(g) != ';')
                ++g.pos;
            evalExpr(g, a, g.pos);
            if (ok(g, v))
                ASM(g, "mov DWORD PTR [g_" + std::to_string(v) + "], eax");
        }
        if (cur(g) == ';')
            ++g.pos;
    }
    static void genPostfix(GenState& g)
    {
        int idx = g.lt->table[g.pos].idxTI;
        ++g.pos;
        load(g, idx);
        while (cur(g) == '.')
        {
            ++g.pos;
            char op = g.pos < g.lt->size ? g.lt->table[g.pos].op : 0;
            ++g.pos;
            if (op == 'P')
                ASM(g, "inc eax");
            else if (op == 'M')
                ASM(g, "dec eax");
            else if (op == 'I')
                ASM(g, "neg eax");
            if (op == 'P' || op == 'M' || op == 'I')
                checkKubitRange(g);
        }
        if (ok(g, idx))
            ASM(g, "mov DWORD PTR [g_" +
                std::to_string(idx) + "], eax");
        if (cur(g) == ';')
            ++g.pos;
    }
    static void genPrint(GenState& g)
    {
        ++g.pos;
        if (cur(g) != '(')
        {
            skipToSemicolon(g);
            return;
        }
        int open = g.pos;
        int cl = close(g, open, g.lt->size);
        if (cl < 0)
        {
            ASM(g, "; ERROR: unclosed print argument list");
            g.pos = g.lt->size;
            return;
        }
        std::vector<std::pair<int, int>> r;
        int start = open + 1;
        int d = 0;
        for (int i = start; i < cl; ++i)
        {
            char c = g.lt->table[i].lexema[0];
            if (c == '(')
                ++d;
            else if (c == ')')
                --d;
            else if (c == ',' && d == 0)
            {
                r.push_back({ start, i });
                start = i + 1;
            }
        }
        if (start < cl)
            r.push_back({ start, cl });
        if (r.size() > 256)
        {
            ASM(g, "; ERROR: too many print arguments");
            r.resize(256);
        }
        for (int i = 0; i < r.size(); ++i)
        {
            evalExpr(g, r[i].first, r[i].second);
            ASM(g, "mov DWORD PTR [argValues + " + std::to_string(i * 4) + "], eax");
            ASM(g, "mov DWORD PTR [argKinds + " + std::to_string(i * 4) + "], " + std::to_string(exprKind(g, r[i].first, r[i].second)));
        }
        PUSH(g, OFFSET argValues);
        PUSH(g, OFFSET argKinds);
        ASM(g, "push " + std::to_string(r.size()));
        ASM(g, "call idd_print");
        ASM(g, "add esp, 12");
        g.pos = cl + 1;
        if (cur(g) == ';')
            ++g.pos;
    }
    static void genInput(GenState& g)
    {
        ++g.pos;
        if (cur(g) == '(')
            ++g.pos;
        int v = -1;
        if (cur(g) == LEX_ID)
        {
            v = g.lt->table[g.pos].idxTI;
            ++g.pos;
        }
        if (cur(g) == ')')
            ++g.pos;
        ASM(g, "invoke idd_input");
        if (ok(g, v))
            ASM(g, "mov DWORD PTR [g_" + std::to_string(v) + "], eax");
        if (cur(g) == ';')
            ++g.pos;
    }
    static bool isArrow(GenState& g)
    {
        return g.pos + 1 < g.lt->size && g.lt->table[g.pos].lexema[0] == '-' &&  g.lt->table[g.pos + 1].lexema[0] == '>';
    }
    static void genChest(GenState& g)
    {
        ++g.pos;
        if (cur(g) != LEX_ID)
        {
            skipToSemicolon(g);
            return;
        }
        load(g, g.lt->table[g.pos].idxTI);
        ++g.pos;
        PUSH(g, eax);
        if (cur(g) == '{')
            ++g.pos;
        std::string endL = newLabel(g, "chest_end_");
        while (g.pos < g.lt->size && cur(g) == LEX_CELL)
        {
            ++g.pos;
            int a = g.pos;
            while (g.pos < g.lt->size && !isArrow(g))
                ++g.pos;
            evalExpr(g, a, g.pos);
            if (isArrow(g))
                g.pos += 2;
            std::string nextL = newLabel(g, "chest_next_");
            ASM(g, "mov ebx, eax");
            ASM(g, "mov eax, DWORD PTR [esp]");
            ASM(g, "cmp eax, ebx");
            ASM(g, "jne " + nextL);
            genBody(g, true);
            ASM(g, "jmp " + endL);
            ASM_LABEL(g, nextL);
            if (cur(g) == LEX_STOP)
            {
                ++g.pos;
                if (cur(g) == ';')
                    ++g.pos;
            }
        }
        ASM(g, "add esp, 4");
        ASM_LABEL(g, endL);
        if (cur(g) == '}')
            ++g.pos;
    }
    static void genExit(GenState& g)
    {
        ++g.pos;
        if (cur(g) == LEX_ID || cur(g) == LEX_LITERAL)
        {
            load(g, g.lt->table[g.pos].idxTI);
            ++g.pos;
        }
        else
            ASM(g, "mov eax, 0");
        if (cur(g) == ';')
            ++g.pos;
        ASM(g, "invoke ExitProcess, eax");
    }
    static void genStatement(GenState& g)
    {
        char c = cur(g);
        if (c == LEX_CRAFT)
            assignCommon(g, 0, true);
        else if (c == LEX_ID)
        {
            char nx = g.pos + 1 < g.lt->size ? g.lt->table[g.pos + 1].lexema[0] : '\0';
            if (nx == '=')
                assignCommon(g, 0, false);
            else if (nx == '.')
                genPostfix(g);
            else
                skipToSemicolon(g);
        }
        else if (c == LEX_IZLOZHIT)
            genPrint(g);
        else if (c == LEX_INPUT)
            genInput(g);
        else if (c == LEX_CHEST)
            genChest(g);
        else if (c == LEX_EXIT)
            genExit(g);
        else if (c == ';' || c == '#' || c == LEX_STOP)
        {
            ++g.pos;

            if (cur(g) == ';')
                ++g.pos;
        }
        else
            skipToSemicolon(g);
    }
    static void genBody(GenState& g, bool stopAtStop)
    {
        while (g.pos < g.lt->size)
        {
            char c = cur(g);
            if (c == '}' || c == '\0' || (stopAtStop && c == LEX_STOP))
                return;
            if (c == '#')
            {
                ++g.pos;
                continue;
            }
            genStatement(g);
        }
    }
    static void emitData(GenState& g)
    {
        *g.out << ".const\n";
        for (int i = 0; i < g.it->size; ++i)
        {
            IT::Entry e = g.it->table[i];
            if (e.idtype != IT::L || e.iddatatype != IT::PERO)
                continue;
            int len = static_cast<unsigned char>(e.value.vstr.len);
            *g.out << "lit_" << i << " LABEL BYTE\n";
            for (int j = 0; j <= len; ++j)
            {
                if (j % 12 == 0)
                {
                    if (j)
                        *g.out << "\n";
                    *g.out << "    BYTE ";
                }
                else
                    *g.out << ", ";
                *g.out << (j == len ? 0 : static_cast<int>(static_cast<unsigned char>(e.value.vstr.str[j])));
            }
            *g.out << "\n";
        }
        *g.out << ".data\n";
        for (int i = 0; i < g.it->size; ++i)
        {
            if (g.it->table[i].idtype == IT::V)
            {
                *g.out << "g_" << i << " DWORD " << g.it->table[i].value.vint << '\n';
            }
        }
        *g.out << "argValues DWORD 256 DUP(0)\n";
        *g.out << "argKinds DWORD 256 DUP(0)\n\n";
    }
    static void genProgram(GenState& g)
    {
        while (g.pos < g.lt->size && cur(g) != '{')
            ++g.pos;
        if (cur(g) == '{')
            ++g.pos;
        *g.out << "\nMir PROC\n";
        ASM(g, "push ebp");
        ASM(g, "mov ebp, esp");
        ASM(g, "push 1251");
        ASM(g, "call SetConsoleOutputCP");
        genBody(g, false);
        if (cur(g) == '}')
            ++g.pos;
        ASM(g, "jmp mir_end");
        ASM_LABEL(g, "kubit_overflow");
        ASM(g, "invoke idd_overflow");
        ASM_LABEL(g, "mir_end");
        ASM(g, "mov esp, ebp");
        ASM(g, "pop ebp");
        ASM(g, "ret");
        *g.out << "Mir ENDP\n";
    }
    bool Generate(MFST::Mfst::Deducation& d,LT::LexTable& lt,IT::IdTable& it,std::ostream& out)
    {
        if (lt.size <= 0 || !lt.table || it.size < 0 || d.size <= 0 || !d.nrules)
            return false;
        GenState g{ &lt, &it, &out, 0, 0 };
        out << ".586P\n"
            ".model flat, stdcall\n"
            "ExitProcess PROTO STDCALL :DWORD\n"
            "idd_print PROTO C, argCount:DWORD, kinds:DWORD, values:DWORD\n"
            "idd_input PROTO STDCALL\n"
            "idd_melt PROTO STDCALL, pStr:DWORD\n"
            "idd_inspect PROTO STDCALL, kind:DWORD\n"
            "idd_signal PROTO STDCALL, value:DWORD\n"
            "idd_overflow PROTO STDCALL\n"
            "SetConsoleOutputCP PROTO STDCALL :DWORD\n";
        emitData(g);
        out << "\n.code\n";
        genProgram(g);
        out << "\nmain PROC\n"
            "    call Mir\n"
            "    invoke ExitProcess, 0\n"
            "main ENDP\n\n"
            "end main";
        return true;
    }
}
