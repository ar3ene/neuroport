#pragma once

#include "ExgDriver.h"


class  AFX_EXT_CLASS CExgDriverBciOpen : public CExgDriver {

public:
	CExgDriverBciOpen();
	~CExgDriverBciOpen();


public:
 
	CExgDeviceBci* CreateDevice(uint32 deviceType);
public:

	int checkHdwrConfigUserset();
	int configSerialPortBsc(CMegSerialPortxj* pSp);
	int parseString2SnsStatus(CStringA& sDvsMsg, CAcqChnlGeomxj* pAcGeom);
};


//jing
// for autodetection
//OpenBCIAutoDetection*				mAutoDetectionThread;
//OpenBCIAutoDetection*				mAutoDetection;
//CExgManageDeviceDrive m_devideManager;
//	//enum { TYPE_ID = ACQ_DRIVER_OPENBCI };

// forward decl. of classes at bottom of header
//class OpenBCIAutoDetection;
//class OpenBCISerialThread;

//
//
//class  AFX_EXT_CLASS OpenBCIAutoDetection { //: public QObject {
//	//Q_OBJECT
//public:
//	// constructor & destructor
//	OpenBCIAutoDetection(CExgDriverBciOpen* driver)   { mDriver = driver; m_bBreak = false; m_bRuning = false; m_nDetectDeviceTime = false; m_bSearching = false; }
//	virtual ~OpenBCIAutoDetection() {}
//private:
//	CExgDriverBciOpen*	mDriver;
//	CMegSerialPortxj* m_pSerialPort; //jing
//
//	bool			m_bRuning;
//	bool			m_nDetectDeviceTime;
//	bool			m_bSearching;
//	bool			m_bBreak;
//
//public:
//
//	void Break() { m_bBreak = true; }
//	void Start() { m_bRuning = true; }
//	void Stop() { m_bRuning = false; }
//
//	void DetectDevicesOnce() { m_nDetectDeviceTime = true; }
//	bool IsSearching() const { return m_bSearching; }
//
//	void DetectDevices();//slots 
//
//
//};
//
//
//// run autodetection once
//void OpenBCIAutoDetection::DetectDevices()
//{
//	if (m_bRuning == false && m_nDetectDeviceTime == false)
//		return;
//	if (!m_pMegSerialPortxj) return;
//
//	// tells driver detection is running now
//	m_bSearching = true;
//
//	// list with all serial ports we want to try
//	CNeuromoreArray<CString> portNames;
//
//	// collect all device configs and their serial ports (if any)
//	CNeuromoreArray<const DeviceConfig*> deviceConfigs;
//	//deviceConfigs.Add(m_devideManager. GetDeviceManager()->FindDeviceConfigsByType(OpenBCIDevice::TYPE_ID));
//	//deviceConfigs.Add(GetDeviceManager()->FindDeviceConfigsByType(OpenBCIDaisyDevice::TYPE_ID));
//
//	//const uint32 numConfigs = deviceConfigs.Size();
//	//for (uint32 i = 0; i<numConfigs; ++i) {
//	//	portNames.Add(DeviceHelpers::FindSerialPorts(*deviceConfigs[i]));
//	//}
//
//	//// check the default usb vid/pid pair
//	m_pMegSerialPortxj->m_stCurrentPortName = m_pMegSerialPortxj->getUsbCom4VidPidI(24597, 1027);//default openbci pid/vids (int: 24597, 1027) or (0x6015, 0x0403)
//	//CNeuromoreArray<CString> defaultPorts = CMegSerialPortxj::FindPortsByUsbID(0x6015, 0x0403); // default openbci pid/vids (int: 24597, 1027)
//	//for (uint32 i = 0; i<defaultPorts.Size(); ++i) {
//	//	// add port if not contained already
//	//	if (portNames.Contains(defaultPorts[i]) == false) {
//	//		portNames.Add(defaultPorts[i]);
//	//		if (deviceConfigs.Size() > 0)
//	//			deviceConfigs.Add(deviceConfigs[0]);   // use first device config, if any (so we can configure electrodes of auto detected devices etc)
//	//		else
//	//			deviceConfigs.Add(NULL);
//	//	}
//	//}
//	if (m_pMegSerialPortxj->m_stCurrentPortName.IsEmpty()) return;
//	if (!m_pMegSerialPortxj->open()) return;
//
//	// try to configure and open the port
//	bool success = m_pMegSerialPortxj->configure(115200, PARITY_NONE, DATABITS_8, STOPBITS_10);
//	if (!success) return;
//
//	uint32 deviceType = 0;
//	uint32 reportedDeviceType = 0;
//	uint32 configuredDeviceType = 0;
//
//	// if device config is specified, just go with it
//	const DeviceConfig* config = deviceConfigs[0];
//	if (config != NULL)
//		configuredDeviceType = config->mDeviceType;
//
//	// FIXME autodetection does not work with 32 bit board, the reset command does nothing from the looks of it (not yet tested with our device)
//	// skip autodetection if a config is specified
//	// Note: this makes it incompatible with 8 bit deviec
//	const bool skipTypeDetection = (configuredDeviceType != 0);
//
//	if (skipTypeDetection == true) {
//		deviceType = configuredDeviceType;
//		Sleep(5000); // safety wait until I can verify it myself with 32 bit board
//	} else {
//		//
//		// Detect device by reading openbci boot message
//		//
//
//		// send stop command first, in case the device is streaming already and was not stopped correctly
//		m_pMegSerialPortxj->writeCmdC("s", 1);
//
//		// in case this is a 32 bit board: send soft reset before waiting for bootscreen
//		if (m_pMegSerialPortxj->writeCmdC("v", 1) == 0 || m_pMegSerialPortxj->wait4ReadSyn(100) == false) {
//			//LogDetailedInfo("OpenBCIAutoDetection: reset command failed.", portNames[i].AsChar());
//			m_pMegSerialPortxj->resetDevice();// .Reset();
//		}
//
//		// give device time to boot
//		if (m_pMegSerialPortxj->wait4ReadSyn(5000) == false) {
//			//LogDetailedInfo("OpenBCIAutoDetection: device did not answer.", portNames[i].AsChar());
//			m_pMegSerialPortxj->resetDevice();
//		}
//		int n = m_pMegSerialPortxj->getNumBytes4read();// GetNumBytesAvailable();
//		CString buff = m_pMegSerialPortxj->readSynAll2Str();// ReadAll();
//		//while (m_pMegSerialPortxj->WaitForRead(500)) {
//		//	// unless we call bytesAvailable() on the serial port, readAll doesn't reply with the current data (sometimes old data, but most of the times no data at all)
//		//	m_pMegSerialPortxj->GetNumBytesAvailable();
//		//	buff += m_pMegSerialPortxj->ReadAll();
//		//}
//
//		//LogDetailedInfo(buff.AsChar());
//
//		// no marker string -> device did not send the expected startup message
//		if (-1 == buff.Find(_T("$$$"))) {
//			//LogDetailedInfo("OpenBCIAutoDetection: device did not send its version", portNames[i].AsChar());
//			m_pMegSerialPortxj->resetDevice();// Reset();
//		}
//
//		// detect daisy from boot message
//		if (-1 == buff.Find(_T("Daisy"))) {
//			reportedDeviceType = HDWR_COM_OPENBCI_CYTON;
//		} else { // assume its a regular 8 channel device
//			reportedDeviceType = HDWR_COM_OPENBCI_DAISY;
//		}
//
//		//// if daisy is reported, but configuration requested the 8 channel device, then disable the daisy module
//		if (reportedDeviceType == HDWR_COM_OPENBCI_DAISY && configuredDeviceType == HDWR_COM_OPENBCI_CYTON) {
//			deviceType = HDWR_COM_OPENBCI_CYTON;
//			if (m_pMegSerialPortxj->writeCmdC("c", 1) != 1) {
//				//LogDetailedInfo("OpenBCIAutoDetection: disabling daisy module failed", portNames[i].AsChar());
//
//				m_pMegSerialPortxj->resetDevice();// Reset();
//				//	continue;
//			}
//		} else {
//			deviceType = reportedDeviceType;
//		}
//
//	}
//
//	// free serial port before creating serialhandler
//	m_pMegSerialPortxj->clearBuf();
//	m_pMegSerialPortxj->resetDevice();// Reset();
//
//	//LogDetailedInfo("OpenBCIAutoDetection: ... success", portNames[i].AsChar());
//
//	//for (uint32 s=0; s<100 && m_bBreak == false; ++s)
//	//	Thread::Sleep(10);
//
//	// now is a good time for a break
//	if (m_bBreak == true)
//		return;// break;
//
//	//
//	// Create Device
//	//
//
//	// create new open bci headset
//	CExgDeviceBci* device = static_cast<CExgDeviceBci*>(mDriver->CreateDevice(deviceType));
//
//	// configure device
//	if (config != NULL) {
//		ASSERT(deviceType == config->mDeviceType);
//		device->Configure(*config);
//	}
//
//	// add device to driver, it will create a serial handler thread for it 
//	mDriver->AddDevice(device, m_pMegSerialPortxj);// portNames[i].AsChar());
//
//	// add device to device manager
//	// GetDeviceManager()->AddDeviceAsync(device);
//
//
//
//	// detect only once? -> stop
//	if (m_nDetectDeviceTime == true)
//		m_nDetectDeviceTime = false;
//
//	// reset flag
//	m_bSearching = false;
//}



