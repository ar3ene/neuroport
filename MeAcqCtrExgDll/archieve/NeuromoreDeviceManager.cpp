#include "stdafx.h"
#include "NeuromoreDeviceManager.h"

// constructor
CNeuromoreManageDeviceDrive::CNeuromoreManageDeviceDrive()
{
	//LogDetailedInfo("Constructing device manager ...");

	// reserve memory
	mTempOscAddressPattern.Preallocate(2048);

	// registers itself as catch-all osc receiver, so it can automatically create osc devices
	//GetOscMessageRouter()->RegisterCatchAllReceiver(this);

	// enable autoremoval by default
	mRemoveInactiveDevices = true;
}


// destructor
CNeuromoreManageDeviceDrive::~CNeuromoreManageDeviceDrive()
{
	//LogDetailedInfo("Destructing device manager ...");

	// unregister itself as catch all osc receiver
	//GetOscMessageRouter()->UnregisterReceiver(this);

	//
	// remove all devices
	//

	// copy list of device we have to remove (because device list will be modified during the process)
	const uint32 numDevices = m_pDeviceBci.Size();
	CNeuromoreArray<CNeuromoreDevice*> devices = m_pDeviceBci;
	for (uint32 i = 0; i<numDevices; ++i) {
		// call remove first
		RemoveDevice(devices[i]);
	}
	m_pDeviceBci.Clear();

	mAddLock.lock();
	DestructArray(mDevicesToAdd);
	mAddLock.unlock();

	mRemoveLock.lock();
	DestructArray(mDevicesToRemove);
	mRemoveLock.unlock();

	//
	// remove all device drivers
	//

	DestructArray(mDeviceDrivers);

	//
	// remove registered device types
	//
	DestructArray(mRegisteredDeviceTypes);
}


// initialize device manager
bool CNeuromoreManageDeviceDrive::Init()
{
	return true;
}


// main update loop
void CNeuromoreManageDeviceDrive::Update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta)
{
	//mFpsCounter.BeginTiming();

	// check for inactive devices and remove them (if feature is enabled)
	if (mRemoveInactiveDevices == true)
		RemoveInactiveDevices();

	// add new devices 
	mAddLock.lock();
	const uint32 numDevicesToAdd = mDevicesToAdd.Size();
	for (uint32 i = 0; i<numDevicesToAdd; ++i)
		AddDevice(mDevicesToAdd[i]);
	mDevicesToAdd.Clear();
	mAddLock.unlock();

	// remove devices 
	mRemoveLock.lock();
	const uint32 numDevicesToRemove = mDevicesToRemove.Size();
	for (uint32 i = 0; i<numDevicesToRemove; ++i)
		RemoveDevice(mDevicesToRemove[i]);
	mDevicesToRemove.Clear();
	mRemoveLock.unlock();

	// update device systems
	const uint32 numDrivers = mDeviceDrivers.Size();
	for (uint32 i = 0; i<numDrivers; ++i)
		mDeviceDrivers[i]->Update(elapsed, delta);

	// update devices
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i)
		m_pDeviceBci[i]->Update(elapsed, delta);

	//mFpsCounter.StopTiming();
}


// register a device using an unitialized instance
void CNeuromoreManageDeviceDrive::RegisterDeviceType(CNeuromoreDevice* prototype)
{
	//LogDetailedInfo("Registering device prototype ...");

	// add only if there is no such device yet
	if (GetRegisteredDeviceType(prototype->GetType()) == NULL) {
		mRegisteredDeviceTypes.Add(prototype);

		//LogInfo("CNeuromoreDevice prototype '%s' registered", prototype->GetHardwareName());
	} else {
		delete prototype;
	}
}


// unregister a device type, deletes the prototype device
void CNeuromoreManageDeviceDrive::UnregisterDeviceType(uint32 typeID)
{
	//LogDetailedInfo("Unregistering device prototype ...");

	// iterate over registered device prototype and remove the one with the matching ID
	const uint32 numDevice = mRegisteredDeviceTypes.Size();
	for (uint32 i = 0; i<numDevice; ++i) {
		if (mRegisteredDeviceTypes[i]->GetType() == typeID) {
			// destruct device
			delete mRegisteredDeviceTypes[i];

			// delete array object
			mRegisteredDeviceTypes.Remove(i);

			//LogInfo("CNeuromoreDevice prototype unregistered");

			// done
			return;
		}
	}
}


