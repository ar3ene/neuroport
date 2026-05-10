#include "stdafx.h"
#include "MeAcqData02Process.h"


CMeAcqData02Process::CMeAcqData02Process()
{
}


CMeAcqData02Process::~CMeAcqData02Process()
{
}

int CMeAcqData02Process::prepareRawData4DcOffFiltDatset(CMeAcqTrialxj* pTrl, int nTrial)
{
	if (NULL == pTrl) { //giving a trial number for me to look for?
		if (!this->m_ppTrialRecord) return false;
		if (-1 == nTrial) {
			nTrial = this->m_nCurntTrial;
		}
		if (nTrial < 0) return false;
		if (nTrial >= this->m_nTotalTrial) return false;

		if (!this->openTrialRecord(nTrial)) return false;
		if (!m_ppTrialRecord[nTrial]) return false;

		pTrl = this->getTrialRecord(nTrial); if (!pTrl) return false;// _T("Unknown Trial");
		if (!pTrl->m_ppMDChannelxj) return false;
	}
	if (!pTrl) return false;

	if (!reSampleTrl4DcOffFilt(pTrl)) return false;

	if (!segmentRemov4DcOffFilt(pTrl)) return false;

	return true;
}

int CMeAcqData02Process::getFilterRange(double& dLowEdge, double& dHighEdge)
{
	if (this->m_nFilterTime <= 0) {//has not been offline filtered 
		dLowEdge = 0;
		dHighEdge = this->m_MEGRecordInfoxj.m_dSampleRate / 2.0;//Nyquist theary
	} else {
		if (this->m_fltDcLtSx.m_bHighPassFilter) {
			dLowEdge = this->m_fltDcLtSx.m_dHighPassFilter;
		} else if (this->m_fltDcLtSx.m_bBandPassFilter) {
			dLowEdge = this->m_fltDcLtSx.m_dBandPassEdgeLow;
		} else {
			dLowEdge = 0;
		}

		if (this->m_fltDcLtSx.m_bLowPassFilter) {
			dHighEdge = this->m_fltDcLtSx.m_dLowPassFilter;
		} else if (this->m_fltDcLtSx.m_bBandPassFilter) {
			dHighEdge = this->m_fltDcLtSx.m_dBandPassEdgeHigh;
		} else {
			dHighEdge = this->m_MEGRecordInfoxj.m_dSampleRate / 2.0;//Nyquist theary;
		}

	}
	return true;
}


CFilterDcLtSettingxj* CMeAcqData02Process::getFilterDcLtSettingxj(void)
{
	return &this->m_fltDcLtSx;
}

int CMeAcqData02Process::setFilterDcLtSettingxj(CFilterDcLtSettingxj* pFilterDcLtSettingxj)
{
	if (pFilterDcLtSettingxj) {
		this->m_fltDcLtSx = *pFilterDcLtSettingxj;
		this->m_nFilterTime++;
	}
	return true;
}

int CMeAcqData02Process::setEEG_electrodes(CEEGelectrodexj* pEEx, int nTrial, bool bAllTrials)
{
	if (bAllTrials) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			if (!this->openTrialRecord(t)) continue;
			if (!this->m_ppTrialRecord[t]->setEEG_electrodes(pEEx)) return false;
		}
	} else {
		if (!this->openTrialRecord(nTrial)) return false;
		return this->m_ppTrialRecord[nTrial]->setEEG_electrodes(pEEx);
	}

	return true;
}

int CMeAcqData02Process::setEEG_electrodesPositionPohemus(int nPin, double fX, double fY, double fZ, int nTrial, bool bAllTrials)
{
	if (bAllTrials) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			if (!this->openTrialRecord(t)) continue;
			if (!this->m_ppTrialRecord[t]->setEEG_electrodesPositionPohemus(nPin, fX, fY, fZ)) return false;
		}
	} else {
		if (!this->openTrialRecord(nTrial)) return false;
		return this->m_ppTrialRecord[nTrial]->setEEG_electrodesPositionPohemus(nPin, fX, fY, fZ);
	}

	return true;
}

int CMeAcqData02Process::setEEG_electrodesPositionMeg(CPtrArray* pEa, int nTrial, bool bAllTrials)
{
	if (bAllTrials) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			if (!this->openTrialRecord(t)) continue;
			if (!this->m_ppTrialRecord[t]->setEEG_electrodesPositionMe(pEa)) return false;
		}
	} else {
		if (-1 == nTrial) {
			nTrial = m_nCurntTrial;
		}
		if (!this->openTrialRecord(nTrial)) return false;
		return this->m_ppTrialRecord[nTrial]->setEEG_electrodesPositionMe(pEa);
	}

	return true;
}

