#include "stdafx.h"
#include "ExgDevice.h"


CExgDevice::CExgDevice()
: m_sOscAddress(_T(""))
{
	m_uDeviceID = CORE_INVALIDINDEX32;
	m_nModality4Usage = MODALITY4USAGE_EEG;//default;

	m_sName = "OpenBci";
	m_nState = HWSTATE_DISCONNECTED;
	m_pLockOwner = NULL;
	m_tInactivityDuration = 0;

	m_nPowerSupplyType = POWERSUPPLY_UNKNOWN;
	m_dBatteryChargeLevel = 0.0;
	m_nReceivedBatteryChargeLevel = false;

	m_dWirelessSignalQuality = 0.0;
	m_nReceivedWirelessSignalQuality = false;
	m_pDriver = NULL;
	m_pHwConfig = NULL;

	//m_pMegData = NULL;
	//m_pTrialMonit = NULL;
	//m_pStimTrigxj = NULL;

	m_pDriver = NULL;

}
 

// destructor
CExgDevice::~CExgDevice()
{
	//LogDetailedInfo("Destructing device ...");

	if (m_nBatteryCritical == true);
		//EMIT_EVENT( OnClearWarning (Notifications::WARNING_DEVICE_POWERSTATECRITICAL) );

	//data are assumed to be transferred or stored if necessary
	//m_aEegChnl.SetAll(NULL);
	//m_aEegChnl.Free();
	//m_aAclChnlFwd = NULL;
	//m_aAclChnlLft = NULL;
	//m_aAclChnlUp = NULL;
	//DestructArray(m_aEegChnl); 
	//DestructArray(mOutputReaders);

	// clear only (sensors were owned by the m_aEegChnl array)
	//mInputSensors.Clear();
	//mOutputSensors.Clear();

	m_pDriver = NULL;
}


// device config constructor
//DeviceConfig::DeviceConfig(const Json& jsonParser)
//{
//	mJson = jsonParser;
//	Init();
//}


void CExgDevice::Configure(CHdwrConfigxj* pHwConfig)
{
	m_pHwConfig = pHwConfig;
	if (!m_pHwConfig) return;

	if (m_pHwConfig->m_bIsValid == false || m_pHwConfig->m_bIsEnabled == false)
		return;

	//mConfig = config;

	// set device parameters from configuration
	m_sName = m_pHwConfig->m_sSectionHdwrModel;// m_sName;
	m_uDeviceID = m_pHwConfig->m_nDeviceID;// .m_uDeviceID;
}


// set device ID and prepare osc prefix
void CExgDevice::SetDeviceId(uint32 deviceId)
{
	m_uDeviceID = deviceId;

	// update osc address
	 m_sOscAddress.Format(_T("/%s/%i/*"), GetTypeName(), m_uDeviceID);
}


// reset device
void CExgDevice::Reset()
{
	// reset all sensors
	//const uint32 numSensors = m_aEegChnl.Size();
	//for (uint32 i = 0; i < numSensors; ++i) {
	//	m_aEegChnl[i]->reset4record();

	//}

	m_nReceivedBatteryChargeLevel = false;
	m_nReceivedWirelessSignalQuality = false;
	m_dBatteryChargeLevel = 0.0;
	m_dWirelessSignalQuality = 0.0;

	// reset all output readers
	//const uint32 numReaders = mOutputReaders.Size();
	//for (uint32 i = 0; i<numReaders; ++i)
	//	mOutputReaders[i]->Reset();
}