// search for the device prototype with the matching id
const CNeuromoreDevice* CNeuromoreManageDeviceDrive::GetRegisteredDeviceType(uint32 typeID)
{
	const uint32 numDevice = mRegisteredDeviceTypes.Size();
	for (uint32 i = 0; i<numDevice; ++i) {
		if (mRegisteredDeviceTypes[i]->GetType() == typeID)
			return mRegisteredDeviceTypes[i];
	}

	return NULL;
}


// run device detection once
int CNeuromoreManageDeviceDrive::DetectDevices()
{
	const uint32 numDrivers = mDeviceDrivers.Size();
	for (uint32 i = 0; i<numDrivers; ++i) {
		CNeuromoreDriver* driver = mDeviceDrivers[i];
		driver->DetectDevices();
	}

	return numDrivers;
}

// enable/disable device autodetection in all device drivers that support it
void CNeuromoreManageDeviceDrive::SetAutoDetectionEnabled(bool enable)
{
	//if (enable == true)
	//	;//LogDetailedInfo("Enabling device auto detection ...");
	//else
	//;//LogDetailedInfo("Disabling device auto detection ...");

	const uint32 numDrivers = mDeviceDrivers.Size();
	for (uint32 i = 0; i< numDrivers; ++i) {
		CNeuromoreDriver* driver = mDeviceDrivers[i];
		if (driver->HasAutoDetectionSupport())
			driver->SetAutoDetectionEnabled(enable);
	}
}


// check if a driver is currently searching for devices
bool CNeuromoreManageDeviceDrive::IsDetectionRunning()
{
	const uint32 numDrivers = mDeviceDrivers.Size();
	for (uint32 i = 0; i<numDrivers; ++i) {
		CNeuromoreDriver* driver = mDeviceDrivers[i];
		if (driver->HasAutoDetectionSupport())
			if (driver->IsDetectionRunning())
				return true;
	}

	return false;
}


// check if any of the devices is in test mode
bool CNeuromoreManageDeviceDrive::IsDeviceTestRunning()
{
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i)
		if (m_pDeviceBci[i]->IsTestRunning() == true)
			return true;

	return false;
}


// check if any of the devices is in test mode
bool CNeuromoreManageDeviceDrive::IsDevicePowerOk()
{
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i)
		if (m_pDeviceBci[i]->IsBatteryCritical() == true)
			return false;

	return true;
}



// add a new device
void CNeuromoreManageDeviceDrive::AddDevice(CNeuromoreDevice* device)
{
	//LogDetailedInfo("Adding device ...");

	// get unique device id, if needed
	if (device->GetDeviceID() == CORE_INVALIDINDEX32) {
		uint32 freeId = FindFreeDeviceId(device->GetType());
		device->SetDeviceId(freeId);
	} else {
		// check if device id is unique, can't add another device of this type and id
		if (FindDeviceByType(device->GetType(), device->GetDeviceID()) != NULL) {
			uint32 freeId = FindFreeDeviceId(device->GetType());
			//LogError("Can't add device '%s': a device of type '%s' with ID %i already exists - changing ID to %i to avoid clash.", device->GetName().AsChar(), device->GetTypeName(), device->GetDeviceID(), freeId);
			device->SetDeviceId(freeId);
		}
	}

	// configure device if not already (and if possible)
	if (device->IsConfigured() == false && HasDeviceConfigForDevice(device->GetType(), device->GetDeviceID())) {
		CHdwrConfigxj* config = FindDeviceConfigForDevice(device->GetType(), device->GetDeviceID());
		device->Configure(config);
	}

	// set device name, if not already
	if (device->GetName().IsEmpty() == true) {
		// format as "HardwareName (ID)", if ID>0
		if (device->GetDeviceID() == 0)
			device->SetName(device->m_sName);// GetHardwareName());
		else {
			CString tmpStr; tmpStr.Format(_T("%s (%i)"), device->m_sName, device->GetDeviceID());
			device->SetName(tmpStr);// .AsChar());
		}
	}


	// add device
	m_pDeviceBci.Add(device);

	// fire events
	//EMIT_EVENT(OnDeviceAdded(device));

	//CString message;		message.Format("%s connected", device->GetName().AsChar());
	//CString description; description.Format("The device '%s' connected sucessfully.", device->GetName().AsChar());
	//EMIT_EVENT( OnInfo(Notifications::INFO_DEVICE_CONNECTED, message.AsChar(), description.AsChar()) );

	// if device is a headset.. set it as the active one
	//if (device->GetBaseType() == BciDevice::BASE_TYPE_ID)
	//	GetEngine()->SetActiveBci(static_cast<BciDevice*>(device));

	//// Auto Sync: schedule an engine sync (doesn't disturb a running session)
	//if (GetEngine()->GetAutoSyncSetting() == true)
	//	GetEngine()->SyncAsync();

	//LogInfo("CNeuromoreDevice '%s' added", device->GetHardwareName());
}


