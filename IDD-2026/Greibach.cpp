
#include "GRB.h"

namespace GRB
{
#define NS(n) Rule::Chain::N(n)
#define TS(n) Rule::Chain::T(n)

    Greibach getGreibach()
    {
        return Greibach(NS('S'), TS('$'), 9,
            Rule(NS('S'), 600, 1,
                Rule::Chain(7, TS('t'), TS('m'), TS('('), TS(')'), TS('{'), NS('B'), TS('}'))),
            Rule(NS('B'), 601, 8,
                Rule::Chain(5, TS('c'), TS('t'), TS('i'), TS(';'), NS('B')),
                Rule::Chain(7, TS('c'), TS('t'), TS('i'), TS('='), NS('E'), TS(';'), NS('B')),
                Rule::Chain(5, TS('i'), TS('='), NS('E'), TS(';'), NS('B')),
                Rule::Chain(6, TS('q'), TS('('), NS('A'), TS(')'), TS(';'), NS('B')),
                Rule::Chain(5, TS('g'), TS('('), TS(')'), TS(';'), NS('B')),
                Rule::Chain(6, TS('h'), TS('i'), TS('{'), NS('C'), TS('}'), NS('B')),
                Rule::Chain(4, TS('i'), NS('U'), TS(';'), NS('B')),
                Rule::Chain(3, TS('e'), NS('X'), TS(';'))
            ),
            Rule(NS('C'), 602, 2,
                Rule::Chain(6, TS('x'), NS('E'), TS('-'), TS('>'), NS('D'), NS('C')),
                Rule::Chain(5, TS('x'), NS('E'), TS('-'), TS('>'), NS('D'))),
            Rule(NS('D'), 603, 9,
                Rule::Chain(2, TS('s'), TS(';')),
                Rule::Chain(5, TS('c'), TS('t'), TS('i'), TS(';'), NS('D')),
                Rule::Chain(7, TS('c'), TS('t'), TS('i'), TS('='), NS('E'), TS(';'), NS('D')),
                Rule::Chain(5, TS('i'), TS('='), NS('E'), TS(';'), NS('D')),
                Rule::Chain(6, TS('q'), TS('('), NS('A'), TS(')'), TS(';'), NS('D')),
                Rule::Chain(5, TS('g'), TS('('), TS(')'), TS(';'), NS('D')),
                Rule::Chain(6, TS('h'), TS('i'), TS('{'), NS('C'), TS('}'), NS('D')),
                Rule::Chain(4, TS('i'), NS('U'), TS(';'), NS('D')),
                Rule::Chain(4, TS('e'), NS('X'), TS(';'), NS('D'))
            ),
            Rule(NS('E'), 604, 18,
                Rule::Chain(1, TS('i')),
                Rule::Chain(1, TS('l')),
                Rule::Chain(4, TS('z'), TS('('), TS('i'), TS(')')),
                Rule::Chain(4, TS('z'), TS('('), TS('l'), TS(')')),
                Rule::Chain(6, TS('f'), TS('('), TS('g'), TS('('), TS(')'), TS(')')),
                Rule::Chain(4, TS('f'), TS('('), NS('E'), TS(')')),
                Rule::Chain(4, TS('o'), TS('('), TS('i'), TS(')')),
                Rule::Chain(3, TS('g'), TS('('), TS(')')),
                Rule::Chain(3, TS('('), NS('E'), TS(')')),
                Rule::Chain(2, TS('i'), NS('U')),
                Rule::Chain(3, TS('i'), NS('U'), NS('M')),
                Rule::Chain(2, TS('i'), NS('M')),
                Rule::Chain(2, TS('l'), NS('M')),
                Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('M')),
                Rule::Chain(4, TS('f'), TS('('), NS('E'), TS(')'), NS('M')),
                Rule::Chain(5, TS('z'), TS('('), TS('l'), TS(')'), NS('M')),
                Rule::Chain(5, TS('z'), TS('('), TS('i'), TS(')'), NS('M')),
                Rule::Chain(6, TS('f'), TS('('), TS('g'), TS('('), TS(')'), TS(')'), NS('M'))
            ),
            Rule(NS('M'), 608, 2,
                Rule::Chain(2, TS('v'), NS('E')),
                Rule::Chain(3, TS('v'), NS('E'), NS('M'))
            ),
            Rule(NS('X'), 607, 2,
                Rule::Chain(1, TS('i')),
                Rule::Chain(1, TS('l'))
            ),
            Rule(NS('A'), 605, 15,
                Rule::Chain(1, TS('i')),
                Rule::Chain(1, TS('l')),
                Rule::Chain(4, TS('z'), TS('('), TS('i'), TS(')')),
                Rule::Chain(4, TS('z'), TS('('), TS('b'), TS(')')),
                Rule::Chain(6, TS('f'), TS('('), TS('g'), TS('('), TS(')'), TS(')')),
                Rule::Chain(4, TS('f'), TS('('), NS('E'), TS(')')),
                Rule::Chain(4, TS('o'), TS('('), TS('i'), TS(')')),
                Rule::Chain(3, TS('g'), TS('('), TS(')')),
                Rule::Chain(3, TS('i'), TS(','), NS('A')),
                Rule::Chain(3, TS('l'), TS(','), NS('A')),
                Rule::Chain(6, TS('z'), TS('('), TS('b'), TS(')'), TS(','), NS('A')),
                Rule::Chain(8, TS('f'), TS('('), TS('g'), TS('('), TS(')'), TS(')'), TS(','), NS('A')),
                Rule::Chain(6, TS('f'), TS('('), NS('E'), TS(')'), TS(','), NS('A')),
                Rule::Chain(6, TS('o'), TS('('), TS('i'), TS(')'), TS(','), NS('A')),
                Rule::Chain(5, TS('g'), TS('('), TS(')'), TS(','), NS('A'))
            ),
            Rule(NS('U'), 606, 2,
            Rule::Chain(3, TS('.'), TS('u'), NS('U')),
            Rule::Chain(2, TS('.'), TS('u'))
            )
        );
#undef NS
#undef TS
    }
}