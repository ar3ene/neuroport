#pragma once

#include "..\CommonDIDllxj\M3DIndex2Colorxj.h"
#include "..\CommonDIDllxj\FilterDcLtSettingxj.h"//back compatible;
#include "..\CommonDIDllxj\FilterDcLtSetAcqxj.h"
#include "..\CommonTrigClsMksDll\MarkerManagerxj.h"
#include "..\CommonSnsMagneticDll\HeadLocalizationxj.h"
#include "..\CommonSnsElectricDll\MEGRecordInfoxj.h"
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\CommonHardwareMesDll\AcqDriverxj.h"

#include "MeAcqTrialxj.h"


enum ACQDATASET_STAGE
{
	ADSTAGE_UNKNOW = -1,

	ADSTAGE_SETUP,
	ADSTAGE_READY,
	ADSTAGE_MONITORING,
	ADSTAGE_RECORDING,
	ADSTAGE_COMPETE,

	ADSTAGE_TOTAL
};

#define ACQMEGX_DATASET_FILE_EXT _T(".mega")
#define ACQMEGX_TRIAL_FILE_EXT _T(".trla")

#define ACQMEGX_TRIALSAVE_TIME_MIN 200
#define ACQMEGX_TRIALSAVE_TIME_MAX 9000


class AFX_EXT_CLASS CMeAcqData
{
public:
	CMeAcqData();
	~CMeAcqData();
public:
	//keep each trial as one file; on the current trial is loaded.
	int m_nTotalTrial;
	int m_nCurntTrial;
	int m_nTrialRecord;  //recorded trial, this is determined when data were import and should not change;
	int m_nTrialVirtual; //virtual trial (such as averaged,substracted, et al), they may change during data analysis;

	CMeAcqTrialxj* m_pTrialAcq;	//device signals-> AcqTrial -> (Monitor + recordings)  
	CMeAcqTrialxj** m_ppTrialRecord;
	CStringArray m_saTrlFilePaths;
 	CString m_sRecordFold; //main file path// date-time fold ->file;
 	CString m_sDirectory;	 //keep 
	CString m_sFileName;	 //user defined file name;

  	CString m_sFilePathArchive; //main file path// date-time fold ->file;

	CString m_sDocName;
	CString m_sSesionName;

	int m_nDataType;
	int m_nDiscontinue;

	//dataset headlocalization (e.g. before and after recording), real-time localization in the trial;
	CHeadLocalizationxj m_hdLocatMeg;
	//for EEG there is only one location, simple!!!	 //nasion, left ear, right ear, innion, top, bottom;
	CFiducialxj         m_fidEegRaw;
	CFiducialxj         m_fidEegWk;

	//classify: trigger, marker and segmentation; 
	CMarkerManagerxj m_trigger;     //imported or obtained by scannning the stim/trig channel;
	CMarkerManagerxj m_trigRecord;  //imported from recorded MEG/EEG data, no change;

	CMarkerManagerxj m_marker;   //user manually added marker;
	CMarkerManagerxj m_segment;  //user added segments;
	CMarkerManagerxj m_classify; //add by user offline, usually trial;
	CMarkerManagerxj m_threshodMkPD;  //threshold marker for peak-deviation ;
	CMarkerManagerxj m_patternMkCrl;  //pattern marker for correlation coefficient;
	CMarkerManagerxj m_aiMarkWave2Disease;  //pattern marker for correlation coefficient;

	CMarkerManagerxj m_MkMg4Remove;	   //marker manager for real-time removing a data selection;
	int m_bDoSelectRemove;
	int m_bSelectRemove2PrePts;

	CString m_sMEGDataProcessNote;

	//reading information;
	CMEGRecordInfoxj m_MEGRecordInfoxj;

	CPtrArray m_paViewers;

	CDocument*  m_pDoc;	   //maybe not useful!
	int m_nID4MultiTrlResult;

	//processing 
	CFilterDcLtSettingxj m_fltDcLtSx;          //filter, DC off and  linear trend removal settings; 
	__int64 m_nFilterTime;                     //filter, DC off and  linear trend removal settings; 

	CFilterDcLtSettingxj m_spctmFilterDCoff;    //filter, DC off and  linear trend removal settings; 
	__int64 m_nSpctmFiltDcoffTime;               //filter, DC off and  linear trend removal settings; 

	//bad or hidden channel in all trials if it has;
	int           m_nTotalChnlParam;       //channel parameters (should == m_nTotalChannel in trial);
	int*          m_pnGoodChnl4AllTrials;   //double word array to 
	int*          m_pnShowChnl4AllTrials;   //double word array to 
	int*          m_pnSelectChnl4AllTrials;   //double word array to 

