#include "Parm.h"
#include "Error.h"
namespace Parm {

	PARM getparm(int argc, _TCHAR* argv[]) {
		PARM parm;
		bool in = false, out = false, log = false;
		for (int i = 1; i < argc; i++) {
			if (wcslen(argv[i]) > PARM_MAX_SIZE)
				throw ERROR_THROW(104);
			if (wcsstr(argv[i], PARM_IN)) {
				wcscpy_s(parm.in, argv[i] + wcslen(PARM_IN));
				in = true;
			}
			if (wcsstr(argv[i], PARM_OUT)) {
				wcscpy_s(parm.out, argv[i] + wcslen(PARM_OUT));
				out = true;
			}
			if (wcsstr(argv[i], PARM_LOG)) {
				wcscpy_s(parm.log, argv[i] + wcslen(PARM_LOG));
				log = true;
			}
			if (wcscmp(argv[i], L"-trace:con") == 0)
				parm.traceToConsole = true;
			else if (wcscmp(argv[i], L"-trace:log") == 0)
				parm.traceToConsole = false;
			if (wcscmp(argv[i], L"-poliz:con") == 0)
				parm.polizToConsole = true;
			else if (wcscmp(argv[i], L"-poliz:log") == 0)
				parm.polizToConsole = false;
		}
		if (!in)
			throw ERROR_THROW(100);
		if (!out) {
			wcscpy_s(parm.out, parm.in);
			wcscat_s(parm.out, PARM_OUT_DEFAULT_EXT);
		}
		if (!log) {
			wcscpy_s(parm.log, parm.in);
			wcscat_s(parm.log, PARM_LOG_DEFAULT_EXT);
		}
		return parm;
	}
}