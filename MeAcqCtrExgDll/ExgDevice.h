#pragma once

#include "..\CommonSnsElectricDll\EEGelectrodexj.h"
#include "..\CommonSnsElectricDll\ManageEelectrodesxj.h"
#include "..\CommonToolDll\NeuromoreSensor.h" //NeuromoreSensor.h"
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\CommonToolDll\MeColor.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonHardwareMesDll\HdwrConfigxj.h"
#include "ExgCommandOpenBci.h"

#define MEACQMANAGE_DEVICE_OPENBCI_CYTON _T("MeAcqDeviceOpenBciCytonConfigSection")
#define MEACQMANAGE_DEVICE_OPENBCI_DAISY _T("MeAcqDeviceOpenBciDaisyConfigSection")

//
class  AFX_EXT_CLASS CExgDevice : public CHardWareInfoxj {// {

public:
	CExgDevice();
	virtual ~CExgDevice();

public:
	//temporal keep them;
	CString m_sOscAddress;
	CHdwrConfigxj*				m_pHwConfig;						// the device configuration (may be empty)Core::CString

public:
	virtual CExgDevice* Clone() = 0;

	virtual void Configure(CHdwrConfigxj* pHwConfig);
	bool IsConfigured() const { if (!m_pHwConfig) return false; return m_pHwConfig->m_bIsEnabled == true; }
	CHdwrConfigxj* GetConfig() const { return m_pHwConfig; }

	// get device system that controls this device (if any)
	bool HasDeviceDriver() const { return m_pDriver != NULL; }
	LPVOID GetDeviceDriver() const { return m_pDriver; }

	// base type
	virtual uint32 GetBaseType() const { return this->m_uDeviceType ; } //BASE_TYPE_ID

	virtual const char* GetUuid() const = 0;														// hardware property
	virtual uint32 GetType() const = 0;																// hardware property

	// extensive hardware name (but without vendor name)											   
	virtual const char* GetHardwareName() const = 0;												// hardware property

	// short device type name (a single lowercase word that describes the hardware type)			   
	virtual const char* GetTypeName() const = 0;													// hardware property

	// device timing stuff																			   
	virtual double GetLatency() const { return 0.0; }			// hardware property
	virtual double GetExpectedJitter() const { return 0.0; }			// hardware property
	virtual double GetTimeoutLimit() const { return 5.0; }			// hardware property

	// device id (continous index within devices of the same type)
	uint32 GetDeviceID() const { return m_uDeviceID; }
	void SetDeviceId(uint32 deviceId);

	// device name
	const CString& GetName() const { return m_sName; }//Core::CString
	void SetName(CString name) { m_sName = name; }//Core::CString

	// init/reset / update
	virtual void Init() {}
	virtual void Reset();
	virtual void Update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta);

	// if device is enabled/disabled
	bool IsEnabled() const;

	bool IsLocked()	const { return m_pLockOwner == NULL; }
	bool AcquireLock(void* owner);
	bool ReleaseLock(void* owner);

	// sync device channels to engine
	virtual void Sync(const CNeuromoreTime& time, bool usePadding = true);

	EState GetState() const { return m_nState; }
	virtual bool Connect() { if (m_nState != HWSTATE_DISCONNECTED) return false; m_nState = HWSTATE_IDLE; return true; }
	virtual bool Disconnect() { m_nState = HWSTATE_DISCONNECTED; return true; }
	bool IsConnected() const { return m_nState == HWSTATE_IDLE || m_nState == HWSTATE_STREAMING || m_nState == HWSTATE_TEST; }
	bool IsStreaming() const { return m_nState == HWSTATE_STREAMING; }
	bool IsTimeoutReached() const { return m_nState == HWSTATE_TIMEOUT; }
	void KeepAlive() { m_tInactivityDuration = 0; }

	//void setSensorParam(CMeAcgChannelxj* sensor);// , ESensorDirection direction = SENSOR_INPUT);

	uint32 GetNumSensors() const { return m_chnlGeomAry.Size(); }

	EPowerSupplyType GetPowerSupplyType() const { return m_nPowerSupplyType; }
	void SetPowerSupplyType(EPowerSupplyType type) { m_nPowerSupplyType = type; }

	bool HasBatteryIndicator() const { return m_nReceivedBatteryChargeLevel; }
	void SetBatteryChargeLevel(double normalizedBatteryLevel);
	double GetBatteryChargeLevel() const;

	virtual double GetCriticalBatteryLevel() const { return 0.25; }		// hardware property; less than one session remaining or sth.
	bool IsBatteryCritical() const;

	// wireless status
	virtual bool IsWireless() const { return false; }		// hardware property
	virtual bool HasWirelessIndicator() const { return m_nReceivedWirelessSignalQuality; }
	void SetWirelessSignalQuality(double normalizedQuality);
	double GetWirelessSignalQuality() const;

	virtual bool HasTestMode() const { return false; }
	virtual void StartTest() {}
	virtual void StopTest() {}
	virtual bool IsTestRunning() { return false; }

	// get highest latency accross all sensors
	double FindMaxLatency();

	// total number of bytes allocated for the sensors
	uint32 CalculateSensorMemoryUsage();

	// disable drift correction for all sensors
	void SetDriftCorrectionEnabled(bool enable = true);

	// default osc receive method