int CMeAcqData02Process::matchAtiveControl(__int64& A1, __int64& A2, __int64& C1, __int64& C2)
{
	__int64 al = A2 - A1;
	__int64 cl = C2 - C1;
	if (al == cl)return true;//no need to check;

	__int64 nSample = this->getTotalSample();

	if ((al <= 0) && (cl <= 0)) {
		::AfxMessageBox(_T("The selected data range is wrong!"));
		return false;
	}

	if (al > cl) {//active > control;
		int nFull = 0;
		do {
			nFull = 0;
			C1--;
			if (C1 < 0) {
				C1 = 0;
				nFull++;
			}
			if ((C2 - C1) >= al) {
				return true;
			}

			C2++;
			if (C2 >= nSample) {
				C2 = nSample - 1;
				nFull++;
			}
			if ((C2 - C1) >= al) {
				return true;
			}

		} while ((nFull < 2) && ((C2 - C1) < al));
	} else if (al < cl) {//control < active;
		int nFull = 0;
		do {
			nFull = 0;
			A1--;
			if (A1 < 0) {
				A1 = 0;
				nFull++;
			}
			if ((A2 - A1) >= cl) {
				return true;
			}

			A2++;
			if (A2 >= nSample) {
				A2 = nSample - 1;
				nFull++;
			}
			if ((A2 - A1) >= cl) {
				return true;
			}

		} while ((nFull < 2) && ((A2 - A1) < cl));
	}
	::AfxMessageBox(_T("Can't match the active and control selections!"));

	return false;
}

int CMeAcqData02Process::setGoodChnl4Alltrials(const int nChnlID, int nStatGood)
{
	if (!this->m_pnGoodChnl4AllTrials) false;
	if ((nChnlID < 0) || (nChnlID >= this->m_nTotalChnlParam)) return false;
	this->m_pnGoodChnl4AllTrials[nChnlID] = nStatGood;

	return true;

}

int CMeAcqData02Process::isGoodChnl4Alltrials(const int nChnlID)
{
	if (!this->m_pnGoodChnl4AllTrials) false;
	if ((nChnlID < 0) || (nChnlID >= this->m_nTotalChnlParam)) return false;
	if (this->m_pnGoodChnl4AllTrials[nChnlID]) {
		return true;
	}

	return false;
}

int CMeAcqData02Process::setShowChnl4Alltrials(const int nChnlID, int nStatShow)
{
	if (!this->m_pnShowChnl4AllTrials) false;
	if ((nChnlID < 0) || (nChnlID >= this->m_nTotalChnlParam)) return false;
	this->m_pnShowChnl4AllTrials[nChnlID] = nStatShow;

	return true;
}

int CMeAcqData02Process::isShowChnl4Alltrials(const int nChnlID)
{
	if (!this->m_pnShowChnl4AllTrials) false;
	if ((nChnlID < 0) || (nChnlID >= this->m_nTotalChnlParam)) return false;
	if (this->m_pnShowChnl4AllTrials[nChnlID]) {
		return true;
	}

	return false;

}

int CMeAcqData02Process::setSelectChnl4Alltrials(const int nChnlID, int nStatSelect, bool bAll)
{
	if (!this->m_pnSelectChnl4AllTrials) false;
	if (bAll) {

		for (int i = 0; i<m_nTotalChnlParam; i++) {
			this->m_pnSelectChnl4AllTrials[i] = nStatSelect;
		}

	} else {
		if ((nChnlID < 0) || (nChnlID >= this->m_nTotalChnlParam)) return false;
		this->m_pnSelectChnl4AllTrials[nChnlID] = nStatSelect;
	}

	return true;

}

int CMeAcqData02Process::isSelectChnl4Alltrials(const int nChnlID)
{
	if (!this->m_pnSelectChnl4AllTrials) false;
	if ((nChnlID < 0) || (nChnlID >= this->m_nTotalChnlParam)) return false;
	if (this->m_pnSelectChnl4AllTrials[nChnlID]) {
		return true;
	}

	return false;
}

int CMeAcqData02Process::checkInitChnlParam(CMeAcqTrialxj* pTrail)
{
	if (!pTrail){
		pTrail = getTrialRecord();
		if (!pTrail) return false;
 	}

	if (this->m_nTotalChnlParam != pTrail->m_nTotalChannel) {
		this->_cleanChnlParam();
	}
	if (pTrail->m_nTotalChannel <= 0) return false;

	BOOL bNew = false;
	if (!this->m_pnGoodChnl4AllTrials) {
		this->m_pnGoodChnl4AllTrials = new int[pTrail->m_nTotalChannel];
		if (!this->m_pnGoodChnl4AllTrials) return false;
		bNew = true;
	}
	if (!this->m_pnShowChnl4AllTrials) {
		this->m_pnShowChnl4AllTrials = new int[pTrail->m_nTotalChannel];
		if (!this->m_pnShowChnl4AllTrials) return false;
		bNew = true;
	}
	if (!this->m_pnSelectChnl4AllTrials) {
		this->m_pnSelectChnl4AllTrials = new int[pTrail->m_nTotalChannel];
		if (!this->m_pnSelectChnl4AllTrials) return false;
		bNew = true;
	}

	this->m_nTotalChnlParam = pTrail->m_nTotalChannel;

	if (bNew) {
		for (int i = 0; i < pTrail->m_nTotalChannel; i++) {
			this->m_pnGoodChnl4AllTrials[i] = true;
			this->m_pnShowChnl4AllTrials[i] = true;
			this->m_pnSelectChnl4AllTrials[i] = false;
		}
	}

	return true;
}

