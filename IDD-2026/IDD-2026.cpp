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
#include "PolishNotation.h"
#include "Generation.h"

int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");
    Log::LOG log = Log::INITLOG;
    Out::OUT outFile = Out::INITOUT;
    In::IN in{};
    LT::LexTable lt = LT::Create(LT_MAXSIZE);
    IT::IdTable it = IT::Create(TI_MAXSIZE);
    bool isValid = false;
    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        log = Log::getlog(parm.log);
        outFile = Out::getout(parm.out);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);
        std::ostream& traceOut = parm.traceToConsole ? std::cout : *log.stream;
        in = In::getin(parm.in);
        isValid = true;
        Log::WriteIn(log, in);
        Lexer::Lexer(in, lt, it);
        std::cout << "Символов: " << in.size << ", строк: " << in.lines + 1 << ", проигнорировано: " << in.ignor << std::endl;
        std::cout << "\nЛексем: " << lt.size << ", идентификаторов: " << it.size << std::endl;
        Lexer::writeLexTable(lt, it, std::cout);
        Lexer::writeIdTable(it, std::cout);
        Lexer::writeLexTable(lt, it, *log.stream);
        Lexer::writeIdTable(it, *log.stream);
        MFST::Mfst mfst(lt, GRB::getGreibach());
        if (mfst.start(traceOut))
        {
            std::cout << "\n----- Дерево разбора -----\n";
            mfst.printrules(std::cout);
            mfst.savededucation();
            if (Semantic::Analyze(it, lt))
            {
                std::cout << "Семантический анализатор ошибок не обнаружил\n";
                *log.stream << "Семантический анализатор ошибок не обнаружил\n";
                Polish::PolishNotationAll(lt, it);
                std::ostream& polizOut = parm.polizToConsole ? std::cout : *log.stream;
                Lexer::writeLexTable(lt, it, polizOut);
                CG::Generate(mfst.deducation, lt,it,*outFile.streamOut);
                std::cout << "Ассемблерный код успешно сгенерирован!\n";
            }
        }
        else
        {
            std::cout << "\nНе удалось построить дерево разбора\n";
        }
    }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.massage;
        if (e.inext.line != -1)
            std::cout << ", строка: " << e.inext.line;
        std::cout << std::endl;
        Log::WriteError(log, e);
    }
    if (isValid)
        In::freein(in);
    Out::Close(outFile);
    Log::Close(log);
    LT::Delete(lt);
    IT::Delete(it);
    system("pause");
    return 0;
}