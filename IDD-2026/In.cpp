#include "In.h"
#include "Error.h"
#include <fstream>
#include <cstring>
#include <cctype>

namespace In
{
    void addToken(IN& in, const char* token, int len, int line)
    {
        if (len <= 0)
            return;
        if (in.tokenCount >= IN_MAX_LEN_TEXT)
            throw ERROR_THROW(124);
        in.text[in.tokenCount] = new unsigned char[len + 1];
        memcpy(in.text[in.tokenCount], token, len);
        in.text[in.tokenCount][len] = '\0';
        in.lineSize[in.tokenCount] = len;
        in.tokenLine[in.tokenCount] = line;
        in.tokenCount++;
    }
    IN getin(wchar_t infile[])
    {
        IN in{};
        static int initCode[256] = IN_CODE_TABLE;
        memcpy(in.code, initCode, sizeof(in.code));
        in.size = 0;
        in.lines = 0;
        in.ignor = 0;
        in.tokenCount = 0;
        const int cap = IN_MAX_LEN_TEXT;
        in.text = new unsigned char* [cap] {};
        in.lineSize = new int[cap] {};
        in.tokenLine = new int[cap] {};
        std::ifstream fin(infile);
        if (!fin.is_open())
            throw ERROR_THROW(110);
        int line = 0;
        char c;
        char word[256] = { 0 };
        int wordLen = 0;
        bool inString = false;
        bool inAngleString = false;
        while (fin.get(c))
        {
            in.size++;
            if (c == '\n')
            {
                if (inString || inAngleString)
                    throw ERROR_THROW_IN(203, line, wordLen);
                addToken(in, word, wordLen, line);
                wordLen = 0;
                line++;
                in.lines = line;
                continue;
            }
            if (inAngleString)
            {
                if (wordLen >= 255)
                    throw ERROR_THROW(204);
                word[wordLen++] = c;
                if (c == '>')
                {
                    addToken(in, word, wordLen, line);
                    wordLen = 0;
                    inAngleString = false;
                }
                continue;
            }
            if (c == '<')
            {
                addToken(in, word, wordLen, line);
                wordLen = 0;
                word[wordLen++] = c;
                inAngleString = true;
                continue;
            }
            if (c == '\'')
            {
                if (!inString)
                {
                    addToken(in, word, wordLen, line);
                    wordLen = 0;
                    word[wordLen++] = c;
                    inString = true;
                    continue;
                }
                else
                {
                    if (wordLen >= 255)
                        throw ERROR_THROW(204);
                    word[wordLen++] = c;
                    addToken(in, word, wordLen, line);
                    wordLen = 0;
                    inString = false;
                    continue;
                }
            }
            if (inString || inAngleString)
            {
                if (wordLen >= 255)
                    throw ERROR_THROW(204);
                word[wordLen++] = c;
                continue;
            }
            unsigned char uc = (unsigned char)c;
            if (isspace(uc))
            {
                addToken(in, word, wordLen, line);
                wordLen = 0;
                continue;
            }
            if (in.code[uc] == IN::I)
            {
                addToken(in, word, wordLen, line);
                wordLen = 0;
                in.ignor++;
                continue;
            }
            if (in.code[uc] == IN::S)
            {
                if (c == '-')
                {
                    int next = fin.peek();
                    if (next != EOF && std::isdigit((unsigned char)next))
                    {
                        if (wordLen >= 255) throw ERROR_THROW(204);
                        word[wordLen++] = c;
                        continue;
                    }
                }
                addToken(in, word, wordLen, line);
                wordLen = 0;
                char sep[2] = { c, '\0' };
                addToken(in, sep, 1, line);
                continue;
            }
            if (wordLen >= 255)
                throw ERROR_THROW(204);
            word[wordLen++] = c;
        }
        if (inString || inAngleString)
            throw ERROR_THROW_IN(203, line, wordLen);
        addToken(in, word, wordLen, line);
        if (in.tokenCount > 0 && in.lines == 0)
            in.lines = 1;
        return in;
    }

    void freein(IN& in)
    {
        if (in.text)
        {
            for (int i = 0; i < in.tokenCount; i++)
                delete[] in.text[i];
            delete[] in.text;
        }
        delete[] in.lineSize;
        delete[] in.tokenLine;
        in.text = nullptr;
        in.lineSize = nullptr;
        in.tokenLine = nullptr;
        in.tokenCount = 0;
    }
}