int CMeAcqData02Process::setChannelGood4Name(CString sName, bool bState, int nTrial, bool bAllTrials)
{

	if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
		return	false;
	}

	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	CMeAcqTrialxj* pTrl = this->getTrialRecord(nTrial);
	if (pTrl) {
		this->checkInitChnlParam(pTrl);
		int nChannel = pTrl->m_nTotalChannel;
		for (int c = 0; c < nChannel; c++) {
			if (-1 != pTrl->m_ppMDChannelxj[c]->getSensorTypeName().Find(sName)) {//find it;
				this->setGoodChnl4Alltrials(c, bState);//->m_ppMDChannelxj[c]->m_bGoodChannel = bState;
				return true;
			}
		}
		return false;
	}
	return false;

	//if(bAllTrials){
	//	for(int t=0; t < this->m_nTotalTrial; t++){
	//		if(!this->openTrialRecord(t)) continue;
	//		if(this->m_ppTrialRecord[t]){
	//			this->m_ppTrialRecord[t]->setChannelGood4Name(sName,bState);
	//		}
	//	}
	//}else{	
	//if(this->openTrialRecord(nTrial)){

	//		//return this->m_ppTrialRecord[nTrial]->setChannelGood4Name(sName,bState);
	//}

}

int CMeAcqData02Process::setMEGSensorShow(bool bShow, int nChannel, int nTrial, bool bAllTrials)
{
	return this->setShowChnl4Alltrials(nChannel, bShow);
	//if(bAllTrials){
	//	for(int t=0; t < this->m_nTotalTrial; t++){
	//		if(this->m_ppTrialRecord[t]){
	//			this->m_ppTrialRecord[t]->setMEGSensorShow(bShow,nChannel);
	//		}
	//	}
	//}else{
	//	if((nTrial < -1) || (nTrial >= this->m_nTotalTrial)){
	//		return	false;
	//	}

	//	if(-1 == nTrial){
	//		nTrial = this->m_nCurntTrial;
	//	}
	//

	//	if(this->m_ppTrialRecord[nTrial]){
	//		return this->m_ppTrialRecord[nTrial]->setMEGSensorShow(bShow,nChannel);
	//	}
	///*}*/
	//return false;
}