// update the sensors
void CExgDevice::Update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta)
{
	m_tInactivityDuration += delta;

	// enter timeout state
	if (m_tInactivityDuration.InSeconds() > GetTimeoutLimit()) {
		m_nState = HWSTATE_TIMEOUT;
 	}

	// do not update sensors if system is disabled
	if (IsEnabled() == false)
		return;

	// update all sensors
	bool receivedData = false;
	//const uint32 numSensors = m_aEegChnl.Size();
	//for (uint32 i = 0; i < numSensors; ++i) {
	//	CMeAcgChannelxj* sensor = m_aEegChnl[i];

	//	// update the sensor
	//	sensor->update(elapsed, delta);
	//	const double sampleRate = sensor->m_dRealSampleRate;// GetSampleRate();

	//	// set the latency of the sensor to (average_burst_overhead / 2 + transmission_latency)
	//	//uint32 burstSize = sensor->CalculateAverageBurstSize();
	//	//if (burstSize <= 1) {
	//	//	const double latency = GetLatency();
	//	//	sensor->SetLatency(latency);
	//	//} else {
	//	//	// calculate burst duration, set to zero in case sample rate is 0
	//	//	double burstDuration = 0.0;
	//	//	if (sampleRate > epsilonx)
	//	//		burstDuration = (burstSize - 1) / sensor->GetSampleRate();

	//	//	const double totalLatency = burstDuration / 2.0 + GetLatency();
	//	//	sensor->SetLatency(totalLatency);
	//	//}

	//	// set flag so we know if any data was received
	//	//receivedData |= (sensor->mInputChannel.Size() > 0);// GetInput()->GetNumNewSamples() > 0);

	//	// apply device jitter value for all sensors
	//	sensor->m_dJitter = GetExpectedJitter();// SetExpectedJitter(GetExpectedJitter());
	//}


	// reset inactivity timer
	if (receivedData == true)
		m_tInactivityDuration = 0;

	// state change
	switch (m_nState) {
		case HWSTATE_IDLE:
			// start streaming: go from IDLE to STREAMING as soon as the first data is received
			if (receivedData) {
				// TODO sync only the device to the engine instead of doing a full engine resync
				//GetEngine()->SyncAsync();
				Sync(elapsed, false);
			}
			break;

		case HWSTATE_STREAMING:
			break;

			// other states not used here yet
		case HWSTATE_TEST:
			break;
		case HWSTATE_TIMEOUT:
			break;
		case HWSTATE_DISCONNECTED:
			break;
		case HWSTATE_ERROR:
			break;
	}

	// jump-set the state to streaming as we received data (allow this from any current state!)
	if (receivedData) {
		m_nState = HWSTATE_STREAMING;
 	}

	// update output readers
	//const uint32 numReaders = mOutputSensors.Size(); // mOutputReaders.Size();
	//for (uint32 i = 0; i<numReaders; ++i)
	//	mOutputReaders[i]->Update();

	//// emit battery warning
	//if (mBatteryCritical == true && mEmitBatteryEvent == true)
	//{
	//	mEmitBatteryEvent = false;
	//
	//	CString message;
	//	message.Format("%s battery low", GetName().AsChar());
	//	CString description;
	//	description.Format("CExgDevice \'%s\' has reached critical battery state of %.0f%%.", GetName().AsChar(), GetBatteryChargeLevel() * 100.0);
	//	
	//	//EMIT_EVENT( OnWarning (Notifications::WARNING_DEVICE_POWERSTATECRITICAL, message.AsChar(), description.AsChar()) );
	//}

}


bool CExgDevice::IsEnabled() const
{
	//if (HasDeviceDriver() == true)
	//	return mDeviceDriver->IsEnabled();
	if (m_pDriver) {
		return m_bDriverEnable;
	}

	return false;
}


bool CExgDevice::AcquireLock(void* owner)
{
	if (m_pLockOwner != NULL && m_pLockOwner != owner) {
		return false;
 	}

	m_pLockOwner = owner;

	return true;
}


bool CExgDevice::ReleaseLock(void* owner)
{
	//CORE_ASSERT(m_pLockOwner == owner);

	if (owner != m_pLockOwner) {
		return false;

	}

	m_pLockOwner = NULL;

	return true;
}


// sync all device sensors 
void CExgDevice::Sync(const CNeuromoreTime& time, bool usePadding)
{
	// TODO sync inputs/outputs differently?
	//const uint32 numSensors = m_aEegChnl.Size();
	//for (uint32 s = 0; s < numSensors; ++s) {
	//	m_aEegChnl[s]->sync(time, usePadding);
 //	}
}