// add the device during the next update call
void CNeuromoreManageDeviceDrive::AddDeviceAsync(CNeuromoreDevice* device)
{
	//LogDetailedInfo("Adding device async ...");

	mAddLock.lock();

	mDevicesToAdd.Add(device);

	// register device as osc message receiver
	//GetOscMessageRouter()->RegisterReceiver(device);

	mAddLock.unlock();
}


// remove the given device
void CNeuromoreManageDeviceDrive::RemoveDevice(CNeuromoreDevice* device)
{
	CString name = device->m_sName;// GetHardwareName();
	//LogInfo("Removing '%s' device ...", name.AsChar());

	// get the index of the device and return if it is not in anymore
	const uint32 index = m_pDeviceBci.Find(device);
	if (index == CORE_INVALIDINDEX32) {
		//LogError("Cannot remove device. CNeuromoreDevice is not part of the core manager.");
		return;
	}

	// 1) change active headset before removing
	// if device is the current active headset, we try to find another one we can select
	//if (GetEngine()->GetActiveBci() == device) {
	//	CNeuromoreDevice* deviceToSelect = NULL;

	//	// find a headset in the device list that is not the one we are removing
	//	const uint32 numDevices = m_pDeviceBci.Size();
	//	for (uint32 i = 0; i<numDevices; ++i) {
	//		if (m_pDeviceBci[i] == device)
	//			continue;

	//		if (m_pDeviceBci[i]->GetBaseType() == BciDevice::BASE_TYPE_ID)
	//			deviceToSelect = m_pDeviceBci[i];
	//	}

	//	// found a device?
	//	if (deviceToSelect != NULL) {
	//		BciDevice* bciDevice = static_cast<BciDevice*>(deviceToSelect);
	//		GetEngine()->SetActiveBci(bciDevice);
	//	} else {
	//		// no more device we can select: select none
	//		GetEngine()->SetActiveBci(NULL);
	//	}
	//}

	//// 2) fire pre-event
	//EMIT_EVENT(OnRemoveDevice(device));

	// 3) unregister device from the osc message router
//	GetOscMessageRouter()->UnregisterReceiver(device);

	// 5) remove the device from manager
	m_pDeviceBci.Remove(index);

	// 6) deallocate device
	delete device;

	// 7) fire post-events
	//EMIT_EVENT(OnDeviceRemoved(device));

	//CString message;		message.Format("%s disconnected", name.AsChar() );
	//CString description; description.Format("The device '%s' has been disconnected.", name.AsChar() );
	//EMIT_EVENT( OnInfo(Notifications::INFO_DEVICE_CONNECTED, message.AsChar(), description.AsChar()) );

	//LogDetailedInfo("CNeuromoreDevice removed");
}


// add the device during the next update call
void CNeuromoreManageDeviceDrive::RemoveDeviceAsync(CNeuromoreDevice* device)
{
	//LogInfo("Removing '%s' device ...", device->GetHardwareName());

	mRemoveLock.lock();

	mDevicesToRemove.Add(device);

	mRemoveLock.unlock();

	//LogDetailedInfo("CNeuromoreDevice removal scheduled");
}


