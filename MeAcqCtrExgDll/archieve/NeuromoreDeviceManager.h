#pragma once
#include "NeuromoreDevice.h"
#include "NeuromoreDeviceDriver.h"

class  AFX_EXT_CLASS CNeuromoreManageDeviceDrive {
public:
	CNeuromoreManageDeviceDrive();
	~CNeuromoreManageDeviceDrive();

 public:
	// active devices and drivers
	CNeuromoreArray<CNeuromoreDevice*>		m_pDeviceBci;
	CNeuromoreArray<CNeuromoreDriver*>		mDeviceDrivers;

	// prototype device instances
	CNeuromoreArray<CNeuromoreDevice*>		mRegisteredDeviceTypes;
	CNeuromoreArray<CHdwrConfigxj*>	        mDeviceConfigs;

	// async add/remove device lists
	CNeuromoreArray<CNeuromoreDevice*>			mDevicesToAdd;
	CNeuromoreArray<CNeuromoreDevice*>			mDevicesToRemove;

	// locks for add/remove device lists
	std::mutex						mAddLock; //Core::Mutex
	std::mutex						mRemoveLock;

	// device manager config
	bool							mRemoveInactiveDevices;

	// misc
	CString				mTempOscAddressPattern;

	// helpers
	int32 GetDeviceIDFromAddress(const char* address) const;

public:

	// init, update, sync
	bool Init();
	void Update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta);

	void SyncDevices(double syncTime);
	void ResetDevices();
	int DetectDevices();

	//
	// CNeuromoreDevice Management
	//

	// device prototypes
	// TODO get rid of this, is only used by nodes to get to the sensor configuration -> will be replaced with JSON
	void RegisterDeviceType(CNeuromoreDevice* devicePrototype);
	void UnregisterDeviceType(uint32 deviceTypeID);
	const CNeuromoreDevice* GetRegisteredDeviceType(uint32 deviceTypeID);

	CNeuromoreDevice* CreateDeviceObjectByType(uint32 deviceTypeID);

	// synchronous add/remove device
	void AddDevice(CNeuromoreDevice* device);
	void RemoveDevice(CNeuromoreDevice* device);

	// add/remove (async -> during next update() call)
	void AddDeviceAsync(CNeuromoreDevice* device);
	void RemoveDeviceAsync(CNeuromoreDevice* device);

	// get devices (by index)
	uint32 GetNumDevices() const { return m_pDeviceBci.Size(); }
	CNeuromoreDevice* GetDevice(uint32 index) const { return m_pDeviceBci[index]; }
	const CNeuromoreArray<CNeuromoreDevice*>& GetDevices() const { return m_pDeviceBci; }

	// get devices (by type)
	uint32 FindDeviceIndex(CNeuromoreDevice* device) const;
	uint32 FindNumDevicesByType(uint32 deviceTypeID);
	CNeuromoreDevice* FindDeviceByType(uint32 deviceTypeID, uint32 deviceID);

	CNeuromoreArray<CNeuromoreDevice*> FindDevicesByUuid(const CString& deviceUuid);
	CNeuromoreArray<CNeuromoreDevice*> FindDevicesByType(uint32 deviceTypeID);

	// device id management
	uint32 FindFreeDeviceId(uint32 deviceTypeID);

	// device configs (device definitions)
	bool AddDeviceConfig(CHdwrConfigxj* config, bool replace = true);
	CNeuromoreArray<const CHdwrConfigxj*> FindDeviceConfigsByType(uint32 deviceType) const;
	bool HasDeviceConfigForDevice(uint32 deviceType, uint32 m_uDeviceID) const;
	CHdwrConfigxj* FindDeviceConfigForDevice(uint32 deviceType, uint32 uDeviceID) const;

	// name <-> type mapping
	uint32 FindDeviceTypeByName(const CString& typeName);
	const char* FindDeviceNameByType(uint32 type);

	//
	// CNeuromoreDevice Driver management
	void AddDeviceDriver(CNeuromoreDriver* driver);
	uint32 GetNumDeviceDrivers() const { return mDeviceDrivers.Size(); }
	CNeuromoreDriver* GetDeviceDriver(uint32 index) const { return mDeviceDrivers[index]; }
	CNeuromoreDriver* FindDeviceDriverByDeviceType(uint32 deviceTypeID) const;
	CNeuromoreDriver* FindDeviceDriverByType(uint32 driverTypeID) const;


	//
	// Configure CNeuromoreDevice Manager Behaviour
	//

	// enable/disable device autodetection in all device systems that support it
	void SetAutoDetectionEnabled(bool enable = true);

	// remove inactive devices after timeout is reached
	void SetRemoveInactiveDevicesEnabled(bool enable = true) { mRemoveInactiveDevices = enable; }

	// is true if at least one driver is currently searching for devices
	bool IsDetectionRunning();

	// true if at least one device is currently in test mode
	bool IsDeviceTestRunning();

	// true if at least one device is currently in test mode
	bool IsDevicePowerOk();

	// find the highest transmission delay accross all devices
	double FindMaximumLatency();

	void RemoveInactiveDevices();
};


/*
this class should be moved to control?

*/
//Core::FpsCounter				mFpsCounter;


	//// performance statistics
	//const Core::FpsCounter& GetFpsCounter() const { return mFpsCounter; }


	//
	// Misc
	//

	//// OscReceiver handles the autocreation of osc devices
	//void ProcessMessage(OscMessageParser* message) override;

// constructors & destructor
//DeviceManager();
//virtual ~DeviceManager();