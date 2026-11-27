#include "Lexer.h"
#include "Error.h"
#include <cstring>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iomanip>

namespace Lexer
{
    FST::FST typeKubit("кубит", 6,
        FST::NODE(1, FST::RELATION('к', 1)),
        FST::NODE(1, FST::RELATION('у', 2)),
        FST::NODE(1, FST::RELATION('б', 3)),
        FST::NODE(1, FST::RELATION('и', 4)),
        FST::NODE(1, FST::RELATION('т', 5)),
        FST::NODE()
    );
    FST::FST typePero("перо", 5,
        FST::NODE(1, FST::RELATION('п', 1)),
        FST::NODE(1, FST::RELATION('е', 2)),
        FST::NODE(1, FST::RELATION('р', 3)),
        FST::NODE(1, FST::RELATION('о', 4)),
        FST::NODE()
    );
    FST::FST typeCraft("скрафтить", 10,
        FST::NODE(1, FST::RELATION('с', 1)),
        FST::NODE(1, FST::RELATION('к', 2)),
        FST::NODE(1, FST::RELATION('р', 3)),
        FST::NODE(1, FST::RELATION('а', 4)),
        FST::NODE(1, FST::RELATION('ф', 5)),
        FST::NODE(1, FST::RELATION('т', 6)),
        FST::NODE(1, FST::RELATION('и', 7)),
        FST::NODE(1, FST::RELATION('т', 8)),
        FST::NODE(1, FST::RELATION('ь', 9)),
        FST::NODE()
    );
    FST::FST typeInput("принять", 8,
        FST::NODE(1, FST::RELATION('п', 1)),
        FST::NODE(1, FST::RELATION('р', 2)),
        FST::NODE(1, FST::RELATION('и', 3)),
        FST::NODE(1, FST::RELATION('н', 4)),
        FST::NODE(1, FST::RELATION('я', 5)),
        FST::NODE(1, FST::RELATION('т', 6)),
        FST::NODE(1, FST::RELATION('ь', 7)),
        FST::NODE()
    );
    FST::FST typeIzlozhit("изложить", 9,
        FST::NODE(1, FST::RELATION('и', 1)),
        FST::NODE(1, FST::RELATION('з', 2)),
        FST::NODE(1, FST::RELATION('л', 3)),
        FST::NODE(1, FST::RELATION('о', 4)),
        FST::NODE(1, FST::RELATION('ж', 5)),
        FST::NODE(1, FST::RELATION('и', 6)),
        FST::NODE(1, FST::RELATION('т', 7)),
        FST::NODE(1, FST::RELATION('ь', 8)),
        FST::NODE()
    );
    FST::FST typeExit("покинутьИгру", 13,
        FST::NODE(1, FST::RELATION('п', 1)),
        FST::NODE(1, FST::RELATION('о', 2)),
        FST::NODE(1, FST::RELATION('к', 3)),
        FST::NODE(1, FST::RELATION('и', 4)),
        FST::NODE(1, FST::RELATION('н', 5)),
        FST::NODE(1, FST::RELATION('у', 6)),
        FST::NODE(1, FST::RELATION('т', 7)),
        FST::NODE(1, FST::RELATION('ь', 8)),
        FST::NODE(1, FST::RELATION('И', 9)),
        FST::NODE(1, FST::RELATION('г', 10)),
        FST::NODE(1, FST::RELATION('р', 11)),
        FST::NODE(1, FST::RELATION('у', 12)),
        FST::NODE()
    );
    FST::FST typeChest("сундук", 7,
        FST::NODE(1, FST::RELATION('с', 1)),
        FST::NODE(1, FST::RELATION('у', 2)),
        FST::NODE(1, FST::RELATION('н', 3)),
        FST::NODE(1, FST::RELATION('д', 4)),
        FST::NODE(1, FST::RELATION('у', 5)),
        FST::NODE(1, FST::RELATION('к', 6)),
        FST::NODE()
    );
    FST::FST typeCell("ячейка", 7,
        FST::NODE(1, FST::RELATION('я', 1)),
        FST::NODE(1, FST::RELATION('ч', 2)),
        FST::NODE(1, FST::RELATION('е', 3)),
        FST::NODE(1, FST::RELATION('й', 4)),
        FST::NODE(1, FST::RELATION('к', 5)),
        FST::NODE(1, FST::RELATION('а', 6)),
        FST::NODE()
    );
    FST::FST typeStop("стоп", 5,
        FST::NODE(1, FST::RELATION('с', 1)),
        FST::NODE(1, FST::RELATION('т', 2)),
        FST::NODE(1, FST::RELATION('о', 3)),
        FST::NODE(1, FST::RELATION('п', 4)),
        FST::NODE()
    );
    FST::FST typeEnchant("зачаровать", 11,
        FST::NODE(1, FST::RELATION('з', 1)),
        FST::NODE(1, FST::RELATION('а', 2)),
        FST::NODE(1, FST::RELATION('ч', 3)),
        FST::NODE(1, FST::RELATION('а', 4)),
        FST::NODE(1, FST::RELATION('р', 5)),
        FST::NODE(1, FST::RELATION('о', 6)),
        FST::NODE(1, FST::RELATION('в', 7)),
        FST::NODE(1, FST::RELATION('а', 8)),
        FST::NODE(1, FST::RELATION('т', 9)),
        FST::NODE(1, FST::RELATION('ь', 10)),
        FST::NODE()
    );
    FST::FST typeDisenchant("снятьЧары", 10,
        FST::NODE(1, FST::RELATION('с', 1)),
        FST::NODE(1, FST::RELATION('н', 2)),
        FST::NODE(1, FST::RELATION('я', 3)),
        FST::NODE(1, FST::RELATION('т', 4)),
        FST::NODE(1, FST::RELATION('ь', 5)),
        FST::NODE(1, FST::RELATION('Ч', 6)),
        FST::NODE(1, FST::RELATION('а', 7)),
        FST::NODE(1, FST::RELATION('р', 8)),
        FST::NODE(1, FST::RELATION('ы', 9)),
        FST::NODE()
    );
    FST::FST typeInvert("перевернуть", 12,
        FST::NODE(1, FST::RELATION('п', 1)),
        FST::NODE(1, FST::RELATION('е', 2)),
        FST::NODE(1, FST::RELATION('р', 3)),
        FST::NODE(1, FST::RELATION('е', 4)),
        FST::NODE(1, FST::RELATION('в', 5)),
        FST::NODE(1, FST::RELATION('е', 6)),
        FST::NODE(1, FST::RELATION('р', 7)),
        FST::NODE(1, FST::RELATION('н', 8)),
        FST::NODE(1, FST::RELATION('у', 9)),
        FST::NODE(1, FST::RELATION('т', 10)),
        FST::NODE(1, FST::RELATION('ь', 11)),
        FST::NODE()
    );
    FST::FST typeSignal("сигнал", 7,
        FST::NODE(1, FST::RELATION('с', 1)),
        FST::NODE(1, FST::RELATION('и', 2)),
        FST::NODE(1, FST::RELATION('г', 3)),
        FST::NODE(1, FST::RELATION('н', 4)),
        FST::NODE(1, FST::RELATION('а', 5)),
        FST::NODE(1, FST::RELATION('л', 6)),
        FST::NODE()
    );
    FST::FST typeFetch("расплавить", 11,
        FST::NODE(1, FST::RELATION('р', 1)),
        FST::NODE(1, FST::RELATION('а', 2)),
        FST::NODE(1, FST::RELATION('с', 3)),
        FST::NODE(1, FST::RELATION('п', 4)),
        FST::NODE(1, FST::RELATION('л', 5)),
        FST::NODE(1, FST::RELATION('а', 6)),
        FST::NODE(1, FST::RELATION('в', 7)),
        FST::NODE(1, FST::RELATION('и', 8)),
        FST::NODE(1, FST::RELATION('т', 9)),
        FST::NODE(1, FST::RELATION('ь', 10)),
        FST::NODE()
    );
    FST::FST typeOsmotret("осмотреть", 10,
        FST::NODE(1, FST::RELATION('о', 1)),
        FST::NODE(1, FST::RELATION('с', 2)),
        FST::NODE(1, FST::RELATION('м', 3)),
        FST::NODE(1, FST::RELATION('о', 4)),
        FST::NODE(1, FST::RELATION('т', 5)),
        FST::NODE(1, FST::RELATION('р', 6)),
        FST::NODE(1, FST::RELATION('е', 7)),
        FST::NODE(1, FST::RELATION('т', 8)),
        FST::NODE(1, FST::RELATION('ь', 9)),
        FST::NODE()
    );
    FST::FST typeMir("Мир", 4,
        FST::NODE(1, FST::RELATION('М', 1)),
        FST::NODE(1, FST::RELATION('и', 2)),
        FST::NODE(1, FST::RELATION('р', 3)),
        FST::NODE()
    );

