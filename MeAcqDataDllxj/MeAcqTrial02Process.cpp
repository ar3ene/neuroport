#include "stdafx.h"
#include "MeAcqTrial02Process.h"


CMeAcqTrial02Process::CMeAcqTrial02Process()
{
}


CMeAcqTrial02Process::~CMeAcqTrial02Process()
{
}

int CMeAcqTrial02Process::applyMEGSnsrGainDir2Chnls(bool bOnce)
{
	//CTF MEG data has a gain, either positive or negative;
	//jing found it is in the proper gain;
	if (!this->m_ppMDChannelxj) return false;
	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		this->m_ppMDChannelxj[c]->applyMEGSnsrGainDir2Data(bOnce);
	}


	return true;
}
//
// int CMeAcqTrial02Process::prepareRawData4DcOffFiltTrl(bool bVirtualChnl)
//{
//
//	if(this->m_ppMDChannelxj){ 
//		for(int c=0; c < this->m_nTotalChannel; c++){
//			if(this->m_ppMDChannelxj[c]){
//				this->m_ppMDChannelxj[c]->prepareRawData4DcOffFiltChn(bVirtualChnl);
//			}
//		}
//	}
//
//	return true;
// }
//


int CMeAcqTrial02Process::setStimTrigChannel2AbsDc(int bIncludeBk)
{
	if (!this->m_ppMDChannelxj) return false;
	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		if (this->m_ppMDChannelxj[c]->isTriggerChannel()) {
			this->m_ppMDChannelxj[c]->stimTrigChnl_AbsDc(true, bIncludeBk);
		}
	}

	return true;
}


int CMeAcqTrial02Process::scaleWaveData(double dScale, int bIncludeBk, int nChnlType)
{
	if (!this->m_ppMDChannelxj) return false;

	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		this->m_ppMDChannelxj[c]->scaleWaveData(dScale, bIncludeBk);
	}

	return true;

}


int CMeAcqTrial02Process::checkInitEegMeaAvrg(int bInit)
{
	if (!this->m_ppMDChannelxj) return false;


	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		if (CHNL_TYPE_EEG_AVERAGE == this->m_ppMDChannelxj[c]->m_nChannelType) {
			return true;
		}
	}

	if (!bInit) {		//not find;
		return false;
	}

	//asking for initializing it, check if there are any EEG measuring channel;
	int nEegMea = 0;
	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		if (!this->m_ppMDChannelxj[c]->isEEGMeasureChannel()) continue;

		nEegMea++;
	}

	if (nEegMea <= 0) return false; //nothing to do

	//make EEG Measure Channel average;
	int nTc = m_nTotalChannel + 1;
	CMeAcgChannelxj** pNC = (CMeAcgChannelxj **)::malloc(nTc*sizeof(CMeAcgChannelxj *));
	if (!pNC) {
		::AfxMessageBox(_T("Not enough memory!"));
		return false;
	}


	//
	pNC[m_nTotalChannel] = new CMeAcgChannelxj();
	if (!pNC) {
		free(pNC);
		::AfxMessageBox(_T("Not enough memory!"));
		return false;
	}

	__int64 nSz = m_ppMDChannelxj[0]->m_i64TotalSamples; if (nSz <= 0) return false;
	__int64 nBk = m_ppMDChannelxj[0]->m_nBkSize;    if (nBk <= 0) return false;

	pNC[m_nTotalChannel]->m_pData = new double[nSz];
	pNC[m_nTotalChannel]->m_bkData = new double[nBk];
	if ((!pNC[m_nTotalChannel]->m_pData) || (!pNC[m_nTotalChannel]->m_bkData)) {
		delete pNC[m_nTotalChannel];
		free(pNC);
		return false;
	}
	ZeroMemory(pNC[m_nTotalChannel]->m_pData, nSz*sizeof(double));
	ZeroMemory(pNC[m_nTotalChannel]->m_bkData, nBk*sizeof(double));


	pNC[m_nTotalChannel]->m_i64CurntSample = 0;
	pNC[m_nTotalChannel]->m_i64TotalSamples = nSz;
	pNC[m_nTotalChannel]->m_nBkSize = nBk;
	pNC[m_nTotalChannel]->m_nChannelType = CHNL_TYPE_EEG_AVERAGE;
	pNC[m_nTotalChannel]->m_sChnlTypeName = EEG_MEASURE_CHNL_AVERAGE;
	pNC[m_nTotalChannel]->m_sNameRaw = EEG_MEASURE_CHNL_AVERAGE;
	pNC[m_nTotalChannel]->m_sNameShow = EEG_MEASURE_CHNL_AVERAGE;



	double* pAvrg = pNC[m_nTotalChannel]->m_pData;// getDataWave();
	double* pBk = pNC[m_nTotalChannel]->m_bkData;

	int nEm = 0;
	for (int i = 0; i < m_nTotalChannel; i++) {
		if (!m_ppMDChannelxj[i]) continue;
		if (!m_ppMDChannelxj[i]->isEEGMeasureChannel()) continue;

		//working data;
		__int64 nsample = m_ppMDChannelxj[i]->getTotalSample();
		__int64 nwk = (nSz < nsample) ? nSz : nsample; //take the smallest;
		for (__int64 k = 0; k < nwk; k++) {
			pAvrg[k] += m_ppMDChannelxj[i]->m_pData[k];
		}

		//backup data;
		__int64 nb = m_ppMDChannelxj[i]->m_nBkSize;
		nwk = (nBk < nb) ? nBk : nb;
		for (__int64 k = 0; k < nwk; k++) {
			double* pBk = pNC[m_nTotalChannel]->m_bkData;
			pBk[k] += m_ppMDChannelxj[i]->m_bkData[k];
		}

		nEm++;
	}
	ASSERT(nEm > 0);

	double dEm = nEm;
	for (__int64 k = 0; k < nSz; k++) {
		pAvrg[k] /= dEm;
		TRACE(_T("..%f \n"), pAvrg[k]);
	}
	for (__int64 k = 0; k < nBk; k++) {
		pBk[k] /= dEm;
		TRACE(_T("..%f \n"), pBk[k]);
	}

	//exchange the Channel points;
	for (int i = 0; i < m_nTotalChannel; i++) {
		pNC[i] = m_ppMDChannelxj[i];
	}

	free(m_ppMDChannelxj);

	this->m_ppMDChannelxj = pNC;
	this->m_nTotalChannel = nTc;

	return true;
}

