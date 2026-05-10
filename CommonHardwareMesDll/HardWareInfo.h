#pragma once
//#include "..\MeAcqDataDllxj\MeAcqDataxj.h";
//#include "..\CommonSnsMagneticDll\MegOpmxj.h"
#include "..\CommonToolDll\NeuromoreArray.h"
#include "..\CommonToolDll\NeuromoreTimerx.h"
#include "HardwareDeviceDefinexj.h"
#include "AcqChnlGeomxj.h"


class   AFX_EXT_CLASS CHardWareInfo
{
public:
	CHardWareInfo();
	~CHardWareInfo();
public:
	int m_uVendorID;
	int m_uProductID;
	DEVICE_LINK_TYPE m_uDeviceType;  //hardware module/model
	int m_uDeviceID;    //device id for multi device support

	CString m_sName;

	//int m_uDeviceType;
	CString m_sHdwChnlModuleName;

	int m_nChnlCrnt;
	CNeuromoreArray<CAcqChnlGeomxj*>		m_chnlGeomAry;// mSensors;					// sensor used by 							// TODO use Array<CNeuromoreSensor> here
	CNeuromoreArray<CAcqChnlGeomxj*>		m_acgRaw;// mSensors; acqusition-channel-geometry  created by device originally							// TODO use Array<CNeuromoreSensor> here
	double m_dSamplingRate;//bci device;

	CStimTrigxj* m_pStimTrig;


	void*						m_pLockOwner;						// exclusive access to device (for output devices)
	int m_bDriverEnable;
	LPVOID		m_pDriver;					// CNeuromoreDriverpointer to the driver responsible for this device / may be NULL, i.e. osc-only devices like Muse 

	EState						m_nState;							// device state
	CNeuromoreTime				m_tInactivityDuration;			// timeout timer during streaming

	EPowerSupplyType			m_nPowerSupplyType;				// current supply (can change during runtime)
	double						m_dBatteryChargeLevel;			// normalized charge state of battery (0..1)
	BOOL						m_nReceivedBatteryChargeLevel;	// false until SetBatteryChargeLevel was called with valid level
	//bool						mEmitBatteryEvent;
	double						m_dWirelessSignalQuality;			// normalized wireless signal quality (0..1)
	BOOL						m_nReceivedWirelessSignalQuality;	// false until SetWirelessSignalQuality was called with valid level
	int m_nBatteryCritical;
	int m_nClassLevel;

	ME_MODALITY4USAGEX m_nModality4Usage;

	static CString m_sPath2HardwareInf;
public:
	int cleanGeom();
	int deleteChnlGeom(int nId);
	virtual int makeAcgSns(DEVICE_LINK_TYPE nDeviceType);
	int checkHardwareGeom();

	CAcqChnlGeomxj*  addSns(CString sName, int nType, int nRaw);
	CAcqChnlGeomxj* getSelectChnlGeom(int nListID);
	CAcqChnlGeomxj* getChnlGeom(int nId);
};

//CPtrArray m_pChnlGeom;	//CAcqChnlGeomxj*

 //	int m_nChnlTotal;
	//CAcqChnlGeomxj *m_pChGeom[MAX_ME_CHNL];
///: m_sPath2HardwareInf()
//m_nChnlTotal = 0;
//for (int i = 0; i < MAX_ME_CHNL; i++) {
//	m_pChGeom[i] = NULL;
//}