// check for devices that have timed out, and schedule them for async removal
void CNeuromoreManageDeviceDrive::RemoveInactiveDevices()
{
	// iterate through devices and remov devices that are inactive for at last $seconds seconds
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i) {
		CNeuromoreDevice* device = m_pDeviceBci[i];

		if (device->IsTimeoutReached()) {
			//LogDetailedInfo("CNeuromoreDevice '%s' timed out. Adding it to async removal queue ...", device->GetHardwareName());
			mDevicesToRemove.Add(device);
		}
	}
}


// find the highest latency of all device sensors
double CNeuromoreManageDeviceDrive::FindMaximumLatency()
{
	// iterate through devices and find the maximum transmission delay
	const uint32 numDevices = m_pDeviceBci.Size();

	double maxLatency = 0;
	for (uint32 i = 0; i<numDevices; ++i) {
		maxLatency = max(maxLatency, m_pDeviceBci[i]->FindMaxLatency());
	}

	return maxLatency;
}


// synchronize all sensors of all devices so the next sample that is received falls on the given relative time
void CNeuromoreManageDeviceDrive::SyncDevices(double syncTime)
{
	const uint32 numDevices = m_pDeviceBci.Size();

	for (uint32 i = 0; i<numDevices; ++i) {
		CNeuromoreDevice* device = m_pDeviceBci[i];
		device->Sync(syncTime);
	}
}


// reset all device sensors and queues (dont reset connection)
void CNeuromoreManageDeviceDrive::ResetDevices()
{
	const uint32 numDevices = m_pDeviceBci.Size();

	for (uint32 i = 0; i<numDevices; ++i) {
		CNeuromoreDevice* device = m_pDeviceBci[i];
		device->Reset();
	}
}


// get number of devices of this type
uint32 CNeuromoreManageDeviceDrive::FindNumDevicesByType(uint32 deviceTypeID)
{
	uint32 numFound = 0;

	// get the number of devices and iterate through them
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i) {
		if (m_pDeviceBci[i]->GetType() == deviceTypeID)
			numFound++;
	}

	return numFound;
}


// get the device of this type with this device index
CNeuromoreDevice* CNeuromoreManageDeviceDrive::FindDeviceByType(uint32 deviceTypeID, uint32 deviceID)
{
	CNeuromoreDevice* foundDevice = NULL;

	// get the number of devices and iterate through them
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i) {
		CNeuromoreDevice* device = m_pDeviceBci[i];
		if (device->GetType() == deviceTypeID && device->GetDeviceID() == deviceID)
			foundDevice = device;
	}

	return foundDevice;
}


// find the index for the given device
uint32 CNeuromoreManageDeviceDrive::FindDeviceIndex(CNeuromoreDevice* device) const
{
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i) {
		if (m_pDeviceBci[i] == device)
			return i;
	}

	return CORE_INVALIDINDEX32;
}


// find devices of a certain UUID
CNeuromoreArray<CNeuromoreDevice*> CNeuromoreManageDeviceDrive::FindDevicesByUuid(const CString& deviceUuid)
{
	CNeuromoreArray<CNeuromoreDevice*> foundDevices;

	// get the number of devices and iterate through them
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i) {
		// check uuid
		CString uIda(deviceUuid), uIdb(m_pDeviceBci[i]->GetUuid());
		if (0== uIda.Compare(uIdb))foundDevices.Add(m_pDeviceBci[i]);
		//if (deviceUuid.IsEqual(m_pDeviceBci[i]->GetUuid()) == true)
		//	foundDevices.Add(m_pDeviceBci[i]);
	}

	return foundDevices;
}


// find devices of a certain type or UUID
CNeuromoreArray<CNeuromoreDevice*> CNeuromoreManageDeviceDrive::FindDevicesByType(uint32 deviceTypeID)
{
	CNeuromoreArray<CNeuromoreDevice*> foundDevices;

	// get the number of devices and iterate through them
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 i = 0; i<numDevices; ++i) {
		// check device type
		if (m_pDeviceBci[i]->GetType() == deviceTypeID)
			foundDevices.Add(m_pDeviceBci[i]);
	}

	return foundDevices;
}


