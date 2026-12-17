#pragma once

#include "LT.h"
#include "IT.h"
#define FUNCTION '@'

namespace Polish
{
    bool PolishNotation(int pos, LT::LexTable& lt, IT::IdTable& it);
    void PolishNotationAll(LT::LexTable& lt, IT::IdTable& it);
}