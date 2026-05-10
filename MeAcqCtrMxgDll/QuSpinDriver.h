#pragma once
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonToolDll\NeuromoreTime.h" //NeuromoreTime.h"
#include "..\CommonHardwareMesDll\AcqDriverxj.h"

#include "QuSpinDevicexj.h"

class   AFX_EXT_CLASS CQuSpinDriver : public CAcqDriverxj {
public:
	CQuSpinDriver();
	~CQuSpinDriver();
public:
	CQuSpinDevicexj* m_pDeviceQuspin;// list to keep track of connected devices (index-matched with theh serial thread array below)
	CNeuromoreArray<QZFM4DTParamV1*> m_aCom2sns;// mSensors;sensor used by 
	int m_nCom2SnsCrnt;

	double m_dSampleRate;
	double m_dGain;

	//link to MEG
	CFaceMegSerialPortxj* m_pFaceMegSerialPort;
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CStimTrigxj* m_pStimTrigxj;
	CDialog* m_pDlgParent;

	int m_nWorkMode;
	int m_nAcqStage;
 	int m_bStopRead;
	int m_nPauseReading;
	CWinThread* m_pWiinThreadReadSnsStat;

public:
	int cleanDevice();
	virtual void* createDevice(uint32 deviceType);
	QZFM4DTParamV1* getMagsnsParam(int nId);
	int getMagsnsTotal();
	CMegSerialPortxj* getCom4Sns(int nId);
	int configSerialPort4Device(CMegSerialPortxj* pSp);
	int parseString2SnsStatus(CStringA& sDvcMsg, QZFM4DTParamV1* pZfm);
	int isQzfmAutoStartComplete();
	int isQzfmFieldZeroComplete();
	int isQzfmCalibrateComplete();
};
//	CMegSerialPortxj*    m_pCom2quspin;// one thread per device

