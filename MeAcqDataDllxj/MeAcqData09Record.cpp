#include "stdafx.h"
#include "MeAcqData09Record.h"


CMeAcqData09Record::CMeAcqData09Record()
{
}


CMeAcqData09Record::~CMeAcqData09Record()
{
}

int CMeAcqData09Record::checkSetMonit2Record(CMeAcqTrialxj* pTrlAcq, __int64 nSz,  __int64 nB, __int64 nE)
{
	 
	if (!pTrlAcq) return false;
	int r = ADSTAGE_SETUP;
	if (nB >= nE) { //turn around because monitor trial repeat?
		if (pTrlAcq->m_uAcqRepeat == 0) return false; //not turn around;

		//finish first round;
		r = setMonit2Record(pTrlAcq, nSz, nB, nSz - 1);
		if (r < ADSTAGE_RECORDING) return ADSTAGE_READY;

		//second round;
		r = setMonit2Record(pTrlAcq, nSz, 0, nE);
		if (r < ADSTAGE_RECORDING) return ADSTAGE_READY;

		TRACE("Recording turn around :%I64d -> %I64d ?! \n", nB, nE);
	} else {
		r = setMonit2Record(pTrlAcq, nSz, nB, nE);
		if (r < ADSTAGE_RECORDING) return ADSTAGE_READY;
	}

	return r;
  
}

