#include "stdafx.h"
#include "VirtMeSystem.h"
#include <windows.h>
#include <chrono>
#include <random>

CDriverVirtual::CDriverVirtual()
	:   m_nAcqWndSz(100)
	, m_nAcqWndPt(100)
	, m_fWaveFreq(12.0)
	, m_dFreqV(1.0)
	, m_dPeriod(1.0)
	, m_dSmpRate(300)
	, m_nSmpRateScale(1)
	, m_bStopMonit(false)
	, m_dAmpFactorBsc(60.0)
	, m_dAmpFactorMeg(30.0)
	, m_dAmpFactorEeg(60.0)
	, m_dAmpFactorTrig(8.0)
	, m_nSimulationSignalType(SIMUL_SIGNAL_GAUSN)
	, m_pStimTrigxj(NULL)
	, m_pHdwr(NULL)
 	//, m_pSerialPort(NULL)
	, m_pThread4Monit(NULL)
	, m_pThread4Record(NULL)
	, m_bStopRecord(false)
	, m_bRandAmpSns(true)
	, m_bRdmAmpSpatioTemp(true)
	, m_pRandomAmpSns(NULL)
	, m_nRandomAmpSns(0)
{
	this->m_pMegData = NULL;
	this->m_pMDTrial = NULL;
	m_pStimTrigxj = NULL;
	//m_pFaceMegSerialPort = NULL;

	m_sHdwrPortDevice = "Virtual Port->Virtual Device";

}


CDriverVirtual::~CDriverVirtual()
{
	this->cleanRdmAmpSns();
}

