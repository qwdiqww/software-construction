#include "LT.h"
#include <cstring>

namespace LT {

    LexTable Create(int size) {
        LexTable lt;
        if (size > LT_MAXSIZE) {
            ERROR_THROW(201);
        }
        lt.maxsize = size;
        lt.size = 0;
        lt.table = new Entry[size];
        for (int i = 0; i < size; i++) {
            lt.table[i].lexema[0] = 0;
            lt.table[i].sn = -1;
            lt.table[i].idxTI = LT_TI_NULLIDX;
        }
        return lt;
    }

    void Add(LexTable& lextable, Entry entry) {
        if (lextable.size >= lextable.maxsize) {
            return;
        }
        lextable.table[lextable.size] = entry;
        lextable.size++;
    }
    Entry GetEntry(LexTable& lextable, int n) {
        if (n < 0 || n >= lextable.size) {
            Entry empty;
            empty.lexema[0] = 0;
            empty.sn = -1;
            empty.idxTI = LT_TI_NULLIDX;
            return empty;
        }
        return lextable.table[n];
    }

    void Delete(LexTable& lextable) {
        if (lextable.table) {
            delete[] lextable.table;
            lextable.table = nullptr;
        }
        lextable.size = 0;
        lextable.maxsize = 0;
    }
}