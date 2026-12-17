#include "GRB.h"
#include "MFST.h"
#include "IT.h"
#include "PolishNotation.h"
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace CG
{
    bool Generate(MFST::Mfst::Deducation& d, LT::LexTable& lt, IT::IdTable& it, std::ostream& out);
}