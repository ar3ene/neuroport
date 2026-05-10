#pragma once
#include "..\CommonSnsElectricDll\ContourMap2DInfoxj.h"
#include "..\CommonSnsElectricDll\SeegProbexj.h"
#include "..\CommonSnsElectricDll\MtgUnit4CommonRefxj.h"
#include "..\CommonSnsElectricDll\MtgUnit4IndividualRefxj.h"
#include "..\CommonSnsMagneticDll\HeadLocalizationxj.h"

#include "MeAcgChannelxj.h"

#define ACQ_TRL_BUF 3 //loading-ready, recording, complete-save


struct ACQ_TRG_RECORDX {
	BOOL	bFindTrg;
	__int64 nTrgPt2Data;
	__int64 nPreTrgSmp;
	__int64 nPstTrgSmp;

	ACQ_TRG_RECORDX()
	{
		reset();
	}

	int reset()
	{
		bFindTrg = false;

		nTrgPt2Data = 0;
		nPreTrgSmp = 0;
		nPstTrgSmp = 0;

		return true;
	}

};

enum ACQ_TRL_STATX {
	ACQ_TRL_STATE_UNKNOWN = -1,

	ACQ_TRL_STATE_LOADING = 0,
	ACQ_TRL_STATE_READY,
	ACQ_TRL_STATE_RECORDING,
	ACQ_TRL_STATE_COMPLETE,

	ACQ_TRL_STRATE_TOTAL

};

#define ACQ_REPEAT_MAX ULLONG_MAX-1 //LLONG_MAX-1

class AFX_EXT_CLASS CMeAcqTrial
{
public:
	CMeAcqTrial();
	~CMeAcqTrial();
public:
	//channel data;
	int m_nCurntChannel;
	int m_nTotalChannel;
	CMeAcgChannelxj** m_ppMDChannelxj; //[m_nTotalChannel];

	//statistic channel data;
	int m_nFreqBin;
	double* m_pdBinPowerAll; //[m_nFreqBin]; all channels;

	CHeadLocalizationxj m_HLtrial;//trial head localization or real-time head localization;

	unsigned __int64	m_lStartTime; // real (clock) time at start of epoch
	double	m_dStimulusTime;	      // seconds from StartTime
	UINT	m_uStimulusCode;	      // stimulus code (0-255)
	__int64 m_nTrigValue;
	__int64 m_nTrigPrePts;
	CString m_nTrigName;     //it is used for data analysis find the storage trials (trigger raw name);

	CContourMap2DInfoxj m_cntMap2DInfo4MEG;
	CContourMap2DInfoxj m_cntMap2DInfo4EEG;

	CPtrArray m_paSeegProbe;
	int m_nCrntSeegProbe;

	//resample information;
	BOOL    m_bAntiAliasLpFtMvAv;		   //low-pass filter with move-averaging;
	__int64 m_nResampleFactor;

	BOOL m_bGoodTrial;
	BOOL m_bMegSnsr2dPlaneDone;
	int  m_bEegElectrod2dPlaneDone;
	__int64	    m_nFlag;		// flag for editing, etc.

	BOOL    m_bHasData;
	BOOL    m_bDataLoaded;
	BOOL    m_bVirtualTrial;
	int     m_nTrialType;
	CString m_sTrialName;

	CString m_sFilePath; //the file path and ID are used for off-line work and then return to the dataset;
	__int64 m_nTrialID;	 //trial number;

	//Montage;
	int m_nMontageType;
	CMeAcgChannelxj* m_pMontgAvrgChnlMeg;
	CMeAcgChannelxj* m_pMontgRefrChnlMeg;
	CMeAcgChannelxj* m_pMontagAvrgChnlEeg;
	CMeAcgChannelxj* m_pMontgRefrChnlEeg;

