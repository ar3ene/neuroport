#include "stdafx.h"
#include "MeAcqData.h"

UINT acqSaveRecordTrl(LPVOID pParam)
{
	//
	CMeAcqData *pMad = (CMeAcqData *)pParam;
	ASSERT(pMad);

	int nTrlPath = pMad->m_saTrlFilePaths.GetSize();
	//1. try to save the completed file;
	int nTrlSave = pMad->m_nTrlRecordSave = pMad->m_nCurntTrial - 1;
	ASSERT(nTrlPath >= nTrlSave);
	if (nTrlSave >= 0) {
		pMad->m_ppTrialRecord[nTrlSave]->m_nAcqState = ACQ_TRL_STATE_COMPLETE;//set acq status;
		CMeAcqTrialxj* pSafeTmp = pMad->m_ppTrialRecord[nTrlSave];
		pMad->m_ppTrialRecord[nTrlSave] = NULL;
		CString sPath = pMad->m_saTrlFilePaths.GetAt(nTrlSave), sDir;
		if (pSafeTmp->saveTrialData4Acq(sPath, sDir)) {
			pMad->m_saTrlFilePaths.SetAtGrow(nTrlSave, pSafeTmp->m_sFilePath);//it may be changed;
		} else {
			::AfxMessageBox(_T("Save trial data error!"));
		}
		delete pSafeTmp;
 	}

	//2. try to open the new trial for record
	int nTrlOpen = pMad->m_nTrlRecordReady = pMad->m_nCurntTrial + 1;
	if (nTrlOpen < pMad->m_nTotalTrial) {
		CMeAcqTrialxj* pSafeTmp = NULL;  //using local temp to avoid being called externally;
		if (!pMad->m_ppTrialRecord[nTrlOpen]) {
			pSafeTmp = new CMeAcqTrialxj();
			if (!pSafeTmp) {
				return NULL;
			}

			CString sPath = pMad->m_saTrlFilePaths.GetAt(nTrlOpen);
			if (pSafeTmp->openTrialData4Acq(sPath)) {//it will call this->m_ppTrialRecord[nTrial]->_bksetFile2TrlChnl();
				pMad->m_ppTrialRecord[nTrlOpen] = pSafeTmp;
			} else {
				::AfxMessageBox(_T("Open trial data failed "));
				return NULL;
			}
		} 
		
		//sanity check;
		ASSERT(pSafeTmp->getTotalChannel() > 0);
		ASSERT(pSafeTmp->getTotalSample() > 0);
 
		pMad->m_ppTrialRecord[nTrlOpen]->m_nAcqState = ACQ_TRL_STATE_READY;//set acq status;
	}

	pMad->m_pThread4SaveTrl = NULL;

	AfxEndThread(0);

	return 0;
}



CMeAcqData::CMeAcqData()
	: m_bShowEegElectrodecOLOR(true)
	, m_bShowMEGSensor(true)
	, m_bShowSensorColor(true)
	, m_bShowSensor2DOverlay(true)
	, m_nSensorSize2D(4)
	, m_bAutofitSensorColor(true)
	, m_fSensorSize3D(4)
	, m_bShowSnsrOrnt(false)
	, m_fSnsrOrntLength(1)
	, m_fSnsrOrntSize(1)
	, m_bShowEegElectrodeOverlay(true)
	, m_dShowTimeScaleX(1.0)
	, m_nFilterTime(0)
	, m_nID4MultiTrlResult(0)
	, m_bDataModify4Redraw(true)
	, m_bDoSelectRemove(0)
	, m_bSelectRemove2PrePts(TRUE)
	, m_nShowMarkLineType(MK_LINE_TYPE_USERMK)
	, m_nSyncMarkLineView(true)
	, m_nSyncViewOffset2PtB(10)
	, m_nDiscontinue(0)
	, m_bShowSeegProble(TRUE)
	, m_bShowSeegProbleColor(TRUE)
	, m_bMkLineInvertHighligh(FALSE)
	, m_bShowSeegContact2Doverlapp(FALSE)
	, m_bShowSeegProbe2DOverlap(FALSE)
	, m_nTrlRecordReady(0)
	, m_nTrlRecordSave(0)
	, m_pThread4SaveTrl(NULL)
	, m_nAcqDataStage(ADSTAGE_UNKNOW)
	, m_nRecordMode(0)
{
	this->m_pDoc = NULL;

	this->m_nTotalTrial = 0;
	this->m_nCurntTrial = -1;
	this->m_nTrialRecord = 0;
	this->m_nTrialVirtual = 0;

	this->m_pTrialAcq = NULL;
	this->m_ppTrialRecord = NULL;

	this->m_nDataType = DATA_TYPE_MEG;

	this->m_f3DCntMapMegAbsLow = 0;  //must > 0;
	this->m_f3DCntMapMegAbsHigh = 100; //Must > 0;
	this->m_n3DCntMapColorScl = 512; //Must > 0;

	this->m_f3DCntMapEegAbsLow = 0;  //must > 0;
	this->m_f3DCntMapEegAbsHigh = 100; //Must > 0;
	this->m_bShowEegElectrode = true;
	this->m_fElectrodeSize3D = 3;
	this->m_nElectrodeSize2D = 2;

	this->m_fContMapEegRatioN = -1.0;//positive;
	this->m_fContMapEegRatioP = 1.0;//Negative;
	this->m_fCntMapEegThresholdP = 1.0; //must > 0;
	this->m_fCntMapEegThresholdN = -1.0; //Must < 0;

	this->m_fShowZoomMegSnsr = 0.005;
	this->m_fShowZoomMegRefs = 0.001;
	this->m_fShowZoomEegSnsr = 0.001;
	this->m_fShowZoomEegRef = 0.001;
	this->m_fShowZoomOther = 0.001;
	this->m_fShowZoomTrig = 180;

	this->m_fShowZoomAcclm = 0.001;
	this->m_fShowZoomAnalog = 0.001;

	//this->m_fShowZoomVcMeg = 0.005;
	//this->m_fShowZoomVcEeg = 0.005;
	//this->m_fShowZoomVcSrc = 0.005;


	this->m_dROIdewar[0] = -90;
	this->m_dROIdewar[1] = 90;
	this->m_dROIdewar[2] = 20;
	this->m_dROIdewar[3] = 120;
	this->m_dROIdewar[4] = -100;
	this->m_dROIdewar[5] = 100;
	this->m_dROIdewar[6] = m_dROIdewar[1] - m_dROIdewar[0];
	this->m_dROIdewar[7] = m_dROIdewar[3] - m_dROIdewar[2];
	this->m_dROIdewar[8] = m_dROIdewar[5] - m_dROIdewar[4];
	this->m_bShowROIDewar = false;
	this->m_clROIDewar2D = 0x0000FF00;            //green;   RGB(0,255,0)
	this->m_clROIDewar3D = 0xFF00FF00;            //green;
	this->m_uROIdewarShape = MDEWAR_ROISHAPE_RECT;//;




	this->m_pnGoodChnl4AllTrials = NULL;
	this->m_pnShowChnl4AllTrials = NULL;
	this->m_pnSelectChnl4AllTrials = NULL;
	this->m_nTotalChnlParam = 0;

	this->m_bUsingDataTmp = false;

	this->m_nSpctmFiltDcoffTime = 0;

	this->m_nSelectPtB = 1;
	this->m_nSelectPtE = 1;

	this->m_bShowSnsCohConnect = true;
	this->m_bShowSnsCohConnectColor = true;
	this->m_dSnsCohConnectSize = 2.0;
}


CMeAcqData::~CMeAcqData()
{
	this->_cleanTrialAcq();
	this->_cleanTrialRecord();
	this->_cleanChnlParam();

}


CMeAcqTrialxj* CMeAcqData::getTrialRecordOpened(int nI)
{
	if ((!this->m_ppTrialRecord) || (this->m_nTotalTrial <= 0)) return NULL;

	//check trial;
	if (-1 == nI) {
		nI = this->m_nCurntTrial;
	}

	if (nI < 0) return NULL;
	if (nI >= this->m_nTotalTrial) return NULL;


	return this->m_ppTrialRecord[nI];

}


CMeAcqTrialxj* CMeAcqData::getTrialRecord(int nID)
{
	if (this->openTrialRecord(nID)) {
		return this->m_ppTrialRecord[this->m_nCurntTrial];
	} else {
		return NULL;
	}
}