	//MEG data information;
	CM3DIndex2Colorxj m_i2cGL;
	BOOL m_bShowMEGSensor;
	BOOL m_bShowSensorColor;
	BOOL m_bShowSensor2DOverlay;
	BOOL m_bShowSnsrOrnt;
	BOOL m_bAutofitSensorColor;
	int m_nSensorSize2D;
	double m_fSensorSize3D;

	BOOL m_bShowSnsCohConnect;
	BOOL m_bShowSnsCohConnectColor;	//<-m_bShowVirtChnl
	double m_dSnsCohConnectSize;

	//Meg Contour Map;
	double m_fContMapMegRatioN;//positive;
	double m_fContMapMegRatioP;//Negative;
	double m_fCntMapMegThresholdP; //must > 0;
	double m_fCntMapMegThresholdN; //Must < 0;

	double m_f3DCntMapMegAbsLow;  //must > 0;
	double m_f3DCntMapMegAbsHigh; //Must > 0;

	//EEG contour map	 //2016020
	BOOL    m_bShowEegElectrode;
	BOOL    m_bShowEegElectrodecOLOR;
	BOOL    m_bShowEegElectrodeOverlay;
	double  m_fElectrodeSize3D;
	int     m_nElectrodeSize2D;

	//SEEG Probable
	BOOL m_bShowSeegProble;
	int m_bShowSeegProbleColor;
	BOOL m_bShowSeegProbeContact;
	BOOL m_bShowSeegContact2Doverlapp;
	BOOL m_bShowSeegProbe2DOverlap;

	//others
	double m_fContMapEegRatioN;//positive;
	double m_fContMapEegRatioP;//Negative;
	double m_fCntMapEegThresholdP; //must > 0;
	double m_fCntMapEegThresholdN; //Must < 0;

	double m_f3DCntMapEegAbsLow;  //must > 0;
	double m_f3DCntMapEegAbsHigh; //Must > 0;

	//
	int     m_n3DCntMapColorScl; //Must > 0;

	BOOL    m_bDataModify4Redraw;

	double m_fSnsrOrntLength;
	double m_fSnsrOrntSize;

	//for display, in Y axis;
	double m_fShowZoomMegSnsr;
	double m_fShowZoomMegRefs;
	double m_fShowZoomEegSnsr;
	double m_fShowZoomEegRef;
	double m_fShowZoomTrig;

	double m_fShowZoomAcclm;  //accelerometer;
	double m_fShowZoomAnalog; //analog signals;

	double m_fShowZoomOther;

	// in X axis (time scale) is same for all;
	double m_dShowTimeScaleX;

	double    m_dROIdewar[MEG_DEWAR_ROIPARAM];	 //region of interest (ROI in dewar or sensor space): x1,x2,y1,y2,z1,z2 in mm;

	BOOL      m_bShowROIDewar;
	DWORD     m_clROIDewar2D;
	DWORD     m_clROIDewar3D;
	UINT      m_uROIdewarShape;

	//to avoid bug in sharing data (e.g. draw and averaging simultaneously);
	BOOL      m_bUsingDataTmp; //no need to save;

	//move selection to dataset so that all the trial can share it 2012-05-02
	__int64 m_nSelectPtB;//
	__int64 m_nSelectPtE;

	int m_nShowMarkLineType;
	int m_nSyncMarkLineView;
	__int64 m_nSyncViewOffset2PtB;
	BOOL m_bMkLineInvertHighligh;


	//Acq specific
	int m_nAcqDataStage;


	int m_nRecordMode;	   //time-limit, continue, trigger evoke 

	int m_nTrlRecordReady;
	int m_nTrlRecordSave;
	CWinThread* m_pThread4SaveTrl;

protected:
	int _cleanTrialRecord();
	int _cleanTrialAcq();
public:

	int acqInitDataTrlChnlGeom4Monit(int nTrial, __int64 nSample, CNeuromoreArray<CAcqChnlGeomxj*>* pAryChnlGeom, int setSns(CMeAcqTrialxj* pMDTrial));

	int acqInitDataTrlChnlGeom4Record(CString sDir, CString sName, int nTrial, __int64 nSample, CNeuromoreArray<CAcqChnlGeomxj*>* pAryChnlGeom, int setSns(CMeAcqTrialxj* pMDTrial));
	int acqCheckTrls4Record();
	CMeAcqTrialxj* getAcqNextTrl4Record(int nTrl);
	int saveOpenTrl4Record();
  	__int64 getTrgRecordSmp(CMeAcqTrialxj* pTrl, __int64 nDp);

