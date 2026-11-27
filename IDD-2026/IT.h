#pragma once
#include "Error.h"
#define ID_MAXSIZE 100
#define TI_MAXSIZE 4096
#define TI_INT_DEFAULT 0x00000000
#define TI_STR_DEFAULT 0x00
#define TI_NULLIDX 0xffffffff
#define TI_STR_MAXSIZE 255
namespace IT {
	enum IDDATATYPE { KUBIT = 1, PERO = 2, UNDEF = 3 };
	enum IDTYPE { V = 1, F = 2, P = 3, L = 3, M = 4, O = 5};
	struct Entry {
		int idxfirstLE;
		char id[ID_MAXSIZE];
		IDDATATYPE iddatatype;
		IDTYPE idtype;
		char scope[255];
		union {
			int vint;
			struct
			{
				char len;
				char str[TI_STR_MAXSIZE - 1];
			} vstr;
		} value;
		int declPosition = -1;
		bool isInitialized = false;
	};
	struct IdTable {
		int maxsize;
		int size;
		Entry* table;
	};
	IdTable Create(int size);
	void Add(IdTable& idtable, Entry entry);
	Entry GetEntry(IdTable& idtable, int n);
	int IsId(IdTable& idtable, const char* id, const char* scope);
	void Delete(IdTable& idtable);
}