// find driver that is responsible for a certain device
CNeuromoreDriver* CNeuromoreManageDeviceDrive::FindDeviceDriverByType(uint32 driverTypeID) const
{
	const uint32 numDrivers = mDeviceDrivers.Size();
	for (uint32 i = 0; i < numDrivers; ++i) {
		CNeuromoreDriver* driver = mDeviceDrivers[i];
		if (driver->GetType() == driverTypeID)
			return driver;
	}

	return NULL;
}


// find driver that is responsible for a certain device
CNeuromoreDriver* CNeuromoreManageDeviceDrive::FindDeviceDriverByDeviceType(uint32 deviceTypeID) const
{
	const uint32 numDrivers = mDeviceDrivers.Size();
	for (uint32 i = 0; i < numDrivers; ++i) {
		CNeuromoreDriver* driver = mDeviceDrivers[i];
		if (driver->IsDeviceSupported(deviceTypeID) == true)
			return driver;
	}

	return NULL;
}


// add a device system (type ID has to be unique!)
void CNeuromoreManageDeviceDrive::AddDeviceDriver(CNeuromoreDriver* driver)
{
	//LogDetailedInfo("Adding device Driver ...");

	// make sure this driver does not support devices that are supported by another driver (every type of device can have only a single driver)
	const uint32 numDrivers = mDeviceDrivers.Size();
	const uint32 numDevicesToSupport = driver->GetNumSupportedDevices();
	for (uint32 i = 0; i < numDevicesToSupport; ++i) {
		// the devices supported by the driver to be added
		uint32 deviceTypeToSupport = driver->GetSupportedDeviceType(i);

		// check against all other drivers that were added before
		for (uint32 d = 0; d < numDrivers; ++d) {
			CNeuromoreDriver* otherDriver = mDeviceDrivers[d];

			// check for overlap
			const uint32 numSupportedDevices = otherDriver->GetNumSupportedDevices();
			for (uint32 s = 0; s < numSupportedDevices; ++s) {
				uint32 deviceTypeSupportByOther = otherDriver->GetSupportedDeviceType(s);
				ASSERT(deviceTypeToSupport != deviceTypeSupportByOther);// CORE_ASSERT(deviceTypeToSupport != deviceTypeSupportByOther);
				if (deviceTypeToSupport == deviceTypeSupportByOther) {
					// we have overlap! The driver cannot be added.
					//LogWarning("Multiple drivers were added for devices of type %x, driver %s will be removed.", deviceTypeToSupport, driver->GetName());
					delete driver;
					return;
				}
			}
		}
	}

	// configure driver autodetection
	if (driver->HasAutoDetectionSupport() == true)
		driver->SetAutoDetectionEnabled();// (GetEngine()->GetAutoDetectionSetting());

	// add driver
	mDeviceDrivers.Add(driver);

	//LogInfo("CNeuromoreDevice driver '%s' added", driver->GetName());
}

// search for a free device id
uint32 CNeuromoreManageDeviceDrive::FindFreeDeviceId(uint32 deviceType)
{
	uint32 foundIndex = CORE_INVALIDINDEX32;

	// for all ids: iterate over devices (of the given type) and check if the id is free
	const uint32 numDevices = m_pDeviceBci.Size();
	for (uint32 id = 0;; ++id) {
		// check if this id is unique
		bool unique = true;
		for (uint32 i = 0; i<numDevices && unique; ++i) {
			CNeuromoreDevice* device = m_pDeviceBci[i];
			if (device->GetType() != deviceType)
				continue;

			// check if id is free
			if (device->GetDeviceID() == id)
				unique = false;
		}

		// found a free id 
		if (unique == true) {
			foundIndex = id;
			break;
		}
	}

	return foundIndex;
}