int CMeAcqData02Process::reSampleData(bool bAntiAliasLpFtMvAv, __int64 nReSampleFactor, bool bAllTrial)
{
	//0. check parameter;
	if (nReSampleFactor < 1) {
		nReSampleFactor = 1;
	}
	const __int64 nSampleMax = this->m_MEGRecordInfoxj.m_nBkSamples;
	if (nReSampleFactor >= (nSampleMax / 2)) {
		CString s;
		s.Format(_T("Re-sampling factor (%I64d) cannot be larger than half of the sampling rate (%I64d)"), nReSampleFactor, nSampleMax / 2);
		::AfxMessageBox(s);
		return false;
	}
	const __int64 nReSamplSiz = nSampleMax / nReSampleFactor + 1;

	int t0 = 0;
	int tn = this->m_nTotalTrial;
	if (!bAllTrial) {
		t0 = this->m_nCurntTrial;
		tn = this->m_nCurntTrial + 1;
	}

	//re-smaple data;
	for (int t = t0; t < tn; t++) {
		CMeAcqTrialxj* pTrl = this->getTrialRecord(t);
		if (!pTrl) continue;
		CMeAcgChannelxj** ppChn = pTrl->m_ppMDChannelxj;
		if (!ppChn) continue;
		int nChannel = pTrl->m_nTotalChannel;
		for (int c = 0; c < nChannel; c++) {
			if ((ppChn[c]->m_nBkSize <= 0) || (!ppChn[c]->m_bkData)) continue;
			ASSERT(ppChn[c]->m_nBkSize <= nSampleMax);

			//if there is data but not match in size.
			if (ppChn[c]->m_i64TotalSamples != nReSamplSiz) {
				ppChn[c]->_cleanTimeDataC(false);//clean old work data, but not back up one;
			}
			if (NULL == ppChn[c]->m_pData) {
				ppChn[c]->m_pData = new double[nReSamplSiz];
				if (!ppChn[c]->m_pData) {
					::AfxMessageBox(_T("Not enough memory!"));
					return false;
				}
				ppChn[c]->m_i64TotalSamples = nReSamplSiz;
			}

			//re-sampling the data;
			for (__int64 i = 0, ii = 0; ii < nReSamplSiz; i += nReSampleFactor, ii++) {
				ASSERT(i >= 0);
				if (i >= ppChn[c]->m_nBkSize) {
					i = ppChn[c]->m_nBkSize - 1;
				}

				if (nReSampleFactor <= 1) {
					ppChn[c]->m_pData[ii] = ppChn[c]->m_bkData[i];
				} else {
					if (bAntiAliasLpFtMvAv) {
						//automatically take care of the aliase (anti-aliase with low-pass filer, moving averaging)
						double dataTmp = 0;
						for (__int64 r = 0; r < nReSampleFactor; r++) {
							__int64 ir = i + r;
							if (ir >= ppChn[c]->m_nBkSize) {
								ir = ppChn[c]->m_nBkSize - 1;

							}
							dataTmp += (ppChn[c]->m_bkData[ir]);
						}
						ppChn[c]->m_pData[ii] = dataTmp / nReSampleFactor;
					} else {
						//user take the anti-aliase 
						ppChn[c]->m_pData[ii] = ppChn[c]->m_bkData[i];
					}
				}
			}
			ppChn[c]->m_i64TotalSamples = nReSamplSiz;

			//check current selection;
			if (ppChn[c]->m_i64CurntSample >= ppChn[c]->m_i64TotalSamples) {
				ppChn[c]->m_i64CurntSample = ppChn[c]->m_i64TotalSamples - 1;
			}
			if (ppChn[c]->m_i64CurntSample < 0) {
				ppChn[c]->m_i64CurntSample = 0;
			}
		}

		//keep the re-sampling information in the trials;
		pTrl->m_bAntiAliasLpFtMvAv = bAntiAliasLpFtMvAv;
		pTrl->m_nResampleFactor = nReSampleFactor;

	}


	//re-smaple triggers
	this->setResampleParameter(bAntiAliasLpFtMvAv, nReSampleFactor);

	return true;
}

int CMeAcqData02Process::reSampleTrl4DcOffFilt(CMeAcqTrialxj* pTrl)
{
	if (!pTrl) return false;
	CMeAcgChannelxj** ppChn = pTrl->m_ppMDChannelxj;
	if (!ppChn)  return false;
	int nChannel = pTrl->m_nTotalChannel;
	__int64 nSample = ppChn[0]->getTotalSample();
	//check if the resample is right 
	if (pTrl->m_nResampleFactor != this->m_MEGRecordInfoxj.m_nResampleFactor) {//the trial and the recording does not match;	 using the trial;
		if (nSample != this->m_MEGRecordInfoxj.m_nSamples) {
			this->setResampleParameter(pTrl->m_bAntiAliasLpFtMvAv, pTrl->m_nResampleFactor);
		}
	}

	if (pTrl->m_nResampleFactor <= 1) {

		for (int c = 0; c < nChannel; c++) {
			if (!pTrl->m_ppMDChannelxj[c]) continue;
			//check parameter;

			if ((ppChn[c]->m_nBkSize <= 0) || (!ppChn[c]->m_bkData)) continue;

			//if there is data but not match in size.
			if (ppChn[c]->m_i64TotalSamples != ppChn[c]->m_nBkSize) {
				ppChn[c]->_cleanTimeDataC(false);//clean old work data, but not back up one;
			}
			if (NULL == ppChn[c]->m_pData) {
				ppChn[c]->m_pData = new double[ppChn[c]->m_nBkSize];
				if (!ppChn[c]->m_pData) {
					::AfxMessageBox(_T("Not enough memory!"));
					return false;
				}
				ppChn[c]->m_i64TotalSamples = ppChn[c]->m_nBkSize;
			}

			//copy the data;
			for (__int64 i = 0; i < ppChn[c]->m_nBkSize; i++) {
				ppChn[c]->m_pData[i] = ppChn[c]->m_bkData[i];
			}
			ppChn[c]->m_i64TotalSamples = ppChn[c]->m_nBkSize;

			//check current selection;
			if (ppChn[c]->m_i64CurntSample >= ppChn[c]->m_i64TotalSamples) {
				ppChn[c]->m_i64CurntSample = ppChn[c]->m_i64TotalSamples - 1;
			}
			if (ppChn[c]->m_i64CurntSample < 0) {
				ppChn[c]->m_i64CurntSample = 0;
			}
		}

	} else {

		for (int c = 0; c < nChannel; c++) {
			if ((ppChn[c]->m_nBkSize <= 0) || (!ppChn[c]->m_bkData)) continue;
			const __int64 nReSamplSiz = ppChn[c]->m_nBkSize / m_MEGRecordInfoxj.m_nResampleFactor + 1;

			//if there is data but not match in size.
			if (ppChn[c]->m_i64TotalSamples != nReSamplSiz) {
				ppChn[c]->_cleanTimeDataC(false);//clean old work data, but not back up one;
			}
			if (NULL == ppChn[c]->m_pData) {
				ppChn[c]->m_pData = new double[nReSamplSiz];
				if (!ppChn[c]->m_pData) {
					::AfxMessageBox(_T("Not enough memory!"));
					return false;
				}
				ppChn[c]->m_i64TotalSamples = nReSamplSiz;
			}

			//re-sampling the data;
			for (__int64 i = 0, ii = 0; ii < nReSamplSiz; i += m_MEGRecordInfoxj.m_nResampleFactor, ii++) {
				ASSERT(i >= 0);
				if (i >= ppChn[c]->m_nBkSize) {
					i = ppChn[c]->m_nBkSize - 1;
				}

				if (this->m_MEGRecordInfoxj.m_bAntiAliasLpFtMvAv) {
					//automatically take care of aliase with low-pass filter (moving average);
					double dataTmp = 0;
					for (__int64 r = 0; r < m_MEGRecordInfoxj.m_nResampleFactor; r++) {
						__int64 ir = i + r;
						if (ir >= ppChn[c]->m_nBkSize) {
							ir = ppChn[c]->m_nBkSize - 1;

						}
						dataTmp += (ppChn[c]->m_bkData[ir]);
					}
					ppChn[c]->m_pData[ii] = dataTmp / m_MEGRecordInfoxj.m_nResampleFactor;
				} else {
					//user will take care of the aliase issue;
					ppChn[c]->m_pData[ii] = ppChn[c]->m_bkData[i];
				}

			}
			ppChn[c]->m_i64TotalSamples = nReSamplSiz;

			//check current selection;
			if (ppChn[c]->m_i64CurntSample >= ppChn[c]->m_i64TotalSamples) {
				ppChn[c]->m_i64CurntSample = ppChn[c]->m_i64TotalSamples - 1;
			}
			if (ppChn[c]->m_i64CurntSample < 0) {
				ppChn[c]->m_i64CurntSample = 0;
			}
		}
	}

	return true;
}