int CMeAcqData::openTrialRecord(int nTrial)
{
	//check parameters;
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if (nTrial >= m_nTotalTrial) return false;
	if (nTrial < 0) return false;
	if (this->m_nTotalTrial <= 0) return false;
	if (!this->m_ppTrialRecord) {
		return false;
	}
	//if it is already opened, just return it; 
	if (nTrial == this->m_nCurntTrial) {
		if (this->m_ppTrialRecord[nTrial]) {
			//this->m_ppTrialRecord[nTrial]->_bksetFile2TrlChnl();
			return true;
		}
	}
	//check file path;
	int nTF = this->m_saTrlFilePaths.GetSize();
	if (m_nTotalTrial != nTF) {
		::AfxMessageBox(_T("File path and trial error!"));
		return false;
	}

	//save all and clean resource for the new open;;
	this->saveAllTrials();
	//try to open the requested trial;
	CString sPath = m_saTrlFilePaths.GetAt(nTrial);
	CMeAcqTrialxj* pSafeTmp = NULL;  //using local temp to avoid being called externally;
	if (!this->m_ppTrialRecord[nTrial]) {
		pSafeTmp = new CMeAcqTrialxj();
		if (!pSafeTmp) {
			return false;
		}
	}
	if (pSafeTmp->openTrialAcq(sPath, m_sRecordFold)) {//it will call this->m_ppTrialRecord[nTrial]->_bksetFile2TrlChnl();
		this->m_saTrlFilePaths.SetAt(nTrial, pSafeTmp->m_sFilePath);//may be changed;
		m_ppTrialRecord[nTrial] = pSafeTmp;
		this->m_nCurntTrial = nTrial;

		//check resample;
		CMeAcgChannelxj** ppChn = pSafeTmp->m_ppMDChannelxj;
		if (!ppChn)  return false;
		int nChannel = pSafeTmp->m_nTotalChannel;
		__int64 nSample = ppChn[0]->getTotalSample();
		//check if the resample is right 
		if (pSafeTmp->m_nResampleFactor != this->m_MEGRecordInfoxj.m_nResampleFactor) {//the trial and the recording does not match;	 using the trial;
			if (nSample != this->m_MEGRecordInfoxj.m_nSamples) {
				CString s;
				s.Format(_T("Sample has been changed: %I64d->%I64d, Please re-sample and check the data"), m_MEGRecordInfoxj.m_nSamples, nSample);
				::AfxMessageBox(s);// _T("Sampling rate has been changed, please re-sample and check the data!"));
			}
		}
		return true;
	} else {
		::AfxMessageBox(_T("Open trial data failed "));
		return false;
	}
}

int CMeAcqData::saveAllTrials(void)
{
	//check parameters;
	if (this->m_nTotalTrial <= 0) return false;
	//check file path;
	int nTF = this->m_saTrlFilePaths.GetSize();
	if (m_nTotalTrial != nTF) {
		::AfxMessageBox(_T("File path and trial error!"));
		return false;
	}
	if (!this->m_ppTrialRecord) return false;

	//save, close and clean all open files;
	for (int i = 0; i < m_nTotalTrial; i++) {
		if (this->m_ppTrialRecord[i]) {
			CMeAcqTrialxj* pSafeTmp = this->m_ppTrialRecord[i];  //using local temp to avoid being called externally;
			this->m_ppTrialRecord[i] = NULL;
			CString sPath = this->m_saTrlFilePaths.GetAt(i), sDir;
			if (pSafeTmp->saveTrialData4Acq(sPath, sDir)){//, this->m_pDoc, this->m_sRecordFold, false)) {
				this->m_saTrlFilePaths.SetAt(i, pSafeTmp->m_sFilePath);//it may be changed;
			} else {
				::AfxMessageBox(_T("Save trial data error!"));
				break;
			}
			delete pSafeTmp;
		}
	}

	return true;



}

__int64 CMeAcqData::getTrgRecordSmp(CMeAcqTrialxj* pTrl, __int64 nDp)
{
 
	if (!pTrl) return -1;
	if (pTrl->m_acqTrg4Rcd.bFindTrg) return 0;

	//check pre-trigger points (background)
	__int64 nPreTrgPts = 0;
	if (m_MEGRecordInfoxj.m_nPreTrigPts >= 0) {
		if (pTrl->m_acqTrg4Rcd.nTrgPt2Data < m_MEGRecordInfoxj.m_nPreTrigPts) {
			if (pTrl->m_uAcqRepeat == 0) {//not qualitifed
				pTrl->m_acqTrg4Rcd.bFindTrg = false;
				return 0;
			} else {
				nPreTrgPts = m_MEGRecordInfoxj.m_nPreTrigPts;// pTrl->m_acqTrg4Rcd.nTrgPt2Data +
			}
		} else {
			nPreTrgPts = m_MEGRecordInfoxj.m_nPreTrigPts;// pTrl->m_acqTrg4Rcd.nTrgPt2Data +
		}
 	}
	__int64 nPstTrgPts = 0;
	if (nDp >= pTrl->m_acqTrg4Rcd.nTrgPt2Data) {
		nPstTrgPts = nDp - pTrl->m_acqTrg4Rcd.nTrgPt2Data;
	} else {//turn around?
		__int64 nBeforeTurn = m_MEGRecordInfoxj.m_nSamples - pTrl->m_acqTrg4Rcd.nTrgPt2Data;
		__int64 nAfterTurn = nDp;
		nPstTrgPts = nBeforeTurn + nAfterTurn;
	}

	return (nPreTrgPts + nPstTrgPts);

	/*
	__int64	m_nSamples;
	__int64	m_nPreTrigPts;
	*/
}


int CMeAcqData::applyMEGSnsrGainDirTrial(int nTrial, bool bOnce)
{
	if (!this->m_ppTrialRecord) return false;
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if (nTrial < 0) return false;
	if (nTrial >= this->m_nTotalTrial) return false;

	if (!this->openTrialRecord(nTrial)) return false;

	if (this->m_ppTrialRecord[nTrial]) {
		this->m_ppTrialRecord[nTrial]->applyMEGSnsrGainDir2Chnls(bOnce);
	}

	return true;
}

int CMeAcqData::_cleanTrialRecord()
{
	if (this->m_nTotalTrial > 0) {
		if (this->m_ppTrialRecord) {
			for (int i = 0; i < this->m_nTotalTrial; i++) {
				if (this->m_ppTrialRecord[i]) {
					delete this->m_ppTrialRecord[i];
					this->m_ppTrialRecord[i] = NULL;
				}
			}
			//Clean pointers;
			::free(this->m_ppTrialRecord);
			this->m_ppTrialRecord = NULL;
		}
	}
	//this->m_nTotalTrialAllocated = 0;
	this->m_nTotalTrial = 0;
	this->m_nCurntTrial = -1;

	return true;
}

int CMeAcqData::_cleanTrialAcq()
{
	if (m_pTrialAcq) {
		delete m_pTrialAcq;
		m_pTrialAcq = NULL;
	}

	return true;
}
int CMeAcqData::setDataL2F(int nTrial, int nChannel, __int64 dwSample, long *pData)
{
	//check condition;
	this->_cleanTrialRecord();

	CMeAcqTrialxj** ppMD = (CMeAcqTrialxj**)::malloc(nTrial * sizeof(CMeAcqTrialxj*));
	if (!ppMD) {
		::AfxMessageBox(_T("Not enough memory?!"));
		return S_FALSE;
	}

	for (int i = 0; i < nTrial; i++) {
		ppMD[i] = NULL;
	}

	//init;
	long *pTmp = pData;

	for (int t = 0; t < nTrial; t++) {

		ppMD[t] = new CMeAcqTrialxj();
		if (!ppMD[t]) {
			::AfxMessageBox(_T("Not enough memory?"));
			break;
		}
		if (!ppMD[t]->allocateChannels(nChannel)) {
			::AfxMessageBox(_T("Not enough memory?"));
			break;
		}

		for (int c = 0; c < nChannel; c++) {
			ppMD[t]->m_ppMDChannelxj[c]->addDataL(dwSample, pTmp);
			pTmp += dwSample;
		}
	}

	//keep data;
	this->m_ppTrialRecord = ppMD;
	this->m_nTotalTrial = nTrial;
	this->m_nCurntTrial = 0;
	return true;
	/***********indicator;/
	CProgressxj pg;
	pg.showProgress(_T("Transfering data..."));
	pg.setRange(0,nTrial); in most of cases it is one trial, then useless;
	*/
	///
	//pg.setPosition(t);
	//
	//this->m_nChannel = nChannel;
	//this->m_n64TotalPtTmDmn = dwSample;

}

