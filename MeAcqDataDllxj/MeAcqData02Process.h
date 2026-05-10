#pragma once
#include "MeAcqData01Localize02Eeg.h"
class AFX_EXT_CLASS CMeAcqData02Process : public CMeAcqData01Localize02Eeg {
public:
	CMeAcqData02Process();
	~CMeAcqData02Process();
private:
	int segmentCut(int bAllTrials);

public:
	int prepareRawData4DcOffFiltDatset(CMeAcqTrialxj* pTrl, int nTrial);
	CFilterDcLtSettingxj* getFilterDcLtSettingxj(void);
	int setFilterDcLtSettingxj(CFilterDcLtSettingxj* pFilterDcLtSettingxj);
	int setEEG_electrodes(CEEGelectrodexj* pEEx, int nTrial, bool bAllTrials);
	int setEEG_electrodesPositionPohemus(int nPin, double fX, double fY, double fZ, int nTrial, bool bAllTrials);
	int setEEG_electrodesPositionMeg(CPtrArray* pEa, int nTrial, bool bAllTrials);
	int getFilterRange(double& dLowEdge, double& dHighEdge);
	int matchAtiveControl(__int64& A1, __int64& A2, __int64& C1, __int64& C2);

	int setGoodChnl4Alltrials(const int nChnlID, int nStatGood);
	int isGoodChnl4Alltrials(const int nChnlID);
	int setShowChnl4Alltrials(const int nChnlID, int nStatShow);
	int isShowChnl4Alltrials(const int nChnlID);
	int setSelectChnl4Alltrials(const int nChnlID, int nStatSelect, bool bAll);
	int isSelectChnl4Alltrials(const int nChnlID);

	int checkInitChnlParam(CMeAcqTrialxj* pTrail);
	int setChannelGood4Name(CString sName, bool bState, int nTrial, bool bAllTrials);
	int setMEGSensorShow(bool bShow, int nChannel, int nTrial, bool bAllTrials);

	int reSampleData(bool bAntiAliasLpFtMvAv, __int64 nReSampleFactor, bool bAllTrial);
	int reSampleTrl4DcOffFilt(CMeAcqTrialxj* pTrl);
	int setResampleParameter(bool bAntiAliasLpFtMvAv, __int64 nReSampleFactor);


	int segmentRemove(int bAllTrials, int bPrePt);
	__int64 addSegment4Cut(__int64 nSelectB, __int64 nSelectE);
	int segmentRemov4DcOffFilt(CMeAcqTrialxj* pTrl);

};

