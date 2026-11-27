
#pragma once

#include "LT.h"
#include "IT.h"
#include "Error.h"
#include <vector>
namespace Semantic
{
	int FindCloseParen(const LT::LexTable& lt, int openIdx);
	bool ExprType(const IT::IdTable& it, LT::LexTable& lt, int pos, IT::IDDATATYPE& out);
	void CheckInit(IT::IdTable& it, LT::LexTable& lt, int idx, bool markInit = false);
	void CheckCall(IT::IdTable& it, LT::LexTable& lt, int fnIdx);
	void CheckMainUniqueAndExists(IT::IdTable& it, LT::LexTable& lt, bool foundExit);
	bool Analyze(IT::IdTable& it, LT::LexTable& lt);
}