int CMeAcqData02Process::setResampleParameter(bool bAntiAliasLpFtMvAv, __int64 nReSampleFactor)
{
	if (nReSampleFactor >= 1) {
		int nTotal = m_trigger.m_paTrigMarkxj.GetSize();
		for (int i = 0; i < nTotal; i++) {
			CMarkerDataxj* pMM = (CMarkerDataxj*)m_trigger.m_paTrigMarkxj.GetAt(i);
			if (!pMM) continue;
			pMM->m_nPrePts = pMM->m_nBKPrePts / nReSampleFactor;
			pMM->m_nPrePtsRange = pMM->m_nBKPrePtsRange / nReSampleFactor;
			pMM->m_nPostPts = pMM->m_nBKPostPts / nReSampleFactor;
			pMM->m_nPostPtsRange = pMM->m_nBKPostPtsRange / nReSampleFactor;//
			INT_PTR  nTtb = pMM->m_aBkMk.GetSize();
			INT_PTR  nTt = pMM->m_aMk.GetSize();
			if (nTt != nTtb) {
				if (nTtb > nTt) {
					::AfxMessageBox(_T("The triggers have been modified and the re-sampling needs to restore original data!"));
					if (!pMM->reloadBkMarkPts()) return false;
				}
			}
			//INT_PTR nMinT = (nTtb < nTt) ? nTtb : nTt;
			for (INT_PTR tm = 0; tm < nTtb; tm++) {
				MarkTrigClass* pOld = (MarkTrigClass*)pMM->m_aBkMk.GetAt(tm); if (!pOld) continue;
				MarkTrigClass* pTM = (MarkTrigClass*)pMM->m_aMk.GetAt(tm);    if (!pTM) continue;
				pTM->uIndexBC = pOld->uIndexBC / nReSampleFactor;
				pTM->uIndexE = pOld->uIndexE / nReSampleFactor;
			}

		}

		//re-smaple recording parameter;
		m_MEGRecordInfoxj.m_nSamples = m_MEGRecordInfoxj.m_nBkSamples / nReSampleFactor;
		m_MEGRecordInfoxj.m_nPreTrigPts = m_MEGRecordInfoxj.m_nBkPreTrigPts / nReSampleFactor;
		m_MEGRecordInfoxj.m_dSampleRate = m_MEGRecordInfoxj.m_dBkSamplRate / nReSampleFactor;

		m_MEGRecordInfoxj.m_bAntiAliasLpFtMvAv = bAntiAliasLpFtMvAv;
		m_MEGRecordInfoxj.m_nResampleFactor = nReSampleFactor;
	}


	return true;
}

