#include "stdafx.h"
#include "MeAcqTrial.h"


CMeAcqTrial::CMeAcqTrial()
: m_bMegSnsr2dPlaneDone(false)
, m_bEegElectrod2dPlaneDone(0)
, m_bVirtualTrial(false)
, m_nTrialType(TRIAL_TYPE_NONE)
, m_bHasDoneMtgCrW(0)
, m_bHasDoneMtgIr(0)
, m_nTrlListID(0)
, m_nCrntSeegProbe(0)

, m_nAcqInputPt(-1)
, m_nAcqPrcsPt(-1)
, m_nAcqDrawPt(-1)
, m_uAcqRepeat(0)

, m_nMontageType(MEMONTAGE_TYPE_NONE)
, m_pMontgAvrgChnlMeg(NULL)
, m_pMontgRefrChnlMeg(NULL)
, m_pMontagAvrgChnlEeg(NULL)
, m_pMontgRefrChnlEeg(NULL)
, m_nAcqState(ACQ_TRL_STATE_UNKNOWN)
, m_nRecordPt(0)

{
	this->m_nCurntChannel = 0;
	this->m_nTotalChannel = 0;
	this->m_ppMDChannelxj = NULL;


	m_pdBinPowerAll = NULL;

	this->m_bGoodTrial = true;

	this->m_nTrigValue = -1;
	this->m_nTrigName = "";
	this->m_nTrigPrePts = 0;

	this->m_nTrialID = 0;
	this->m_sFilePath.Empty();

	this->m_bAntiAliasLpFtMvAv = false;
	this->m_nResampleFactor = 1;

	this->m_pMtgUnit4CommonRefxj = NULL;
}


CMeAcqTrial::~CMeAcqTrial()
{

	if (m_pMontgAvrgChnlMeg) {
		delete m_pMontgAvrgChnlMeg;
		m_pMontgAvrgChnlMeg = NULL;
	}
	if (m_pMontgRefrChnlMeg) {
		delete m_pMontgRefrChnlMeg;
		m_pMontgRefrChnlMeg = NULL;
	}
	if (m_pMontagAvrgChnlEeg) {
		delete m_pMontagAvrgChnlEeg;
		m_pMontagAvrgChnlEeg = NULL;
	}
	if (m_pMontgRefrChnlEeg) {
		delete m_pMontgRefrChnlEeg;
		m_pMontgRefrChnlEeg = NULL;
	}

	int n = m_paSeegProbe.GetSize();
	for (int i = 0; i < n; i++) {
		CSeegProbexj* pSep = (CSeegProbexj*)m_paSeegProbe.GetAt(i);
		if (pSep) {
			delete pSep;
		}
	}
	m_paSeegProbe.RemoveAll();
	m_nCrntSeegProbe = -1;


	this->_cleanTrialChannels();

}


int CMeAcqTrial::backupAllChnlData()
{
	int n = 0;
	if (this->m_ppMDChannelxj) {
		for (int i = 0; i < m_nTotalChannel; i++) {
			if (this->m_ppMDChannelxj[i]) {
				this->m_ppMDChannelxj[i]->backup2RawData();
				n++;
			}
		}
	}

	return n;

}

int CMeAcqTrial::setChannelName(CString name, int nChannel, bool bRaw)
{
	if ((nChannel < 0) || (nChannel >= this->m_nTotalChannel)) {
		return false;
	}
	if (this->m_ppMDChannelxj[nChannel]) {
		return this->m_ppMDChannelxj[nChannel]->setChannelName(name, bRaw);
	}

	return false;
}

CString CMeAcqTrial::getChannelName(int iC)
{
	if (-1 == iC) {
		iC = this->m_nCurntChannel;
	}
	if ((iC < 0) || (iC >= this->m_nTotalChannel)) {
		return _T("Unknown");
	}
	if (!m_ppMDChannelxj) return _T("Unknown");
	if (!m_ppMDChannelxj[iC]) return _T("Unknown");
	CString s = this->m_ppMDChannelxj[iC]->getSensorTypeName();
	if (s.IsEmpty()) return _T("Unknown");
	return s;
}


