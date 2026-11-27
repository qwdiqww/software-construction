#include "Semantic.h"

namespace Semantic
{
    int FindCloseParen(LT::LexTable& lt, int openIdx)
    {
        int depth = 0;
        for (int i = openIdx; i < lt.size; ++i)
        {
            if (lt.table[i].lexema[0] == '(') ++depth;
            else if (lt.table[i].lexema[0] == ')' && --depth == 0) return i;
        }
        return -1;
    }
    bool ExprType(IT::IdTable& it, LT::LexTable& lt, int pos, IT::IDDATATYPE& out)
    {
        if (pos < 0 || pos >= lt.size) return false;
        char c = lt.table[pos].lexema[0];
        if (c == LEX_FETCH || c == LEX_SIGNAL || c == LEX_ENCHANT)
        {
            out = IT::KUBIT;
            return true;
        }
        if (c == LEX_OSMOTRET || c == LEX_INPUT)
        {
            out = IT::PERO;
            return true;
        }
        if (lt.table[pos].idxTI != LT_TI_NULLIDX)
        {
            out = it.table[lt.table[pos].idxTI].iddatatype;
            return true;
        }
        return false;
    }
    void CheckInit(IT::IdTable& it, LT::LexTable& lt, int idx, bool markInit)
    {
        if (idx < 0 || idx >= lt.size) return;
        LT::Entry le = lt.table[idx];
        if (lt.table[idx].lexema[0] != LEX_ID || lt.table[idx].idxTI == LT_TI_NULLIDX) return;
        if (it.table[le.idxTI].idtype != IT::V && it.table[le.idxTI].idtype != IT::P) return;
        if (markInit) { it.table[le.idxTI].isInitialized = true; return; }
        if (idx != it.table[le.idxTI].idxfirstLE && !it.table[le.idxTI].isInitialized)
            throw ERROR_THROW_IN(614, le.sn, 0);
    }
    void CheckCall(IT::IdTable& it, LT::LexTable& lt, int fnIdx)
    {
        if (fnIdx + 1 >= lt.size || lt.table[fnIdx + 1].lexema[0] != '(') return;
        int close = FindCloseParen(lt, fnIdx + 1);
        if (close == -1) return;
        char fnLex = lt.table[fnIdx].lexema[0];
        int depth = 0, argStart = -1, argCount = 0;
        for (int k = fnIdx + 1; k <= close; ++k)
        {
            char tok = lt.table[k].lexema[0];
            if (tok == '(' && ++depth == 1) argStart = k + 1;
            else if ((tok == ',' && depth == 1) || (tok == ')' && depth == 1))
            {
                if (argStart < k)
                {
                    if (lt.table[argStart].lexema[0] == LEX_ID)
                        CheckInit(it, lt, argStart, fnLex == LEX_INPUT);
                    IT::IDDATATYPE t;
                    bool ok = ExprType(it, lt, argStart, t);
                    int line = lt.table[fnIdx].sn;
                    if (fnLex == LEX_FETCH && (!ok || !(t == IT::PERO)))
                        throw ERROR_THROW_IN(617, line, 0);
                    if (fnLex == LEX_SIGNAL && (!ok || !(t == IT::KUBIT)))
                        throw ERROR_THROW_IN(617, line, 0);
                    if (fnLex == LEX_OSMOTRET && (!ok || (!(t == IT::KUBIT) && !(t == IT::PERO))))
                        throw ERROR_THROW_IN(618, line, 0);
                    ++argCount;
                }
                if (tok == ')') --depth;
                else argStart = k + 1;
            }
            else if (tok == ')')
            {
                --depth;
            }
        }
        if ((fnLex == LEX_FETCH || fnLex == LEX_SIGNAL || fnLex == LEX_OSMOTRET) && argCount != 1)
            throw ERROR_THROW_IN(617, lt.table[fnIdx].sn, 0);
    }
    void CheckMainUniqueAndExists(IT::IdTable& it, LT::LexTable& lt, bool foundExit)
    {
        int mainCount = 0, mirIdx = -1;
        for (int i = 0; i < it.size; ++i)
        {
            if (it.table[i].idtype == IT::M)
            {
                ++mainCount;
                if (mirIdx == -1) mirIdx = i;
            }
        }
        if (mainCount > 1)
            throw ERROR_THROW_IN(609, mirIdx >= 0 ? lt.table[it.table[mirIdx].idxfirstLE].sn : 0, 0);
        if (mirIdx >= 0 && !foundExit)
            throw ERROR_THROW_IN(616, lt.table[it.table[mirIdx].idxfirstLE].sn, 0);
    }
    bool Analyze(IT::IdTable& it, LT::LexTable& lt)
    {
        struct Chest { int depth; std::vector<int> vals; };
        std::vector<Chest> chests;
        bool waitBrace = false, foundExit = false, hasMir = false;
        int depth = 0;
        IT::IDDATATYPE mirType;
        for (int m = 0; m < it.size; ++m)
            if (it.table[m].idtype == IT::M) { mirType = it.table[m].iddatatype; hasMir = true; break; }
        for (int i = 0; i < lt.size; ++i)
        {
            LT::Entry le = lt.table[i];
            char c = le.lexema[0];
            if (c == LEX_CHEST && i + 1 < lt.size) {
                waitBrace = true;
                CheckInit(it, lt, i + 1);
                IT::IDDATATYPE t;
                if (ExprType(it, lt, i + 1, t) && !(t == IT::KUBIT)) throw ERROR_THROW_IN(610, le.sn, 0);
            }
            else if (c == '{') {
                ++depth;
                if (waitBrace) { chests.push_back({ depth, {} }); waitBrace = false; }
            }
            else if (c == '}') {
                while (!chests.empty() && chests.back().depth == depth) chests.pop_back();
                --depth;
            }
            else if (c == LEX_CELL && i + 1 < lt.size) {
                LT::Entry vLe = lt.table[i + 1];
                if (vLe.idxTI == LT_TI_NULLIDX) throw ERROR_THROW_IN(610, le.sn, 0);
                IT::Entry e = it.table[vLe.idxTI];
                bool okLit = (vLe.lexema[0] == LEX_LITERAL && e.idtype == IT::L && e.iddatatype == IT::KUBIT);
                bool okVar = (vLe.lexema[0] == LEX_ID && (e.idtype == IT::V || e.idtype == IT::P) && e.iddatatype == IT::KUBIT);
                if (!okLit && !okVar) throw ERROR_THROW_IN(610, le.sn, 0);
                if (okVar) CheckInit(it, lt, i + 1);
                if (!chests.empty()) {
                    auto& v = chests.back().vals;
                    if (std::find(v.begin(), v.end(), e.value.vint) != v.end()) throw ERROR_THROW_IN(612, vLe.sn, 0);
                    v.push_back(e.value.vint);
                }
            }
            else if (c == LEX_ENCHANT && i >= 2 && lt.table[i - 1].lexema[0] == '.' && lt.table[i - 2].lexema[0] == LEX_ID && lt.table[i - 2].idxTI != LT_TI_NULLIDX) {
                CheckInit(it, lt, i - 2);
                if (!(it.table[lt.table[i - 2].idxTI].iddatatype == IT::KUBIT)) throw ERROR_THROW_IN(611, le.sn, 0);
            }
            else if (c == LEX_FETCH || c == LEX_OSMOTRET || c == LEX_SIGNAL || c == LEX_INPUT) {
                CheckCall(it, lt, i);
            }
            else if (c == LEX_EXIT) {
                int j = i + 1;
                while (j < lt.size && lt.table[j].lexema[0] == ';') ++j;
                if (j < lt.size) {
                    CheckInit(it, lt, j);
                    IT::IDDATATYPE retT;
                    if (ExprType(it, lt, j, retT)) {
                        if (hasMir && retT != mirType) throw ERROR_THROW_IN(616, le.sn, 0);
                        foundExit = true;
                    }
                }
            }
            else if (c == LEX_ID && le.idxTI != LT_TI_NULLIDX) {
                IT::Entry e = it.table[le.idxTI];
                char next = (i + 1 < lt.size) ? lt.table[i + 1].lexema[0] : '\0';
            if (next == '.' && (((lt.table[i + 2].op == 'P' || lt.table[i + 2].op == 'I') && it.table[lt.table[i].idxTI].value.vint == 127) || ((lt.table[i + 2].op == 'M' || lt.table[i + 2].op == 'I') && it.table[lt.table[i].idxTI].value.vint == -128))) throw ERROR_THROW_IN(615, lt.table[i + 2].sn, 0);
                if ((e.idtype == IT::V || e.idtype == IT::P) && next == '=' && i + 2 < lt.size) {
                    char rc = lt.table[i + 2].lexema[0];
                    if (rc != ';' && rc != ')' && rc != ',') {
                        CheckInit(it, lt, i + 2);
                        IT::IDDATATYPE rhsT;
                        if (ExprType(it, lt, i + 2, rhsT) && e.iddatatype != rhsT) throw ERROR_THROW_IN(613, lt.table[i + 1].sn, 0);
                    }
                    else
                        e.isInitialized = true;
                }
                else if ((e.idtype == IT::F || e.idtype == IT::M) && next == '(') CheckCall(it, lt, i);
                else if ((e.idtype == IT::V || e.idtype == IT::P) && i != e.idxfirstLE && next != '=') CheckInit(it, lt, i);
            }
        }
        CheckMainUniqueAndExists(it, lt, foundExit);
        return true;
    }
}