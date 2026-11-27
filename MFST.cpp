#include "MFST.h"
namespace MFST {
	char rbuf[205], sbuf[205], lbuf[1024];
	int FST_TRACE_n = -1;
	MfstState::MfstState() {
		lenta_position = 0;
		nrule = -1;
		nrulechain = -1;
	}
	MfstState::MfstState(short pposition, MFSTSTSTACK pst, short pnrulechain) {
		lenta_position = pposition;
		nrulechain = pnrulechain;
		st = pst;
	}
	MfstState::MfstState(short pposition, MFSTSTSTACK pst, short pnrule, short pnrulechain) {
		lenta_position = pposition;
		st = pst;
		nrule = pnrule;
		nrulechain = pnrulechain;
	}
	Mfst::MfstDiagnosis::MfstDiagnosis() {
		lenta_position = -1;
		rc_step = SURPRISE;
		nrule = -1;
		nrule_chain = -1;
	}
	Mfst::MfstDiagnosis::MfstDiagnosis(short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain) {
		lenta_position = plenta_position;
		rc_step = prc_step;
		nrule = pnrule;
		nrule_chain = pnrule_chain;
	}
	Mfst::Mfst() {
		lenta = 0;
		lenta_size = lenta_position = 0;
	}
	Mfst::Mfst(LT::LexTable plt, GRB::Greibach pgrebach) {
		lt = plt;
		grebach = pgrebach;
		lenta = new short[lenta_size = lt.size];
		for (int k = 0; k < lenta_size; k++)
			lenta[k] = TS(lt.table[k].lexema[0]);
		lenta_position = 0;
		st.push(grebach.stbottomT);
		st.push(grebach.startN);
		nrulechain = -1;
	}
	char* Mfst::getCSt(char* buf) { // stack
		for (int k = (signed)st.size() - 1; k >= 0; --k) {
			short p = st.c[k];
			buf[st.size() - 1 - k] = GRB::Rule::Chain::alphabet_to_char(p);
		}
		buf[st.size()] = 0x00;
		return buf;
	}
	char* Mfst::getCLenta(char* buf, short pos, short n) {
		short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
		for (i = pos; i < k; i++)
			buf[i - pos] = GRB::Rule::Chain::alphabet_to_char(lenta[i]);
		buf[i - pos] = 0x00;
		return buf;
	}
	const char* Mfst::getDiagnosis(short n, char* buf) {
		const char* rc = "";
		int errid = 0;
		int lpos = -1;
		if (n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0) {
			errid = grebach.getRule(diagnosis[n].nrule).iderror;
			Error::ERROR err = Error::geterror(errid);
			sprintf_s(buf, MFST_DIAGN_MAXSIZE, "%d: строка %d, %s", err.id, lt.table[lpos].sn + 1, err.massage);
			rc = buf;
		};
		return rc;
	}

	bool Mfst::savestate(std::ostream& out) {
		storestate.push(MfstState(lenta_position, st, nrule, nrulechain));
		MFST_TRACE6("SAVESTATE: ", storestate.size(), out);
		return true;
	}

	bool Mfst::reststate(std::ostream& out) {
		bool rc = false;
		MfstState state;
		if (rc = (storestate.size() > 0)) {
			state = storestate.top();
			lenta_position = state.lenta_position;
			st = state.st;
			nrule = state.nrule;
			nrulechain = state.nrulechain;
			storestate.pop();
			MFST_TRACE5("RESSTATE", out)
				MFST_TRACE2(out)
		};
		return rc;
	}

	bool Mfst::push_chain(GRB::Rule::Chain chain) {
		for (int k = chain.size - 1; k >= 0; k--) st.push(chain.nt[k]);
		return true;
	}