void CExgDevice::SetBatteryChargeLevel(double normalizedBatteryLevel)
{
	// set flag to true after we received a valid non-zero charge level
	if (normalizedBatteryLevel > 0.0)
		m_nReceivedBatteryChargeLevel = true;

	// use hysteresis so it doesn't jitter if there is noise in the signal
	if (abs(m_dBatteryChargeLevel - normalizedBatteryLevel) > 0.011) // >1%
		m_dBatteryChargeLevel = normalizedBatteryLevel;
}


double CExgDevice::GetBatteryChargeLevel() const
{
	if (m_nPowerSupplyType == POWERSUPPLY_BATTERY &&
		HasBatteryIndicator() == true && m_nReceivedBatteryChargeLevel == true) {
		return m_dBatteryChargeLevel;
	} else if (m_nPowerSupplyType == POWERSUPPLY_LINE) {
		return 1.0;
	} else {
		return 0.0;	// default value
	}
 }


bool CExgDevice::IsBatteryCritical() const
{
	if (m_nPowerSupplyType == POWERSUPPLY_BATTERY &&
		HasBatteryIndicator() == true &&
		m_nReceivedBatteryChargeLevel == true) {
		return (m_dBatteryChargeLevel <= GetCriticalBatteryLevel());
	}

	return false;
}


double CExgDevice::GetWirelessSignalQuality() const
{
	if (IsWireless() && HasWirelessIndicator())
		return m_dWirelessSignalQuality;
	else
		return 0.0;
}


void CExgDevice::SetWirelessSignalQuality(double normalizedQuality)
{
	// set flag to true after we received a valid non-zero charge level
	if (normalizedQuality > 0.0)
		m_nReceivedWirelessSignalQuality = true;

	m_dWirelessSignalQuality = normalizedQuality;
}


// enable/disable drift correction of all sensors
void CExgDevice::SetDriftCorrectionEnabled(bool enable)
{
	//const uint32 numSensors = m_aEegChnl.Size();
	//for (uint32 s = 0; s < numSensors; ++s) {
	//	m_aEegChnl[s]->setDriftCorrectEnable(enable);// SetDriftCorrectionEnabled(enable);
 //	}
}



// default processor for osc messages
//void CExgDevice::ProcessMessage(OscMessageParser* message)
//{
//	if (IsEnabled() == false)
//		return;
//
//	// battery message
//	if (message->MatchAddress("/*/*/batt") == true) {
//		float level = 0.0;
//		(*message) >> level;
//		m_dBatteryChargeLevel = level;
//	}
//}


// get highest latency accross all sensors
double CExgDevice::FindMaxLatency()
{
	const uint32 numSensors = m_chnlGeomAry.Size();// m_aEegChnl.Size();

	double maxLatency = 0.0;
	for (uint32 i = 0; i < numSensors; ++i) {
		OPENBCIPARAMV1* pParam = (OPENBCIPARAMV1*)m_chnlGeomAry[i]->pExData; ASSERT(pParam);//
		if (!pParam) continue;

		maxLatency = max(maxLatency, pParam->dLatency);// m_chnlGeomAry[i]->dLatency);// GetLatency());
	}

	return maxLatency;
}


// total number of bytes allocated for the sensors
uint32 CExgDevice::CalculateSensorMemoryUsage()
{
	uint32 numBytes = 0;

	//const uint32 numSensors = m_aEegChnl.Size();
	//for (uint32 i = 0; i<numSensors; ++i) {
	//	//ChannelBase* channel = m_aEegChnl[i]->GetChannel();
	//	//numBytes += channel->CalculateMemoryAllocated(false);
	//}

	return numBytes;
}


//// find sensor by name
//CMeAcgChannelxj* CExgDevice::FindSensorByName(const CString name) const // char* name) const
//{
//	const uint32 numSensors = m_aEegChnl.Size();
//	for (uint32 i = 0; i<numSensors; ++i) {
//		if (0 == m_aEegChnl[i]->m_sNameShow.Compare(name)) { //== true)
//			return m_aEegChnl[i];
//		}
//	}
//
//	return NULL;
//}