double* CMeAcqTrial02Process::getChannMEGData(int nChann)
{
	if ((this->m_nTotalChannel < 0) || (!this->m_ppMDChannelxj)) {
		return NULL;
	}


	if (-1 == nChann) {
		nChann = this->m_nCurntChannel;
	}

	if (nChann < 0) return NULL;
	if (nChann >= m_nTotalChannel) return NULL;


	return this->m_ppMDChannelxj[nChann]->m_pData;
}

__int64 CMeAcqTrial02Process::getTotalSample(int c)
{
	if (-1 == c) {
		c = m_nCurntChannel;
	}
	if (!this->m_ppMDChannelxj) return 0;
	if (this->m_nTotalChannel <= 0) return 0;
	if (c < 0) return 0;//m_nCurntChannel = 0;
	if (c >= m_nTotalChannel) return 0;// m_nCurntChannel = m_nTotalChannel-1;

	//if (!m_ppMDChannelxj[c]){
	//	if(!this->m_ppMDChannelxj[0]){
	//		return 0;
	//	}else{
	//		this->m_ppMDChannelxj[0]->getTotalSample();
	//	}
	//}

	return this->m_ppMDChannelxj[c]->getTotalSample();
}



double* CMeAcqTrial02Process::getChnlBkData(int c)
{
	if (-1 == c) {
		c = m_nCurntChannel;
	}

	if (!m_ppMDChannelxj) return NULL;
	if (c < 0) return NULL;
	if (c >= m_nTotalChannel) return NULL;
	if (!m_ppMDChannelxj[c]) return NULL;

	return m_ppMDChannelxj[c]->m_bkData;
}


__int64 CMeAcqTrial02Process::getChnlBkDataSz(int c)
{

	if (-1 == c) {
		c = m_nCurntChannel;
	}

	if (!m_ppMDChannelxj) return 0;
	if (c < 0) return 0;
	if (c >= m_nTotalChannel) return 0;
	if (!m_ppMDChannelxj[c]) return 0;

	return m_ppMDChannelxj[c]->m_nBkSize;
}


int CMeAcqTrial02Process::findChnlID4NameS(CString sName)
{
	ASSERT(m_nTotalChannel >= 0);
	ASSERT(m_ppMDChannelxj);

	for (int i = 0; i < m_nTotalChannel; i++) {

		if (!m_ppMDChannelxj[i])	continue;
		if (-1 != m_ppMDChannelxj[i]->m_sNameShow.Find(sName)) {
			return i;
		};
	}

	return -1;
}