int CDriverVirtual::makeWave4Record() //CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial)
{
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	if (!m_pMegData->acqCheckTrls4Record()) return false;
	double dSr = m_pMegData->getSampleRate();
	int nTrl = m_pMegData->getTotalTrial();
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt();
	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	int nTrgT = 0, nTrgC = 0;
	if (m_pStimTrigxj) {
		nTrgT = m_pStimTrigxj->m_pAryAcqTrgMk.GetSize();
	}

	ASSERT(ppChl);
	ASSERT(nChnl > 0);
	ASSERT(nSmpMax > 0);
	ASSERT(dSr > 0);
	m_bStopRecord = false;

	if (!randomAmpSns(nChnl)) return false;
	ASSERT(m_pRandomAmpSns);



	LARGE_INTEGER StartingTime, EndingTime, ElapsedMicroseconds;
	LARGE_INTEGER Frequency;

	QueryPerformanceFrequency(&Frequency);
	ASSERT(Frequency.QuadPart != 0);
	//TRACE("frequency.quadpart:%I64d \n", Frequency.QuadPart);

	double dTus = (1.0 / dSr)*Frequency.QuadPart;//number of microsecond  per sample;;//number of second per sample; *1000000.0
	double dPus = 0;
	m_dFreqV = ((double)3.141592653584*m_fWaveFreq) / dSr; //2 * 
	m_dPeriod = 2.0  *m_fWaveFreq / dSr;
	// construct a trivial random generator engine from a time-based seed:
	unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
	std::default_random_engine generator(seed);
	std::normal_distribution<double> distribution(0.0, 0.5); //mean, stddev

	//const int nRcdType = CAcqDriverxj::getRecordType();
	//check and record data if necessary; //int nT  = 0;
	amPostMessage(WMU_MEACQ_RECORD_NEWDATA, 0,0);
	m_nAcqWndPt = 0;
	__int64 nDp = 0;
	double dAngle = 0;
	while (!m_bStopRecord) {//for (__int64 i = 0; i < (nSmpMax); i++) { //if ((nDp >= nSmpMax) || (nT >= nTrl)) break;
		// Activity to be timed
		QueryPerformanceCounter(&StartingTime);

		//generating signals -1.0~1.0
		switch (m_nSimulationSignalType) {
			case SIMUL_SIGNAL_COSINE:
				dAngle = cos(nDp *m_dFreqV);
				break;
			case SIMUL_SIGNAL_SQURE:
				dAngle = (0 == (__int64(nDp*m_dPeriod) % 2)) ? 1.0 : -1.0;
				break;
			case SIMUL_SIGNAL_GAUSN:
				dAngle = distribution(generator);
				break;
			case SIMUL_SIGNAL_NOISE:
				dAngle = rand() / static_cast<double>(RAND_MAX + 1);;
				break;
			default://since waveforms
				dAngle = sin(nDp *m_dFreqV);// ::cos(m_nAcqWndPt*f)*(double);
		}

		//transfer to each channel in a trial;
		srand((unsigned)time(0));
		double data = 1.0;
		for (int c = 0; c < nChnl; c++) {
			if (m_bRdmAmpSpatioTemp) {
				m_pRandomAmpSns[c] = (rand() % RAMD_AMP_SNS) + 1.0;
			}

			if (ppChl[c]->isMEGChannel()) {
				ppChl[c]->addData1(nDp, dAngle*m_dAmpFactorMeg*m_pRandomAmpSns[c]);
			} else if (ppChl[c]->isEEGChannel()) {
				ppChl[c]->addData1(nDp, dAngle*m_dAmpFactorEeg*m_pRandomAmpSns[c]);
			} else if (ppChl[c]->isTriggerChannel()) {
				if ((nDp > 2) && (nDp < 9)) {
					if ((m_pStimTrigxj) && (nTrgT >= 1)) {//has settings
						ACQ_TRIG_MARK* pTrg = m_pStimTrigxj->getAcqStim(nTrgC);
						if (pTrg) {
							ppChl[c]->addData1(nDp, pTrg->uPattern);
						}
						nTrgC++;
						if (nTrgC >= nTrgT) nTrgC = 0;
					} else {
						ppChl[c]->addData1(nDp, m_dAmpFactorTrig);
					}
				} else {
					ppChl[c]->addData1(nDp, 0.0);
				}
			} else {
				ppChl[c]->addData1(nDp, 0);// dAngle*m_dAmpFactorBsc);
			}
		}
		m_pMDTrial->m_nAcqInputPt++;
		// TRACE("wave %I64d angle %f \n", nDp,dAngle);

		//one circla of accquisition;
		m_nAcqWndPt++;
		nDp++;
		if ((nDp >= nSmpMax) || (m_pMDTrial->m_nAcqInputPt >= nSmpMax)) {
			nDp = 0;//re-start;
			if (m_pMDTrial->m_uAcqRepeat >= LLONG_MAX) {
				m_pMDTrial->m_uAcqRepeat = 0;
			} else {
				m_pMDTrial->m_uAcqRepeat++;
			}
			m_pMDTrial->m_nAcqInputPt = 0;
		}
		
		//TRACE("\n\nwait stard: %I64d \n", StartingTime.QuadPart);
		do {
			QueryPerformanceCounter(&EndingTime);
			ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;

			dPus = double(ElapsedMicroseconds.QuadPart);// / double(Frequency.QuadPart); //microsecond;
			//TRACE("%f -> %f = %f \n", dTus,dPus,  dTus - dPus);

		} while ((dPus < dTus) && (!m_bStopRecord));//maintain sampling rate?

	};// while ((nT < nTrl) && (!m_bStopRecord));

	//amPostMessage(WMU_MEACQ_RECORD_END, 0, 0); //SendMessage

	return true;
	//switch (nRcdType) {//assuming no change during recordings;
	//	case ACQRCDTYPE_TIME_LIMIT:
	//		if (nDp >= nSmpMax) {
	//			int newT = nT++;
	//			if (newT >= nTrl) {//end of the recordings
	//				m_pMegData->saveOpenTrl4Record();
	//				amPostMessage(WMU_MEACQ_RECORD_END, (WPARAM)m_pMDTrial, nDp);
	//			} else {//shift to next trial
	//				m_pMDTrial = m_pMegData->getAcqNextTrl4Record(newT);
	//				m_pMDTrial->m_nAcqInputPt = 0;
	//				m_pMDTrial->m_nAcqPrcsPt = 0;
	//				m_pMDTrial->m_nAcqDrawPt = 0;
	//				m_pMDTrial->m_uAcqRepeat = 0;
	//				nChnl = m_pMDTrial->getTotalChannel();
	//				nSmpMax = m_pMDTrial->getTotalSample();
	//				ppChl = m_pMDTrial->getAllChannelPt();

	//				m_pMegData->saveOpenTrl4Record();

	//				amPostMessage(WMU_MEACQRCD_TIMLMT_CMP_TRL, (WPARAM)m_pMDTrial, nDp);
	//			}
	//		}
	//		break;
	//		//case ACQRCDTYPE_CONTINUE:
	//		//	amPostMessage(WMU_MEACQRCD_CONTNU_CMP_TRL, (WPARAM)m_pMDTrial, nDp);
	//		//	break;
	//	case ACQRCDTYPE_TRIG_EVOKE:
	//		if ((m_pMDTrial) && (m_pMDTrial->m_acqTrg4Rcd.bFindTrg)) {
	//			if (m_pMegData->getTrgRecordSmp(m_pMDTrial, nDp) >= nSmpMax) {
	//				int newT = nT++;
	//				if (newT >= nTrl) {
	//					m_pMegData->saveOpenTrl4Record();
	//					amPostMessage(WMU_MEACQ_RECORD_END, (WPARAM)m_pMDTrial, nDp);
	//				} else {
	//					m_pMDTrial = m_pMegData->getAcqNextTrl4Record(newT);
	//					m_pMDTrial->m_nAcqInputPt = 0;
	//					m_pMDTrial->m_nAcqPrcsPt = 0;
	//					m_pMDTrial->m_nAcqDrawPt = 0;
	//					m_pMDTrial->m_uAcqRepeat = 0;
	//					nChnl = m_pMDTrial->getTotalChannel();
	//					nSmpMax = m_pMDTrial->getTotalSample();
	//					ppChl = m_pMDTrial->getAllChannelPt();

	//					m_pMegData->saveOpenTrl4Record();

	//					amPostMessage(WMU_MEACQRCD_TIMLMT_CMP_TRL, (WPARAM)m_pMDTrial, nDp);
	//				}
	//			}
	//			amPostMessage(WMU_MEACQRCD_TRGEVK_CMP_TRL, (WPARAM)m_pMDTrial, nDp);
	//		}
	//		break;
	//	default:
	//		amPostMessage(WMU_MEACQ_RECORD_NEWDATA, (WPARAM)m_pMDTrial, nDp);

	//}


}

