#pragma once
#include "In.h"
#include "FST.h"
#include "LT.h"
#include "IT.h"

namespace Lexer {
	char getKeywordType(const char* word);
	bool isNumber(const char* word);
	char isIdentifier(const char* word);
	void putLex(LT::LexTable& lt, char lex, int sn, int idxTI, char op = 0);
	int putId(IT::IdTable& it, LT::LexTable& lt, const char* word, const char* scope, IT::IDDATATYPE datatype, IT::IDTYPE idtype, int line, bool isDeclaration = false);
	void pushScope(char scopes[32][256], int& top, const char* name);
	void popScope(int& top);
	void Lexer(In::IN& in, LT::LexTable& lt, IT::IdTable& it);
	void writeLexTable(LT::LexTable& lt, IT::IdTable& it, std::ostream& out);
	void writeIdTable(IT::IdTable& it, std::ostream& out);
}