/*

//class  AFX_EXT_CLASS OpenBCISerialThread : public CWinThread {
////	Q_OBJECT
//public:
//	OpenBCISerialThread(CExgDeviceBci* device, CString serialPortName) : mDevice(device), mPortName(serialPortName) { 
///*moveToThread(this);   }
//	virtual ~OpenBCISerialThread() {};
//public:
//	CExgDeviceBci*	mDevice;
//	CString	mPortName;
//
//	CMegSerialPortxj* m_pSp; //CExgSerialPort
//public:
//	virtual BOOL InitInstance();//add for winThread
//	virtual int Run();// void run(); change for windows;
//	void quit();
//	void wait();
//
//};


BOOL OpenBCISerialThread::InitInstance()
{

return true;
/*
AfxBeginThread( ThreadFunc, (LPVOID) ptp );
AfxEndThread( 0 )

CWinThread initialization process calls InitInstance()
when it first creates the thread
the thread and expects a TRUE return value.
The default function returns FALSE so the thread will not start.

*/
//}
//
//int OpenBCISerialThread::Run()
//{
//	// creat serial port
//	// creat serial port
//	if (!m_pSp) {//CMegSerialPortxj serialPort(mPortName, NULL);
//		m_pSp = new CMegSerialPortxj();// mPortName, NULL);
//		if (!m_pSp) return -1;
//		m_pSp->m_stCurrentPortName = mPortName;
//	}
//
//	//// try to connect to the versus
//	OpenBCISerialHandler serialHandler(&serialPort, mDevice, this);
//
//	const bool success = serialHandler.Connect();
//
//	//if (success == false)
//	//	;// LogError("%s device failed to initialize", mDevice->GetName().AsChar());
//	//else {
//	//	;// LogDetailedInfo("%s device successfully initialized", mDevice->GetName().AsChar());
//
//	//	// start event loop
//	//	//exec();
//	//}
//
//	return 0; //Run->0->OK!
//}
//void OpenBCISerialThread::quit()
//{
//	ExitInstance();
//	//exit(true);
//	/*
////	You can simply call the CreatThread() function on the object (inherited from CWinThread) 
//but that starts the thread immediately and does not give you an opportunity to perform any initialization on the contents of the object and can sometime cause a race condition.
//A nice way to start the thread [I think] is to start it suspended, do some initialization and then resume it. I have set the m_bAutoDelete to false so that when the thread is finished I can still access the contents of the class to get the results, but that’s optional. Setting it to true (the default) means that when the thread terminates the object will automatically be deleted.
//
//	*/
//}
//
//void OpenBCISerialThread::wait()
//{
//	WaitForSingleObject(m_hThread, INFINITE);
//
//}

//*/