// load from json (does not delete jsonParser on failure, but in case of success the CNeuromoreManageDeviceDrive takes ownership
bool CNeuromoreManageDeviceDrive::AddDeviceConfig(CHdwrConfigxj* config, bool replace)
{
	if (config->m_bIsValid == false)
		return false;

	if (config->m_bIsEnabled == false) {
		//LogInfo("Skipping disabled device definition");
		return true;
	}

	// check if we already have a definition with this exact name
	CString name = config->m_sSectionHdwrModel;
	name.MakeLower();

	const uint32 numDefs = mDeviceConfigs.Size();
	for (uint32 i = 0; i < numDefs; ++i) {
		CHdwrConfigxj* def =  mDeviceConfigs[i];

		// name matches and replace is disabled
		if (def->m_sSectionHdwrModel.Compare(name) == 0) {
			if (replace == false) {
				//LogWarning("Error loading device definition: There already is a definition with the name '%s'.", name.AsChar());
				return false;
			} else // replace existing definition
			{
				mDeviceConfigs[i] = config;
				break;
			}
		}
	}

	mDeviceConfigs.Add(config);

	// we're done
	const char* typeName = FindDeviceNameByType(config->m_nDeviceType);
	//LogInfo("Loaded device definition '%s' for device of type '%s'", name.AsChar(), typeName);

	return true;
}


CNeuromoreArray<const CHdwrConfigxj*> CNeuromoreManageDeviceDrive::FindDeviceConfigsByType(uint32 deviceType) const
{
	CNeuromoreArray<const CHdwrConfigxj*> configs;

	const uint32 numConfigs = mDeviceConfigs.Size();
	for (uint32 i = 0; i < numConfigs; ++i) {
		const CHdwrConfigxj*config = mDeviceConfigs[i];

		if (config->m_nDeviceType  == deviceType)
			configs.Add(config);
	}

	return configs;
}

bool CNeuromoreManageDeviceDrive::HasDeviceConfigForDevice(uint32 deviceType, uint32 m_uDeviceID) const
{
	const uint32 numDefs = mDeviceConfigs.Size();
	for (uint32 i = 0; i < numDefs; ++i) {
		const CHdwrConfigxj* definition = mDeviceConfigs[i];

		if (definition->m_nDeviceType != deviceType)
			continue;

		if (definition->m_nDeviceID != m_uDeviceID)
			continue;

		// found matching device type with matching index
		return true;
	}

	return false;
}


// find device definition for unique device (type + ID makes is unique identification)
CHdwrConfigxj* CNeuromoreManageDeviceDrive::FindDeviceConfigForDevice(uint32 deviceType, uint32 uDeviceID) const
{
	const uint32 numDefs = mDeviceConfigs.Size();
	for (uint32 i = 0; i < numDefs; ++i) {
		 CHdwrConfigxj* definition = mDeviceConfigs[i];

		if (definition->m_nDeviceType != deviceType)
			continue;

		if (definition->m_nDeviceID != uDeviceID)
			continue;

		// found matching device type with matching index
		return  definition;
	}

	ASSERT(false);// CORE_ASSERT(false);
	return NULL;
}


// mapping typeName -> tupeId via registered devices
uint32 CNeuromoreManageDeviceDrive::FindDeviceTypeByName(const CString& typeName)
{
	// lowercase device type name, just to be general
	CString lcTypeName = typeName;
	lcTypeName.MakeLower();// ToLower();

	const uint32 numRegDevices = mRegisteredDeviceTypes.Size();
	for (uint32 i = 0; i < numRegDevices; ++i) {
		CNeuromoreDevice* device = mRegisteredDeviceTypes[i];

		// found matching device type
		CString s(device->GetTypeName());
		if (lcTypeName.Compare(s) == 0)
			return device->GetType();
	}

	return HDWR_MODE_INVALIDE;
}


// mapping typeID -> typeName via registered devices
const char* CNeuromoreManageDeviceDrive::FindDeviceNameByType(uint32 type)
{
	const uint32 numRegDevices = mRegisteredDeviceTypes.Size();
	for (uint32 i = 0; i < numRegDevices; ++i) {
		CNeuromoreDevice* device = mRegisteredDeviceTypes[i];

		// found matching device type
		if (device->GetType() == type)
			return device->GetTypeName();
	}

	return "UNKNOWNDEVICE";
}


