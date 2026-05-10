
#pragma once
//mark line type;
#define MK_LINE_TYPE_TRIG        0
#define MK_LINE_TYPE_USERMK      1
#define MK_LINE_TYPE_SGMENT      2
#define MK_LINE_TYPE_CLASIFY     3
#define MK_LINE_TYPE_THRESHOLD   4
#define MK_LINE_TYPE_PATTERNTM   5
#define MK_LINE_TYPE_SELECT4MOVE 6
#define MK_LINE_TYPE_AIMARKER    7

#define MINI_SR_DIFFERENCE        0.0000001

enum TRIGMRK_GRPIDx{//Main_TYPE
	TRIGMRK_GRPID_UNKNOWN = 0,
	TRIGMRK_GRPID_MARK = 1,
	TRIGMRK_GRPID_TRIG = 100,
	TRIGMRK_GRPID_CLASS = 200,
	TRIGMRK_GRPID_SEGMENT = 300,
	//TRIGMRK_GRPID_SEGMENT_GOOD = 301,
	TRIGMRK_GRPID_SEGMENT_BAD = 302,
	TRIGMRK_GRPID_THRESHOLD_MK = 360,
	TRIGMRK_GRPID_PATTERN_MK = 366,
	TRIGMRK_GRPID_TMPLAT = 400,
	TRIGMRK_GRPID_SELECT4MOVE = 460,
	TRIGMRK_GRPID_CONDITION = 500,
	TRIGMRK_GRPID_MANUAL = 600,
};

#define AI_PATTERN_MATCH_R     0
#define AI_PATTERN_MATCH_Rr    1
#define AI_PATTERN_MATCH_Mag   2
#define AI_PATTERN_MATCH_Dev   3


#define SRT_MCT_KV_TRIAL 0
#define SRT_MCT_KV_CHNL 1
#define SRT_MCT_KV_LTNC 2
#define SRT_MCT_KV_R 3 
#define SRT_MCT_KV_RR 4 
#define SRT_MCT_KV_MAG 5 
#define SRT_MCT_KV_DVS 6
#define SRT_MCT_KV_PTS 7


typedef struct MarkTrigClass{
	__int64 nID;//used in list;
	CString sName; //dataset-trial-channel names;
	int nTrial;
	int nChnl;
	double dTime2SyncPntBC;//millisecond;
	double dTime2SyncPntE; //millisecond;
	__int64   uIndexBC;    //begin point or center point related to synchronization point in data acquisition;
	__int64   uIndexE;     //end point;

    __int64 nBeforValue;   //the value before the current m_nValue (Neuromag, event->from;
	__int64 nPostValue;   //the value  after the current m_nValue in mark data, reserved;

	//for pattern match and artificial intelligent analysis
	double dR;			//correlation, pearson
	double dRr;			//squre correlation = dR*dR;
	double dMag;	    //magnitude/amplitude;
	double dDeviat;		//deviation = value - mean;

	MarkTrigClass(){
		reset();
	}
	int reset(){
		nID = 0;//used in list;
		sName.Empty();
		nTrial = 0;
		nChnl = 0;
		dTime2SyncPntBC = 0;//millisecond;
		dTime2SyncPntE = 0; //millisecond;
		uIndexBC = 0;      //begin point or center point related to synchronization point in data acquisition;
		uIndexE = 0;       //end point;
		nBeforValue = 0;   //the value before the current m_nValue (Neuromag, event->from;
		nPostValue = 0;   //the value  after the current m_nValue in mark data, reserved;

		dR = 0;
		dRr = 0;
		dMag = 0;
		dDeviat = 0;

		return true;
	}
	int setCr(double r){
		dR = r;
		dRr = r*r;
		return true;
	}
	int setMs(double r, double Mag, double dVs){
		dR = r;
		dRr = r*r;
		dMag = Mag;
		dDeviat = dVs;
		return true;
	}
	double getMctKey(int nKy)
	{
		switch (nKy) {
			case   SRT_MCT_KV_TRIAL:
				return 	 nTrial;
				break;
			case SRT_MCT_KV_CHNL:
				return nChnl;
				break;
			case SRT_MCT_KV_LTNC:
				return dTime2SyncPntBC;// dVariance;
				break;
			case SRT_MCT_KV_R:
				return dR;
			case SRT_MCT_KV_RR:
				return 	dRr;
				break;
			case SRT_MCT_KV_MAG:
				return 	dMag;
				break;	
			case SRT_MCT_KV_DVS:
				return 	dDeviat;
				break;	
			default:
				return uIndexBC;
		}
	}
}MarkTrigClass;

 enum TRIG_SCANx{
	 TRIG_SCAN_BASIC = 0,
	 TRIG_SCAN_DC_OFF,
	 TRIG_SCAN_ABS_MINI,
	 TRIG_SCAN_ABS_MEAN
 } ;
 enum TRIG_PULSEx{
	 TRIG_PULSE_BEGIN = 0,
	 TRIG_PULSE_PEAK,
	 TRIG_PULSE_END
 } ;

typedef struct TrigScanParam{
	int nScanType;//used in list;
	int nTrigPulseType;
	double dThreshold;
	CString sNameBasic;

	TrigScanParam(){
		nScanType = TRIG_SCAN_DC_OFF;
		nTrigPulseType =  TRIG_PULSE_PEAK;
		dThreshold = 1.0;
		sNameBasic = "ScnTrig";
	}
}TrigScanParam;