int CMeAcqData::getDataB(int *pnTrial, int *pnChannel, __int64 *pdwSample, double **ppData)
{
	if (!this->m_ppTrialRecord) return false;
	if (!this->m_ppTrialRecord[this->m_nCurntTrial]) return false;
	*pnTrial = this->m_nTotalTrial;
	*pnChannel = this->m_ppTrialRecord[this->m_nCurntTrial]->m_nTotalChannel;
	CMeAcgChannelxj* pChnl = this->m_ppTrialRecord[this->m_nCurntTrial]->getChannel();
	*pdwSample = pChnl->m_i64TotalSamples;//m_n64TotalPtTmDmn;
	*ppData = this->m_ppTrialRecord[this->m_nCurntTrial]->m_ppMDChannelxj[0]->m_pData;

	return true;
}

int CMeAcqData::getTotalTrial()
{
	return this->m_nTotalTrial;
}

int CMeAcqData::getCurntTrialChannelSample(int *pnChannel, __int64 *pdwSample)
{
	*pnChannel = 0;
	*pdwSample = 0;
	if (!this->m_ppTrialRecord) return false;
	if (this->m_nTotalTrial <= 0) return false;
	if (!this->m_ppTrialRecord[this->m_nCurntTrial]) return false;


	*pnChannel = this->m_ppTrialRecord[this->m_nCurntTrial]->getTotalChannel();//m_nTotalChannel;
	int uCC = this->m_ppTrialRecord[this->m_nCurntTrial]->getCurntChnlIndx();
	*pdwSample = this->m_ppTrialRecord[this->m_nCurntTrial]->getTotalSample();//m_ppMDChannelxj[uCC ]->m_i64TotalSamples;//;his->m_n64TotalPtTmDmn;

	return this->m_nTotalTrial;
}

int CMeAcqData::getCurntTrialCSD(int *pnChannel, __int64 *pnSample, CMeAcqTrialxj **ppMDTrial)
{

	if (pnSample) {
		*pnSample = this->getTotalSample();
	}
	if (pnChannel) {
		*pnChannel = this->getTotalChannel();
	}
	if (ppMDTrial) {
		*ppMDTrial = this->getTrialRecord(-1);
	}
	return this->m_nCurntTrial;

	//this->m_ppTrialRecord[this->m_nCurntTrial]; 
	//CMeAcgChannelxj* pChl=  this->m_ppTrialRecord[this->m_nCurntTrial]->getChannel();//(iC);
	//if(!pChl){
	//	return false;
	//} 
}

BOOL CMeAcqData::hasData2Draw()
{
	if (this->m_nTotalTrial <= 0) return false;
	if (this->m_nCurntTrial < 0) return false;
	if (NULL == this->m_ppTrialRecord[this->m_nCurntTrial]) return false;
	CMeAcgChannelxj* pChl = this->m_ppTrialRecord[this->m_nCurntTrial]->getChannel();
	if (!pChl) return false;
	if (pChl->getTotalSample() <= 0) return false;
	//if(this->m_n64TotalPtTmDmn <= 0) return false;

	return true;
}
//
//int CMeAcqData::setCurrentTrial(int nCurnt)
//{
//	return this->openTrialRecord(nCurnt);
//}

int CMeAcqData::getCurrentTrialIndx() const
{
	return this->m_nCurntTrial;
}

int CMeAcqData::setChannelName(CString name, int nChannel, int nTrial, bool bRaw)
{
	if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
		return false;
	}

	if (-1 == nTrial) {
		for (int i = 0; i < this->m_nTotalTrial; i++) {
			this->m_ppTrialRecord[i]->setChannelName(name, nChannel, bRaw);
		}
	} else {
		this->m_ppTrialRecord[nTrial]->setChannelName(name, nChannel, bRaw);
	}


	return true;
}

int CMeAcqData::getTotalChannel(int t)
{
	//check condition;
	CMeAcqTrialxj* pCrnt = this->getTrialRecord(t);
	if (pCrnt) {
		return pCrnt->getTotalChannel();//m_nTotalChannel;
	}
	return 0;
	//if(this->m_nTotalTrial <= 0) return -1;
	//if(-1 == t){
	//}else{
	//	if(t >= this->m_nTotalTrial) t = this->m_nTotalTrial-1;
	//	if(t < 0) t = 0;
	//	if(this->m_ppTrialRecord[t]){
	//		return this->m_ppTrialRecord[t]->getTotalChannel();
	//	}else{
	//		return 0;
	//	}
	//}
}

CString CMeAcqData::getCurrentTrialChannelName(int iC)
{
	if (this->m_nTotalTrial <= 0) return _T("No Data");//no data;
	return this->m_ppTrialRecord[this->m_nCurntTrial]->getChannelName(iC);
}

__int64 CMeAcqData::getTotalSample()
{
	//by default, all trial, all channel has the sample sample size;
	if ((!this->m_ppTrialRecord) || (this->m_nTotalTrial <= 0)) return 0;
	//check condition;
	CMeAcqTrialxj* pCrnt = this->getTrialRecord();
	if (pCrnt) {
		CMeAcgChannelxj* pChl = pCrnt->getChannel();//(iC);
		if (pChl) {
			return pChl->getTotalSample();
		}
	}

	return 0;
}

double* CMeAcqData::getCurntTrialCurntChannDataWave()
{
	if ((!this->m_ppTrialRecord) || (this->m_nTotalTrial <= 0)) return NULL;
	int ctcc = this->m_ppTrialRecord[this->m_nCurntTrial]->m_nCurntChannel;
	return this->m_ppTrialRecord[this->m_nCurntTrial]->m_ppMDChannelxj[ctcc]->m_pData;
}

double* CMeAcqData::getChannMEGData(int nChann, int nTrial)
{
	if ((!this->m_ppTrialRecord) || (this->m_nTotalTrial <= 0)) return NULL;

	//check trial;
	//int nT;
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	} else {
		if (nTrial < 0) return NULL;
		if (nTrial >= this->m_nTotalTrial) return NULL;
	}

	return this->m_ppTrialRecord[nTrial]->getChannMEGData(nChann);

}

int CMeAcqData::getChannMEGDataS(__int64 *pnSize, double **ppfData, int nTrial, int nChann)
{
	*ppfData = NULL;
	*pnSize = 0;

	if ((!this->m_ppTrialRecord) || (this->m_nTotalTrial <= 0)) return NULL;

	//check channel;
	int nT;
	if (-1 == nTrial) {
		nT = this->m_nCurntTrial;
	} else {
		if (nTrial < 0) return false;
		if (nTrial >= this->m_nTotalTrial) return false;
	}
	CMeAcgChannelxj* pChl = this->m_ppTrialRecord[nT]->getChannel();//getChannelName(nChann);//
	if (!pChl) {
		return false;
	}
	*pnSize = pChl->getTotalSample();//this->m_n64TotalPtTmDmn;
	return this->m_ppTrialRecord[nT]->getChannMEGDataS(ppfData, nChann);

}