double* CMeAcqTrial::getChannMEGData4Name(CString s)
{
	int nChannel = this->m_nTotalChannel;
	for (int c = 0; c < nChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		CString sSnsrName = m_ppMDChannelxj[c]->getSensorTypeName();
		//TRACE(_T("%s -> %s \n"), sSnsrName,sSensorName);
		//if(-1 != sSnsrName.Find(sSensorName)){//find it;
		if (-1 != sSnsrName.Find(s)) {//find it;
			return this->m_ppMDChannelxj[c]->m_pData;
		}
	}

	return NULL;
}
int CMeAcqTrial::getChannMEGDataS(double **ppfData, int nChann)
{
	*ppfData = NULL;

	if ((this->m_nTotalChannel < 0) || (!this->m_ppMDChannelxj)) {
		return false;
	}

	int nC;
	if (-1 == nChann) {
		nC = this->m_nCurntChannel;
	} else {
		if (nChann < 0) return false;
		if (nChann >= m_nTotalChannel) return false;
		nC = nChann;
	}

	*ppfData = this->m_ppMDChannelxj[nC]->m_pData;

	return true;
}



int CMeAcqTrial::setChannelPos(int nChnl, double fX, double fY, double fZ)
{
	if ((nChnl < 0) || (nChnl >= this->m_nTotalChannel)) {
		return false;
	}
	CMEGSensorxj* pSns = this->m_ppMDChannelxj[nChnl]->getMEGSensorxj();
	if (pSns) {
		pSns->setSnsPos(-1,0,fX, fY, fZ);// m_megCoilWork[0].setCoilPosition(fX, fY, fZ);//setWKSensorCoilPosition(0,fX,fY,fZ);
	} else {
		fX = fY = fZ = 0;
	}
	/*
	this->m_ppMDChannelxj[nChnl]->m_snsr.m_fPosAvrgx = fX;
	this->m_ppMDChannelxj[nChnl]->m_snsr.m_fPosAvrgy = fY;
	this->m_ppMDChannelxj[nChnl]->m_snsr.m_fPosAvrgz = fZ;
	*/
	return true;
}


int CMeAcqTrial::_cleanTrialChannels()
{
	if (this->m_ppMDChannelxj) {
		for (int i = 0; i < m_nTotalChannel; i++) {
			if (this->m_ppMDChannelxj[i]) {
				delete  this->m_ppMDChannelxj[i];
				this->m_ppMDChannelxj[i] = NULL;
			}
		}
		::free(this->m_ppMDChannelxj);
		this->m_ppMDChannelxj = NULL;
	}
	this->m_nTotalChannel = 0;
	this->m_nCurntChannel = 0;

	return true;
}


int CMeAcqTrial::initHM4Chnl()
{
	ASSERT(false);
	//check condition;
	/*
	if(m_nTotalChannel <= 0) return false;
	if(!m_ppMDChannelxj) return false;
	double fXmin=0, fXmax=0, fYmin=0, fYmax=0,fZmin=0,fZmax=0;
	for(int i=0; i < m_nTotalChannel; i++){
	if(m_ppMDChannelxj[i]){
	if(m_ppMDChannelxj[i]->m_fPos1x < fXmin) fXmin = m_ppMDChannelxj[i]->m_fPos1x;
	if(m_ppMDChannelxj[i]->m_fPos1x > fXmax) fXmax = m_ppMDChannelxj[i]->m_fPos1x;
	if(m_ppMDChannelxj[i]->m_fPos1y < fYmin) fYmin = m_ppMDChannelxj[i]->m_fPos1y;
	if(m_ppMDChannelxj[i]->m_fPos1y > fYmax) fYmax = m_ppMDChannelxj[i]->m_fPos1y;
	if(m_ppMDChannelxj[i]->m_fPos1z < fZmin) fZmin = m_ppMDChannelxj[i]->m_fPos1z;
	if(m_ppMDChannelxj[i]->m_fPos1z > fZmax) fZmax = m_ppMDChannelxj[i]->m_fPos1z;
	}
	}
	this->m_hms.fXc = (fXmax-fXmin)/2.0;
	this->m_hms.fYc = (fYmax-fYmin)/2.0;
	this->m_hms.fZc = (fZmax-fZmin)/2.0;
	double r = m_hms.fXc;
	if(r < m_hms.fYc) r = m_hms.fYc;
	if(r < m_hms.fZc) r = m_hms.fZc;
	this->m_hms.fRd = r;
	this->m_hms.fCnd = 1;
	*/
	return true;
}

