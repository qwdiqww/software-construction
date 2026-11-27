#include <iostream>
#include <locale>
#include <iomanip>
#include <fstream>
#include "Error.h"
#include "Parm.h"
#include "In.h"
#include "Log.h"
#include "Out.h"
#include "Lexer.h"
#include "MFST.h"
#include "Semantic.h"

int _tmain(int argc, _TCHAR* argv[]) {
    setlocale(LC_ALL, "rus");
    Log::LOG log = Log::INITLOG;
    Out::OUT out = Out::INITOUT;
    In::IN in{};
    bool isValid = false;
    LT::LexTable lt = LT::Create(LT_MAXSIZE);
    IT::IdTable it = IT::Create(TI_MAXSIZE);
    try {
        Parm::PARM parm = Parm::getparm(argc, argv);
        std::wcout << L"-in:" << parm.in
            << L"  -out:" << parm.out
            << L"  -log:" << parm.log << std::endl;
        log = Log::getlog(parm.log);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);
        in = In::getin(parm.in);
        isValid = true;
        Log::WriteIn(log, in);
        std::cout << "Символов: " << in.size
            << ", строк: " << in.lines + 1
            << ", проигнорировано: " << in.ignor << std::endl;
        Lexer::Lexer(in, lt, it);
        std::cout << "\nЛексем: " << lt.size
            << ", идентификаторов: " << it.size << std::endl;
        Lexer::writeLexTable(lt, it, *log.stream);
        Lexer::writeIdTable(it, *log.stream);
        Lexer::writeLexTable(lt, it, std::cout);
        Lexer::writeIdTable(it, std::cout);
        out = Out::getout(parm.out);
        Out::WriteInOut(out, in);
        MFST::Mfst mfst(lt, GRB::getGreibach());
        if (mfst.start(std::cout)) {
            std::cout << "\n----- Дерево разбора -----\n";
            mfst.printrules(std::cout);
            if (Semantic::Analyze(it, lt)) {
                std::cout << "Семантический анализатор не обнаружил ошибок" << std::endl;
            }
        }
        else {
            std::cout << "\nОшибка построения дерева разбора\n";
        }
    }
    catch (Error::ERROR e) {
        std::cout << "Ошибка " << e.id << ": " << e.massage;
        if (e.inext.line != -1) {
            std::cout << ", строка: " << e.inext.line
                << ", позиция: " << e.inext.col;
        }
        std::cout << std::endl;
        Log::WriteError(log, e);
    }
    if (isValid) In::freein(in);
    Out::Close(out);
    Log::Close(log);
    LT::Delete(lt);
    IT::Delete(it);
    system("pause");
    return 0;
}