    FST::FST typeStringLiteral("", 3,
        FST::NODE(1, FST::RELATION('<', 1)),
        FST::NODE(86,
            FST::RELATION('А', 1), FST::RELATION('Б', 1), FST::RELATION('В', 1),
            FST::RELATION('Г', 1), FST::RELATION('Д', 1), FST::RELATION('Е', 1),
            FST::RELATION('Ё', 1), FST::RELATION('Ж', 1), FST::RELATION('З', 1),
            FST::RELATION('Л', 1), FST::RELATION('М', 1), FST::RELATION('Н', 1),
            FST::RELATION('О', 1), FST::RELATION('П', 1), FST::RELATION('Р', 1),
            FST::RELATION('С', 1), FST::RELATION('Т', 1), FST::RELATION('У', 1),
            FST::RELATION('Ф', 1), FST::RELATION('Х', 1), FST::RELATION('Ц', 1),
            FST::RELATION('Ч', 1), FST::RELATION('Ш', 1), FST::RELATION('Щ', 1),
            FST::RELATION('Ъ', 1), FST::RELATION('Ы', 1), FST::RELATION('Ь', 1),
            FST::RELATION('Э', 1), FST::RELATION('Ю', 1), FST::RELATION('Я', 1),
            FST::RELATION('а', 1), FST::RELATION('б', 1), FST::RELATION('в', 1),
            FST::RELATION('г', 1), FST::RELATION('д', 1), FST::RELATION('е', 1),
            FST::RELATION('ё', 1), FST::RELATION('ж', 1), FST::RELATION('з', 1),
            FST::RELATION('и', 1), FST::RELATION('й', 1), FST::RELATION('к', 1),
            FST::RELATION('л', 1), FST::RELATION('м', 1), FST::RELATION('н', 1),
            FST::RELATION('о', 1), FST::RELATION('п', 1), FST::RELATION('р', 1),
            FST::RELATION('с', 1), FST::RELATION('т', 1), FST::RELATION('у', 1),
            FST::RELATION('ф', 1), FST::RELATION('х', 1), FST::RELATION('ц', 1),
            FST::RELATION('ч', 1), FST::RELATION('ш', 1), FST::RELATION('щ', 1),
            FST::RELATION('ъ', 1), FST::RELATION('ы', 1), FST::RELATION('ь', 1),
            FST::RELATION('э', 1), FST::RELATION('ю', 1), FST::RELATION('я', 1),
            FST::RELATION(' ', 1), FST::RELATION('0', 1), FST::RELATION('1', 1),
            FST::RELATION('2', 1), FST::RELATION('3', 1), FST::RELATION('4', 1),
            FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1),
            FST::RELATION('8', 1), FST::RELATION('9', 1), FST::RELATION('.', 1),
            FST::RELATION(',', 1), FST::RELATION('!', 1), FST::RELATION('?', 1),
            FST::RELATION(':', 1), FST::RELATION(';', 1), FST::RELATION('-', 1),
            FST::RELATION('+', 1), FST::RELATION('И', 1), FST::RELATION('(', 1),
            FST::RELATION(')', 1), FST::RELATION('>', 2)),
        FST::NODE()
    );
    FST::FST typeCharLiteral("", 4,
        FST::NODE(1,
            FST::RELATION('\'', 1)
        ),
        FST::NODE(86,
            FST::RELATION('А', 2), FST::RELATION('Б', 2), FST::RELATION('В', 2), FST::RELATION('Г', 2),
            FST::RELATION('Д', 2), FST::RELATION('Е', 2), FST::RELATION('Ё', 2), FST::RELATION('Ж', 2),
            FST::RELATION('З', 2), FST::RELATION('И', 2), FST::RELATION('Й', 2), FST::RELATION('К', 2),
            FST::RELATION('Л', 2), FST::RELATION('М', 2), FST::RELATION('Н', 2), FST::RELATION('О', 2),
            FST::RELATION('П', 2), FST::RELATION('Р', 2), FST::RELATION('С', 2), FST::RELATION('Т', 2),
            FST::RELATION('У', 2), FST::RELATION('Ф', 2), FST::RELATION('Х', 2), FST::RELATION('Ц', 2),
            FST::RELATION('Ч', 2), FST::RELATION('Ш', 2), FST::RELATION('Щ', 2), FST::RELATION('Ъ', 2),
            FST::RELATION('Ы', 2), FST::RELATION('Ь', 2), FST::RELATION('Э', 2), FST::RELATION('Ю', 2),
            FST::RELATION('Я', 2),
            FST::RELATION('а', 2), FST::RELATION('б', 2), FST::RELATION('в', 2), FST::RELATION('г', 2),
            FST::RELATION('д', 2), FST::RELATION('е', 2), FST::RELATION('ё', 2), FST::RELATION('ж', 2),
            FST::RELATION('з', 2), FST::RELATION('и', 2), FST::RELATION('й', 2), FST::RELATION('к', 2),
            FST::RELATION('л', 2), FST::RELATION('м', 2), FST::RELATION('н', 2), FST::RELATION('о', 2),
            FST::RELATION('п', 2), FST::RELATION('р', 2), FST::RELATION('с', 2), FST::RELATION('т', 2),
            FST::RELATION('у', 2), FST::RELATION('ф', 2), FST::RELATION('х', 2), FST::RELATION('ц', 2),
            FST::RELATION('ч', 2), FST::RELATION('ш', 2), FST::RELATION('щ', 2), FST::RELATION('ъ', 2),
            FST::RELATION('ы', 2), FST::RELATION('ь', 2), FST::RELATION('э', 2), FST::RELATION('ю', 2),
            FST::RELATION('я', 2),
            FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2),
            FST::RELATION('4', 2), FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2),
            FST::RELATION('8', 2), FST::RELATION('9', 2), FST::RELATION(' ', 2),
            FST::RELATION(';', 2), FST::RELATION('.', 2), FST::RELATION('-', 2), FST::RELATION('>', 2),
            FST::RELATION(',', 2), FST::RELATION('(', 2), FST::RELATION(')', 2), FST::RELATION('{', 2),
            FST::RELATION('}', 2)
        ),
        FST::NODE(1,
            FST::RELATION('\'', 3)
        ),

        FST::NODE()
    );

    FST::FST typeNumbLiteral("", 3,
        FST::NODE(11,
            FST::RELATION('-', 1),
            FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2),
            FST::RELATION('4', 2), FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2),
            FST::RELATION('8', 2), FST::RELATION('9', 2)),
        FST::NODE(10,
            FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2),
            FST::RELATION('4', 2), FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2),
            FST::RELATION('8', 2), FST::RELATION('9', 2)),
        FST::NODE(10,
            FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2),
            FST::RELATION('4', 2), FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2),
            FST::RELATION('8', 2), FST::RELATION('9', 2))
    );

    FST::FST typeIdentificator("", 2,
        FST::NODE(66,
            FST::RELATION('А', 1), FST::RELATION('Б', 1), FST::RELATION('В', 1), FST::RELATION('Г', 1),
            FST::RELATION('Д', 1), FST::RELATION('Е', 1), FST::RELATION('Ё', 1), FST::RELATION('Ж', 1),
            FST::RELATION('З', 1), FST::RELATION('И', 1), FST::RELATION('Й', 1), FST::RELATION('К', 1),
            FST::RELATION('Л', 1), FST::RELATION('М', 1), FST::RELATION('Н', 1), FST::RELATION('О', 1),
            FST::RELATION('П', 1), FST::RELATION('Р', 1), FST::RELATION('С', 1), FST::RELATION('Т', 1),
            FST::RELATION('У', 1), FST::RELATION('Ф', 1), FST::RELATION('Х', 1), FST::RELATION('Ц', 1),
            FST::RELATION('Ч', 1), FST::RELATION('Ш', 1), FST::RELATION('Щ', 1), FST::RELATION('Ъ', 1),
            FST::RELATION('Ы', 1), FST::RELATION('Ь', 1), FST::RELATION('Э', 1), FST::RELATION('Ю', 1),
            FST::RELATION('Я', 1),
            FST::RELATION('а', 1), FST::RELATION('б', 1), FST::RELATION('в', 1), FST::RELATION('г', 1),
            FST::RELATION('д', 1), FST::RELATION('е', 1), FST::RELATION('ё', 1), FST::RELATION('ж', 1),
            FST::RELATION('з', 1), FST::RELATION('и', 1), FST::RELATION('й', 1), FST::RELATION('к', 1),
            FST::RELATION('л', 1), FST::RELATION('м', 1), FST::RELATION('н', 1), FST::RELATION('о', 1),
            FST::RELATION('п', 1), FST::RELATION('р', 1), FST::RELATION('с', 1), FST::RELATION('т', 1),
            FST::RELATION('у', 1), FST::RELATION('ф', 1), FST::RELATION('х', 1), FST::RELATION('ц', 1),
            FST::RELATION('ч', 1), FST::RELATION('ш', 1), FST::RELATION('щ', 1), FST::RELATION('ъ', 1),
            FST::RELATION('ы', 1), FST::RELATION('ь', 1), FST::RELATION('э', 1), FST::RELATION('ю', 1),
            FST::RELATION('я', 1)
        ),
        FST::NODE(76,
            FST::RELATION('А', 1), FST::RELATION('Б', 1), FST::RELATION('В', 1), FST::RELATION('Г', 1),
            FST::RELATION('Д', 1), FST::RELATION('Е', 1), FST::RELATION('Ё', 1), FST::RELATION('Ж', 1),
            FST::RELATION('З', 1), FST::RELATION('И', 1), FST::RELATION('Й', 1), FST::RELATION('К', 1),
            FST::RELATION('Л', 1), FST::RELATION('М', 1), FST::RELATION('Н', 1), FST::RELATION('О', 1),
            FST::RELATION('П', 1), FST::RELATION('Р', 1), FST::RELATION('С', 1), FST::RELATION('Т', 1),
            FST::RELATION('У', 1), FST::RELATION('Ф', 1), FST::RELATION('Х', 1), FST::RELATION('Ц', 1),
            FST::RELATION('Ч', 1), FST::RELATION('Ш', 1), FST::RELATION('Щ', 1), FST::RELATION('Ъ', 1),
            FST::RELATION('Ы', 1), FST::RELATION('Ь', 1), FST::RELATION('Э', 1), FST::RELATION('Ю', 1),
            FST::RELATION('Я', 1),
            FST::RELATION('а', 1), FST::RELATION('б', 1), FST::RELATION('в', 1), FST::RELATION('г', 1),
            FST::RELATION('д', 1), FST::RELATION('е', 1), FST::RELATION('ё', 1), FST::RELATION('ж', 1),
            FST::RELATION('з', 1), FST::RELATION('и', 1), FST::RELATION('й', 1), FST::RELATION('к', 1),
            FST::RELATION('л', 1), FST::RELATION('м', 1), FST::RELATION('н', 1), FST::RELATION('о', 1),
            FST::RELATION('п', 1), FST::RELATION('р', 1), FST::RELATION('с', 1), FST::RELATION('т', 1),
            FST::RELATION('у', 1), FST::RELATION('ф', 1), FST::RELATION('х', 1), FST::RELATION('ц', 1),
            FST::RELATION('ч', 1), FST::RELATION('ш', 1), FST::RELATION('щ', 1), FST::RELATION('ъ', 1),
            FST::RELATION('ы', 1), FST::RELATION('ь', 1), FST::RELATION('э', 1), FST::RELATION('ю', 1),
            FST::RELATION('я', 1),
            FST::RELATION('0', 1), FST::RELATION('1', 1), FST::RELATION('2', 1), FST::RELATION('3', 1),
            FST::RELATION('4', 1), FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1),
            FST::RELATION('8', 1), FST::RELATION('9', 1)
        )
    );
    FST::FST typeBinaryLiteral("", 10,
        FST::NODE(2, FST::RELATION('0', 1), FST::RELATION('1', 1)),
        FST::NODE(2, FST::RELATION('0', 2), FST::RELATION('1', 2)),
        FST::NODE(2, FST::RELATION('0', 3), FST::RELATION('1', 3)),
        FST::NODE(2, FST::RELATION('0', 4), FST::RELATION('1', 4)),
        FST::NODE(2, FST::RELATION('0', 5), FST::RELATION('1', 5)),
        FST::NODE(2, FST::RELATION('0', 6), FST::RELATION('1', 6)),
        FST::NODE(2, FST::RELATION('0', 7), FST::RELATION('1', 7)),
        FST::NODE(2, FST::RELATION('0', 8), FST::RELATION('1', 8)),
        FST::NODE(1, FST::RELATION('д', 9)),
        FST::NODE()
    );

    FST::FST* automats[] = { &typeKubit, &typePero, &typeCraft, &typeInput, &typeIzlozhit, &typeExit, &typeChest, &typeCell, &typeStop, &typeEnchant, &typeDisenchant, &typeInvert, &typeSignal, &typeFetch, &typeOsmotret, &typeMir };
    char lexemes[] = { LEX_KUBIT, LEX_PERO, LEX_CRAFT, LEX_INPUT, LEX_IZLOZHIT, LEX_EXIT, LEX_CHEST, LEX_CELL, LEX_STOP, LEX_ENCHANT, LEX_DISENCHANT, LEX_INVERT, LEX_SIGNAL, LEX_FETCH, LEX_OSMOTRET, LEX_MIR };

    char getKeywordType(const char* word) {
        int size = sizeof(automats) / sizeof(automats[0]);
        for (int i = 0; i < size; i++) {
            automats[i]->string = word;
            if (FST::execute(*automats[i])) return lexemes[i];
        }
        return 0;
    }
    bool isNumber(const char* word)
    {
        typeNumbLiteral.string = word;
        return FST::execute(typeNumbLiteral);
    }
    bool isCharLiteral(const char* word) {
        typeCharLiteral.string = word;
        return FST::execute(typeCharLiteral);
    }
    bool isStringLiteral(const char* word) {
        typeStringLiteral.string = word;
        return (FST::execute(typeStringLiteral));
    }
    char isIdentifier(const char* word)
    {
        typeIdentificator.string = word;
        if (FST::execute(typeIdentificator)) return LEX_ID;
        return 0;
    }
    bool isBinaryLiteral(const char* word) {
        typeBinaryLiteral.string = word;
        return (FST::execute(typeBinaryLiteral));
    }
    void putLex(LT::LexTable& lt, char lex, int sn, int idxTI, char op)
    {
        LT::Entry e;
        e.lexema[0] = lex;
        e.sn = sn;
        e.idxTI = idxTI;
        e.op = op;
        LT::Add(lt, e);
    }
    int putId(IT::IdTable& it, LT::LexTable& lt, const char* word, const char* scope, IT::IDDATATYPE datatype, IT::IDTYPE idtype, int line,bool isDeclaration)
    {
        char id[256] = { 0 };
        strcpy_s(id, sizeof(id), word);
        for (int i = 0; i < it.size; i++)
        {
            bool sameName = strcmp(it.table[i].id, word) == 0;
            bool sameScope = strcmp(it.table[i].scope, scope) == 0;
            if (sameName && sameScope)
            {
                if (isDeclaration)
                    throw ERROR_THROW_IN(608, line, 0);
                return i;
            }
        }
        IT::Entry e;
        memset(&e, 0, sizeof(e));
        strncpy_s(e.id, sizeof(e.id), id, ID_MAXSIZE - 1);
        e.id[ID_MAXSIZE - 1] = '\0';
        e.idxfirstLE = lt.size;
        e.iddatatype = datatype;
        e.idtype = idtype;
        strcpy_s(e.scope, sizeof(e.scope), scope);
        memset(&e.value, 0, sizeof(e.value));
        IT::Add(it, e);
        return it.size - 1;
    }
    int findIdInScopes(IT::IdTable& it, const char* word, char scopes[32][256], int scopeTop)
    {
        for (int s = scopeTop - 1; s >= 0; s--)
        {
            int idx = IT::IsId(it, word, scopes[s]);
            if (idx != (int)TI_NULLIDX)
                return idx;
        }
        return (int)TI_NULLIDX;
    }
    void pushScope(char scopes[32][256], int& top, const char* name)
    {
        if (top >= 32) return;
        strcpy_s(scopes[top], 256, name);
        top++;
    }
    void popScope(int& top)
    {
        if (top > 1) top--;
    }
    void Lexer(In::IN& in, LT::LexTable& lt, IT::IdTable& it)
    {
        int initIdx = -1;
        char scopes[32][256];
        int  scopeTop = 0;
        pushScope(scopes, scopeTop, "global");
        char pendingFunction[256] = "";
        char pendingChestName[256] = "";
        int mainCount = 0;
        bool functionParams = false;
        bool expectChestBody = false;
        bool declaration = false;
        bool insideCell = false;
        int  cellCounter = 0;
        int  declPosition = 0;
        int pendingChestLtIdx = -1;
        IT::IDDATATYPE current = IT::KUBIT;
        for (int i = 0; i < in.tokenCount; i++)
        {
            const char* word = (const char*)in.text[i];
            int line = in.tokenLine[i];
            if (word[0] == '\0') continue;
            char lex = getKeywordType(word);
            if (lex != 0)
            {
                if (lex == LEX_KUBIT) {
                    if (FST::execute(typeKubit)) current = IT::KUBIT;
                    else if (FST::execute(typePero)) current = IT::PERO;
                }
                else if (lex == LEX_CRAFT) {
                    declaration = true;
                    declPosition = i;
                }
                else if (lex == LEX_CHEST) {
                    expectChestBody = true;
                    pendingChestName[0] = '\0';
                }
                else if (lex == LEX_CELL) {
                    if (insideCell) {
                        popScope(scopeTop);
                    }
                    cellCounter++;
                    char name[256];
                    sprintf_s(name, sizeof(name), "ячейка_%d", cellCounter);
                    pushScope(scopes, scopeTop, name);
                    insideCell = true;
                }
                else if (lex == LEX_MIR) {
                    int idxTI = putId(it, lt, word, scopes[scopeTop - 1], current, IT::M, line, false);
                    putLex(lt, lex, line, idxTI);
                    continue;
                }
                else if (lex == LEX_ENCHANT) {
                    if (FST::execute(typeEnchant)) putLex(lt, lex, line, LT_TI_NULLIDX, 'P');
                    else if (FST::execute(typeDisenchant)) putLex(lt, lex, line, LT_TI_NULLIDX, 'M');
                    else if (FST::execute(typeInvert)) putLex(lt, lex, line, LT_TI_NULLIDX, 'I');
                    continue;
                }
                putLex(lt, lex, line, LT_TI_NULLIDX);
                continue;
            }
            if (isCharLiteral(word)) {
                int idx = putId(it, lt, word, scopes[scopeTop - 1], IT::PERO, IT::L, line, false);
                IT::Entry& e = it.table[idx];
                e.value.vstr.len = 1;
                e.value.vstr.str[0] = word[1];
                e.value.vstr.str[1] = '\0';
                putLex(lt, LEX_LITERAL, line, idx);
                continue;
            }
            if (isStringLiteral(word)) {
                int idx = putId(it, lt, word, scopes[scopeTop - 1], IT::PERO, IT::L, line, false);
                IT::Entry& e = it.table[idx];
                int n = (int)strlen(word) - 2;
                if (n < 0) n = 0;
                if (n > TI_STR_MAXSIZE - 1) n = TI_STR_MAXSIZE - 1;
                e.value.vstr.len = (char)n;
                memcpy(e.value.vstr.str, word + 1, n);
                e.value.vstr.str[n] = '\0';
                putLex(lt, LEX_LITERAL, line, idx);
                continue;
            }
            if (isBinaryLiteral(word)) {
                char number[9];
                strncpy_s(number, word, 8);
                number[8] = '\0';
                int idx = putId(it, lt, word, scopes[scopeTop - 1], IT::KUBIT, IT::L, line, false);
                it.table[idx].value.vint = strtol(word, NULL, 2);
                if (initIdx != -1) {
                    it.table[initIdx].value.vint = it.table[idx].value.vint;
                    initIdx = -1;
                }
                if (it.table[idx].value.vint < -129 || it.table[idx].value.vint > 127) throw ERROR_THROW_IN(615, line, 0);
                putLex(lt, LEX_BINARY_LITERAL, line, idx);
                continue;
            }
            if (isNumber(word)) {
                int idx = putId(it, lt, word, scopes[scopeTop - 1], IT::KUBIT, IT::L, line, false);
                it.table[idx].value.vint = strtol(word, NULL, 10);
                if (initIdx != -1) {
                    it.table[initIdx].value.vint = it.table[idx].value.vint;
                    initIdx = -1;
                }
                if (it.table[idx].value.vint < -129 || it.table[idx].value.vint > 127) throw ERROR_THROW_IN(615, line, 0);
                putLex(lt, LEX_LITERAL, line, idx);
                continue;
            }
            if (word[1] == '\0' && in.code[(unsigned char)word[0]] == In::IN::S)
            {
                char c = word[0];
                putLex(lt, c, line, LT_TI_NULLIDX);

                if (c == '(') {
                    if (pendingFunction[0]) {
                        pushScope(scopes, scopeTop, pendingFunction);
                        functionParams = true;
                    }
                }
                else if (c == ')') {
                    functionParams = false;
                }
                else if (c == '{') {
                    if (pendingFunction[0]) {
                        pendingFunction[0] = '\0';
                    }
                    else if (expectChestBody) {
                        int foundIdx = (int)TI_NULLIDX;
                        for (int s = scopeTop - 1; s >= 0; s--) {
                            foundIdx = IT::IsId(it, pendingChestName, scopes[s]);
                            if (foundIdx != (int)TI_NULLIDX) break;
                        }
                        if (pendingChestLtIdx >= 0 && pendingChestLtIdx < lt.size && foundIdx != (int)TI_NULLIDX) {
                            lt.table[pendingChestLtIdx].idxTI = foundIdx;
                        }
                        pushScope(scopes, scopeTop, pendingChestName);
                        expectChestBody = false;
                        pendingChestName[0] = '\0';
                        pendingChestLtIdx = -1;
                    }
                    else {
                        pushScope(scopes, scopeTop, "блок");
                    }
                }
                else if (c == '}') {
                    popScope(scopeTop);
                    insideCell = false;
                }
                else if (c == ';') {
                    declaration = false;
                    if (expectChestBody && pendingChestName[0] == '\0') {
                        expectChestBody = false;
                        pendingChestLtIdx = -1;
                    }
                }
                continue;
            }
            if (isIdentifier(word) != 0)
            {
                if (expectChestBody && pendingChestName[0] == '\0') {
                    strcpy_s(pendingChestName, sizeof(pendingChestName), word);
                    putLex(lt, LEX_ID, line, LT_TI_NULLIDX);
                    pendingChestLtIdx = lt.size - 1;
                    continue;
                }
                bool isFunction = (i + 1 < in.tokenCount && strcmp((const char*)in.text[i + 1], "(") == 0);
                if (declaration) {
                    IT::IDTYPE idType = isFunction ? IT::F : IT::V;
                    int idxTI = putId(it, lt, word, scopes[scopeTop - 1], current, idType, line, true);
                    it.table[idxTI].declPosition = declPosition;
                    if (strcmp((const char*)in.text[i + 1], "=") == 0) {it.table[idxTI].isInitialized = true; initIdx = idxTI;}
                    if (isFunction) {
                        it.table[idxTI].iddatatype = current;
                        strcpy_s(pendingFunction, sizeof(pendingFunction), word);
                    }
                    putLex(lt, LEX_ID, line, idxTI);
                    declaration = false;
                    continue;
                }
                IT::IDTYPE idType = functionParams ? IT::P : IT::V;
                int idxTI = findIdInScopes(it, word, scopes, scopeTop);
                if (idxTI == (int)TI_NULLIDX)
                {
                    idxTI = putId(it, lt, word, scopes[scopeTop - 1], current, idType, line, false);
                }
                if (strcmp((const char*)in.text[i + 1], "=") == 0) { it.table[idxTI].isInitialized = true; initIdx = idxTI; }
                if (functionParams)
                    it.table[idxTI].idtype = IT::P;
                putLex(lt, LEX_ID, line, idxTI);
                continue;
            }
            throw ERROR_THROW_IN(200, line, 0);
        }
    }
    void writeLexTable(LT::LexTable& lt, IT::IdTable& it, std::ostream& out)
    {
        int curLine = -1;
        for (int i = 0; i < lt.size; i++)
        {
            LT::Entry e = LT::GetEntry(lt, i);
            if (e.sn != curLine)
            {
                if (curLine != -1)
                    out << std::endl;
                curLine = e.sn;
                out << std::setfill('0') << std::setw(2) << curLine + 1 << " ";
            }
            char c = e.lexema[0];
            if (c == LEX_ID && e.idxTI != LT_TI_NULLIDX)
                out << LEX_ID << "_" << e.idxTI;
            else if (c == LEX_LITERAL)
                out << "l";
            else
                out << c;
            if (i + 1 >= lt.size || LT::GetEntry(lt, i + 1).sn != curLine)
                out << " ";
        }
        out << std::endl;
    }
    void writeIdTable(IT::IdTable& it, std::ostream& out)
    {
        out << "\n----- ТАБЛИЦА ИДЕНТИФИКАТОРОВ -----\n";

        out << std::setfill(' ') << "№" << std::setw(8) << "ID" << std::setw(70) << "Данные" << std::setw(12) << "Область" << '\n';

        for (int i = 0; i < it.size; i++)
        {
            IT::Entry e = IT::GetEntry(it, i);
            const char* dataStr =
                (e.iddatatype == IT::KUBIT) ? "кубит" : "перо";
            out << std::left << std::setw(4) << i << std::setw(70) << e.id << std::setw(10) << dataStr << std::setw(12) << e.scope << std::setw(5);
            if (e.declPosition != -1) {
                out << e.declPosition;
            }
            out << '\n';
        }
    }
}