int CMeAcqTrial::setSensorListID(int nI, int nID)
{
	if (nI < 0) return false;
	if (nI >= this->m_nTotalChannel) return false;
	if (!this->m_ppMDChannelxj[nI]) return false;
	this->m_ppMDChannelxj[nI]->m_nMegListID = nID;

	return true;
}



CMeAcgChannelxj* CMeAcqTrial::getChannel(int nC)
{

	if (m_nTotalChannel <= 0) return NULL;
	if (!m_ppMDChannelxj) return NULL;
	if (-1 == nC) {
		nC = this->m_nCurntChannel;
	}
	if (nC < 0) return NULL;
	if (nC >= this->m_nTotalChannel) return NULL;
	if (!this->m_ppMDChannelxj[nC]) return NULL;
	return this->m_ppMDChannelxj[nC];
}

int CMeAcqTrial::setCurntChannel2MegListID(int nID)
{
	if (m_nTotalChannel <= 0) return NULL;
	if (!m_ppMDChannelxj) return NULL;
	for (int i = 0; i < m_nTotalChannel; i++) {
		if (this->m_ppMDChannelxj[i]) {
			if (m_ppMDChannelxj[i]->isMEGChannel()) {
				if (nID == this->m_ppMDChannelxj[i]->m_nMegListID) {
					this->m_nCurntChannel = i;
					return m_nCurntChannel;
				}
			}

		}
	}

	return -1;
}

int CMeAcqTrial::setCurntChannel2EegListID(int nID)
{
	if (m_nTotalChannel <= 0) return NULL;
	if (!m_ppMDChannelxj) return NULL;
	for (int i = 0; i < m_nTotalChannel; i++) {
		if (this->m_ppMDChannelxj[i]) {
			//if (m_ppMDChannelxj[i]->isEEGChannel()){
			if (nID == this->m_ppMDChannelxj[i]->m_nEegListID) {	//can be non-EEG channels;
				this->m_nCurntChannel = i;
				return m_nCurntChannel;
			}
		}
	}
	//}

	return -1;
}



int CMeAcqTrial::getTotalChannel(void)
{
	if (!m_ppMDChannelxj) return 0;

	return m_nTotalChannel;
}

int CMeAcqTrial::getChannType(int nC)
{
	if (-1 == nC) {
		nC = this->m_nCurntChannel;
	}
	if (nC < 0) return -1;
	if (nC >= this->m_nTotalChannel) {
		//if(this->m_pVirtualChannelsxj){
		//	return this->m_pVirtualChannelsxj->getChannType(nC-m_nCurntChannel);
		//}
		return -1;
	}
	if (!this->m_ppMDChannelxj[nC]) return -1;

	return this->m_ppMDChannelxj[nC]->m_nChannelType;
}


int CMeAcqTrial::find1stTrig(const int nTrigValue, int &nTrigPrePts, int &nTrigPostPts)
{
	if (m_nTotalChannel <= 0) return false;
	if (!m_ppMDChannelxj) return false;

	for (int c = 0; c < m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		if (CHNL_TYPE_STIM != this->m_ppMDChannelxj[c]->m_nChannelType) continue;

		for (__int64 s = 0; s < this->m_ppMDChannelxj[c]->m_i64TotalSamples; s++) {
			if (nTrigValue == int(this->m_ppMDChannelxj[c]->m_pData[s])) {
				nTrigPrePts = s;
				nTrigPostPts = this->m_ppMDChannelxj[c]->m_i64TotalSamples - s;
				return true;
			}
		}
	}
	//TRACE(_T("Find trigger:%d 
	return false;
}