int CMeAcqData09Record::setMonit2Record(CMeAcqTrialxj* pTrlAcq, __int64 nSz, __int64 nB, __int64 nE)
{
	ASSERT(pTrlAcq);
 	ASSERT(nB <= nE);
	ASSERT(nB >= 0);
	ASSERT(nE < pTrlAcq->getTotalSample());

	//check and record data if necessary;
	switch (m_nRecordMode) {//assuming no change during recordings;
		case ACQRCDTYPE_TIME_LIMIT:
			{
				CMeAcqTrialxj* pTrlRcd = getTrialRecordOpened(-1);
				if (!pTrlRcd) return false;

				__int64 nSmpRcd = pTrlRcd->getTotalSample();
				__int64 nRcd = pTrlRcd->m_nRecordPt;
				__int64 nNext = nRcd + (nE - nB + 1) - nSmpRcd;	//if nNext > 0, goes beyond the maximum;
				ASSERT((nRcd >= 0) && (nRcd <= nSmpRcd));
				ASSERT((nB >= 0) && (nE <= nSmpRcd));

				//copy data;
				int nChnlM = pTrlAcq->getTotalChannel();
				ASSERT(nChnlM == pTrlRcd->getTotalChannel());
				CMeAcgChannelxj** ppChlM = pTrlAcq->getAllChannelPt();
				CMeAcgChannelxj** ppChlR = pTrlRcd->getAllChannelPt();
				__int64 m = 0, r = 0;
				for (int c = 0; c < nChnlM; c++) {
					double* pDataM = ppChlM[c]->getDataWave();
					double* pBkdtM = ppChlM[c]->getBkData();

					double* pDataR = ppChlR[c]->getDataWave();
					double* pBkdtR = ppChlR[c]->getBkData();
					
 					for (m = nB, r = nRcd; (m <= nE) && (r < nSmpRcd); m++, r++) {
						pDataR[r] = pDataM[m];
						pBkdtR[r] = pBkdtM[m];
 					}
					ppChlR[c]->m_i64CurntSample = r;
				}
				pTrlRcd->m_nRecordPt = r;

 				//check if a new trial is necessary;
				if ((nNext > 0) || (r >= nSmpRcd)) {
					m_nCurntTrial++;
					if (m_nCurntTrial >= m_nTotalTrial) {//end of the recordings
						saveOpenTrl4Record();
						m_nAcqDataStage = ADSTAGE_COMPETE;
						return 	ADSTAGE_COMPETE;
					} else {//shift to next trial
						saveOpenTrl4Record();

						CMeAcqTrialxj* pTrlRcdNew = getAcqNextTrl4Record(m_nCurntTrial);
						CMeAcgChannelxj** ppChlRn = pTrlRcdNew->getAllChannelPt();

						m_nAcqDataStage = ADSTAGE_RECORDING;
						return ADSTAGE_RECORDING;
 					}
				}
			}
			break;

		case ACQRCDTYPE_TRIG_EVOKE:
			{
				CMeAcqTrialxj* pTrlRcd = getTrialRecordOpened(-1);
				if (!pTrlRcd) return false;

				if (!pTrlRcd->m_acqTrg4Rcd.bFindTrg) return false;

				//copy data;
				__int64 nSmpRcd = pTrlRcd->getTotalSample();
				__int64 nRcd = pTrlRcd->m_nRecordPt;
				__int64 nNext = nRcd + (nE - nB + 1) - nSmpRcd;
				ASSERT((nRcd >= 0) && (nRcd <= nSmpRcd));
				ASSERT((nB >= 0) && (nE <= nSmpRcd));

				//copy data;
				int nChnlM = pTrlAcq->getTotalChannel();
				ASSERT(nChnlM == pTrlRcd->getTotalChannel());
				CMeAcgChannelxj** ppChlM = pTrlAcq->getAllChannelPt();
				CMeAcgChannelxj** ppChlR = pTrlRcd->getAllChannelPt();
				__int64 m = 0, r = 0;
				for (int c = 0; c < nChnlM; c++) {
					double* pDataM = ppChlM[c]->getDataWave();
					double* pBkdtM = ppChlM[c]->getBkData();

					double* pDataR = ppChlR[c]->getDataWave();
					double* pBkdtR = ppChlR[c]->getBkData();

					for (m = nB, r = nRcd; (m <= nE) && (r < nSmpRcd); m++, r++) {
						pDataR[r] = pDataM[m];
						pBkdtR[r] = pBkdtM[m];
					}
					ppChlR[c]->m_i64CurntSample = r;
				}
				pTrlRcd->m_nRecordPt = r;

				//get new trials;
				if ((nNext >= 0) || (r >= nSmpRcd)) {
					int newT = m_nCurntTrial++;
					if (newT >= m_nTotalTrial) {//end of the recordings
						saveOpenTrl4Record();
						m_nAcqDataStage = ADSTAGE_COMPETE;
						return ADSTAGE_COMPETE;
					} else {//shift to next trial
						saveOpenTrl4Record();

						CMeAcqTrialxj* pTrlRcdNew = getAcqNextTrl4Record(newT);
						CMeAcgChannelxj** ppChlRn = pTrlRcdNew->getAllChannelPt();

						return ADSTAGE_RECORDING;
					}
				}
				//amPostMessage(WMU_MEACQRCD_TRGEVK_CMP_TRL, (WPARAM)m_pMDTrial, nDp);
			}

			break;
		default:
			TRACE("Unknown recording type? \n");//amPostMessage(WMU_MEACQ_RECORD_NEWDATA, (WPARAM)m_pMDTrial, nDp);

	}

	return ADSTAGE_RECORDING;

	//case ACQRCDTYPE_CONTINUE:
	//	amPostMessage(WMU_MEACQRCD_CONTNU_CMP_TRL, (WPARAM)m_pMDTrial, nDp);
	//	break;

	//if ((m < nE) && (nRcd < nSmpRcd)) {

	//	nSmpRcd = pTrlRcdNew->getTotalSample();
	//	nRcd = pTrlRcdNew->m_nRecordPt = 0;

	//	//copy rest of the data to the new trial;
	//	__int64 mn = 0, rn = 0;
	//	for (int c = 0; c < nChnlM; c++) {
	//		double* pDataM = ppChlM[c]->getDataWave();
	//		double* pBkdtM = ppChlM[c]->getBkData();

	//		double* pDataR = ppChlRn[c]->getDataWave();
	//		double* pBkdtR = ppChlRn[c]->getBkData();

	//		for (mn = m, rn = nRcd; (mn <= nE) && (rn < nSmpRcd); mn++, rn++) {
	//			pDataR[rn] = pDataM[mn];
	//			pBkdtR[rn] = pBkdtM[mn];
	//		}
	//		ppChlRn[c]->m_i64CurntSample = r;
	//	}
	//	pTrlRcdNew->m_nRecordPt = rn;
	//}

}


