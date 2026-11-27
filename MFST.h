#pragma once
#include <iostream>
#include <iomanip>
#include "GRB.h"
#include "LT.h"
#include <stack>
extern char rbuf[205], sbuf[205], lbuf[1024];
extern int FST_TRACE_n;
#define NS(n) GRB::Rule::Chain::N(n)
#define TS(n) GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)
#define MFST_TRACE(out) out << std::setw(4) << std::left << "Шаг" << ": " << std::setw(20) << std::left << "Правило" << std::setw(30) << std::left << "Входная лента" << std::setw(20) << std::left << " Стек" << std::endl;
#define MFST_TRACE1(out) out  << std::setw(4) << std::left << ++FST_TRACE_n << ": " << std::setw(20) << std::left << rule.getRule(rbuf, nrulechain) << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) << std::setw(20) << std::left << getCSt(sbuf) << std::endl;
#define MFST_TRACE2(out) out  << std::setw(4) << std::left << FST_TRACE_n << ": " << std::setw(20) << std::left << " " << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) << std::setw(20) << std::left << getCSt(sbuf) << std::endl;
#define MFST_TRACE3(out) out  << std::setw(4) << std::left << ++FST_TRACE_n << ": " << std::setw(20) << std::left << " " << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) << std::setw(20) << std::left << getCSt(sbuf) << std::endl;
#define MFST_TRACE4(c, out) out << std::setw(4) << std::left << ++FST_TRACE_n << ": " << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE5(c, out) out << std::setw(4) << std::left << FST_TRACE_n << ": " << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE6(c, k, out) out << std::setw(4) << std::left << FST_TRACE_n << ": " << std::setw(20) << std::left << c << k << std::endl;
#define MFST_TRACE7(out) out  << std::setw(4) << std::left << state.lenta_position << ": " << std::setw(20) << std::left << rule.getRule(rbuf, state.nrulechain) << std::endl;
#define MFST_DIAGN_MAXSIZE 2*ERROR_MAXSIZE_MASSAGE
#define MFST_DIAGN_NUMBER 3
class MFSTSTSTACK : public std::stack<short> {
public:
	using std::stack<short>::c;
};
namespace MFST {
	struct MfstState {
		short lenta_position;
		short nrule;
		short nrulechain;
		MFSTSTSTACK st;
		MfstState();
		MfstState(short pposition, MFSTSTSTACK pst, short pnrulechain);
		MfstState(short pposition, MFSTSTSTACK pst, short pnrule, short pnrulechain);
	};
	class MFSTSTATE : public std::stack<MfstState> {
	public:
		using std::stack<MfstState>::c;
	};
	struct Mfst {
		enum RC_STEP {
			NS_OK,
			NS_NORULE,
			NS_NORULECHAIN,
			NS_ERROR,
			TS_OK,
			TS_NOK,
			LENTA_END,
			SURPRISE
		};
		struct MfstDiagnosis {
			short lenta_position;
			RC_STEP rc_step;
			short nrule;
			short nrule_chain;
			MfstDiagnosis();
			MfstDiagnosis(short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain);
		} diagnosis[MFST_DIAGN_NUMBER];

		GRBALPHABET* lenta;
		short lenta_position;
		short nrule;
		short nrulechain;
		short lenta_size;
		GRB::Greibach grebach;
		LT::LexTable lt;
		MFSTSTSTACK st;
		MFSTSTATE storestate;
		Mfst();
		Mfst(LT::LexTable plt, GRB::Greibach pgrebach);
		char* getCSt(char* buf);
		char* getCLenta(char* buf, short pos, short n = 25);
		const char* getDiagnosis(short n, char* buf);
		bool savestate(std::ostream& out);
		bool reststate(std::ostream& out);
		bool push_chain(GRB::Rule::Chain chain);
		RC_STEP step(std::ostream& out);
		bool start(std::ostream& out);
		bool savediagnosis(RC_STEP pprc_step);
		void printrules(std::ostream& out);
		struct Deducation {
			short size;
			short* nrules;
			short* nrulechains;
			Deducation() { size = 0; nrules = 0; nrulechains = 0; };
		} deducation;
		bool savededucation();
	};
}