int CMeAcqData::acqInitDataTrlChnlGeom4Monit(int nTrial, __int64 nSample, CNeuromoreArray<CAcqChnlGeomxj*>* pAryChnlGeom, int setSns(CMeAcqTrialxj* pMDTrial))
{
	//check condition;
	ASSERT(nTrial >= 1);
	ASSERT(nSample >= 1);
	ASSERT(pAryChnlGeom);
	int nChannel = pAryChnlGeom->Size();// GetSize();
	ASSERT(nChannel >= 1);

	this->_cleanTrialAcq();

	CMeAcqTrialxj* pMD = new CMeAcqTrialxj();//
	if (!pMD) {
		::AfxMessageBox(_T("Not enough memory?!"));
		return false;
	}
 
	//init;
	CMeColor uc;
	if (!pMD->allocateChannels(nChannel)) {
		::AfxMessageBox(_T("Not enough memory?"));
		return false;
	}

	for (int c = 0; c < nChannel; c++) {
		//setup channel  hardware;
		CAcqChnlGeomxj* pChnlGeom = pAryChnlGeom->GetItem(c);// (CAcqChnlGeomxj*)pAryChnlGeom->GetAt(c);
		if (pChnlGeom) {
			pMD->m_ppMDChannelxj[c]->setChnlGeom(pChnlGeom);
			pMD->m_ppMDChannelxj[c]->m_nColor = uc.getUniqueColor(c);
		}

		//setup data;
		if (!pMD->m_ppMDChannelxj[c]->initData(nSample, true)) {
			return false;
		}
	}

	if (setSns) {
		setSns(pMD);
	}

	//keep data;
	this->m_pTrialAcq = pMD;

	return true;

	/*
	//check condition;
	ASSERT(nTrial >= 1);
	ASSERT(nSample >= 1);
	ASSERT(pAryChnlGeom);

	int nChannel = pAryChnlGeom->Size();// GetSize();
	ASSERT(nChannel >= 1);

	this->_cleanDatasetTrials();


	//
	CMeAcqTrialxj** ppMD = (CMeAcqTrialxj**)::malloc(nTrial * sizeof(CMeAcqTrialxj*));
	if (!ppMD) {
		::AfxMessageBox(_T("Not enough memory?!"));
		return false;
	}

	//
	for (int i = 0; i < nTrial; i++) {
		ppMD[i] = NULL;
	}

	//init;
		CMeColor uc;
	for (int t = 0; t < nTrial; t++) {
		ppMD[t] = new CMeAcqTrialxj();
		if (!ppMD[t]) {
			::AfxMessageBox(_T("Not enough memory?"));
			return false;
		}
		if (!ppMD[t]->allocateChannels(nChannel)) {
			::AfxMessageBox(_T("Not enough memory?"));
			return false;
		}


		for (int c = 0; c < nChannel; c++) {
			//setup channel  hardware;
			CAcqChnlGeomxj* pChnlGeom = pAryChnlGeom->GetItem(c);// (CAcqChnlGeomxj*)pAryChnlGeom->GetAt(c);
			if (pChnlGeom) {
				ppMD[t]->m_ppMDChannelxj[c]->setChnlGeom(pChnlGeom);
				ppMD[t]->m_ppMDChannelxj[c]->m_nColor = uc.getUniqueColor(c);
			}

			//setup data;
			if (!ppMD[t]->m_ppMDChannelxj[c]->initData(nSample, true)) {
				return false;
			}
		}

		//save data?
		//ppMD[t]->saveTrialData();
	}

	//keep data;
	this->m_ppTrialRecord = ppMD;
	this->m_nTotalTrial = nTrial;
	this->m_nCurntTrial = 0;
 	return true;
	
	*/

}

int CMeAcqData::acqInitDataTrlChnlGeom4Record(CString sMainDir, CString sName, int nTrial, __int64 nSample, CNeuromoreArray<CAcqChnlGeomxj*>* pAryChnlGeom, int setSns(CMeAcqTrialxj* pMDTrial))
{
	//check condition;
	ASSERT(nTrial >= 1);
	ASSERT(nSample >= 1);
	ASSERT(pAryChnlGeom);
	int nChannel = pAryChnlGeom->Size();// GetSize();
	ASSERT(nChannel >= 1);

	this->_cleanTrialRecord();
	m_saTrlFilePaths.RemoveAll();

	//setup directory and name;
	if (sMainDir.IsEmpty()) {
		sMainDir = m_sDirectory;
		if (sMainDir.IsEmpty()) {
			AfxMessageBox(_T("Wrong Acq file path!?, please setup the path first!"));
			return false;
		}
	}
	if (sName.IsEmpty()) {
		sName = m_sFileName;
		if (sName.IsEmpty()) {
			AfxMessageBox(_T("Wrong Acq file name!?, please define a proper name first!"));
			return false;
		}
	}

	if (!checkCreateDir(sMainDir)) {
		if (!pickFoldDir(sMainDir)) return false;
	}

	CMeAcqTrialxj** ppMD = (CMeAcqTrialxj**)::malloc(nTrial * sizeof(CMeAcqTrialxj*));
	if (!ppMD) {
		::AfxMessageBox(_T("Not enough memory?!"));
		return false;
	}

	//
	for (int i = 0; i < nTrial; i++) {
		ppMD[i] = NULL;
	}

	//init;
	int nTmin = min(ACQ_TRL_BUF, nTrial);
 	CMeColor uc;
	for (int t = 0; t < nTrial; t++) {
		ppMD[t] = new CMeAcqTrialxj();
		if (!ppMD[t]) {
			::AfxMessageBox(_T("Not enough memory?"));
			return false;
		}
		if (!ppMD[t]->allocateChannels(nChannel)) {
			::AfxMessageBox(_T("Not enough memory?"));
			return false;
		}


		for (int c = 0; c < nChannel; c++) {
			//setup channel  hardware;
			CAcqChnlGeomxj* pChnlGeom = pAryChnlGeom->GetItem(c);// (CAcqChnlGeomxj*)pAryChnlGeom->GetAt(c);
			if (pChnlGeom) {
				ppMD[t]->m_ppMDChannelxj[c]->setChnlGeom(pChnlGeom);
				ppMD[t]->m_ppMDChannelxj[c]->m_nColor = uc.getUniqueColor(c);
			}

			//setup data;
			if (!ppMD[t]->m_ppMDChannelxj[c]->initData(nSample, true)) {
				return false;
			}
		}

		if (setSns) {
			setSns(ppMD[t]);
		}
		//save trials 
		CString sPath, sDir;
		sPath.Format(_T("%s\\%s%d%s"), sMainDir, sName, t, ACQMEGX_TRIAL_FILE_EXT);
		int r = ppMD[t]->saveTrialData4Acq(sPath, sDir);
		if (1 == r) {  //allocate space by save data;
			this->m_saTrlFilePaths.SetAtGrow(t, sPath);
		} else if (2 == 4) { //find new directory and saved;
			if (sDir.IsEmpty()) {
				break;
			} else {
				this->m_saTrlFilePaths.SetAtGrow(t, sPath);
				sMainDir = sDir;
			}
		} else {
			::AfxMessageBox(_T("Save trial data error!"));
			break;
		}

		if (t > nTmin) {
			delete ppMD[t];
			ppMD[t] = NULL;
		}
	}

	//keep data;
	this->m_ppTrialRecord = ppMD;
	this->m_nTotalTrial = nTrial;
	this->m_nCurntTrial = 0;

	//set acq status;
	for (int t = 0; t < nTmin; t++) {
		//try to open the requested trial;
		CMeAcqTrialxj* pSafeTmp = NULL;  //using local temp to avoid being called externally;
		if (!this->m_ppTrialRecord[t]) {
			pSafeTmp = new CMeAcqTrialxj();
			if (!pSafeTmp) {
				return false;
			}

			CString sPath = m_saTrlFilePaths.GetAt(t);
			if (pSafeTmp->openTrialData4Acq(sPath)) {//it will call this->m_ppTrialRecord[nTrial]->_bksetFile2TrlChnl();
				m_ppTrialRecord[t] = pSafeTmp;
			} else {
				::AfxMessageBox(_T("Open trial data failed "));
				return false;
			}
		}

		m_ppTrialRecord[t]->m_nAcqState = ACQ_TRL_STATE_READY;
	}
	this->m_nCurntTrial = 0;

	m_sDirectory = sMainDir;
	m_sRecordFold = sMainDir;	 //maindir + date
	m_sFileName = sName;

 	return true;
	//assuming alway make a new fold for a recordings
	//if (!CreateDirectory(_T("C:\\Screenshottest\\202002"), NULL)) {
	//	if (GetLastError() == ERROR_ALREADY_EXISTS) {
	//		AfxMessageBox(_T("dataset directory already exists! change to a new fold!"));
	//		return false;
	//	} else {
	//		CString s;
	//		s.Format(_T("Create directory error:%d"), GetLastError());
	//		AfxMessageBox(s);// _T("Creation failed !"));
	//		return false;
	//	}
	//}
	//	if (!CreateDirectory(sMainDir, NULL)) {
	//	if (GetLastError() == ERROR_ALREADY_EXISTS) {
	//		AfxMessageBox(_T("dataset directory already exists! change to a new fold!"));
	//		//return false;
	//	} else {
	//		CString s;
	//		s.Format(_T("Create directory error:%d"), GetLastError());
	//		AfxMessageBox(s);// _T("Creation failed !"));
	//		//return false;
	//	}
	//}
	//


	////check if a file / directory exists is to use
	//if (GetFileAttributes(sMainDir) == INVALID_FILE_ATTRIBUTES) {
	//	CreateDirectory(sMainDir, NULL);
	//}
	//SYSTEMTIME st;
	//::GetLocalTime(&st);

	//CString sRecordFold;
	//sRecordFold.Format(_T("%s\\d%d%d%d%d%d\\"), sMainDir, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wMilliseconds);


}

