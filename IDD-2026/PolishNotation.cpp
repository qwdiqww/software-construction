
#include "PolishNotation.h"
#include <stack>

namespace Polish
{
    struct StackItem
    {
        LT::Entry entry;
        bool function;
        int commas;
        int openPos;
    };
    int Priority(char op)
    {
        switch (op)
        {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case 'M':
        case 'P':
        case 'I':
            return 3;
        default:
            return 0;
        }
    }
    bool IsFunction(char lex)
    {
        return lex == LEX_IZLOZHIT ||lex == LEX_INPUT ||lex == LEX_FETCH ||lex == LEX_OSMOTRET ||lex == LEX_SIGNAL;
    }
    bool IsOperand(char lex)
    {
        return lex == LEX_ID ||lex == LEX_LITERAL;
    }

    bool PolishNotation(int pos, LT::LexTable& lt, IT::IdTable& it)
    {
        int end = pos;
        int bracket = 0;
        while (end < lt.size)
        {
            char c = lt.table[end].lexema[0];
            if (c == '(')
                ++bracket;
            else if (c == ')')
                --bracket;
            if (c == ';' && bracket == 0)
                break;
            ++end;
        }
        if (end >= lt.size)
            return false;
        LT::Entry result[LT_MAXSIZE];
        int resultSize = 0;
        std::stack<StackItem> st;
        for (int i = pos; i < end; ++i)
        {
            LT::Entry e = lt.table[i];
            char c = e.lexema[0];
            if (c == '.' && i + 1 < end && lt.table[i + 1].lexema[0] == LEX_ENCHANT)
            {
                continue;
            }
            else if (IsOperand(c))
            {
                if (resultSize >= LT_MAXSIZE)
                    return false;
                result[resultSize++] = e;
                continue;
            }
            else if (IsFunction(c) && i + 1 < end && lt.table[i + 1].lexema[0] == '(')
            {
                st.push({ e, true, 0, -1 });
                continue;
            }
            else if (c == '(')
            {
                st.push({ e, false, 0, i });
                continue;
            }
            else if (c == ')')
            {
                while (!st.empty() &&st.top().entry.lexema[0] != '(')
                {
                    if (resultSize >= LT_MAXSIZE)
                        return false;
                    result[resultSize++] = st.top().entry;
                    st.pop();
                }
                if (st.empty())
                    return false;
                int openPos = st.top().openPos;
                st.pop();
                if (!st.empty() && st.top().function)
                {
                    LT::Entry fn = st.top().entry;
                    int commas = st.top().commas;
                    st.pop();
                    fn.op = fn.lexema[0];
                    fn.lexema[0] = FUNCTION;
                    if (openPos + 1 == i)
                        fn.paramsCount = 0;
                    else
                        fn.paramsCount = commas + 1;
                    if (resultSize >= LT_MAXSIZE)
                        return false;
                    result[resultSize++] = fn;
                }
                continue;
            }
            else if (c == ',')
            {
                while (!st.empty() && st.top().entry.lexema[0] != '(')
                {
                    if (resultSize >= LT_MAXSIZE)
                        return false;
                    result[resultSize++] = st.top().entry;
                    st.pop();
                }
                if (st.empty())
                    return false;
                if (st.size() >= 2)
                {
                    std::stack<StackItem> temp;
                    StackItem open = st.top();
                    st.pop();
                    StackItem fn = st.top();
                    st.pop();
                    ++fn.commas;
                    st.push(fn);
                    st.push(open);
                }
                continue;
            }
            else if (c == LEX_PLUS || c == LEX_ENCHANT)
            {
                while (!st.empty() && st.top().entry.lexema[0] != '(' &&!st.top().function && Priority(st.top().entry.op) >= Priority(e.op))
                {
                    if (resultSize >= LT_MAXSIZE)
                        return false;
                    result[resultSize++] = st.top().entry;
                    st.pop();
                }
                st.push({ e, false, 0, -1 });
                continue;
            }
            if (resultSize >= LT_MAXSIZE)
                return false;

            result[resultSize++] = e;
        }
        while (!st.empty())
        {
            if (st.top().entry.lexema[0] == '(' || st.top().function)
                return false;
            if (resultSize >= LT_MAXSIZE)
                return false;
            result[resultSize++] = st.top().entry;
            st.pop();
        }
        int oldSize = end - pos;
        if (resultSize > oldSize)
            return false;
        for (int i = 0; i < resultSize; ++i)
            lt.table[pos + i] = result[i];
        for (int i = resultSize; i < oldSize; ++i)
        {
            lt.table[pos + i].lexema[0] = '#';
            lt.table[pos + i].idxTI = -1;
            lt.table[pos + i].op = 0;
            lt.table[pos + i].paramsCount = 0;
        }
        return true;
    }
    void PolishNotationAll(LT::LexTable& lt, IT::IdTable& it)
    {
        for (int i = 0; i < lt.size; ++i)
        {
            if (lt.table[i].lexema[0] == '=')
            {
                if (!PolishNotation(i + 1, lt, it))
                    return;
            }
        }
    }
}
