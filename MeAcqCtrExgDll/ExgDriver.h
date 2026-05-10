#pragma once

#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonToolDll\NeuromoreArray.h" //#include "NeuromoreArray.h"
#include "..\CommonToolDll\NeuromoreTime.h" //NeuromoreTime.h"
#include "..\SerialPortxjDll\MegSerialPortxj.h" //NeuromoreSerialPort.h"
#include "..\SerialPortxjDll\FaceMegSerialPortxj.h"
#include "..\CommonHardwareMesDll\AcqDriverxj.h"

#include "ExgDeviceBciOpenDaisy.h"
#include "ExgDeviceBciOpenCyton.h"
#include "ExgCommandOpenBci.h"
#include "DataPacketADS1299.h"


class  AFX_EXT_CLASS CExgDriver : public CAcqDriverxj {
public:
	CExgDriver();
	~CExgDriver();

public:
	CExgDeviceBci* m_pDeviceBci;// list to keep track of connected devices (index-matched with theh serial thread array below)
	CMegSerialPortxj*    m_pCom2openBci;// one thread per device
	double				 m_dSampleRate;

	//link to MEG
	CFaceMegSerialPortxj* m_pFaceMegSerialPort;
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CStimTrigxj* m_pStimTrigxj;
	CDialog* m_pDlgParent;

	int m_nWorkMode;
	int m_nAcqStage;

	//reading sensor status
	int m_nPauseReading;
	int m_bStopReadStatus;
	DWORD m_nBufPos4ReadStat;
	DWORD m_nBufPos4ParseStat;
	unsigned char m_ucBuf4Stat[READBUFSZ_OPENBCI]; //=COMREADERBUFLEN, READBUFSZ_OPENBCI
	CStringA m_DvcMsg;

	CWinThread* m_pWiThreadReadSnsStat;
	CWinThread* m_pWnThOpenBciMonit;
	CWinThread* m_pWnThOpenBciRecord;

	//reading data
	int m_nReadStreamMode;
	int m_bStopReadData;
	BOOL m_bFirstSample4Record;
	unsigned char m_ucBuf[READBUFSZ_OPENBCI]; //=COMREADERBUFLEN, READBUFSZ_OPENBCI
	
	DWORD m_nBufPos4Read;
	DWORD m_nBufPos4Parse;
	unsigned _int64  m_nParsPkg2Chnl;// outpos, processed, sent;

	//reading stream;
	uint32					m_uLastPacketIndex;
	CNeuromoreArray<uint32>	 m_uaElectrodeGain; //gain for raw valude scaling;

	PACKETStructX		m_PACKET;
	CDataPacketADS1299 m_pkgReceivedRaw;
	CDataPacketADS1299 m_pkgMissed;

	 int m_bUseOpenBciEegScaleDefault; // (micro-Volts/count) = 4.5 Volts / 24 gain / 24 bits(2^23 - 1);
	 double m_dAccLft4FillEmpty;
	 double m_dAccUp4FillEmpty;
	 double m_dAccFwd4FillEmpty;

	
	 // note: impedance values are transported via the EEG sensors //measure impedance;
	 double avgImpedance = 0.0;
	 uint32 avgCount = 0;

	// bool testPassed = true;

	 byte m_ucChnlSetVs[MAX_EEG_CHNL_OPENBCI][6]; //powerDown, gain, InpType,Bias, Srb2, Srb1;
	 byte m_ucImpdnCkVs[MAX_EEG_CHNL_OPENBCI][2]; //up to 16 channle, each has up to 6 parameters;


	 static CString s_gOpenBciComNameLast;

   
public:
	// enable/disable device driver
 	int cleanDevice();
 	int setAcqIntvlTimer();
	int loadDefaultChnlSet();

	OPENBCIPARAMV1* getChnlParam(int nC);
	int registDriverInfo(int nSet);
};

//static char cmds4ChnlSet[]  = {
//	'1', // Power Down :: (0)ON (default) (1)OFF
//	'6', // Gain :: (0) x1, (1) x2, (2) x4, (3) x6, (4) x8, (5) x12, (6) x24 (default)
//	'7', // Channel Input :: (0)Normal Electrode Input (default), (1)Input Shorted, 
//		//(2)Used in conjunction with BIAS_MEAS, (3)MVDD for supply measurement, 
//		//(4)Temperature Sensor, (5)Test Signal, (6)BIAS_DRP ... positive electrode is driver,
//		//(7)BIAS_DRN ... negative electrode is driver
//	'1', // BIAS :: (0) Yes (remove from BIAS), (1) No (include in BIAS, default)
//	'1', // SRB2 :: (0) Open (disconnect this inp0ut from SRB2), (1) Closed (connect this input to SRB2 (default);
//	'1'  // SRB1 :: (0) Disconnect ALL N inputs from SRB1 (default), (1) Connect ALL N inputs to SRB1
//}; //P pin->up raw pin (SRB1); N pin -> bottom raw pin (SRB2)




//	CThreadHandlerSerialportDeviceBci*mSerialHandlerThreads;// TODO use one thread for all serial handlers
//uint32					m_uNumPackets;
//OpenBciCyton8c3aPacket*		m_pH1n1C8A3f1Pkg33B;  
//double                  mAccValueLeft;
//double                  mAccValueUp;
//double                  mAccValueForward;


//float input1;
//int mintime;
//int cnt;
//unsigned char act_value;
//OUTPORTStruct out_ports[MAX_PORTS];
//INPORTStruct  in_ports[MAX_PORTS];

//brainBay;
//#include "NeuromoreSerialportDeviceBciHandler.h"
//#include "BrainBayDefs.h"