	CMtgUnit4CommonRefxj* m_pMtgUnit4CommonRefxj;//Common reference montage;
	CPtrArray  m_paMtgUnit4IndividualRefxj;      //individual reference montage;
	int m_bHasDoneMtgCrW;
	int m_bHasDoneMtgIr;

	//
	int m_nTrlListID;

	//Acq specific
	int m_nAcqState;

	__int64 m_nAcqInputPt; //input data, before process ( should > 0, < maximum)
	__int64 m_nAcqPrcsPt; //processed  points (between input<-> draw) ( should > 0, < maximum)   and recorded
	__int64 m_nAcqDrawPt; //draw/show points ( should > 0, < maximum)
	unsigned __int64 m_uAcqRepeat;


	__int64 m_nRecordPt;
	ACQ_TRG_RECORDX m_acqTrg4Rcd; //
public:

	int backupAllChnlData();
	int _cleanTrialChannels();
	int initHM4Chnl();
	int find1stTrig(const int nTrigValue, int &nTrigPrePts, int &nTrigPostPts);
	int setChannelPos(int nChnl, double fX, double fY, double fZ);
	int find1stTrigHD(const int nTrigValue, int &nTrigPrePts, int &nTrigPostPts, long* plTrlData);
	int getChannType(int nC);
	int setCurntChannel2MegListID(int nID);
	int setCurntChannel2EegListID(int nID);
	CMeAcgChannelxj* getChannel(int nC = -1);
	CMeAcgChannelxj** getAllChannelPt(void);
	int setSensorListID(int nI, int nID);
	int getChannMEGDataS(double **ppfData, int nChann = -1);
	CString getChannelName(int iC);
	int setChannelName(CString name, int nChannel, bool bRaw);
	int setChannelSizeData(DWORD dwSample, double* pfData, int nChann);
	int getTotalChannel(void);
	int setCurrentChannel(int nChannel);
	int getCurntChnlIndx(void);
	int isGoodTrial(void);
	int setTrialGood(bool bGood);
	int isSameTrig(const int nTrigValue);
	int setCurrentChannel2Name(CString sChnlName);
	double* getChannMEGData4Name(CString s);
	CHeadLocalizationxj* getTrialHeadLocat(void);
	int isVirtualTrial(void);
 
	int _addChnl(CMeAcgChannelxj* pChnl, int nId);
	int _deleteChnl(int nId);

	int reset4Acq();
};
//__int64 getTrgRecordSmp(const __int64 nDp);

//double* m_pdStduV;    //[m_nTotalChannel];
//double* m_pdPolarity; //[m_nTotalChannel];
//double** m_ppdChnlBinPower; //[m_nTotalChannel][m_nFreqBin];

//double*  m_pdEegImpOhm;  //[m_nTotalChannel] imp_ohm

//CSpctmTrialxj* m_pSpctmTrlA;
//CSpctmTrialxj* m_pSpctmTrlC;
//CSpctmTrialxj* m_pSpctmTrlX;

//CSnsCohFacexj*      m_pSnsCohFace;               //CxC time (wave) cross-channel data (three: act, ctl and mix);
//CGroupMeegCxcFacexj* m_pGroupCxcData;  //spectral cross-channel data;
//CMEGSpctmCCDataFacexj* m_pMegSpctmCCDataFacexj;  //spectral cross-channel data;

////virtual wave/spectrum and their coherences;
//CFaceVirtChnlWavexj*  m_pFaceVirtChnlWave;
//CFaceVirtChnlSpctmxj* m_pFaceVirtChnlSpctm;


////volumetric source imaging and volumetric imaging of coherent sources;
//CFaceVolumSourceImagexj* m_pFaceVolumSourceImage;
//CFaceVolumSourceCoherenceImagexj* m_pFaceVolumSourceCoherenImag;
//CSrcCohFacexj*        m_pSrcCohFace;  //source coherence data from virtual wave and spectrum;

////ICA face (void* )
//void* m_pFaceIcaxj;