int CMeAcqData02Process::segmentCut(int bAllTrials)
{
	//0. check parameter;
	const __int64 nSampleMax = this->m_MEGRecordInfoxj.m_nSamples;
	const __int64 nMaxId = this->m_MEGRecordInfoxj.m_nSamples - 1;
	const __int64 nPreTrgPts = this->m_MEGRecordInfoxj.m_nPreTrigPts;	//since the sampling rate may change, data points may vary;
	const __int64 nPreTrgId = this->m_MEGRecordInfoxj.m_nPreTrigPts - 1;	//since the sampling rate may change, data points may vary;
	const double dSmpRate = this->m_MEGRecordInfoxj.m_dSampleRate;	//since the sampling rate may change, data points may vary;

	CMarkerDataxj* pSelect4Remove = m_MkMg4Remove.getMarkerRoundIndx(-1, true);
	if (!pSelect4Remove) return false;

	const INT_PTR nTotalMark = pSelect4Remove->getTotalTrgMrkPts();
	if ((dSmpRate - pSelect4Remove->m_dWorkSampleRate) > 0.00001) {
		::AfxMessageBox(_T("The sampling rate changed, the cut range is invalidated!!??"));
		return false;
	}

	__int64 nNewID = 0;
	__int64 nNewPrTrgID = 0;
	__int64 nTotalCutPreTrgPts = 0;
	__int64 nTotalCutPts = 0;
	{
		for (__int64 s = 0; s < nSampleMax; s++) {

			BOOL bCut = false;
			for (INT_PTR i = 0; i < nTotalMark; i++) {
				MarkTrigClass* pSgC = pSelect4Remove->getMarkPt(i);
				if (!pSgC) continue;

				//total points;
				__int64 nCb = pSgC->uIndexBC;
				__int64 nCe = pSgC->uIndexE;
				if (nCb < 0) nCb = 0;
				if (nCe > nMaxId) nCe = nMaxId;
				if ((s >= nCb)& (s <= nCe)) {
					bCut = true;
					s = nCe;		//jump;
					nTotalCutPts += (nCe - nCb + 1);
					//pre-trigger points;
					if (nCb >= nPreTrgId) continue;
					if (nCe > nPreTrgId) nCe = nPreTrgId;
					if (nCb > nCe) continue;
					nTotalCutPreTrgPts += (nCe - nCb + 1);
					break;
				}
			}

			if (!bCut) {
				nNewID++;
				if (s < nPreTrgId) {
					nNewPrTrgID++;
				}
			}
		}
	}
	if (nTotalCutPts <= 0) return false;


	const __int64 nNewSamplSiz = nNewID + 1;
	int t0 = 0;
	int tn = this->m_nTotalTrial;
	if (!bAllTrials) {
		t0 = this->m_nCurntTrial;
		tn = this->m_nCurntTrial + 1;
	}

	//re-smaple data;
	for (int t = t0; t < tn; t++) {
		CMeAcqTrialxj* pTrl = this->getTrialRecord(t);
		if (!pTrl) continue;
		CMeAcgChannelxj** ppChn = pTrl->m_ppMDChannelxj;
		if (!ppChn) continue;
		int nChannel = pTrl->m_nTotalChannel;
		for (int c = 0; c < nChannel; c++) {
			if ((ppChn[c]->m_nBkSize <= 0) || (!ppChn[c]->m_bkData)) continue;
			ASSERT(ppChn[c]->m_nBkSize <= nSampleMax);

			//if there is data but not match in size.
			double*pNewData = new double[nNewSamplSiz];
			if (!pNewData) {
				::AfxMessageBox(_T("Not enough memory!"));
				return false;
			}

			__int64 nNewId = 0;
			__int64 nTotalCutPtReal = 0;
			for (__int64 s = 0; s < nSampleMax; s++) {


				BOOL bCut = false;
				for (INT_PTR i = 0; i < nTotalMark; i++) {
					MarkTrigClass* pSgC = pSelect4Remove->getMarkPt(i);
					if (!pSgC) continue;

					//total points;
					__int64 nCb = pSgC->uIndexBC;
					__int64 nCe = pSgC->uIndexE;
					if (nCb < 0) nCb = 0;
					if (nCe > nMaxId) nCe = nMaxId;
					if ((s >= nCb)& (s <= nCe)) {
						bCut = true;
						s = nCe;		//jump;
						nTotalCutPtReal += (nCe - nCb + 1);
						break;
					}
				}

				if (!bCut) {
					pNewData[nNewId] = ppChn[c]->m_pData[s];
					nNewId++;
				}
			}

			//check current selection;
			ppChn[c]->_cleanTimeDataC(false);//clean old work data, but not back up one;
			ppChn[c]->m_pData = pNewData;
			ppChn[c]->m_i64TotalSamples = nNewSamplSiz;
			if (ppChn[c]->m_i64CurntSample >= ppChn[c]->m_i64TotalSamples) {
				ppChn[c]->m_i64CurntSample = ppChn[c]->m_i64TotalSamples - 1;
			}
			if (ppChn[c]->m_i64CurntSample < 0) {
				ppChn[c]->m_i64CurntSample = 0;
			}
		}
	}

	//re-smaple triggers
	int nTotal = m_trigger.m_paTrigMarkxj.GetSize();
	for (int i = 0; i < nTotal; i++) {
		CMarkerDataxj* pMM = (CMarkerDataxj*)m_trigger.m_paTrigMarkxj.GetAt(i);
		if (!pMM) continue;
		int  nTt = pMM->m_aMk.GetSize();
		for (INT_PTR tm = 0; tm < nTt; tm++) {
			MarkTrigClass* pTM = (MarkTrigClass*)pMM->m_aMk.GetAt(tm);    if (!pTM) continue;
			pTM->uIndexBC -= nTotalCutPreTrgPts;
			pTM->uIndexE -= nTotalCutPreTrgPts;
		}
	}

	//re-smaple recording parameter;
	m_MEGRecordInfoxj.m_nSamples = nNewSamplSiz;
	m_MEGRecordInfoxj.m_nPreTrigPts = nNewPrTrgID + 1;

	return true;

}