int CMeAcqTrial::find1stTrigHD(const int nTrigValue, int &nTrigPrePts, int &nTrigPostPts, long* plTrlData)
{
	//this call from huge data format;
	if (plTrlData == NULL) return false;
	if (m_nTotalChannel <= 0) return false;
	if (!m_ppMDChannelxj) return false;

	for (int c = 0; c < m_nTotalChannel; c++) {
		if (CHNL_TYPE_STIM != this->m_ppMDChannelxj[c]->m_nChannelType) continue;

		long* pData = plTrlData + c*m_ppMDChannelxj[c]->m_i64TotalSamples;
		for (__int64 s = 0; s < this->m_ppMDChannelxj[c]->m_i64TotalSamples; s++) {
			if (nTrigValue == int(pData[s])) {
				nTrigPrePts = s;
				nTrigPostPts = this->m_ppMDChannelxj[c]->m_i64TotalSamples - s;
				return true;
			}
		}
	}
	//TRACE(_T("Find trigger:%d 
	return false;
}

int CMeAcqTrial::setChannelSizeData(DWORD dwSample, double* pfData, int nChann)
{
	//****
	if ((!this->m_ppMDChannelxj) || (this->m_nTotalChannel <= 0)) {
		return false;
	}
	int nC;
	if (-1 == nChann) {
		nC = this->m_nCurntChannel;
	} else {
		if (nChann < 0) return false;
		if (nChann >= m_nTotalChannel) return false;
		nC = nChann;
	}

	this->m_ppMDChannelxj[nC]->setSizeData(dwSample, pfData);

	return true;
}

int CMeAcqTrial::getCurntChnlIndx(void)
{
	//****
	if ((!this->m_ppMDChannelxj) || (this->m_nTotalChannel <= 0)) {
		return -1;
	}

	if (this->m_nCurntChannel < 0) {
		this->m_nCurntChannel = 0;
	}
	if (this->m_nCurntChannel >= this->m_nTotalChannel) {
		this->m_nCurntChannel = this->m_nTotalChannel - 1;
	}
	return this->m_nCurntChannel;

	//return true;
}
int CMeAcqTrial::setCurrentChannel(int nChannel)
{
	//****
	if ((!this->m_ppMDChannelxj) || (this->m_nTotalChannel <= 0)) {
		return false;
	}

	if (nChannel < 0) return false;
	if (nChannel < m_nTotalChannel) {
		this->m_nCurntChannel = nChannel;
		return true;
	}


	return false;

}

//int CMeAcqTrial::getDataPointMax(void)
//{
//	if(this->m_ppMDChannelxj[0]){
//		return this->m_ppMDChannelxj[0]->m_i64TotalSamples;
//	}
//	return -1;
//}


int CMeAcqTrial::isGoodTrial(void)
{
	return this->m_bGoodTrial;
}

int CMeAcqTrial::setTrialGood(bool bGood)
{
	return this->m_bGoodTrial = bGood;
}

int CMeAcqTrial::isSameTrig(const int nTrigValue)
{
	if (m_nTotalChannel <= 0) return false;
	if (!m_ppMDChannelxj) return false;

	for (int c = 0; c < m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		if (CHNL_TYPE_STIM != this->m_ppMDChannelxj[c]->m_nChannelType) continue;

		for (__int64 s = 0; s < this->m_ppMDChannelxj[c]->m_i64TotalSamples; s++) {
			if (nTrigValue == int(this->m_ppMDChannelxj[c]->m_pData[s])) {
				return true;
			}
		}
	}
	//TRACE(_T("Find trigger:%d 
	return false;
}