	CMeAcqTrialxj* getTrialRecord(int nID = -1);
	CMeAcqTrialxj* getTrialRecordOpened(int nI);

	int openTrialRecord(int nTrial);
	int saveAllTrials(void);

	int getChannMEGDataS(__int64 *pnSize, double **ppfData, int nTrial = -1, int nChann = -1);
	double* getChannMEGData(int nChann = -1, int nTrial = -1);
	double* getCurntTrialCurntChannDataWave();
	__int64 getTotalSample();
	int getTotalChannel(int t = -1);
	int getTotalTrial();
	CString getCurrentTrialChannelName(int iC);
	int setChannelName(CString name, int nChannel, int nTrial = -1, bool bRaw = false);
	int getCurrentTrialIndx() const;
	BOOL hasData2Draw();
	int getCurntTrialCSD(int *pnChannel, __int64 *pnSample, CMeAcqTrialxj **ppMDTrial);
	int getCurntTrialChannelSample(int *pnChannel, __int64 *pdwSample);
	int getDataB(int *pnTrial, int *pnChannel, __int64 *pdwSample, double **ppData);
	int setDataL2F(int nTrial, int nChannel, __int64 dwSample, long *pData);
	int setChannelType(UINT uType, bool bShow, int nChannel, int nTrial = -1);
	int getChannelTypeX(UINT& uType, bool& bShow, int nChannel, int nTrial = -1);

	int setChannelPos(int nTrial, int nChnl, double fX, double fY, double fZ);
	int setCurrentChannel(int nTrial, int nChannel);
	CString getSessionName(void);
	CMEGRecordInfoxj* getMEGRecordInfoxj(void);
	int setMEGRecordInfoxj(CMEGRecordInfoxj* pMegRecordInfo);

	int setSessionName(CString sName);
	const int getTotalTrigs(void);
	const int getAverageTrigValue(void);
	double getSampleRate(void);
	__int64 getPreTrigPts(void);
	double  getPreTrigMsc(void);
	int applyMEGSnsrGainDirTrial(int nTrial, bool bOnce);
	BOOL getTrialComments(int i);
	int getTrialRecordVirtual(int& nRecord, int& nVirt, int nCheck0No1Fast2All);//return total trial number;

	CString getTrialFilePath(int nTrial);
	CString getTrialFileName(int nTrial);

	int _cleanChnlParam(void);

	double getLatency4ptSecond(const __int64 dwPt);
	__int64 getPts4LatencyMs(double dLatency);
	double dataPoints2TimeMs(const __int64 dwPt);
	__int64 timeMs2DataPoints(double dLatency);

	int _checkFindFile(CString& sPath);
	CString _checkGetFileSameFold4Path(CString& sPath);

	double getSelectDataRecord(int iC, __int64 iSb, __int64 iSe);//channel and select begin and end;
	CString getSelectDataValueUnitRecord(int iC, __int64 iSb, __int64 iSe, BOOL bShowSelectTimeWndPeaks);//channel and select begin and end;
	CString getSelectUnitRecord(int iC);//channel and select begin and end;
 
	double getSelectDataMonit(int iC, __int64 iSb, __int64 iSe);//channel and select begin and end;
	CString getSelectDataValueUnitMonit(int iC, __int64 iSb, __int64 iSe, BOOL bShowSelectTimeWndPeaks);//channel and select begin and end;
	CString getSelectUnitMonit(int iC);//channel and select begin and end;

	int setSelect(__int64 nSelectB, __int64 nSelectE);
	__int64 getSelect(__int64 &nSelectB, __int64 &nSelectE);
	__int64 nextSelect(int nStep, bool bTurnAround);

	int checkCreateDir(CString sDir);
	int makeSurePathExist(CString& sPath, int bHasName);
	int makeSurePathExistc(const TCHAR *iPath, int bHasName);
	int pickFoldDir(CString& sDir);
};

//virtual channels have been moved to other datasets;
//double m_fShowZoomVcMeg;
//double m_fShowZoomVcEeg;
//double m_fShowZoomVcSrc;

//double    m_dROIdewar[MEG_DEWAR_ROIPARAM];	 //region of interest (ROI in dewar or sensor space): x1,x2,y1,y2,z1,z2 in mm;
//BOOL      m_bShowROIDewar;
//DWORD     m_clROIDewar2D;
//DWORD     m_clROIDewar3D;
//UINT      m_uROIdewarShape;

////virtual sensor location list
//CVirtSnsPOXlistxj* m_pVirtSnsPOXlist4Wave;
//CVirtSnsPOXlistxj* m_pVirtSnsPOXlist4Spctm;