int CMeAcqData02Process::segmentRemove(int bAllTrials, int bPrePt)
{
	//0. check parameter;
	if (-1 == bPrePt) {
		bPrePt = this->m_bSelectRemove2PrePts;
	}

	CMarkerDataxj* pSelect4Remove = m_MkMg4Remove.getMarkerRoundIndx(-1, true);
	if (!pSelect4Remove) return false;

	const INT_PTR nTotalMark = pSelect4Remove->getTotalTrgMrkPts();
	int t0 = 0;
	int tn = this->m_nTotalTrial;
	if (!bAllTrials) {
		t0 = this->m_nCurntTrial;
		tn = this->m_nCurntTrial + 1;
	}

	//re-smaple data;
	double dTotalV = 0;
	__int64 nTotalPrePts = 0;
	if (bPrePt) {
		for (int t = t0; t < tn; t++) {
			CMeAcqTrialxj* pTrl = this->getTrialRecord(t);
			if (!pTrl) continue;
			CMeAcgChannelxj** ppChn = pTrl->m_ppMDChannelxj;
			if (!ppChn) continue;
			int nChannel = pTrl->m_nTotalChannel;

			for (int c = 0; c < nChannel; c++) {
				if (!ppChn[c]) continue;

				const __int64 nMaxId = ppChn[c]->m_i64TotalSamples - 1;
				double dLast = 0;

				for (__int64 s = 0; s <= nMaxId; s++) {

					BOOL bCut = false;
					for (INT_PTR i = 0; i < nTotalMark; i++) {
						MarkTrigClass* pSgC = pSelect4Remove->getMarkPt(i);
						if (!pSgC) continue;

						//total points;
						__int64 nCb = pSgC->uIndexBC;
						__int64 nCe = pSgC->uIndexE;
						if (nCb < 0) nCb = 0;
						if (nCe > nMaxId) nCe = nMaxId;
						if ((s >= nCb) && (s <= nCe)) {
							ppChn[c]->m_pData[s] = dLast;
							bCut = true;
							break;
						}
					}
					if (!bCut) dLast = ppChn[c]->m_pData[s];
				}
			}
		}

	} else {
		for (int t = t0; t < tn; t++) {
			CMeAcqTrialxj* pTrl = this->getTrialRecord(t);
			if (!pTrl) continue;
			CMeAcgChannelxj** ppChn = pTrl->m_ppMDChannelxj;
			if (!ppChn) continue;
			int nChannel = pTrl->m_nTotalChannel;

			for (int c = 0; c < nChannel; c++) {
				if (!ppChn[c]) continue;

				const __int64 nMaxId = ppChn[c]->m_i64TotalSamples - 1;

				for (__int64 s = 0; s <= nMaxId; s++) {

					for (INT_PTR i = 0; i < nTotalMark; i++) {
						MarkTrigClass* pSgC = pSelect4Remove->getMarkPt(i);
						if (!pSgC) continue;

						//total points;
						__int64 nCb = pSgC->uIndexBC;
						__int64 nCe = pSgC->uIndexE;
						if (nCb < 0) nCb = 0;
						if (nCe > nMaxId) nCe = nMaxId;
						if ((s >= nCb) && (s <= nCe)) {
							ppChn[c]->m_pData[s] = 0;
						}
					}
				}
			}

		}
	}

	this->m_bDoSelectRemove = true;
	this->m_bSelectRemove2PrePts = bPrePt;

	return true;
}