CMeAcgChannelxj** CMeAcqTrial::getAllChannelPt(void)
{
	return this->m_ppMDChannelxj;
}

int CMeAcqTrial::setCurrentChannel2Name(CString sChnlName)
{
	int nChannel = this->m_nTotalChannel;
	for (int c = 0; c < nChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		CString sSnsrName = m_ppMDChannelxj[c]->m_sNameShow;//m_snsr.getSensorName();
		//TRACE(_T("%s -> %s \n"), sSnsrName,sSensorName);
		//if(-1 != sSnsrName.Find(sSensorName)){//find it;
		if (-1 != sSnsrName.Find(sChnlName)) {//find it;
			this->m_nCurntChannel = c;
			return  c;//this->m_ppMDChannelxj[c];//->m_snsr.getGradOrderNo();
		}
	}

	return -1;
}


CHeadLocalizationxj* CMeAcqTrial::getTrialHeadLocat(void)
{
	return &this->m_HLtrial;
}

int CMeAcqTrial::isVirtualTrial(void)
{
	return this->m_bVirtualTrial;
}



int CMeAcqTrial::_addChnl(CMeAcgChannelxj* pChnl, int nId)
{
	int nTotalNew = m_nTotalChannel + 1;
	if (nTotalNew < 1) return false;
	if (-1 == nId) {
		nId = m_nTotalChannel;
	}
	if (nId < 0) nId = 0;
	if (nId > m_nTotalChannel) nId = m_nTotalChannel;

	CMeAcgChannelxj** pNC = (CMeAcgChannelxj **)::malloc(nTotalNew*sizeof(CMeAcgChannelxj *));
	if (!pNC) {
		return false;
	}

	int k = 0;
	for (int i = 0; i < nTotalNew; i++) {
		if (nId == k) {
			pNC[i] = pChnl;
		} else {
			pNC[i] = m_ppMDChannelxj[k];
			k++;
		}
	}

	if (this->m_ppMDChannelxj) {
		this->_cleanTrialChannels();
	}
	//Keep;
	this->m_ppMDChannelxj = pNC;
	this->m_nTotalChannel = nTotalNew;
	this->m_nCurntChannel = nId;


	return true;
}


int CMeAcqTrial::_deleteChnl(int nId)
{
	if (-1 == nId) {
		nId = m_nTotalChannel-1;
	}
	if (nId >= m_nTotalChannel) nId = m_nTotalChannel-1;
	if (nId < 0) nId = 0;

	int nTotalNew = m_nTotalChannel -1;
	if (nTotalNew < 1) {
		if (this->m_ppMDChannelxj) {
			if (m_ppMDChannelxj[nId]) {
				delete m_ppMDChannelxj[nId];
				m_ppMDChannelxj[nId] = NULL;
			}
			this->_cleanTrialChannels();
		}
		return true;
	}


	CMeAcgChannelxj** pNC = (CMeAcgChannelxj **)::malloc(nTotalNew*sizeof(CMeAcgChannelxj *));
	if (!pNC) {
		return false;
	}

	int k = 0;
	for (int i = 0; i < m_nTotalChannel; i++) {
		if (nId == k) {
			if (m_ppMDChannelxj[nId]) {
				delete m_ppMDChannelxj[nId];
				m_ppMDChannelxj[nId] = NULL;
			}
		} else {
			pNC[k] = m_ppMDChannelxj[i];
			k++;
		}
	}


	//Keep;
	this->m_ppMDChannelxj = pNC;
	this->m_nTotalChannel = nTotalNew;
	if (m_nCurntChannel >= nTotalNew) m_nCurntChannel = nTotalNew - 1;
	if (m_nCurntChannel < 0) m_nCurntChannel = 0;


	return true;
}


int CMeAcqTrial::reset4Acq()
{
	m_nAcqInputPt = 0;
 	m_nAcqPrcsPt = 0;
	m_nAcqDrawPt = 0;
	m_uAcqRepeat = 0;

	m_nRecordPt = 0;

	return true;
}