class AFX_EXT_CLASS CMarkerData  
{
public:
	CMarkerData();
	virtual ~CMarkerData();
public:
	UINT m_uMainClass;// group in the class;
	UINT m_uSubType;
 	__int64 m_nValue;      //the value of the triger or mark ;
	__int64 m_nRawValue;   //raw value in CTF or original (from) value in Neuromag;
	__int64 m_nValueRange; //trigger differential range;

	__int64 m_nTotalTrlRead;

	CString m_sName;		//e.g. trigger/marker name or AI dataname;
	CString m_sComment;		//e.g. AI diagnosis;
	CString m_sComputeNote;	//e.g. Threshold or pattern detection;
	COLORREF m_color;
	CString m_sPolarity;
	CString m_sSource;
	CString m_sThreshold;
	CString m_sRawName;
	bool m_bEditable;
	bool m_bSetTrigNameVlum;
	int m_nListID;               //index in the list;

	//time and de-smaple related, or selected removal;
	double m_dWorkSampleRate;    //working sampling rate, if this changed, all the following points will be invalidated;

	//AI mark and diagnosis
	__int64 m_nUidW2D;      //uniqu ID for 	waveform <-> diseases;
	CString m_sDiagnoses;   //all disease name;
	CString m_sDiseaseInfo; //all disease-related information;
	double  m_dRthresholdAb;	//absolute value?

	__int64 m_nPrePts;
	__int64 m_nPrePtsRange;
	__int64 m_nPostPts;
	__int64 m_nPostPtsRange;//
	CPtrArray m_aMk;	       //real marker;	 
	INT_PTR m_nCrntMk;


	//backup;
	__int64 m_nBKPrePts;
	__int64 m_nBKPrePtsRange;
	__int64 m_nBKPostPts;
	__int64 m_nBKPostPtsRange;//
	CPtrArray m_aBkMk;	       //backup real marker;	 
 
	//processing
	int m_nSrtKey;


public:
	int reloadBkMarkPts(void);
	int setMarkPts2Bk(void);

	int addClassifyTrial(int nTrial,int Chnl, __int64 i64BC, __int64 i64E, double dSr, double dPreTrgTime);
	int reset();
	bool isSameTrigValue(int nValue, int nRange);
	int updatePostPtRange(int nPostPt, int nValue);
	int updatePrePtRange(int nPrePt, int nValue);
	int getTrigV(void);
	CString getName(void);
	int cleanMarkedPts(void);
	int getTrgMrkTrial(int indx);
	MarkTrigClass*  getMarkPt(int nIndex=-1);
	MarkTrigClass*  getMarkPt4Trl(int nTrial);
	MarkTrigClass*  getMarkPt4TrlMid(int nTrial, __int64 nID);
	MarkTrigClass*  findMarkPt4PtListID(int nListID);

	INT_PTR getTotalTrgMrkPts();
	INT_PTR getTotalTrgMrkPts4Trial(int nTrial);
	INT_PTR deleteMarker(INT_PTR nIndex);
	INT_PTR deleteMarker4TrgPtRng(const __int64 nTSPmin, const __int64 nTSPmax);
	int findTrial(const int nTrial);
	int getTrgPtsShft2Syn(__int64& nTSPmin, __int64& nTSPmax, __int64& nTSPmean);
	int getTrgPtsShft2SynTims(double& dTSPmin, double& dTSPmax, double& dTSPmean);
	CString getTrgPtsShiftTimeInfoPro(double& dTSPmin, double& dTSPmax, double& dTSPmean, __int64& nTSPmin, __int64& nTSPmax, __int64& nTSPmean);//p
	CString getTrgPtsShiftTimeInfoStd(double& dTSPmin, double& dTSPmax, double& dTSPmean, __int64& nTSPmin, __int64& nTSPmax, __int64& nTSPmean);//standard parameter;
	__int64 getMeanTrgShft2Syn(void);
	int setCurrentTrig(int i);
	int correctIndexE();
};
//int addMarkPt(int nTrial, const UINT uSample);

//#include <afxtempl.h>
 // 	friend class CDlgCWTsettings;
 // 	friend class CDlgGaborSettings;
 // 	friend class CDlgTrigManager;
 // 	friend class CDlgTrigSetup;
 // 	friend class CListTriggers;
	//friend class CMarkerManagerxj;
	//friend class CMarkerManager;
	//friend class CMEGData2Process;
	////friend class CMDTrial6Classify;
	//friend class CDlgAverager;
	//friend class CMEGDraw1background;
	//friend class CListBoxColorString;
	//friend class CListBoxColorStringMks;
	//friend class CDlgMegDataMarkxj;
	//friend class CCTF2006MEGRead4Triggers;
 //	friend class CDlgMEGDataImporter;
	//friend class CMEGDataxj;
	//friend class CMEGData6Classify;
	//friend class CCTF2005MEGRead1read;
	//friend class CListBoxMainClass;
	//friend class CListBoxSubType;
	//friend class CDlgDataSetTrialClassification;

	//friend class CDlgAverager;
	//friend class CDlgVolumLocalizeTime01;
	//friend class CDlgVolumLocalizeTime02;

	//friend class CDlgTimFreqTransformContinueSettings;
	//friend class CDlgTimFreqTransformBlockSettings;

	//friend class CDlgSpctmCohSet;
	//friend class CDlgCoherenceSettings;
	//friend class CDlgSpctmMultiTrlPrcs;

	//friend class CDlgVolumLocalizeSpctm;