//	virtual void ProcessMessage(OscMessageParser* message) override;


public:
	void CollectSensors();
};

/*
1. this class has device parameter and driver function to simplify the complex relationship
between classess;



*/
//CMeAcgChannelxj* GetSensor(uint32 index) const { return m_chnlGeomAry[index]; }
//CMeAcgChannelxj* FindSensorByName(const CString name) const;// char* name) const;



//enum { BASE_TYPE_ID = 0x01 };
//CNeuromoreArray<CMeAcgChannelxj*>	m_aEegChnl;		//channels to accept data // neurosensor = EEG electrode
//CMeAcgChannelxj*					m_aAclChnlFwd;
//CMeAcgChannelxj*					m_aAclChnlUp;
//CMeAcgChannelxj*					m_aAclChnlLft;
//
////
//CMeAcqDataxj* m_pMegData;
//CMeAcqTrialxj* m_pMDTrial;
//CStimTrigxj* m_pStimTrigxj;

//enum ESensorDirection {
//	SENSOR_INPUT,
//	SENSOR_OUTPUT
//};
//int acgSns2chnl(int nTrial, __int64 nSample);
//CExgDevice(LPVOID deviceDriver);
//CManageEelectrodes ee;//setup;

//CNeuromoreArray<CEEGelectrodexj* >	mElectrodes;		// electrode positions for the neuro sensors
//CNeuromoreArray<CEEGelectrodexj* >	mDefaultElectrodes;	// default (original) electrode positions for the neuro sensors given by the device implementation

//
//int CExgDevice::acgSns2chnl(int nTrial, __int64 nSample)
//{
//	if ((!m_pHdwr) || (m_chnlGeomAry.Size() <= 0)) {
//		AfxMessageBox(_T("Initialize hardware sensors first!?"));
//		return false;
//	}
//
//	if (!m_pMegData) return false;
//	if (0 < m_pMegData->getTotalMEGChannel(false, false)) {
//		if (IDNO == AfxMessageBox(_T("Exist channels will be deleted?!"), MB_YESNO)) {
//			return false;
//		}
//	}
//
//	CMEGRecordInfoxj* pRcd = m_pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
//	pRcd->m_dSampleRate = pRcd->m_dBkSamplRate = m_dSamplingRate;
//
//	if (!m_pMegData->acqInitDataTrlChnlGeom(nTrial, nSample, &m_chnlGeomAry)) {
//		return false;
//	}
//	m_pMDTrial = m_pMegData->getTrialxj(0);
//
//	CMeAcgChannelxj** ppC = m_pMDTrial->getAllChannelPt();
//	int nTc = m_pMDTrial->getTotalChannel();
//	for (int c = 0; c < nTc; c++) {
//		m_aEegChnl.Add(ppC[c]);// add sensors to our lists
//		AddSensor(ppC[c]);
//	}
//
//	return true;
//	//to be done in sub-class
//	// create electrodes with default positions
//	//makeAcgSns();
//
//	//// copy original electrode configuration
//	//mDefaultElectrodes = mElectrodes;
//
//	//// create a sensor for each electrode
//	//const uint32 numSensors = mElectrodes.Size();
//	//for (uint32 i = 0; i < numSensors; ++i) {
//	//	// create sensor with the neuro headset sample rate
//	//	Sensor* sensor = new Sensor(mElectrodes[i].GetName(), GetSampleRate());
//
//	//	// set unique color for each sensor
//	//	sensor->GetChannel()->GetColor().SetUniqueColor(i);
//
//	//	// add sensors to our lists
//	//	m_aEegChnl.Add(sensor);
//	//	AddSensor(sensor);
//	//}
//}
//
//CMeAcgChannelxj* CExgDevice::AddSensor(ESensorDirection direction, const char* name, double sampleRate, bool isIrregularInput, double minValue, double maxValue, const char* unit, const Color& color)
//{
//	CMeAcgChannelxj* sensor;
//
//	// input does not have a stable sample rate
//	if (isIrregularInput == true)
//		sensor = new CMeAcgChannelxj(name, sampleRate, 0.0);
//	else
//		sensor = new CMeAcgChannelxj(name, sampleRate);
//
//	sensor->GetChannel()->SetMinValue(minValue);
//	sensor->GetChannel()->SetMaxValue(maxValue);
//	sensor->GetChannel()->SetUnit(unit);
//	sensor->GetChannel()->SetColor(color);
//
//	AddSensor(sensor, direction);
//
//	return sensor;
//}
// if device is input or output (maybe both)
//bool IsInputDevice() const { return mInputSensors.IsEmpty() == false; }
//bool IsOutputDevice() const { return mOutputSensors.IsEmpty() == false; }

