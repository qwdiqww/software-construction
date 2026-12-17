#pragma once
#include "Error.h"
#define LEXEMA_FIXSIZE 1
#define LT_MAXSIZE 4096
#define LT_TI_NULLIDX 0xffffffff
#define LEX_ID 'i'
#define LEX_KUBIT 't'
#define LEX_PERO 't'
#define LEX_CRAFT 'c'
#define LEX_INPUT 'g'
#define LEX_IZLOZHIT 'q'
#define LEX_EXIT 'e'
#define LEX_CHEST 'h'
#define LEX_CELL 'x'
#define LEX_STOP 's'
#define LEX_ENCHANT 'u'
#define LEX_DISENCHANT 'u'
#define LEX_INVERT 'u'
#define LEX_SIGNAL 'z'
#define LEX_FETCH 'f'
#define LEX_OSMOTRET 'o'
#define LEX_LITERAL 'l'
#define LEX_MIR 'm'
#define LEX_PLUS 'v'
#define LEX_MINUS 'v'
#define LEX_MULATION 'v'
#define LEX_DIVISION 'v'

namespace LT {
	struct Entry {
		char lexema[LEXEMA_FIXSIZE];
		int sn;
		int idxTI;
		char op = 0;
		int paramsCount = 0;
	};

	struct LexTable {
		int maxsize;
		int size;
		Entry* table;
	};
	LexTable Create(int size);
	Entry GetEntry(LexTable& lextable, int n);
	void Add(LexTable& lextable, Entry entry);
	void Delete(LexTable& lextable);
}