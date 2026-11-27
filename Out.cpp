#include "Out.h"
using namespace std;


namespace Out {
    OUT getout(wchar_t outfile[]) {

        OUT out;
        out.streamOut = new std::ofstream;
        out.streamOut->open(outfile);
        if (!out.streamOut->is_open())
        {
            throw ERROR_THROW(110);
        }
        wcscpy_s(out.outfile, outfile);
        return out;
    }

    void WriteErrorOut(OUT out, Error::ERROR error) {
        if (error.inext.line != -1)
        {
            *out.streamOut << "Ошибка: " << error.id << ": " << error.massage << ", строка: " << error.inext.line << ", позиция: " << error.inext.col << endl << endl;
        }
        else {
            *out.streamOut << "Ошибка: " << error.id << ":" << error.massage << endl;
        }
    }
    void WriteInOut(OUT out, In::IN in) {
        for (int i = 0; i < in.tokenCount; ++i) {
            *out.streamOut << (const char*)in.text[i];
            *out.streamOut << ' ';
            if (i + 1 < in.tokenCount && in.tokenLine[i + 1] != in.tokenLine[i])
                *out.streamOut << '|';
        }
    }
    void Close(OUT& out) {
        if (out.streamOut) {
            out.streamOut->close();
            delete out.streamOut;
            out.streamOut = nullptr;
        }
    }
};