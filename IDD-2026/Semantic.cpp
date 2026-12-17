#include "Semantic.h"
#include <vector>
#include <algorithm>

namespace Semantic
{
    struct Sem
    {
        IT::IdTable& it;
        const LT::LexTable& lt;
        std::vector<bool> hasConst;
        std::vector<int> constVal;
        Sem(IT::IdTable& i, const LT::LexTable& l) : it(i), lt(l), hasConst(i.size, false), constVal(i.size, 0) {
        }
        char lex(int p) const { return (p >= 0 && p < lt.size) ? lt.table[p].lexema[0] : '\0'; }
        bool validId(int idx) const { return idx >= 0 && idx < it.size; }
        int skip(int p, char ch, int dir) const
        {
            while (lex(p) == ch) p += dir;
            return p;
        }
        int closeParen(int p) const
        {
            for (int d = 0, i = p; i < lt.size; ++i)
            {
                if (lex(i) == '(') ++d;
                else if (lex(i) == ')' && --d == 0) return i;
            }
            return -1;
        }
        bool exprType(int p, IT::IDDATATYPE& type) const
        {
            p = skip(p, '(', 1);
            char c = lex(p);
            if (!c) return false;
            if (c == LEX_FETCH || c == LEX_SIGNAL || c == LEX_ENCHANT || c == LEX_PLUS)
                return type = IT::KUBIT, true;
            if (c == LEX_OSMOTRET || c == LEX_INPUT)
                return type = IT::PERO, true;
            int idx = lt.table[p].idxTI;
            if (validId(idx))
                return type = it.table[idx].iddatatype, true;
            return false;
        }
        void checkInit(int p, bool setInit = false)
        {
            p = skip(p, '(', 1);
            if (lex(p) != LEX_ID || !validId(lt.table[p].idxTI)) return;
            IT::Entry& e = it.table[lt.table[p].idxTI];
            if (e.idtype != IT::V && e.idtype != IT::P) return;
            if (setInit) e.isInitialized = true;
            else if (p != e.idxfirstLE && !e.isInitialized)
                throw ERROR_THROW_IN(306, lt.table[p].sn);
        }

