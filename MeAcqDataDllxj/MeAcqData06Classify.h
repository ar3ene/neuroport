#pragma once
#include "MeAcqData02Process.h"
class AFX_EXT_CLASS CMeAcqData06Classify : public CMeAcqData02Process {
public:
	CMeAcqData06Classify();
	~CMeAcqData06Classify();
public:
	CMarkerManagerxj* getTrigManager(void);
	CMarkerManagerxj* getClassManager(void);
	CMarkerManagerxj* getMarkerManager(void);
	CMarkerManagerxj* getSegmentManager(void);
	CMarkerManagerxj* getThreshodMkManager(void);
	CMarkerManagerxj* getPatternMkManager(void);
	CMarkerManagerxj* getAiMarkWave2Disease(void);

	CMarkerManagerxj* getMkManagerSelect4Move(void);

	CMarkerManagerxj* getShowMarkLineManager(int nMarkLineType);

	int checkTrig_bk01(bool bForceCheck = false);

	int checkTrig(bool bForceCheck = false);
	int getTrialTriggers(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP);

	int checkTrigAbsDc(bool bForceCheck = false);
	int getTrialTrigAbsDc(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP);

	int checkTrigAbsDcM(bool bForceCheck = false);
	int getTrialTrigAbsDcM(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP);

	int checkTrigPro(bool bForceCheck = false);
	int getTrialTrigPro(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP);

	int addTrialBadSegment(double dStartTime, double dEndTime);
	int addTrialBadSegment(int nTrial, double dStartTime, double dEndTime);
	int showAllBadChannels(bool bShow);
	int getTotalMEGChannel(bool bExcludeBad, bool bVisible);
	int getTotalMEGChannelMeasure(bool bExcludeBad);
	int getTotalChnlMonit(bool bVisibleOnly);
	

	CString findPeakChnl_RN(__int64 nSelectB, __int64 nSelectE, bool bSelect, bool bVisibleChnl);
	int findPeakChnl_RID(__int64 nSelectB, __int64 nSelectE, bool bSelect, bool bVisibleChnl);
	int getChannelType(UINT& uType, bool& bShow, int nChannel, int nTrial);
	int isMarkTrig2TrlMatch(CMarkerDataxj* pMkTrg, CMeAcqTrialxj* pTrl);
	int getTRIGMRK_GRPID2MK_LINE_TYPE(int nTrigMkGrpID);
	int reloadTrigRecord(void);
	int setTrig2Record(void);
	int trigChannelDcoff(int bIncludeBackup);
	CString getTrialTrigInfoPro();
	CString getTrialTrigInfoStd();

	int changeChannelOrderID(int nOld, int nNew, int nChangeMode, BOOL bAllTrials);


};

// int setChannelType(UINT uType, bool bShow, int nChannel);
//int CMeAcqData06Classify::setChannelType(UINT uType, bool bShow, int nChannel)
//{
//	CMeAcqTrialxj *pTrl = this->getTrialRecord(); if (!pTrl) return false;
//
//	if (-1 == nChannel) {
//		nChannel = pTrl->m_nCurntChannel;
//	}
//
//	if ((nChannel < 0) || (nChannel >= pTrl->m_nTotalChannel)) {
//		return false;
//	}
//	//
//	ASSERT(CHNL_TYPE_MEG_SNSR <= uType);
//	ASSERT((CHNL_TYPE_OTHER >= uType));
//	//
//	pTrl->m_ppMDChannelxj[nChannel]->m_nChannelType = uType;
//	this->setShowChnl4Alltrials(nChannel, bShow);//this->m_ppMDChannelxj[nChannel]->m_bShow = bShow;
//
//	return true;
//}
