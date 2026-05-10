#pragma once
#include <math.h>
#include <float.h>
#include "../CommonDIDllxj/Fiducialxj.h"	
#include "../CommonSnsElectricDll/EEGelectrodexj.h" 
#include "../CommonSnsElectricDll/StimTrigxj.h"
#include "../CommonSnsElectricDll/MisceSnsrxj.h"
#include "..\CommonSnsMagneticDll\MegOpmxj.h"
#include "..\CommonSnsMagneticDll\MEGSensorxj.h" //'MEGSensorxj.h"
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonHardwareMesDll\AcqChnlGeomxj.h"
#include "..\CommonToolDll\NeuromoreTime.h"
#include "..\CommonToolDll\MeColor.h"


class AFX_EXT_CLASS CMeAcgChannel
{
public:
	CMeAcgChannel();
	~CMeAcgChannel();
public:
	//it should not be changed;
	double*   m_bkData;
	__int64  m_nBkSize;      //raw size;

	double *m_pData;
	__int64 m_i64TotalSamples;
	__int64 m_i64CurntSample;

	//acquisition hardware information
	CString m_sChnlTypeName;
	int	m_nChannelType;	// TYPE_MEG, TYPE_EEG, etc.
	int	m_nGeomType;	// GEOM_NONE etc.
	CHNL_GEOM01 m_Geom;

	int	m_nBalOrder;	        // balance order: 0, 1, 2, 3 (for real or ideal); 10, 11, 12, 13 (for adaptive coefficients)
	int	m_nNumBal;		        // number of balance coefficients

	MEG_BalInfo	*m_pBalance;	// Balance[NumBal] -- balance information

	//data;
	double m_fEpochTime;	//new added 2006 06 12

	int  m_nApplySnsGain2Data;

	int	m_nChannelNumber;	// physical channel in a/d multiplexed list order, Neuromag Logic channel
	int	m_nUnits;		    // physical quantity measured -- UNIT_TESLA, UNIT_VOLTS, etc.
	double	m_dScale;		// CTF: multiplier for data (when using integer types, only); Neuromag:Calibration from volts to units used */
	int 	m_nUnit_mul;		// neuromag:Unit multiplier exponent 

	CString	m_sNameRaw;  // channel name from raw;
 
	//for contour map displays;	201303
	double m_dMegCntMap2Dx;
	double m_dMegCntMap2Dy;

	double m_dEegCntMap2Dx;
	double m_dEegCntMap2Dy;

	CString	m_sNameShow; // channel name for display
	BOOL m_bSelect;
	BOOL m_bShow1TC;
	BOOL m_bGood1TC;
	__int64	m_nFlag;		// flag for editing, etc.

	int m_nMegListID;			//MEG sensor manager;
	int m_nEegListID;			//EEG sensor manager;

	//Neuromag	2014;
	int m_nLogicChnNo;
	double m_dMin;			 //digital minimum;
	double m_dMean;
	double m_dMax;			 //digital maximum;
	double m_dMaxAbsValue;
	
	//2020509 added for acq;
	double m_dPolarity[3];    //[polarity][selectB][selectC];
	double m_dStd[3];    //[std][selectB][selectC];
	double m_dEegImpOhm[3];  //[std][selectB][selectC];
	int m_nEegEmpListID;

	int m_nFreqBin;
	double* m_pFreqBinReal; //[m_nFreqBin]
	double* m_pFreqBinImg;
	double* m_pFreqBinPower;
	double* m_pFreqBinPhase;

	double m_dMinPhysical; //in units of physical dimension;   channel value min?
	double m_dMaxPhysical; //in units of physical dimension;   channel value max?

	CString m_sPhysicalDimensionUnit;
	CString m_sInfoExt;

	double	m_dAnalogHpFreq;	//HP: high-pass analog filter (Hz)
	double	m_dAnalogLpFreq;	//LP: low-pass analog filter frequency (Hz)
	double  m_dNotchFilter;		//notch filter;

	//Acq  for openBCI and other;
	double m_dAcqSampleRate; // support unique ampling rate (may be different from SR in data recordings);
	double m_dRealSampleRate; // support unique ampling rate (may be different from SR in data recordings);
	double m_dJitter; // expected jitter;
	double m_dLatency; // expected latency;
	BOOL m_bEnable; 

	BOOL m_bHasGain;
	int m_nGain;

	BOOL m_bUseInputType;
	CString m_sInputType;

	BOOL m_bHasBias;
	BOOL m_bSrb1;
	BOOL m_bSrb2;

	CString m_sUnit;		//such as acceleration, 
	COLORREF  m_nColor;

public:
	int _cleanTimeDataC(bool bBk);
	int _cleanGeomHw(void);
public:
	int initData(__int64 dwSample, bool bZero);
	int initDataBk(__int64 dwSample, __int64 nSampleBk, bool bZero);
	int reverseRawData(void);
	int backup2RawData(void);
	double* getDataWave(void);
	__int64 getTotalSample(void);
	double* getBkData(void);
	__int64 getBkDataSample(void);
	double getCurrentV(__int64 nSelectB, __int64 nSelectE);
	__int64 getSelectMinMeaMaxV(__int64 nSelectB, __int64 nSelectE, double* pdMin, double* pdMean, double* pdMax, double* pdRms);
	__int64 getSelectMinMeaMaxSdV(__int64 nSelectB, __int64 nSelectE, double* pdMin, double* pdMean, double* pdMax, double* pdRms, double* pdSd, double* pdMean2Sd);

	__int64 addV(double dData);
	__int64 addData1(__int64 nID, double dData);
	__int64 addData(__int64 dwSample, double *pData);
	__int64 addDataF(__int64 dwSample, float *pData);
	__int64 addDataL(__int64 dwSample, long *pData);  //CTF MEG
	__int64 addDataInt(__int64 dwSample, int *pData); //EDF format
	__int64 addDataInt4ID(__int64 nID, __int64 dwSample, int *pData); //EDF format
	__int64 addDataFscaleD(__int64 dwSample, float *pData, double dScale);
	__int64 setSizeData(__int64 dwSample, double* pData);
	int updateHDTrialDataL(const __int64 dwSample, long* pData);
	int applyMEGSnsrGainDir2Data(bool bOnce);

	CString traceDataInfo(void);
	__int64 getSelectData(double*& pSelectData, __int64 nSelectB, __int64 nSelectE);
	int chopSize4Select(__int64 nSize, int nDragDropMode, __int64 nSelectB, __int64 nSelectE);
	__int64 checkInitData4MontageIr();
	int _initGeomHw(int nGoemType);
	int getMegChnlNumBal();
	MEG_BalInfo* getMegBalInf();

};

//CGeomxj* m_pGeomBsc;
//union {
//	CMEGSensorxj*    pMsns;	// MEG sensor geometry, including balance coefficients
//	CEEGelectrodexj* pEetd;	// EEG sensor geometry structure
//	CStimTrigxj* pStimTrig; //Stimulation*	 pVcmp;  // 'TRUE' if no sensor geometry (as in either MEG or EEG)
//	CMisceSnsrxj*	 pMisc;  //other miscesensors;
//}m_Geom;
//m_pdStduV = NULL;
//m_pdPolarity = NULL;
//m_ppdChnlBinPower = NULL;