int CDriverVirtual::makeWave4Monit() 
{
	//if (g_pDlgManager) TRACE("dlg manager ok2 \n");

	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	double dSr = m_pMegData->getSampleRate();
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt();
	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	int nTrgT = 0, nTrgC=0;
	if (m_pStimTrigxj) {
		nTrgT = m_pStimTrigxj->m_pAryAcqTrgMk.GetSize();
	}

	ASSERT(ppChl);
	ASSERT(nChnl > 0);
	ASSERT(nSmpMax > 0);
	ASSERT(dSr > 0);
	m_bStopMonit = false;

	if (!randomAmpSns(nChnl)) return false;
	ASSERT((m_pRandomAmpSns) && (nChnl == m_nRandomAmpSns));


	LARGE_INTEGER StartingTime, EndingTime, ElapsedMicroseconds;
	LARGE_INTEGER Frequency;


	QueryPerformanceFrequency(&Frequency);
	ASSERT(Frequency.QuadPart != 0);
	//TRACE("frequency.quadpart:%I64d \n", Frequency.QuadPart);

	double dTus = (1.0 / dSr)*Frequency.QuadPart;//number of microsecond  per sample;;//number of second per sample; *1000000.0
	double dPus = 0;

	m_dFreqV = ((double)3.141592653584*m_fWaveFreq) / dSr; //2 * 
	m_dPeriod = 2.0  *m_fWaveFreq / dSr;
	// construct a trivial random generator engine from a time-based seed:
	unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
	std::default_random_engine generator(seed);
	std::normal_distribution<double> distribution(0.0, 0.5); //mean, stddev

	amPostMessage(WMU_MEACQ_MONIT_NEWDATA, 0, 0); //SendMessage
	m_nAcqWndPt = 0;
	__int64 nDp = 0;
	double dAngle = 0;
	while (!m_bStopMonit) {//for (__int64 i = 0; i < (nSmpMax); i++) {
		// Activity to be timed
		QueryPerformanceCounter(&StartingTime);

		//generating signals -1.0~1.0

		switch (m_nSimulationSignalType) {
			case SIMUL_SIGNAL_COSINE:
				dAngle = cos(nDp *m_dFreqV);
				break;
			case SIMUL_SIGNAL_SQURE:
				dAngle = (0 == (__int64(nDp*m_dPeriod) % 2)) ? 1.0 : -1.0;
				break;
			case SIMUL_SIGNAL_GAUSN:
				dAngle = distribution(generator);
				break;
			case SIMUL_SIGNAL_NOISE:
				srand((unsigned)time(0));
				dAngle = double(rand()) / static_cast<double>(RAND_MAX + 1)* (1.0 - (-1.0)) + (-1.0);
				//TRACE("random:%f \n", dAngle);
				break;
			default://since waveforms
				dAngle = sin(nDp *m_dFreqV);// ::cos(m_nAcqWndPt*f)*(double);
		}
 
		//transfer to each channel in a trial;
		srand((unsigned)time(0));
		double data = 1.0;
		for (int c = 0; c < nChnl; c++) {
			if (m_bRdmAmpSpatioTemp) {
				m_pRandomAmpSns[c] = (rand() % RAMD_AMP_SNS) + 1.0;
			}

			if (ppChl[c]->isMEGChannel()) {
				ppChl[c]->addData1(nDp, dAngle*m_dAmpFactorMeg*m_pRandomAmpSns[c]);
			} else if (ppChl[c]->isEEGChannel()) {
				ppChl[c]->addData1(nDp, dAngle*m_dAmpFactorEeg*m_pRandomAmpSns[c]);
			} else if (ppChl[c]->isTriggerChannel()) {
				if ((nDp > 2) && (nDp < 9)) {
					if ((m_pStimTrigxj) && (nTrgT >= 1)) {//has settings
						ACQ_TRIG_MARK* pTrg = m_pStimTrigxj->getAcqStim(nTrgC);
						if (pTrg) {
							ppChl[c]->addData1(nDp, pTrg->uPattern);
						}
						nTrgC++;
						if (nTrgC >= nTrgT) nTrgC = 0;
					} else {
						ppChl[c]->addData1(nDp, m_dAmpFactorTrig);
					}
				} else {
					ppChl[c]->addData1(nDp, 0.0);
				}
			} else {
				ppChl[c]->addData1(nDp, 0);// dAngle*m_dAmpFactorBsc);
			}
		}
		m_pMDTrial->m_nAcqInputPt++;
		// TRACE("wave %I64d angle %f \n", nDp,dAngle);

		//one circla of accquisition;
		m_nAcqWndPt++;
		nDp++;
		if ((nDp >= nSmpMax) || (m_pMDTrial->m_nAcqInputPt >= nSmpMax)) {
			nDp = 0;//re-start;
			if (m_pMDTrial->m_uAcqRepeat >= LLONG_MAX) {
				m_pMDTrial->m_uAcqRepeat = 0;
			} else {
				m_pMDTrial->m_uAcqRepeat++;
			}
			m_pMDTrial->m_nAcqInputPt = 0;
		}

 
		//TRACE("\n\nwait stard: %I64d \n", StartingTime.QuadPart);
		do {
			QueryPerformanceCounter(&EndingTime);
			ElapsedMicroseconds.QuadPart = EndingTime.QuadPart - StartingTime.QuadPart;

			dPus = double(ElapsedMicroseconds.QuadPart);// / double(Frequency.QuadPart); //microsecond;
			//TRACE("%f -> %f = %f \n", dTus,dPus,  dTus - dPus);

		} while ((dPus < dTus) && (!m_bStopMonit));//maintain sampling rate?
	}

 	//amPostMessage(WMU_MEACQ_MONIT_END, 0, 0); //SendMessage
 
	return true;
	/*

	//TRACE("StartingTime.QuadPart%I64d -> EndingTime.QuadPart%I64d = ElapsedMicroseconds.QuadPart%f \n",
	//	  StartingTime.QuadPart, EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
	//TRACE("stard->end = elapse: %I64d -> %I64d = %I64d \n",
	//	  StartingTime.QuadPart, EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
	//TRACE("End = elapse: %I64d = %I64d \n",   EndingTime.QuadPart, ElapsedMicroseconds.QuadPart);
	ULONGLONG bt = GetTickCount64();
	time(&start);
	time(&end);
	double dif = difftime(end, start);
	TRACE(_T("Monit time: %d:%d:%d:%d \n"),
	ct.tm_mday - bt.tm_mday, ct.tm_hour - bt.tm_hour, ct.tm_min - bt.tm_min, ct.tm_sec - bt.tm_sec);
	m_pDlgParent->PostMessage(WMU_MEACQ_MONIT_NEWDATA, (WPARAM)&bt, (LPARAM)&ct); //SendMessage



	CTime time(CTime::GetCurrentTime());
	tm bt,ct;
	time.GetLocalTm(&bt);
	if (m_pDlgParent) {
	time.GetLocalTm(&ct);
	m_pDlgParent->PostMessage(WMU_MEACQ_MONIT_NEWDATA, (WPARAM)&bt, (LPARAM)&ct); //SendMessage
	}

	//TRACE("\n\nwait stard: %I64d \n", StartingTime.QuadPart);
	TRACE(_T("Monit time: %d:%d:%d:%d \n"),
	ct.tm_mday - bt.tm_mday, ct.tm_hour - bt.tm_hour, ct.tm_min - bt.tm_min, ct.tm_sec - bt.tm_sec);

	
	*/
 
}