int CMeAcqData::acqCheckTrls4Record()
{
	//set acq status;
	int nTmin = min(ACQ_TRL_BUF, m_nTotalTrial);
	for (int t = 0; t < nTmin; t++) {
		//try to open the requested trial;
		CMeAcqTrialxj* pSafeTmp = NULL;  //using local temp to avoid being called externally;
		if (!this->m_ppTrialRecord[t]) {
			pSafeTmp = new CMeAcqTrialxj();
			if (!pSafeTmp) {
				return false;
			}

			CString sPath = m_saTrlFilePaths.GetAt(t);
			if (pSafeTmp->openTrialData4Acq(sPath)) {//it will call this->m_ppTrialRecord[nTrial]->_bksetFile2TrlChnl();
				m_ppTrialRecord[t] = pSafeTmp;
			} else {
				::AfxMessageBox(_T("Open trial data failed "));
				return false;
			}
		}

		m_ppTrialRecord[t]->m_nAcqState = ACQ_TRL_STATE_READY;
	}
	this->m_nCurntTrial = 0;

	return true;

}

CMeAcqTrialxj*  CMeAcqData::getAcqNextTrl4Record(int nTrl)
{
	if (nTrl >= m_nTotalTrial) return NULL;

	//try to open the requested trial;
	CMeAcqTrialxj* pSafeTmp = NULL;  //using local temp to avoid being called externally;
	if (!this->m_ppTrialRecord[nTrl]) {
		pSafeTmp = new CMeAcqTrialxj();
		if (!pSafeTmp) {
			return NULL;
		}

		CString sPath = m_saTrlFilePaths.GetAt(nTrl);
		if (pSafeTmp->openTrialData4Acq(sPath)) {//it will call this->m_ppTrialRecord[nTrial]->_bksetFile2TrlChnl();
			m_ppTrialRecord[nTrl] = pSafeTmp;
		} else {
			delete pSafeTmp;
			::AfxMessageBox(_T("Open trial data failed "));
			return NULL;
		}
	}  

	ASSERT(m_ppTrialRecord[nTrl]);
	m_ppTrialRecord[nTrl]->m_nAcqState = ACQ_TRL_STATE_READY;//set acq status;
	m_ppTrialRecord[nTrl]->reset4Acq();

	this->m_nCurntTrial = nTrl;

	return m_ppTrialRecord[nTrl];

}

int CMeAcqData::saveOpenTrl4Record()
{

	m_pThread4SaveTrl = AfxBeginThread(&acqSaveRecordTrl, this);

	return true;
 
}

int CMeAcqData::setChannelPos(int nTrial, int nChnl, double fX, double fY, double fZ)
{
	if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
		return false;
	}

	if (-1 == nTrial) {
		for (int i = 0; i < this->m_nTotalTrial; i++) {
			this->m_ppTrialRecord[i]->setChannelPos(nChnl, fX, fY, fZ);
		}
	} else {
		this->m_ppTrialRecord[nTrial]->setChannelPos(nChnl, fX, fY, fZ);
	}
	//TRACE(_T("%d->(%0.4f %0.4f %0.4f) \n"), nChnl,fX,fY,fZ);
	return true;
}


int CMeAcqData::setChannelType(UINT uType, bool bShow, int nChannel, int nTrial)
{
	if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
		return false;
	}
	CMeAcqTrialxj* pTrl = getTrialRecord(nTrial);
	if (pTrl) {
		CMeAcgChannelxj* pChnl = pTrl->getChannel(nChannel);
		if (pChnl) {
			pChnl->setChannelType(uType);
		}
	}

	if (!this->m_pnShowChnl4AllTrials) false;
	if ((nChannel < 0) || (nChannel >= this->m_nTotalChnlParam)) return false;
	this->m_pnShowChnl4AllTrials[nChannel] = bShow;

	return true;

 	//this->setShowChnl4Alltrials(nChannel, bShow);//this->m_ppMDChannelxj[nChannel]->m_bShow = bShow;

	//if (-1 == nTrial) {

	//	//for (int i = 0; i < this->m_nTotalTrial; i++) {
	//	//	this->setChannelType(uType, bShow, nChannel, nTrial);
	//	//	//this->m_ppTrialRecord[i]->setChannelType();
	//	//}
	//} else {
	//	CMeAcqTrialxj* pTrl = getTrialRecord(nTrial);
	//	if (pTrl) {
	//		CMeAcgChannelxj* pChnl= pTrl->getChannel(nChannel);
	//		if (pChnl) {
	//			pChnl->setChannelType(uType);
	//		}
	//	}
	//	
	//		//this->setChannelType(uType, bShow, nChannel);
	////this->m_ppTrialRecord[nTrial]->setChannelType(uType,bShow,nChannel);
	//}

}


int CMeAcqData::getChannelTypeX(UINT& uType, bool& bShow, int nChannel, int nTrial)
{
	CMeAcqTrialxj *pTrl = this->getTrialRecord(nTrial); if (!pTrl) return false;

	if ((!pTrl->m_ppMDChannelxj) || (pTrl->m_nTotalChannel <= 0)) {
		return false;
	}
	int nC;
	if (-1 == nChannel) {
		nC = pTrl->m_nCurntChannel;
	} else {
		if (nChannel < 0) return false;
		if (nChannel >= pTrl->m_nTotalChannel) return false;
		nC = nChannel;
	}

	uType = pTrl->m_ppMDChannelxj[nC]->m_nChannelType;

	if (!this->m_pnShowChnl4AllTrials) false;
	if ((nChannel < 0) || (nChannel >= this->m_nTotalChnlParam)) return false;
	bShow = this->m_pnShowChnl4AllTrials[nChannel];

	return true;
}



int CMeAcqData::setCurrentChannel(int nTrial, int nChannel)
{
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if ((nTrial < 0) || (nTrial >= this->m_nTotalTrial)) {
		return false;
	}
	if (!this->m_ppTrialRecord[nTrial]) return false;

	this->m_ppTrialRecord[nTrial]->setCurrentChannel(nChannel);

	return true;
}

CString CMeAcqData::getSessionName(void)
{
	return this->m_sSesionName;
}

int CMeAcqData::setSessionName(CString sName)
{
	this->m_sSesionName = sName;

	return true;
}

CMEGRecordInfoxj* CMeAcqData::getMEGRecordInfoxj(void)
{
	return &this->m_MEGRecordInfoxj;
}

int CMeAcqData::setMEGRecordInfoxj(CMEGRecordInfoxj* pMegRecordInfo)
{
	if (!pMegRecordInfo) return false;

	m_MEGRecordInfoxj = (*pMegRecordInfo);

	return true;
}

const int CMeAcqData::getTotalTrigs(void)
{
	return this->m_trigger.getTotalMarkxj();
}

const int CMeAcqData::getAverageTrigValue(void)
{
	return this->m_MEGRecordInfoxj.m_nAvgdValue;//m_nAvgValue;//m_pmt.m_nAvgValue;
}

double CMeAcqData::getSampleRate(void)
{
	if (this->m_MEGRecordInfoxj.m_dSampleRate <= 0) {  //to avoid problem, try to fix it here 2011-11-28
		::AfxMessageBox(_T("Sampling rate must be larger than 0!"));
		this->m_MEGRecordInfoxj.m_dSampleRate = SAMPLING_RATE_MIN;// 38;
	}
	return this->m_MEGRecordInfoxj.m_dSampleRate;
}

__int64 CMeAcqData::getPreTrigPts(void)
{
	return this->m_MEGRecordInfoxj.m_nPreTrigPts;
}

double CMeAcqData::getPreTrigMsc(void)
{
	double dSr = this->getSampleRate();
	if (dSr > 0) {
		return (this->m_MEGRecordInfoxj.m_nPreTrigPts / dSr) * 1000;
	} else {
		return 0;
	}
}

BOOL CMeAcqData::getTrialComments(int i)
{
	if (this->openTrialRecord(i)) {
		return this->m_ppTrialRecord[i]->m_bGoodTrial;
	}
	return false;
}