// CNeuromoreArray<CMeAcgChannelxj*>		mInputSensors;					// references to all input sensors (writable to driver, readable from engine)		// keep using poitner here (or use reference)
//CNeuromoreArray<CMeAcgChannelxj*>		mOutputSensors;					// references to all readable sensors (readable from driver, writable from engine)	// keep using poitner here (or use reference)
//CNeuromoreArray<ChannelReader*>	mOutputReaders;					// output reader for reading the output sensor streams in the device or driver implementation	// TODO use Array<ChannelReader> here

//// input sensors: data from device to engine (input device)
//uint32 GetNumInputSensors() const { return mInputSensors.Size(); }
//CMeAcgChannelxj* GetInputSensor(uint32 index) const { return mInputSensors[index]; }

//// output sensors: data from engine to device (output device)
//uint32 GetNumOutputSensors() const { return mOutputSensors.Size(); }
//CMeAcgChannelxj* GetOutputSensor(uint32 index) const { return mOutputSensors[index]; }



//
//// Device Properties / Configuration
////
//class    AFX_EXT_CLASS DeviceConfig { //ENGINE_API
//public:
//	DeviceConfig() : mIsValid(false), m_bEnable(false), mDeviceType(INVALID_DEVICE_TYPEID), m_uDeviceID(CORE_INVALIDINDEX32) {}
//	//DeviceConfig(const Core::Json& jsonParser);
//	//DeviceConfig(const DeviceConfig& config) : DeviceConfig(config.mJson) {}
//	~DeviceConfig() {}
//
//	//DeviceConfig& operator= (const DeviceConfig &source) { mJson = source.mJson; Init(); return *this; }
//public:
//	//Core::Json mJson;
//	bool mIsValid;
//	bool m_bEnable;
//
//	// preparsed values for faster searching of definitions
//	CString m_sName;// Core::CString m_sName;
//
//	// type and name
//	CStringA m_sDeviceTypeName;
//	uint32 mDeviceType;
//	uint32 m_uDeviceID;
//
//protected:
//	virtual bool Init();
//public:
//
//	int check()
//	{
//		return 0;
//	}
//};


//
//bool DeviceConfig::Init() //CExgDevice::
//{
//	mIsValid = false;
//	m_bEnable = false;
//	mDeviceType = INVALID_DEVICE_TYPEID;
//	m_uDeviceID = CORE_INVALIDINDEX32;
//
//	if (INVALID_DEVICE_TYPEID == mDeviceType) {
//		TRACE("Error loading device definition: CExgDevice Type '%s' not found.", typeName);
//		return false;
//	}
//
//	//	// enable flag
//	//	Json::Item enableItem = rootItem.Find("enable");
//	//	if (enableItem.IsBool() == true)
//	//		m_bEnable = enableItem.GetBool();
//	//	else
//	//		m_bEnable = true;  // enable device by default
//
//	//	// device ID
//	//	Json::Item deviceNumberItem = rootItem.Find("deviceNumber");
//	//	if (deviceNumberItem.IsInt() == true) {
//	//		// convert device number into device ID (1-indexed to 0-indexed)
//	//		m_uDeviceID = deviceNumberItem.GetInt();
//	//		if (m_uDeviceID > 0)
//	//			m_uDeviceID -= 1;
//	//	} else {
//	//		m_uDeviceID = 0;
//	//	}
//
//	//	// name
//	//	Json::Item nameItem = rootItem.Find("name");
//	//	if (nameItem.IsCString() == true)
//	//		m_sName = nameItem.GetCString();
//	//}
//
//	mIsValid = true;
//
//	return true;
//}


//friend CExgDriver;

//CNeuromoreArray<CMeAcgChannelxj*>		m_aEeG;						// main sensor array: all the sensors the device provides							// TODO use Array<CMeAcgChannelxj> here
//CNeuromoreArray<CMeAcgChannelxj*>		m_aAcclt;			 // acceleration

//CMeAcgChannelxj*					m_pcAccForward;     //acceleration
//CMeAcgChannelxj*					m_pcmAccUp;			//acceleration
//CMeAcgChannelxj*					m_pcmAccLeft;        //acceleration