int CDriverVirtual::setCombSamplingRate(CComboBox& cmbSr)
{
	cmbSr.ResetContent();
	cmbSr.AddString(_T("150Hz"));
	cmbSr.AddString(_T("300Hz"));
	cmbSr.AddString(_T("600Hz"));
	cmbSr.AddString(_T("1200Hz"));

	cmbSr.SetCurSel(m_nSmpRateScale);

	return true;
}


double CDriverVirtual::getSmpRate4scale(int& nScale, CComboBox* pCmb)
{
	if (-1 == nScale) {
		if (pCmb) {
			nScale = pCmb->GetCurSel();
		}
	}
	if (nScale < 0) nScale = 0;
	if (nScale > 3) nScale = 3;
	m_nSmpRateScale = nScale;
	switch (nScale) {
		case 0:
			m_dSmpRate = 150;
			break;// return 30;
		case 1:
			m_dSmpRate = 300;
			break;// return 300;
		case 2:
			m_dSmpRate = 600;
			break;// return 1200;
		case 3:
			m_dSmpRate = 1200;
			break;// return 2400;
 		default:
			m_dSmpRate = 300;
			//return 1200;
			//break;
	}
	return m_dSmpRate;
}


int CDriverVirtual::randomAmpSns(const int nChnl)
{

	if (nChnl != m_nRandomAmpSns) {
		cleanRdmAmpSns();
	}
	if (nChnl <= 0) return false;

	if (!m_pRandomAmpSns) {
		m_pRandomAmpSns = new double[nChnl];
		if (!m_pRandomAmpSns) return false;
		m_nRandomAmpSns = nChnl;

		for (int i = 0; i < m_nRandomAmpSns; i++) {
			m_pRandomAmpSns[i] = 1.0;
		}
	}

	if (m_bRandAmpSns) {
		srand((unsigned)time(0));
		for (int i = 0; i < m_nRandomAmpSns; i++) {
			m_pRandomAmpSns[i] = (rand() % RAMD_AMP_SNS) + 1.0;
		}
	} else {
		for (int i = 0; i < m_nRandomAmpSns; i++) {
			m_pRandomAmpSns[i] = 1.0;
		}
	}

	return true;
}


int CDriverVirtual::cleanRdmAmpSns()
{
	if (m_pRandomAmpSns) {
		delete m_pRandomAmpSns;
		m_pRandomAmpSns = NULL;
	}
	m_nRandomAmpSns = 0;

	return true;
}
