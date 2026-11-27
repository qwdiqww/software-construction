#include "Log.h"
namespace Log {
	LOG getlog(wchar_t logfile[]) {
		LOG log;
		log.stream = new std::ofstream;
		log.stream->open(logfile);
		if (!log.stream->is_open())
			throw ERROR_THROW(112);
		wcscpy_s(log.logfile, logfile);
		return log;
	}
	void WriteLine(LOG log, char* c, ...) {
		char** ptr = &c;
		int i = 0;
		while (ptr[i] != "") {
			*log.stream << ptr[i++];
		}
	}
	void WriteLine(LOG log, wchar_t* c, ...) {
		wchar_t** ptr = &c;
		char buffer[50];
		size_t tsize = 0;
		int i = 0;
		while (ptr[i] != L"") {
			wcstombs_s(&tsize, buffer, ptr[i++], sizeof(buffer));
			*log.stream << buffer;
		}
	}
	void WriteLog(LOG log) {
		char date[50];
		tm local;
		time_t nowDate = time(NULL);
		localtime_s(&local, &nowDate);
		strftime(date, sizeof(date), "%d.%m.%Y %H:%M:%S", &local);
		*log.stream << "-----ПРОТОКОЛ-----" << date << std::endl;
	}
	void WriteParm(LOG log, Parm::PARM parm) {
		char buffer[PARM_MAX_SIZE];
		size_t tsize = 0;
		*log.stream << "----- Параметры -----" << std::endl;
		wcstombs_s(&tsize, buffer, parm.in, PARM_MAX_SIZE);
		*log.stream << "-in: " << buffer;
		wcstombs_s(&tsize, buffer, parm.out, PARM_MAX_SIZE);
		*log.stream << "\t-out: " << buffer;
		wcstombs_s(&tsize, buffer, parm.log, PARM_MAX_SIZE);
		*log.stream << "\t-log: " << buffer << std::endl;
	}
	void WriteIn(LOG log, In::IN in) {
		*log.stream << "----- Исходные данные -----" << std::endl;
		*log.stream << "Прочитано всего символов: " << in.size << std::endl;
		*log.stream << "Всего строк: " << in.lines << std::endl;
		*log.stream << "Проигнорировано: " << in.ignor << std::endl;
	}
	void WriteError(LOG log, Error::ERROR error) {
		if (log.stream) {
			if (error.inext.line != -1) {
				*log.stream << "Ошибка: " << error.id << ": " << error.massage << " , строка: " << error.inext.line << ", позиция:" << error.inext.col << std::endl;
			}
			else
			{
				*log.stream << "Ошибка: " << error.id << ": " << error.massage << std::endl;
			}
		}

	}
	void Close(LOG& log) {
		if (log.stream) {
			log.stream->close();
			delete log.stream;
			log.stream = nullptr;
		}
	}
}