//// process the osc message that could not be routed anywhere else and try to autocreate devices if the osc address prefix is known
//void CNeuromoreManageDeviceDrive::ProcessMessage(OscMessageParser* message)
//{
//	// check if the address of the message fits any of the known device types
//
//	// NOTE: Reverted back temporarly
//	// we don't want to loose messages during device creation: 
//	// Multiple messages come in at the same time and the first message creates the devices, then all other messages are in the wrong queue.
//	// -> We simply route the messages again (just like the OscMessageRouter does)
//	// -> feels weird at first but makes sense: "The CNeuromoreDevice manager handle the routing during device startup, because we can't reroute messages)
//	//OscMessageQueue* queue = GetOscMessageRouter()->FindMessageQueueByOscAddress(message->GetAddress());
//	//if (queue != NULL)
//	//{
//	//	// clone message and push it into the other queue
//	//	queue->Push(new OscMessageParser(*message));
//	//	message->mIsReady = true;
//	//	return;
//	//}
//
//	const uint32 numRegistered = mRegisteredDeviceTypes.Size();
//	for (uint32 i = 0; i<numRegistered; ++i) {
//		CNeuromoreDevice* prototype = mRegisteredDeviceTypes[i];
//		const uint32 deviceType = prototype->GetType();
//
//		// construct osc address using the osc prefix and a wildcard for device ID
//		//mTempOscAddressPattern.Format("/%s/*/*", prototype->GetTypeName());
//		// performance optimized version
//		mTempOscAddressPattern.Clear();
//		mTempOscAddressPattern += "/";
//		mTempOscAddressPattern += prototype->GetTypeName();
//		mTempOscAddressPattern += "/*/*";
//
//		// check if address matches the address pattern
//		if (message->MatchAddress(mTempOscAddressPattern.AsChar())) {
//			// try to extract device ID from the message address
//			const int32 deviceId = GetDeviceIDFromAddress(message->GetAddress());
//
//			// looks like we have a match! Create the device!
//			if (deviceId != -1) {
//				// find driver for that device
//				CNeuromoreDriver* driver = FindDeviceDriverByDeviceType(deviceType);
//
//				CNeuromoreDevice* device = NULL;
//
//				// let device driver create the device, clone it if there isn't one
//				if (driver != NULL)
//					device = driver->CreateDevice(deviceType);
//				else
//					device = prototype->Clone();
//
//				// configure the device id
//				device->SetDeviceId(deviceId);
//
//				// add device to engine asynchronously
//				// Note: this also registers the receiver immediately!
//				AddDeviceAsync(device);
//
//				// process the first message directly so we don't lose it
//				device->ProcessMessage(message);
//
//				// NOTE: Reverted back temporarly
//				// the other (old) solution: we have to clear the message queue
//				GetOscMessageRouter()->GetMessageQueue(this)->ClearQueue();
//
//				break;
//			}
//		}
//
//		// mark message as processed
//		message->mIsReady = true;
//	}
//}
//

int32 CNeuromoreManageDeviceDrive::GetDeviceIDFromAddress(const char* address) const
{
	int32 deviceId = -1;

	// get the number between the second pair of slashes
	// e.g. if the address has the form "/muse/13/foobar" the result should be 13 as a decimal number

	// no performance required here, so we just use CStrings and split them by '/'
	//CString addressCString = address;
	//Array<CString> elements = addressCString.Split(CStringCharacter::forwardSlash);

	//// try to convert the second element of the address into a decimal number
	//if (elements.Size() > 2) {
	//	int32 id = elements[2].ToInt();
	//	if (id >= 0 && elements[2].IsValidInt())
	//		deviceId = id;
	//}

	return deviceId;
}


CNeuromoreDevice* CNeuromoreManageDeviceDrive::CreateDeviceObjectByType(uint32 deviceTypeID)
{
	CNeuromoreDriver* driver = FindDeviceDriverByDeviceType(deviceTypeID);
	if (driver == NULL)
		return NULL;

	return (CNeuromoreDevice* ) driver->CreateDevice(deviceTypeID);
}
