#pragma once
#include "LT.h"
#include "IT.h"
#include "Error.h"
#include <vector>
namespace Semantic
{

	bool Analyze(IT::IdTable& it, LT::LexTable& lt);
}