int CMeAcqData::_checkFindFile(CString& sPath)
{

	//1. find;
	CFileFind finder;
	BOOL bWorking = finder.FindFile(sPath);
	if (bWorking) {
		bWorking = finder.FindNextFile();
		this->m_sDirectory = finder.GetRoot();
		SetCurrentDirectory(m_sDirectory);
		return 1;//got it;
	}
	//not find, is in the same direcotry?

	TCHAR Buffer[512];
	DWORD dwRet = ::GetCurrentDirectory(512, Buffer);
	if ((dwRet != 0) && (dwRet <= 512)) {//get the directory;
		CString sDir;
		sDir.Format(_T("%s"), Buffer);

		int s = sPath.GetLength();
		int i = sPath.ReverseFind('\\');
		CString sName = sPath.Right(s - i);
		CString sNew = sDir + sName;
		CFileFind finder2;

		BOOL bWorking = finder2.FindFile(sNew);
		CString fp;
		if (bWorking) {
			bWorking = finder2.FindNextFile();
			sPath = finder.GetFilePath();
			this->m_sDirectory = finder.GetRoot();
			SetCurrentDirectory(m_sDirectory);
			return 1;//got it;
		}
	}

	//3, manually find it;
	CString s;
	s.Format(_T("Would like to find the file%s %s"), sPath);
	if (IDYES == ::AfxMessageBox(s, MB_YESNO)) {
		static int nFilterIndex = 1;
		TCHAR szFilter[] = _T("MEG trial files (*.trl)|*.trl|All Files (*.*)|*.*||");

		CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, szFilter);
		FileDlg.m_ofn.nFilterIndex = (DWORD)nFilterIndex;

		if (FileDlg.DoModal() != IDOK) return false;
		nFilterIndex = FileDlg.m_ofn.nFilterIndex;
		sPath = FileDlg.GetPathName();
		this->m_sDirectory = FileDlg.GetFolderPath();
		return 2;
	}


	return false;
}


CString CMeAcqData::_checkGetFileSameFold4Path(CString& sPath)
{
	//0. find it in the same document, this is necessary because the data may be copied or moved;
	if (this->m_pDoc) {
		CString sPathd = this->m_pDoc->GetPathName();
		if (!sPathd.IsEmpty()) {//this is saved file;
			int s = sPathd.GetLength();
			int i = sPathd.ReverseFind('\\');
			CString sDir = sPathd.Left(i);//main document directory;


			s = sPath.GetLength();
			i = sPath.ReverseFind('\\');
			CString sName = sPath.Right(s - i); //possible trial data;
			CString sNew = sDir + sName;
			//1. find;
			CFileFind finder;
			BOOL bWorking = finder.FindFile(sNew);
			if (bWorking) {
				bWorking = finder.FindNextFile();
				this->m_sDirectory = finder.GetRoot();
				SetCurrentDirectory(m_sDirectory);
				return sNew;
			}
		}
	}
	//1. find;
	CFileFind finder;
	BOOL bWorking = finder.FindFile(sPath);
	if (bWorking) {
		bWorking = finder.FindNextFile();
		this->m_sDirectory = finder.GetRoot();
		SetCurrentDirectory(m_sDirectory);
		return sPath;//got it;
	}
	//not find, is in the same direcotry?

	TCHAR Buffer[512];
	DWORD dwRet = ::GetCurrentDirectory(512, Buffer);
	if ((dwRet != 0) && (dwRet <= 512)) {//get the directory;
		CString sDir;
		sDir.Format(_T("%s"), Buffer);

		int s = sPath.GetLength();
		int i = sPath.ReverseFind('\\');
		CString sName = sPath.Right(s - i);
		CString sNew = sDir + sName;
		CFileFind finder2;

		BOOL bWorking = finder2.FindFile(sNew);
		CString fp;
		if (bWorking) {
			bWorking = finder2.FindNextFile();
			sPath = finder.GetFilePath();
			this->m_sDirectory = finder.GetRoot();
			SetCurrentDirectory(m_sDirectory);
			return sPath;//got it;
		}
	}

	//3, manually find it;
	CString s;
	s.Format(_T("Would like to find the file%s %s"), sPath);
	if (IDYES == ::AfxMessageBox(s, MB_YESNO)) {
		static int nFilterIndex = 1;
		TCHAR szFilter[] = _T("MEG trial files (*.trl)|*.trl|All Files (*.*)|*.*||");

		CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, szFilter);
		FileDlg.m_ofn.nFilterIndex = (DWORD)nFilterIndex;

		if (FileDlg.DoModal() != IDOK) return _T("");
		nFilterIndex = FileDlg.m_ofn.nFilterIndex;
		sPath = FileDlg.GetPathName();
		this->m_sDirectory = FileDlg.GetFolderPath();
		return sPath;
	}

	return _T("");
}

int CMeAcqData::getTrialRecordVirtual(int& nRecord, int& nVirt, int nCheck0No1Fast2All)
{
	nRecord = nVirt = 0;
	//check parameters;
	if (this->m_nTotalTrial <= 0) return 0;
	//check file path;
	int nTF = this->m_saTrlFilePaths.GetSize();
	if (m_nTotalTrial != nTF) {
		::AfxMessageBox(_T("File path and trial error!"));
		return 0;
	}
	if (!this->m_ppTrialRecord) return 0;

	switch (nCheck0No1Fast2All) {
		case 0:
			nRecord = this->m_nTrialRecord;
			nVirt = this->m_nTrialVirtual;
			break;
		case 1:
			{
				//this function is assuming that the virtual trials are listed at the end;
				for (int i = m_nTotalTrial - 1; i >= 0; i--) {
					if (this->openTrialRecord(i)) {
						if (m_ppTrialRecord[this->m_nCurntTrial]->m_bVirtualTrial) {
							nVirt++;
						} else {
							nRecord = m_nTotalTrial - nVirt;
							this->m_nTrialRecord = nRecord;
							this->m_nTrialVirtual = nVirt;
						}
					} else {
						return 0;
					}
				}
			}
			break;
		case 2:
			{
				for (int i = 0; i < m_nTotalTrial; i++) {
					if (this->openTrialRecord(i)) {
						if (m_ppTrialRecord[this->m_nCurntTrial]->m_bVirtualTrial) {
							nVirt++;
						} else {
							nRecord++;
						}
					} else {
						::AfxMessageBox(_T("Open trial for checking error!"));
						return 0;
					}
				}
				this->m_nTrialRecord = nRecord;
				this->m_nTrialVirtual = nVirt;
			}

			break;
		default:
			return 0;
	}

	if ((m_nTrialRecord + m_nTrialVirtual) != this->m_nTotalTrial) {
		this->m_nTrialRecord = m_nTotalTrial - m_nTrialVirtual;
		nRecord = this->m_nTrialRecord;
		nVirt = this->m_nTrialVirtual;
	}

	return this->m_nTotalTrial;
}

CString CMeAcqData::getTrialFilePath(int nTrial)
{
	//check parameters;
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if (nTrial >= m_nTotalTrial) return _T("Error > total");
	if (nTrial < 0) return _T("Error < 0");
	if (this->m_nTotalTrial <= 0) _T("Error Total < 0");
	if (!this->m_ppTrialRecord) {
		return _T("Error No Trials");
	}
	//if it is already opened, just return it; 
	//check file path;
	int nTF = this->m_saTrlFilePaths.GetSize();
	if (m_nTotalTrial != nTF) {
		return _T("Error Path Array");
	}

	CString sFilePath = this->m_saTrlFilePaths.GetAt(nTrial);


	return sFilePath;
	//const int nDocSes  = sFileTitle.ReverseFind('_');
	//	const int nName = nTitle - nDocSes;
}

CString CMeAcqData::getTrialFileName(int nTrial)
{
	//check parameters;
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if (nTrial >= m_nTotalTrial) return _T("Error > total");
	if (nTrial < 0) return _T("Error < 0");
	if (this->m_nTotalTrial <= 0) _T("Error Total < 0");
	if (!this->m_ppTrialRecord) {
		return _T("Error No Trials");
	}
	//if it is already opened, just return it; 
	//check file path;
	int nTF = this->m_saTrlFilePaths.GetSize();
	if (m_nTotalTrial != nTF) {
		return _T("Error Path Array");
	}

	CString sFilePath = this->m_saTrlFilePaths.GetAt(nTrial);
	CString sFileName = CMeAcqTrial09File::filePath2FileName(sFilePath);
	CString sFileTitle = CMeAcqTrial09File::fileName2FileTitle(sFileName);

	return sFileTitle;

	//trial name is the left side of "_"
	//	int nTitle= sFileTitle.GetLength();
	//if(nTitle > 9) nTitle = 9;

	//CString sTrlName = sFileTitle.Right(nTitle);

	//return sTrlName;
	//const int nDocSes  = sFileTitle.ReverseFind('_');
	//	const int nName = nTitle - nDocSes;
}


int CMeAcqData::_cleanChnlParam(void)
{
	if (this->m_pnGoodChnl4AllTrials) {
		delete this->m_pnGoodChnl4AllTrials;
		this->m_pnGoodChnl4AllTrials = NULL;
	}

	if (this->m_pnShowChnl4AllTrials) {
		delete this->m_pnShowChnl4AllTrials;
		this->m_pnShowChnl4AllTrials = NULL;
	}
	if (this->m_pnSelectChnl4AllTrials) {
		delete this->m_pnSelectChnl4AllTrials;
		this->m_pnSelectChnl4AllTrials = NULL;
	}
	this->m_nTotalChnlParam = 0;

	return true;
}