__int64 CMeAcqData02Process::addSegment4Cut(__int64 nSelectB, __int64 nSelectE)
{
	CMarkerDataxj* pSelect4Remove = m_MkMg4Remove.getMarkerRoundIndx(-1, true);
	if (!pSelect4Remove) {
		pSelect4Remove = new CMarkerDataxj();
		if (!pSelect4Remove) return false;
		this->m_MkMg4Remove.addMarker(pSelect4Remove);
	}

	const INT_PTR nTotalMark = pSelect4Remove->getTotalTrgMrkPts();

	const double dSmpRate = this->m_MEGRecordInfoxj.m_dSampleRate;	//since the sampling rate may change, data points may vary;
	if (nTotalMark > 0) {
		if ((dSmpRate - pSelect4Remove->m_dWorkSampleRate) > 0.00001) {
			if (IDYES == ::AfxMessageBox(_T("The sampling rate changed, would you like to remove all the old selection?!"), MB_YESNO)) {
				pSelect4Remove->cleanMarkedPts();
			} else {
				return false;
			}
		}
	}

	//check range;
	if (-1 == nSelectB) {
		nSelectB = this->m_nSelectPtB;
	}
	if (-1 == nSelectE) {
		nSelectE = this->m_nSelectPtE;
	}

	if (m_nSelectPtE >= this->m_MEGRecordInfoxj.m_nSamples) {
		nSelectE = m_MEGRecordInfoxj.m_nSamples - 1;
	}
	if (nSelectB >= nSelectE) return false;

	pSelect4Remove->m_dWorkSampleRate = dSmpRate;

	CMeAcqTrialxj* pTrl = this->getTrialRecord();
	if (!pTrl) return false;
	int nChnl = pTrl->getCurntChnlIndx();
	double dSr = this->getSampleRate();
	double dPrTgMs = this->getPreTrigMsc();

	return pSelect4Remove->addClassifyTrial(this->m_nCurntTrial, nChnl, nSelectB, nSelectE, dSr, dPrTgMs);

}

int CMeAcqData02Process::segmentRemov4DcOffFilt(CMeAcqTrialxj* pTrl)
{
	//0. check parameter;
	if (!this->m_bDoSelectRemove) return true;
	if (!pTrl) return false;
	CMarkerDataxj* pSelect4Remove = m_MkMg4Remove.getMarkerRoundIndx(-1, true);
	if (!pSelect4Remove) {
		return false;
	}


	const INT_PTR nTotalMark = pSelect4Remove->getTotalTrgMrkPts();
	CMeAcgChannelxj** ppChn = pTrl->m_ppMDChannelxj;
	if (!ppChn) return false;
	int nChannel = pTrl->m_nTotalChannel;
	if (m_bSelectRemove2PrePts) {

		for (int c = 0; c < nChannel; c++) {
			if (!ppChn[c]) continue;

			const __int64 nMaxId = ppChn[c]->m_i64TotalSamples - 1;
			double dLast = 0;

			for (__int64 s = 0; s <= nMaxId; s++) {

				BOOL bCut = false;
				for (INT_PTR i = 0; i < nTotalMark; i++) {
					MarkTrigClass* pSgC = pSelect4Remove->getMarkPt(i);
					if (!pSgC) continue;

					//total points;
					__int64 nCb = pSgC->uIndexBC;
					__int64 nCe = pSgC->uIndexE;
					if (nCb < 0) nCb = 0;
					if (nCe > nMaxId) nCe = nMaxId;
					if ((s >= nCb)& (s <= nCe)) {
						ppChn[c]->m_pData[s] = dLast;
						bCut = true;
						break;
					}
				}
				if (!bCut) dLast = ppChn[c]->m_pData[s];
			}
		}

	} else {

		for (int c = 0; c < nChannel; c++) {
			if (!ppChn[c]) continue;

			const __int64 nMaxId = ppChn[c]->m_i64TotalSamples - 1;

			for (__int64 s = 0; s <= nMaxId; s++) {

				for (INT_PTR i = 0; i < nTotalMark; i++) {
					MarkTrigClass* pSgC = pSelect4Remove->getMarkPt(i);
					if (!pSgC) continue;

					//total points;
					__int64 nCb = pSgC->uIndexBC;
					__int64 nCe = pSgC->uIndexE;
					if (nCb < 0) nCb = 0;
					if (nCe > nMaxId) nCe = nMaxId;
					if ((s >= nCb)& (s <= nCe)) {
						ppChn[c]->m_pData[s] = 0;
					}
				}
			}
		}
	}

	return true;
}
