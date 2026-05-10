#include "stdafx.h"
#include "MeAcqTrialxj.h"


CMeAcqTrialxj::CMeAcqTrialxj()
{

}


CMeAcqTrialxj::~CMeAcqTrialxj()
{
}

int CMeAcqTrialxj::allocateChannels(int nTotalChannel)
{
	if (this->m_ppMDChannelxj) {
		this->_cleanTrialChannels();
	}
	if (nTotalChannel <= 0) return false;

	CMeAcgChannelxj** pNC = (CMeAcgChannelxj **)::malloc(nTotalChannel*sizeof(CMeAcgChannelxj *));
	if (!pNC) {
		return false;
	}
	for (int i = 0; i < nTotalChannel; i++) {
		pNC[i] = new CMeAcgChannelxj();
		if (!pNC[i]) {
			::AfxMessageBox(_T("Not enough memory?"));
			for (int ii = 0; ii < i; ii++) {//clean;
				delete pNC[ii];
			}
			return false;
		}
	}

	//Keep;
	this->m_ppMDChannelxj = pNC;
	this->m_nTotalChannel = nTotalChannel;
	this->m_nCurntChannel = 0;


	return true;
}
int CMeAcqTrialxj::copyTrialInfo(const CMeAcqTrialxj* trl)
{
	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if ((this->m_ppMDChannelxj[c]) && (trl->m_ppMDChannelxj[c])) {
			this->m_ppMDChannelxj[c]->copyChannelInfo(trl->m_ppMDChannelxj[c]);
		}
	}

	return true;
}

int CMeAcqTrialxj::copyRawData(bool bMEG, bool bEEG, bool bVc, bool bOthers)
{
	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		if (bMEG) {
			if (this->m_ppMDChannelxj[c]->isMEGChannel()) {
				this->m_ppMDChannelxj[c]->reverseRawData();
				continue;
			}
		}
		if (bEEG) {
			if (this->m_ppMDChannelxj[c]->isEEGChannel()) {
				this->m_ppMDChannelxj[c]->reverseRawData();
				continue;
			}
		}
		if (bVc) {
			//if(this->m_ppMDChannelxj[c]->isVirtualChannel_obsolete()){
			//	this->m_ppMDChannelxj[c]->reverseRawData();
			//	continue;
			//}
		}
		if (bOthers) {
			this->m_ppMDChannelxj[c]->reverseRawData();
			continue;
		}
	}


	return true;
}



int CMeAcqTrialxj::setEEG_electrodes(CEEGelectrodexj* pEEx)
{
	//we suppose to have the EEG electrodes
	if (!m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 0) return false;
	if (!pEEx) return false;
	for (int pc = 0; pc < this->m_nTotalChannel; pc++) {//find the reference physical channel;
		if (!m_ppMDChannelxj[pc]->isEEGChannel()) continue;
		if (!m_ppMDChannelxj[pc]->m_Geom.pEetd) continue;
		CEEGelectrodexj* pEetd = (CEEGelectrodexj*)m_ppMDChannelxj[pc]->m_Geom.pEetd;
		if (!pEetd) continue;

		if (0 == m_ppMDChannelxj[pc]->m_sNameRaw.Compare(pEEx->m_sHardwareName)) {
			(*pEetd) = (*pEEx);
			break;//goback to 
		}
	}


	return true;
}

int CMeAcqTrialxj::setEEG_electrodesPositionPohemus(int nPin, double fX, double fY, double fZ)
{
	//we suppose to have the EEG electrodes
	if (!m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 0) return false;
	//if(!pEEx) return false;
	for (int pc = 0; pc < this->m_nTotalChannel; pc++) {//find the reference physical channel;
		if (!m_ppMDChannelxj[pc]->isEEGChannel()) continue;
		if (!m_ppMDChannelxj[pc]->m_Geom.pEetd) continue;
		CEEGelectrodexj* pEetd = (CEEGelectrodexj*)m_ppMDChannelxj[pc]->m_Geom.pEetd;
		if (!pEetd) continue;

		if (pEetd->m_nPin == nPin) {
			pEetd->m_dPos4[0] = fX;
			pEetd->m_dPos4[1] = fY;
			pEetd->m_dPos4[2] = fZ;
			break;//goback to 
		}
	}

	return true;
}

int CMeAcqTrialxj::setEEG_electrodesPositionMe(CPtrArray* pE)
{
	//we suppose to have the EEG electrodes
	if (!m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 0) return false;
	//if(!pEEx) return false;
	for (int pc = 0; pc < this->m_nTotalChannel; pc++) {//find the reference physical channel;
		if (!m_ppMDChannelxj[pc]->isEEGChannel()) continue;
		if (!m_ppMDChannelxj[pc]->m_Geom.pEetd) continue;
		CEEGelectrodexj* pEetd = (CEEGelectrodexj*)m_ppMDChannelxj[pc]->m_Geom.pEetd;
		if (!pEetd) continue;


		if (pEetd) {
			pEetd->findPosReadPea(pE);
		}
	}

	return true;
}


int CMeAcqTrialxj::setChnlWaveData(const int nChannel, const __int64 uSample, double* pFData)
{
	if ((this->m_nTotalChannel != nChannel)) {
		if (this->m_ppMDChannelxj) {
			this->_cleanTrialChannels();
		}
	}
	if (nChannel <= 0) return false;

	if (NULL == this->m_ppMDChannelxj) {
		allocateChannels(nChannel);
	}
	//set data to each channel;
	if (uSample <= 0) return false;
	if (!pFData) return false;

	double *pTmp = pFData;
	for (int c = 0; c < nChannel; c++) {
		this->m_ppMDChannelxj[c]->addData(uSample, pTmp);
		pTmp += uSample;
	}

	return true;
}