	Mfst::RC_STEP Mfst::step(std::ostream& out) {
		RC_STEP rc = SURPRISE;
		if (lenta_position < lenta_size) {
			if (ISNS(st.top())) {
				GRB::Rule rule;
				if ((nrule = grebach.getRule(st.top(), rule)) >= 0) {
					GRB::Rule::Chain chain;
					if ((nrulechain = rule.getNextChain(lenta[lenta_position], chain, nrulechain + 1)) >= 0) {
						MFST_TRACE1(out)
							savestate(out);
						st.pop();
						push_chain(chain);
						rc = NS_OK;
						MFST_TRACE2(out)
					}
					else {
						MFST_TRACE4("TNS_NORULECHAIN/NS_NORULE", out)
							savediagnosis(NS_NORULECHAIN);
						rc = reststate(out) ? NS_NORULECHAIN : NS_NORULE;
					};
				}
				else
					rc = NS_ERROR;
			}
			else if ((st.top() == lenta[lenta_position])) {
				lenta_position++; st.pop(); nrulechain = -1; rc = TS_OK;
				MFST_TRACE3(out)
			}
			else { MFST_TRACE4("TS_NOK/NS_NORULECHAIN", out) rc = reststate(out) ? TS_NOK : NS_NORULECHAIN; };
		}
		else {
			if (st.size() == 1 && st.top() == grebach.stbottomT) {
				rc = LENTA_END; MFST_TRACE4("LENTA_END", out)
			}
			else {
				rc = NS_NORULE; MFST_TRACE4("LENTA_ENDS_WITH_NOEMPTY_STACK", out);
			}
		};
		return rc;
	}
	bool Mfst::start(std::ostream& out) {
		bool rc = false;
		RC_STEP rc_step = SURPRISE;
		char buf[MFST_DIAGN_MAXSIZE];
		out << std::endl << std::endl << "\t\t\t\tСИНТАКСИЧЕСКИЙ АНАЛИЗАТОР\t\t\t\t" << std::endl << std::endl;
		MFST_TRACE(out)
			rc_step = step(out);
		while (rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK) rc_step = step(out);
		switch (rc_step) {
		case LENTA_END: MFST_TRACE4("------->LENTA_END", out)
			out << "-------------------------------------------------------- ----" << std::endl;
			sprintf_s(buf, MFST_DIAGN_MAXSIZE, "%d: всего строк: %d, синтаксический анализ выполнен без ошибок", 0, lenta_size);
			out << std::setw(4) << std::left << 0 << "всего строк: " << lenta_size << ", синтаксический анализ выполнен без ошибок" << std::endl;
			rc = true;
			break;
		case NS_NORULE: MFST_TRACE4("------->NS_NORULE", out)
			out << "-------------------------------------------------------- ----" << std::endl;
			out << getDiagnosis(0, buf) << std::endl;
			out << getDiagnosis(1, buf) << std::endl;
			out << getDiagnosis(2, buf) << std::endl;
			break;
		case NS_NORULECHAIN: MFST_TRACE4("------->NS_NORULENORULECHAIN", out) break;
		case NS_ERROR: MFST_TRACE4("------->NS_ERROR", out) break;
		case SURPRISE: MFST_TRACE4("------->SURPRISE", out) break;
		};
		return rc;
	}
	bool Mfst::savediagnosis(RC_STEP pprc_step) {
		bool rc = false;
		short k = 0;
		while (k < MFST_DIAGN_NUMBER && lenta_position <= diagnosis[k].lenta_position) k++;
		if (rc = (k < MFST_DIAGN_NUMBER)) {
			diagnosis[k] = MfstDiagnosis(lenta_position, pprc_step, nrule, nrulechain);
			for (short j = k + 1; j < MFST_DIAGN_NUMBER; j++) diagnosis[j].lenta_position = -1;
		};
		return rc;
	};
	void Mfst::printrules(std::ostream& out) {
		MfstState state;
		GRB::Rule rule;
		for (unsigned short k = 0; k < storestate.size(); k++) {
			state = storestate.c[k];
			rule = grebach.getRule(state.nrule);
			MFST_TRACE7(out)
		}
	}
	bool Mfst::savededucation() {
		MfstState state;
		GRB::Rule rule;
		deducation.nrules = new short[deducation.size = storestate.size()];
		deducation.nrulechains = new short[deducation.size];
		for (unsigned short k = 0; k < storestate.size(); k++) {
			state = storestate.c[k];
			deducation.nrules[k] = state.nrule;
			deducation.nrulechains[k] = state.nrulechain;
		}
		return true;
	}
}