        void checkOp(int p, int line, bool left)
        {
            p = skip(p, left ? ')' : '(', left ? -1 : 1);
            char c = lex(p);
            if (!c || c == ';' || c == '(' || c == ')' || c == ',' || c == '{' || c == '}')
                throw ERROR_THROW_IN(305, line);
            if (c == LEX_ID) checkInit(p);
            IT::IDDATATYPE t;
            if (!exprType(p, t) || t != IT::KUBIT)
                throw ERROR_THROW_IN(305, line);
        }
        void checkOverflow(int pos) const
        {
            if (lex(pos - 1) != LEX_LITERAL || lex(pos + 1) != LEX_LITERAL) return;
            int aIdx = lt.table[pos - 1].idxTI, bIdx = lt.table[pos + 1].idxTI;
            if (!validId(aIdx) || !validId(bIdx)) return;
            short a = it.table[aIdx].value.vint, b = it.table[bIdx].value.vint, res = 0;
            switch (lt.table[pos].op)
            {
            case '+': res = a + b; break;
            case '-': res = a - b; break;
            case '*': res = a * b; break;
            case '/':
                if (b == 0) throw ERROR_THROW_IN(310, lt.table[pos].sn);
                res = a / b; break;
            default: return;
            }
            if (res < -128 || res > 127)
                throw ERROR_THROW_IN(307, lt.table[pos].sn);
        }
        bool evalFactor(int& p, int end, int& val) const
        {
            if (p >= end) return false;
            if (lex(p) == '(')
            {
                ++p;
                if (!evalExpr(p, end, val) || lex(p) != ')') return false;
                ++p;
            }
            else if (lex(p) == LEX_LITERAL && validId(lt.table[p].idxTI) && it.table[lt.table[p].idxTI].iddatatype == IT::KUBIT)
                val = it.table[lt.table[p++].idxTI].value.vint;
            else if (lex(p) == LEX_ID && validId(lt.table[p].idxTI) && hasConst[lt.table[p].idxTI])
                val = constVal[lt.table[p++].idxTI];
            else if (p + 3 < end && lex(p) == LEX_FETCH && lex(p + 1) == '(')
            {
                int cl = closeParen(p + 1);
                if (cl == -1 || cl >= end) return false;
                int arg = skip(p + 2, '(', 1);
                int r = arg + 1;
                while (r < cl && lex(r) == ')') ++r;
                if (lex(arg) != LEX_LITERAL || r != cl || !validId(lt.table[arg].idxTI) || it.table[lt.table[arg].idxTI].iddatatype != IT::PERO)
                    return false;
                const char* str = it.table[lt.table[arg].idxTI].value.vstr.str;
                char* endptr = nullptr;
                long v = std::strtol(str, &endptr, 10);
                if (endptr == str || *endptr != '\0') return false;
                val = static_cast<int>(v);
                p = cl + 1;
            }
            else
                return false;
            while (p + 1 < end && lex(p) == '.' && lex(p + 1) == LEX_ENCHANT)
            {
                char op = lt.table[p + 1].op;
                if (op == 'P') ++val; else if (op == 'M') --val; else if (op == 'I') val = -val;
                p += 2;
            }
            return true;
        }
        bool evalTerm(int& p, int end, int& val) const
        {
            if (!evalFactor(p, end, val)) return false;
            while (p < end && lex(p) == LEX_PLUS && (lt.table[p].op == '*' || lt.table[p].op == '/'))
            {
                char op = lt.table[p].op;
                int line = lt.table[p++].sn, rhs = 0;
                if (!evalFactor(p, end, rhs)) return false;
                if (op == '*') val *= rhs;
                else { if (rhs == 0) throw ERROR_THROW_IN(310, line); val /= rhs; }
            }
            return true;
        }
        bool evalExpr(int& p, int end, int& val) const
        {
            if (!evalTerm(p, end, val)) return false;
            while (p < end && lex(p) == LEX_PLUS && (lt.table[p].op == '+' || lt.table[p].op == '-'))
            {
                char op = lt.table[p++].op;
                int rhs = 0;
                if (!evalTerm(p, end, rhs)) return false;
                val = (op == '+') ? val + rhs : val - rhs;
            }
            return true;
        }
        void checkCall(int pos)
        {
            if (lex(pos + 1) != '(') return;
            int cl = closeParen(pos + 1);
            if (cl == -1) return;
            char fn = lex(pos);
            int line = lt.table[pos].sn, depth = 0, argStart = pos + 2, argCount = 0;

            for (int i = pos + 2; i <= cl; ++i)
            {
                char c = lex(i);
                if (c == '(') ++depth;
                else if (c == ')' && depth > 0) --depth;
                if ((c == ',' && depth == 0) || i == cl)
                {
                    int first = skip(argStart, '(', 1);
                    if (argStart < i && first < i)
                    {
                        if (lex(first) == LEX_ID)
                        {
                            checkInit(first, fn == LEX_INPUT);
                            if (fn == LEX_INPUT && validId(lt.table[first].idxTI))
                                hasConst[lt.table[first].idxTI] = false;
                        }
                        IT::IDDATATYPE t;
                        bool ok = exprType(first, t);
                        if ((fn == LEX_FETCH && (!ok || t != IT::PERO)) || ((fn == LEX_OSMOTRET) && (!ok || (t != IT::KUBIT && t != IT::PERO))) || ((fn == LEX_SIGNAL) && (!ok || (t != IT::PERO))))
                            throw ERROR_THROW_IN(309, line);
                    }
                    if (argStart < i) ++argCount;
                    argStart = i + 1;
                }
            }
            if ((fn == LEX_FETCH || fn == LEX_SIGNAL || fn == LEX_OSMOTRET) && argCount != 1)
                throw ERROR_THROW_IN(309, line);
        }
    };
    bool Analyze(IT::IdTable& it, LT::LexTable& lt)
    {
        Sem s(it, lt);
        struct Chest { int depth; std::vector<int> values; };
        std::vector<Chest> chests;
        bool waitBrace = false, foundExit = false, hasMain = false;
        int depth = 0, mainCount = 0, mainIdx = -1;
        IT::IDDATATYPE mainType = IT::KUBIT;

        for (int i = 0; i < it.size; ++i)
            if (it.table[i].idtype == IT::M && ++mainCount == 1)
                hasMain = true, mainIdx = i, mainType = it.table[i].iddatatype;

        for (int i = 0; i < lt.size; ++i)
        {
            const LT::Entry& le = lt.table[i];
            char c = le.lexema[0];

            if (c == LEX_CHEST && i + 1 < lt.size)
            {
                waitBrace = true;
                s.checkInit(i + 1);
                IT::IDDATATYPE t;
                if (s.exprType(i + 1, t) && t != IT::KUBIT)
                    throw ERROR_THROW_IN(302, le.sn);
            }
            else if (c == '{')
            {
                ++depth;
                if (waitBrace) { chests.push_back({ depth, {} }); waitBrace = false; }
            }
            else if (c == '}')
            {
                while (!chests.empty() && chests.back().depth == depth) chests.pop_back();
                --depth;
            }
            else if (c == LEX_CELL && i + 1 < lt.size)
            {
                const LT::Entry& val = lt.table[i + 1];
                if (!s.validId(val.idxTI)) throw ERROR_THROW_IN(302, le.sn);
                const IT::Entry& e = it.table[val.idxTI];
                bool isLit = (val.lexema[0] == LEX_LITERAL && e.idtype == IT::L && e.iddatatype == IT::KUBIT);
                bool isVar = (val.lexema[0] == LEX_ID && (e.idtype == IT::V || e.idtype == IT::P) && e.iddatatype == IT::KUBIT);
                if (!isLit && !isVar) throw ERROR_THROW_IN(302, le.sn);
                if (isVar) s.checkInit(i + 1);
                if (!chests.empty())
                {
                    auto& vals = chests.back().values;
                    if (std::find(vals.begin(), vals.end(), e.value.vint) != vals.end())
                        throw ERROR_THROW_IN(304, val.sn);
                    vals.push_back(e.value.vint);
                }
            }
            else if (c == LEX_ENCHANT && s.lex(i - 1) == '.' && s.lex(i - 2) == LEX_ID)
            {
                s.checkInit(i - 2);
                int idx = lt.table[i - 2].idxTI;
                if (!s.validId(idx) || it.table[idx].iddatatype != IT::KUBIT)
                    throw ERROR_THROW_IN(303, le.sn);
            }
            else if (c == LEX_PLUS)
            {
                s.checkOp(i - 1, le.sn, true);
                s.checkOp(i + 1, le.sn, false);
                s.checkOverflow(i);
                if (le.op == '/')
                {
                    int p = i + 1, div = 0;
                    if (s.evalFactor(p, lt.size, div) && div == 0)
                        throw ERROR_THROW_IN(310, le.sn);
                }
            }
            else if (c == LEX_FETCH || c == LEX_SIGNAL || c == LEX_OSMOTRET || c == LEX_INPUT)
            {
                s.checkCall(i);
            }
            else if (c == LEX_EXIT)
            {
                int p = s.skip(i + 1, ';', 1);
                if (p < lt.size)
                {
                    s.checkInit(p);
                    IT::IDDATATYPE t;
                    if (s.exprType(p, t))
                    {
                        if (hasMain && t != mainType) throw ERROR_THROW_IN(308, le.sn);
                        foundExit = true;
                    }
                }
            }
            else if (c == LEX_ID && s.validId(le.idxTI))
            {
                IT::Entry& e = it.table[le.idxTI];
                if (e.declPosition == -1) throw ERROR_THROW_IN(306, lt.table[e.idxfirstLE].sn);
                char next = s.lex(i + 1);

                if (next == '.')
                {
                    s.checkInit(i);
                    int val = s.hasConst[le.idxTI] ? s.constVal[le.idxTI] : e.value.vint;
                    bool standalone = (i == 0 || s.lex(i - 1) == ';' || s.lex(i - 1) == '{' || s.lex(i - 1) == '>');
                    for (int k = i + 1; s.lex(k) == '.' && s.lex(k + 1) == LEX_ENCHANT; k += 2)
                    {
                        char op = lt.table[k + 1].op;
                        if ((op == 'P' && val == 127) || ((op == 'M' || op == 'I') && val == -128))
                            throw ERROR_THROW_IN(307, lt.table[k + 1].sn);
                        if (op == 'P') ++val; else if (op == 'M') --val; else if (op == 'I') val = -val;
                    }
                    if (standalone && s.hasConst[le.idxTI]) s.constVal[le.idxTI] = val;
                }
                if ((e.idtype == IT::V || e.idtype == IT::P) && next == '=' && i + 2 < lt.size)
                {
                    int end = i + 2;
                    bool arith = false;
                    while (end < lt.size && s.lex(end) != ';' && s.lex(end) != ')' && s.lex(end) != ',')
                        arith |= (s.lex(end++) == 'v');
                    int right = s.skip(i + 2, '(', 1);
                    if (right < end)
                    {
                        s.checkInit(right);
                        IT::IDDATATYPE t;
                        if ((arith && e.iddatatype != IT::KUBIT) ||
                            (!arith && s.exprType(right, t) && e.iddatatype != t))
                            throw ERROR_THROW_IN(305, lt.table[i + 1].sn);
                    }
                    e.isInitialized = true;
                    int ep = i + 2, ev = 0;
                    s.hasConst[le.idxTI] = (e.iddatatype == IT::KUBIT && s.evalExpr(ep, end, ev) && ep == end);
                    if (s.hasConst[le.idxTI]) s.constVal[le.idxTI] = ev;
                }
                else if ((e.idtype == IT::F || e.idtype == IT::M) && next == '(')
                    s.checkCall(i);
                else if ((e.idtype == IT::V || e.idtype == IT::P) && i != e.idxfirstLE && next != '=')
                    s.checkInit(i);
            }
        }
        if (mainCount > 1) throw ERROR_THROW_IN(301, lt.table[it.table[mainIdx].idxfirstLE].sn);
        if (mainIdx != -1 && !foundExit) throw ERROR_THROW_IN(308, lt.table[it.table[mainIdx].idxfirstLE].sn);
        return true;
    }
}