double CMeAcqData::getLatency4ptSecond(const __int64 dwPt)
{
	//	double dTT = this->m_n64TotalPtTmDmn/this->m_MEGRecordInfoxj.m_dSampleRate;//total time second;
	//	if(this->m_MEGRecordInfoxj.m_dSampleRate < SAMPLING_RATE_MIN) this->m_MEGRecordInfoxj.m_dSampleRate = SAMPLING_RATE_MIN;
	if (this->m_MEGRecordInfoxj.m_dSampleRate <= 0) this->m_MEGRecordInfoxj.m_dSampleRate = SAMPLING_RATE_MIN;
	if (this->m_MEGRecordInfoxj.m_nPreTrigPts < 0) this->m_MEGRecordInfoxj.m_nPreTrigPts = 0;
	double dTPreTrig = this->m_MEGRecordInfoxj.m_nPreTrigPts / this->m_MEGRecordInfoxj.m_dSampleRate; //pre-trig
	double dTcrnt = dwPt / this->m_MEGRecordInfoxj.m_dSampleRate; //current point

	//if(dwPt <= 0) dwPt
	double dLtncy = (dTcrnt - dTPreTrig);

	return dLtncy;

}

__int64 CMeAcqData::getPts4LatencyMs(double dLatency)
{
	if (this->m_MEGRecordInfoxj.m_dSampleRate <= 0) this->m_MEGRecordInfoxj.m_dSampleRate = SAMPLING_RATE_MIN;
	if (this->m_MEGRecordInfoxj.m_nPreTrigPts< 0) this->m_MEGRecordInfoxj.m_nPreTrigPts = 0;
	double dTPreTrigTime = (this->m_MEGRecordInfoxj.m_nPreTrigPts / this->m_MEGRecordInfoxj.m_dSampleRate);// *1000; //pre-trig, ms;
	//pre-trigger;
	double nmlLatency = dTPreTrigTime + (dLatency / 1000.0);//add pretrigger it if it has;
	__int64 pt = nmlLatency*(m_MEGRecordInfoxj.m_dSampleRate);// / 1000);

	return pt;
}

double CMeAcqData::dataPoints2TimeMs(const __int64 dwPt)
{
	if (this->m_MEGRecordInfoxj.m_dSampleRate <= 0) this->m_MEGRecordInfoxj.m_dSampleRate = SAMPLING_RATE_MIN;
	double dTcrnt = (dwPt / this->m_MEGRecordInfoxj.m_dSampleRate) * 1000; //second->ms;

	return dTcrnt;

}

__int64 CMeAcqData::timeMs2DataPoints(double dLatency)
{
	__int64 pt = (dLatency / 1000.0)*(m_MEGRecordInfoxj.m_dSampleRate);
	return pt;
}

double CMeAcqData::getSelectDataRecord(int iC, __int64 iSb, __int64 iSe)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord();
	if (!pTrl) return false;

	if (iC == -1) iC = pTrl->m_nCurntChannel;
	if ((iC < 0) || (iC >= pTrl->m_nTotalChannel)) {
		return 0;
	}
	if (-1 == iSb) {
		iSb = this->m_nSelectPtB;
	}
	if (-1 == iSe) {
		iSe = this->m_nSelectPtE;
	}

	return pTrl->m_ppMDChannelxj[iC]->getCurrentV(iSb, iSe);
}

double CMeAcqData::getSelectDataMonit(int iC, __int64 iSb, __int64 iSe)
{
	CMeAcqTrialxj* pTrl = m_pTrialAcq;
	if (!pTrl) return false;

	if (iC == -1) iC = pTrl->m_nCurntChannel;
	if ((iC < 0) || (iC >= pTrl->m_nTotalChannel)) {
		return 0;
	}
	if (-1 == iSb) {
		iSb = this->m_nSelectPtB;
	}
	if (-1 == iSe) {
		iSe = this->m_nSelectPtE;
	}

	return pTrl->m_ppMDChannelxj[iC]->getCurrentV(iSb, iSe);
}

CString CMeAcqData::getSelectDataValueUnitRecord(int iC, __int64 iSb, __int64 iSe, BOOL bShowSelectTimeWndPeaks)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord();
	if (!pTrl) return _T("None");

	if (iC == -1) iC = pTrl->m_nCurntChannel;
	if ((iC < 0) || (iC >= pTrl->m_nTotalChannel)) {
		return _T("OutRange");
	}
	if (-1 == iSb) {
		iSb = this->m_nSelectPtB;
	}
	if (-1 == iSe) {
		iSe = this->m_nSelectPtE;
	}

	double dMin = 0, dMean = 0, dMax = 0, dRms = 0;
	pTrl->m_ppMDChannelxj[iC]->getSelectMinMeaMaxV(iSb, iSe, &dMin, &dMean, &dMax, &dRms);
	double v = dMean;
	if (bShowSelectTimeWndPeaks) {
		v = (fabs(dMax) > fabs(dMin)) ? dMax : dMin;
	}
	//double v = pTrl->m_ppMDChannelxj[iC]->getCurrentV(iSb,iSe);
	CString sv("u");
	if (pTrl->m_ppMDChannelxj[iC]->isMEGChannel()) {
		if (abs(v) < 1000) {
			sv.Format(_T("%0.0ffT"), v);
		} else {
			sv.Format(_T("%0.2fpT"), v / 1000);
		}
	} else if (pTrl->m_ppMDChannelxj[iC]->isEEGChannel()) {
		if (abs(v) < 1000) {
			sv.Format(_T("%0.0fuV"), v);
		} else {
			sv.Format(_T("%0.2fmV"), v / 1000);
		}
	} else {

	}

	return sv;
}

CString CMeAcqData::getSelectDataValueUnitMonit(int iC, __int64 iSb, __int64 iSe, BOOL bShowSelectTimeWndPeaks)
{
	CMeAcqTrialxj* pTrl = m_pTrialAcq;// this->getTrialRecord();
	if (!pTrl) return _T("None");

	if (iC == -1) iC = pTrl->m_nCurntChannel;
	if ((iC < 0) || (iC >= pTrl->m_nTotalChannel)) {
		return _T("OutRange");
	}
	if (-1 == iSb) {
		iSb = this->m_nSelectPtB;
	}
	if (-1 == iSe) {
		iSe = this->m_nSelectPtE;
	}

	double dMin = 0, dMean = 0, dMax = 0, dRms = 0;
	pTrl->m_ppMDChannelxj[iC]->getSelectMinMeaMaxV(iSb, iSe, &dMin, &dMean, &dMax, &dRms);
	double v = dMean;
	if (bShowSelectTimeWndPeaks) {
		v = (fabs(dMax) > fabs(dMin)) ? dMax : dMin;
	}
	//double v = pTrl->m_ppMDChannelxj[iC]->getCurrentV(iSb,iSe);
	CString sv("u");
	if (pTrl->m_ppMDChannelxj[iC]->isMEGChannel()) {
		if (abs(v) < 1000) {
			sv.Format(_T("%0.0ffT"), v);
		} else {
			sv.Format(_T("%0.2fpT"), v / 1000);
		}
	} else if (pTrl->m_ppMDChannelxj[iC]->isEEGChannel()) {
		if (abs(v) < 1000) {
			sv.Format(_T("%0.0fuV"), v);
		} else {
			sv.Format(_T("%0.2fmV"), v / 1000);
		}
	} else {

	}

	return sv;
}

CString CMeAcqData::getSelectUnitRecord(int iC)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord();
	if (!pTrl) return _T("None");

	if (iC == -1) iC = pTrl->m_nCurntChannel;
	if ((iC < 0) || (iC >= pTrl->m_nTotalChannel)) {
		return _T("OutRange");
	}

	CString sv("u");
	if (pTrl->m_ppMDChannelxj[iC]->isMEGChannel()) {
		sv = "fT";
	} else if (pTrl->m_ppMDChannelxj[iC]->isEEGChannel()) {
		sv = "uV";
	} else {

	}

	return sv;
}

CString CMeAcqData::getSelectUnitMonit(int iC)
{
	CMeAcqTrialxj* pTrl = m_pTrialAcq;
	if (!pTrl) return _T("None");

	if (iC == -1) iC = pTrl->m_nCurntChannel;
	if ((iC < 0) || (iC >= pTrl->m_nTotalChannel)) {
		return _T("OutRange");
	}

	CString sv("u");
	if (pTrl->m_ppMDChannelxj[iC]->isMEGChannel()) {
		sv = "fT";
	} else if (pTrl->m_ppMDChannelxj[iC]->isEEGChannel()) {
		sv = "uV";
	} else {

	}

	return sv;
}