int CMeAcqData09Record::setTrg2StartRecord(ACQ_TRG_RECORDX* pTrgRcd, CMeAcqTrialxj* pTrlAcq)
{
	ASSERT(pTrgRcd&& pTrlAcq);
	if (!pTrgRcd->bFindTrg) return false;

	int newT = m_nCurntTrial++;
	if (m_nCurntTrial >= m_nTotalTrial) return false;

	CMeAcqTrialxj* pTrlRcdNew = getAcqNextTrl4Record(newT); if (!pTrgRcd) return false;
	CMeAcgChannelxj** ppChlRn = pTrlRcdNew->getAllChannelPt();	if (!ppChlRn) return false;

	pTrlRcdNew->m_acqTrg4Rcd = (*pTrgRcd);

	//no pre-trigger points, just return;
	if (m_MEGRecordInfoxj.m_nPreTrigPts <= 0) return true;


	//copy pre-trigger points from the montor trial to the new triggered-trial;
	__int64 nSmpRcd = pTrlRcdNew->getTotalSample();
	__int64 nRcd = pTrlRcdNew->m_nRecordPt = 0;

	int nChnlM = pTrlAcq->getTotalChannel();
	ASSERT(nChnlM == pTrlRcdNew->getTotalChannel());
	CMeAcgChannelxj** ppChlM = pTrlAcq->getAllChannelPt();

	__int64 mn = 0, rn = 0;
	if (pTrgRcd->nTrgPt2Data >= m_MEGRecordInfoxj.m_nPreTrigPts) {	//direct copy the data before triggering-points;
		for (int c = 0; c < nChnlM; c++) {
			double* pDataM = ppChlM[c]->getDataWave();
			double* pBkdtM = ppChlM[c]->getBkData();

			double* pDataR = ppChlRn[c]->getDataWave();
			double* pBkdtR = ppChlRn[c]->getBkData();

			for (mn = pTrgRcd->nTrgPt2Data, rn = m_MEGRecordInfoxj.m_nPreTrigPts-1; (mn >=0) && (rn >= 0); mn--, rn--) {
				pDataR[rn] = pDataM[mn];
				pBkdtR[rn] = pBkdtM[mn];
			}
			ppChlRn[c]->m_i64CurntSample = m_MEGRecordInfoxj.m_nPreTrigPts;
		}
	} else {
		//1. copy all data before nTrgPt2Data in Monitor trial to new trial;
		for (int c = 0; c < nChnlM; c++) {
			double* pDataM = ppChlM[c]->getDataWave();
			double* pBkdtM = ppChlM[c]->getBkData();

			double* pDataR = ppChlRn[c]->getDataWave();
			double* pBkdtR = ppChlRn[c]->getBkData();

			for (mn = pTrgRcd->nTrgPt2Data, rn = m_MEGRecordInfoxj.m_nPreTrigPts - 1; (mn >= 0) && (rn >= 0); mn--, rn--) {
				pDataR[rn] = pDataM[mn];
				pBkdtR[rn] = pBkdtM[mn];
			}
			ppChlRn[c]->m_i64CurntSample = m_MEGRecordInfoxj.m_nPreTrigPts;
		}

	//2. copy data at the end of the Monitor trial to the new trial to ensure we have enough pre-trigger points in the new trial;
		__int64 nSmpMonit = pTrlAcq->getTotalSample();
		__int64 nEndSize = m_MEGRecordInfoxj.m_nPreTrigPts - pTrgRcd->nTrgPt2Data; if (nEndSize <= 0) return true;
		for (int c = 0; c < nChnlM; c++) {
			double* pDataM = ppChlM[c]->getDataWave();
			double* pBkdtM = ppChlM[c]->getBkData();

			double* pDataR = ppChlRn[c]->getDataWave();
			double* pBkdtR = ppChlRn[c]->getBkData();

			for (mn = nSmpMonit, rn = nEndSize - 1; (mn >= 0) && (rn >= 0); mn--, rn--) {
				pDataR[rn] = pDataM[mn];
				pBkdtR[rn] = pBkdtM[mn];
			}
			ppChlRn[c]->m_i64CurntSample = m_MEGRecordInfoxj.m_nPreTrigPts;
		}


		pTrlRcdNew->m_nRecordPt = m_MEGRecordInfoxj.m_nPreTrigPts;

	}
 
	return true;
}
