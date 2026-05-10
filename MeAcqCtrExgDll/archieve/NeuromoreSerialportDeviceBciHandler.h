#pragma once
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "..\SerialPortxjDll\MegSerialPortxj.h" //#include "NeuromoreSerialPort.h"
#include "NeuromoreOpenBciCommand.h"
#include "NeuromoreDeviceOpenBciDaisy.h"

class  AFX_EXT_CLASS CThreadHandlerSerialportDeviceBci : public CWinThread {
public:
	CThreadHandlerSerialportDeviceBci();
	~CThreadHandlerSerialportDeviceBci();

public:
	CNeuromoreDeviceBci*	 mDevice;
	CMegSerialPortxj*		 mSerialPort;
	bool					mIsConnected;
	CNeuromoreTimerx*		mTimer;

	uint32					mLastPacketIndex;
	double					mSampleRate;

	OpenBCIStreamPacket		mStreamPacket;
	CNeuromoreArray<uint32>		mElectrodeGainSettings; //gain for raw valude scaling;
	double                  mAccValueLeft;
	double                  mAccValueUp;
	double                  mAccValueForward;

	int m_bStop;
 	uint32					mNumPackets;

	// acq data 
	//__int64 m_nSampleMax;
	//__int64 m_nSampleCurnt;

	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CStimTrigxj* m_pStimTrigxj;
	CDialog* m_pDlgParent;

public: //thread call;
	virtual BOOL InitInstance();//add for winThread
	virtual int Run();// void run(); change for windows;
	void quit();
	void wait();

public:// slots are specific for Qt!
	void ReadStream();
	void Disconnect();	
	
	
public:	
	int checkInitComDvc(CMegSerialPortxj* port, CNeuromoreDeviceBci* headset);
	bool Connect();
 
	// serial commands
	bool ConfigureChannels(CHdwrConfigxj* pHwConfig);
	bool getChannelConfig(CString& outConfig);
	bool SendChannelCommands(uint32 index, bool enabled, uint32 gain, uint32 inputType, bool bias, bool srb2, bool srb1);
	bool SendChannelPowerCommands(uint32 index, bool enabled);

	bool SendStartCommand();
	bool SendStopCommand();
	bool SendResetCommand();

	// process data from an incoming stream packet
	void ReadStreamPacketProcess(const OpenBCIStreamPacket& packet);
	bool ReadStreamPacket(OpenBCIStreamPacket* data);
};