int CMeAcqData::setSelect(__int64 nSelectB, __int64 nSelectE)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord();
	if (!pTrl) return false;

	if (pTrl->m_nTotalChannel <= 0) return false;
	if (!pTrl->m_ppMDChannelxj) return false;
	//
	if (nSelectB > nSelectE) nSelectB = nSelectE;
	//if(nSelectB   >=   nSelectE){  //ensure at least one larger;
	//	nSelectE = nSelectB +1;
	//}
	if (!pTrl->m_ppMDChannelxj[0]) return false;
	__int64 max = pTrl->m_ppMDChannelxj[0]->m_i64TotalSamples;
	ASSERT(max >= 1);
	if (nSelectB >= max) nSelectB = max - 1;
	if (nSelectE >= max) nSelectE = max - 1;

	if (nSelectB < 0) nSelectB = 0;
	if (nSelectE < 0) nSelectE = 0;


	this->m_nSelectPtB = nSelectB;
	this->m_nSelectPtE = nSelectE;

	return true;
}

__int64 CMeAcqData::getSelect(__int64 &nSelectB, __int64 &nSelectE)
{
	nSelectB = nSelectE = 0;
	CMeAcqTrialxj* pTrl = this->getTrialRecord();
	if (!pTrl) return false;

	if (pTrl->m_nTotalChannel <= 0) return -1;
	if (!pTrl->m_ppMDChannelxj) return -1;

	//check condition;
	__int64 nTs = pTrl->getTotalSample();
	if (this->m_nSelectPtB < 0)	m_nSelectPtB = 0;
	if (m_nSelectPtB >= nTs)	m_nSelectPtB = nTs - 1;

	if (m_nSelectPtE < m_nSelectPtB)  m_nSelectPtE = m_nSelectPtB;
	if (m_nSelectPtE >= nTs)	m_nSelectPtE = nTs - 1;


	nSelectB = this->m_nSelectPtB;
	nSelectE = this->m_nSelectPtE;

	return (m_nSelectPtE - m_nSelectPtB + 1);	 //be sure to add one for selected index ID
}

__int64 CMeAcqData::nextSelect(int nStep, bool bTurnAround)
{
	//check correct;
	if (this->m_nSelectPtE < this->m_nSelectPtB) {
		this->m_nSelectPtE = this->m_nSelectPtB;
	}

	__int64 diff = this->m_nSelectPtE - this->m_nSelectPtB;

	this->m_nSelectPtB += nStep;
	this->m_nSelectPtE += nStep;

	CMeAcqTrialxj* pTrl = this->getTrialRecord();
	if (!pTrl) return false;

	if (pTrl->m_nTotalChannel <= 0) return false;
	if (!pTrl->m_ppMDChannelxj) return false;

	__int64 mTotalPoints = pTrl->m_ppMDChannelxj[0]->m_i64TotalSamples;

	if (this->m_nSelectPtB < 0) {//return;
		if (bTurnAround) {
			this->m_nSelectPtB = mTotalPoints - 1 - diff;
			this->m_nSelectPtE = mTotalPoints - 1;
		} else {
			this->m_nSelectPtB = 0;
			this->m_nSelectPtE = diff;
			if (this->m_nSelectPtE >= mTotalPoints) m_nSelectPtE = mTotalPoints - 1;
		}
	}

	if (this->m_nSelectPtE >= mTotalPoints) {//return;
		if (bTurnAround) {
			this->m_nSelectPtB = 0;
			this->m_nSelectPtE = diff;
		} else {
			this->m_nSelectPtE = mTotalPoints - 1;
			this->m_nSelectPtB = mTotalPoints - 1 - diff;
			if (this->m_nSelectPtB < 0) m_nSelectPtB = 0;
		}
	}

	if (this->m_nSelectPtE < this->m_nSelectPtB) {
		this->m_nSelectPtE = this->m_nSelectPtB;
	}

	return 	m_nSelectPtB;
}


int CMeAcqData::checkCreateDir(CString sDir)
{
	if (sDir.IsEmpty()) return false;

	//check if a file / directory exists is to use
	DWORD dwAttrs = GetFileAttributes(sDir);
	if (dwAttrs == INVALID_FILE_ATTRIBUTES) {
		TRACE("%s directory does not exist: %d\n", sDir, GetLastError());
		//CreateDirectory(sDir, NULL);
	} else if (FILE_ATTRIBUTE_DIRECTORY & dwAttrs){
		TRACE("%s directory exist\n", sDir);
		return true;
	} else {
		TRACE("%s not a directory \n", sDir);
	}

	if (!CreateDirectory(sDir, NULL)) {
		TRACE("CreateDirectory failed (%d)\n", GetLastError());
		DWORD r = SHCreateDirectoryEx(NULL, sDir, NULL);
		if (ERROR_SUCCESS != r) {
			TRACE("CreateDirectory failed (%d)\n", GetLastError());

			return makeSurePathExist(sDir, false);
 		}
	}

	return true;

	//MakeSureDirectoryPathExists()
	/*
	SHCreateDirectory(NULL, sDir);
		TCHAR strPathName[_MAX_PATH];
	::GetModuleFileName(NULL, strPathName, _MAX_PATH);

	// The following code will allow you to get the path.
	CString newPath(strPathName);
	int fpos = newPath.ReverseFind('\\');

	if (fpos != -1)
		newPath = newPath.Left(fpos + 1);
	newPath += "NDSLog\\";

	
	*/
}


int CMeAcqData::makeSurePathExist(CString& sPath, int bHasName)
{
	int Pos = 0;
	while ((Pos = sPath.Find('\\', Pos + 1)) != -1)
		CreateDirectory(sPath.Left(Pos), NULL);

	if (!bHasName)
		CreateDirectory(sPath, NULL);

	return ((!bHasName) ? !_waccess(sPath, 0) :
			!_waccess(sPath.Left(sPath.ReverseFind('\\')), 0));

	return 0;

	/*
mode value Checks file for
00			Existence only
02			Write-only
04			Read-only
06			Read and write	
	*/
}

int CMeAcqData::makeSurePathExistc(const TCHAR *iPath, int bHasName)
{
	TCHAR *Path = (TCHAR*)iPath,
		*TmpPath = Path,
		TmpSmb = 0,
		*LastDPtr = NULL;
	while ((TmpPath = wcspbrk(TmpPath + 1, _T("\\/")))) { //strpbrk
		TmpSmb = Path[TmpPath - Path];
		Path[TmpPath - Path] = 0;
		CreateDirectory(Path, NULL);
		Path[TmpPath - Path] = TmpSmb;
		LastDPtr = TmpPath;
	}

	int Res = 1;
	if (!bHasName) {
		CreateDirectory(iPath, NULL);
		Res = !_waccess(iPath, 0);
	} else {
		if (LastDPtr) {
			Path = (TCHAR*)iPath;
			TmpSmb = Path[LastDPtr - Path];
			Path[LastDPtr - Path] = 0;
			Res = !_waccess(Path, 0); //_access
			Path[LastDPtr - Path] = TmpSmb;
		}
	}

	return Res;
}


int CMeAcqData::pickFoldDir(CString& sDir)
{
	int r = false;
	LPWSTR cDir = new TCHAR[_MAX_PATH];
	IFileDialog *pfd=NULL;
	if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pfd)))) {
		DWORD dwOptions =0;
		if (SUCCEEDED(pfd->GetOptions(&dwOptions))) {
			pfd->SetOptions(dwOptions | FOS_PICKFOLDERS);
		}
		if (SUCCEEDED(pfd->Show(NULL))) {
			IShellItem *psi=NULL;
			if (SUCCEEDED(pfd->GetResult(&psi))) {
				if (!SUCCEEDED(psi->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &cDir))){//(LPWSTR*)(LPCWSTR*)&sDir))) {
					MessageBox(NULL, _T("GetIDListName() failed"), NULL, NULL);
				} else {
					sDir = CString(cDir);
					r = true;
				}
				psi->Release();
			}
		}
		pfd->Release();
	}

	return r;

	//CFileDialog FileDlg(FALSE, NULL, filenam, OFN_ENABLESIZING, szFilter);
	//FileDlg.m_ofn.nFilterIndex = (DWORD)nFilterIndex;

	//if (FileDlg.DoModal() != IDOK) return false;

	//nFilterIndex = FileDlg.m_ofn.nFilterIndex;

	//return CString();
}
