#include "IT.h"
#include <cstring>

namespace IT {

    IdTable Create(int size) {
        IdTable it;
        if (size > TI_MAXSIZE) {
            ERROR_THROW(202);
        }
        it.maxsize = size;
        it.size = 0;
        it.table = new Entry[size];

        for (int i = 0; i < size; i++) {
            it.table[i].idxfirstLE = -1;
            it.table[i].declPosition = -1;
            it.table[i].id[0] = 0;
            it.table[i].iddatatype = KUBIT;
            it.table[i].idtype = V;
            strcpy_s(it.table[i].scope, sizeof(it.table[i].scope), "global");
            memset(&it.table[i].value, 0, sizeof(it.table[i].value));
        }
        return it;
    }

    void Add(IdTable& idtable, Entry entry) {
        if (idtable.size >= idtable.maxsize) {
            return;
        }
        idtable.table[idtable.size] = entry;
        idtable.size++;
    }

    Entry GetEntry(IdTable& idtable, int n) {
        if (n < 0 || n >= idtable.size) {
            Entry empty;
            memset(&empty, 0, sizeof(empty));
            empty.idxfirstLE = -1;
            empty.id[0] = 0;
            strcpy_s(empty.scope, sizeof(empty.scope), "global");
            return empty;
        }
        return idtable.table[n];
    }

    int IsId(IdTable& idtable, const char* id, const char* scope) {
        for (int i = 0; i < idtable.size; i++) {
            if (strcmp(idtable.table[i].id, id) == 0 && strcmp(idtable.table[i].scope, scope) == 0) return i;
        }
        if (strcmp(scope, "global") != 0) {
            for (int i = 0; i < idtable.size; i++)
                if (strcmp(idtable.table[i].id, id) == 0 && strcmp(idtable.table[i].scope, "global") == 0) return i;
        }
        return TI_NULLIDX;
    }

    void Delete(IdTable& idtable) {
        if (idtable.table) {
            delete[] idtable.table;
            idtable.table = nullptr;
        }
        idtable.size = 0;
        idtable.maxsize = 0;
    }
}