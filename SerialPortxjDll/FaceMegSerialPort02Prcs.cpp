#include "stdafx.h"
#include "FaceMegSerialPort02Prcs.h"
#include <initguid.h>
#include <windows.h>
#include <Setupapi.h>
// crt_itoa_s.c
#include <stdlib.h>
#include <string.h>
#include <devguid.h>
#include <cfgmgr32.h>

//Buffer length
#define BUFF_LEN 20

//defaultServiceProvider()->deviceDescription(QByteArray(Q_MEDIASERVICE_CAMERA), device);

CString portNameToSystemLocation(const CString &source)
{
	return source.Find(_T("COM")) //startsWith(QLatin1String("COM"))
		? (CString(_T("\\\\.\\") + source)) : source;
}

CString portNameFromSystemLocation(const CString &source)
{
	return (source.Find(_T("\\\\.\\")) //  startsWith(QLatin1String("\\\\.\\"))
			|| source.Find(_T("//./")) //startsWith(QLatin1String("//./")))
			? source.Mid(4) : source);
}

static CString deviceRegistryProperty(HDEVINFO deviceInfoSet, PSP_DEVINFO_DATA deviceInfoData, DWORD property)
{
	DWORD dataType = 0;
	std::vector<wchar_t> outputBuffer(MAX_PATH + 1, 0);
	DWORD bytesRequired = MAX_PATH;
	for (;;) {
		if (::SetupDiGetDeviceRegistryProperty(deviceInfoSet, deviceInfoData, property, &dataType,
			reinterpret_cast<PBYTE>(&outputBuffer[0]),
			bytesRequired, &bytesRequired)) {
			break;
		}

		if (::GetLastError() != ERROR_INSUFFICIENT_BUFFER
			|| (dataType != REG_SZ && dataType != REG_EXPAND_SZ)) {
			return CString();
		}
		outputBuffer.resize(bytesRequired / sizeof(wchar_t) + 2, 0);
	}
	return CString(&outputBuffer[0]);
}

static CString deviceInstanceIdentifier(DEVINST deviceInstanceNumber)
{
	//std::vector<wchar_t> outputBuffer(MAX_DEVICE_ID_LEN + 1, 0);
	TCHAR outputBuffer[MAX_DEVICE_ID_LEN + 1] = { 0 };

	if (::CM_Get_Device_ID(
		deviceInstanceNumber,
		outputBuffer, //&outputBuffer[0],
		MAX_DEVICE_ID_LEN,
		0) != CR_SUCCESS) {
		return CString();
	}
	return CString(outputBuffer);// QString::fromWCharArray(&outputBuffer[0]).toUpper();
}

static CString parseDeviceSerialNumber(const CString &instanceIdentifier)
{
	int firstbound = instanceIdentifier.ReverseFind('\\');// lastIndexOf(QLatin1Char('\\'));
	int lastbound = instanceIdentifier.Find('_', firstbound);// indexOf(QLatin1Char('_'), firstbound);
	if (instanceIdentifier.Find(_T("USB\\"))){//startsWith(QLatin1String("USB\\"))) {
		if (lastbound != instanceIdentifier.GetLength() - 3);// .size() - 3)
		lastbound = instanceIdentifier.GetLength();// .size();
		int ampersand = instanceIdentifier.Find('&', firstbound);// .indexOf(QLatin1Char('&'), firstbound);
		if (ampersand != -1 && ampersand < lastbound)
			return CString();
	} else if (instanceIdentifier.Find(_T("FTDIBUS\\"))){//startsWith(QLatin1String("FTDIBUS\\"))) {
		firstbound = instanceIdentifier.ReverseFind('+');// .lastIndexOf(QLatin1Char('+'));
		lastbound = instanceIdentifier.Find('\\', firstbound);// indexOf(QLatin1Char('\\'), firstbound);
		if (lastbound == -1)
			return CString();// QString();
	} else {
		return CString();
	}

	return instanceIdentifier.Mid(firstbound + 1, lastbound - firstbound - 1);
}

static int parseDeviceIdentifier(const CString &instanceIdentifier, const CString &identifierPrefix, int identifierSize, bool &ok)
{
	const int index = instanceIdentifier.Find(identifierPrefix);// indexOf(identifierPrefix);
	if (index == -1)
		return 0;// quint16(0);
	
	CString sInt = instanceIdentifier.Mid(index + identifierPrefix.GetLength(), identifierSize);
	int n = _tstoi(sInt);
	return n;
	//.toInt(&ok, 16);
	
	//return instanceIdentifier.Mid(index + identifierPrefix.GetLength(), identifierSize).toInt(&ok, 16);
}

static int deviceVendorIdentifier(const CString &instanceIdentifier, bool &ok)
{
	static const int vendorIdentifierSize = 4;
	int result = parseDeviceIdentifier( instanceIdentifier,  "VID_", vendorIdentifierSize, ok);//QStringLiteral("VID_")
	if (!ok)
		result = parseDeviceIdentifier( instanceIdentifier, "VEN_", vendorIdentifierSize, ok);//QStringLiteral("VEN_")
	return result;
}

static DEVINST parentDeviceInstanceNumber(DEVINST childDeviceInstanceNumber)
{
	ULONG nodeStatus = 0;
	ULONG problemNumber = 0;
	if (::CM_Get_DevNode_Status(&nodeStatus, &problemNumber,
		childDeviceInstanceNumber, 0) != CR_SUCCESS) {
		return 0;
	}
	DEVINST parentInstanceNumber = 0;
	if (::CM_Get_Parent(&parentInstanceNumber, childDeviceInstanceNumber, 0) != CR_SUCCESS)
		return 0;
	return parentInstanceNumber;
}

static CString deviceSerialNumber(CString instanceIdentifier, DEVINST deviceInstanceNumber)
{
	for (;;) {
		const CString result = parseDeviceSerialNumber(instanceIdentifier);
		if (!result.IsEmpty())
			return result;
		deviceInstanceNumber = parentDeviceInstanceNumber(deviceInstanceNumber);
		if (deviceInstanceNumber == 0)
			break;
		instanceIdentifier = deviceInstanceIdentifier(deviceInstanceNumber);
		if (instanceIdentifier.IsEmpty())
			break;
	}

	return CString();
}

static int deviceProductIdentifier(const CString &instanceIdentifier, bool &ok)
{
	static const int productIdentifierSize = 4;
	int result = parseDeviceIdentifier( instanceIdentifier, "PID_", productIdentifierSize, ok);//QStringLiteral("PID_")
	if (!ok)
		result = parseDeviceIdentifier(instanceIdentifier, "DEV_", productIdentifierSize, ok);//QStringLiteral("DEV_")
	return result;
}

static CString devicePortName(HDEVINFO deviceInfoSet, PSP_DEVINFO_DATA deviceInfoData)
{
	CString sName;
	const HKEY key = ::SetupDiOpenDevRegKey(deviceInfoSet, deviceInfoData, DICS_FLAG_GLOBAL,0, DIREG_DEV, KEY_READ);
	if (key == INVALID_HANDLE_VALUE)
		return sName;

	static const wchar_t * const keyTokens[] = {
		L"PortName\0",
		L"PortNumber\0"
	};

	enum { KeyTokensCount = sizeof(keyTokens) / sizeof(keyTokens[0]) };

	CString portName;
	for (int i = 0; i < KeyTokensCount; ++i) {
		DWORD dataType = 0;
		std::vector<wchar_t> outputBuffer(MAX_PATH + 1, 0);
		DWORD bytesRequired = MAX_PATH;
		for (;;) {
			const LONG ret = ::RegQueryValueEx(key, keyTokens[i], nullptr, &dataType, reinterpret_cast<PBYTE>(&outputBuffer[0]), &bytesRequired);
			if (ret == ERROR_MORE_DATA) {
				outputBuffer.resize(bytesRequired / sizeof(wchar_t) + 2, 0);
				continue;
			} else if (ret == ERROR_SUCCESS) {
				if (dataType == REG_SZ)
					portName = CStringA(&outputBuffer[0]);// QString::fromWCharArray(&outputBuffer[0]);
				else if (dataType == REG_DWORD)
					portName.Format(_T("COM%u"), *(PDWORD(&outputBuffer[0])));// = QStringLiteral("COM%1").arg(*(PDWORD(&outputBuffer[0])));
			}
			break;
		}

		if (!portName.IsEmpty())
			break;
	}
	::RegCloseKey(key);

	return portName;
}

CFaceMegSerialPort02Prcs::CFaceMegSerialPort02Prcs()
{
}


CFaceMegSerialPort02Prcs::~CFaceMegSerialPort02Prcs()
{
}

CString CFaceMegSerialPort02Prcs::getComPort(TCHAR *pszComePort, TCHAR * vid, TCHAR * pid)
{

	//create device hardware id
	//TCHAR ExpectedDeviceId[80] = { 0 }; //Store hardware id
	//wcscpy_s(ExpectedDeviceId, L"vid_");
	//wcscat_s(ExpectedDeviceId, vid);
	//wcscat_s(ExpectedDeviceId, L"&pid_");
	//wcscat_s(ExpectedDeviceId, pid);

	//SetupDiGetClassDevs returns a handle to a device information set
	HDEVINFO DeviceInfoSet;
	PCWSTR DevEnum = L"USB";
	CString sCom;

	DeviceInfoSet = SetupDiGetClassDevs(
		NULL,
		DevEnum,
		NULL,
		DIGCF_ALLCLASSES | DIGCF_PRESENT);
	if (DeviceInfoSet == INVALID_HANDLE_VALUE)
		return sCom;

	SP_DEVINFO_DATA DeviceInfoData;
	DWORD DeviceIndex = 0;
	BYTE szBuffer[1024] = { 0 };   // The size, in bytes
	DEVPROPTYPE ulPropertyType;
	DWORD dwSize = 0;
	DWORD Error = 0;

	//Fills a block of memory with zeros
	ZeroMemory(&DeviceInfoData, sizeof(SP_DEVINFO_DATA));
	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	//Receive information about an enumerated device
	while (SetupDiEnumDeviceInfo(DeviceInfoSet,DeviceIndex,&DeviceInfoData)) {
		DeviceIndex++;
		//Retrieves a specified Plug and Play device property
		if (SetupDiGetDeviceRegistryProperty(DeviceInfoSet, &DeviceInfoData, SPDRP_HARDWAREID, &ulPropertyType, (BYTE*)szBuffer, sizeof(szBuffer), &dwSize)) {
			HKEY hDeviceRegistryKey;
			//Get the key
			hDeviceRegistryKey = SetupDiOpenDevRegKey(DeviceInfoSet, &DeviceInfoData, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_READ);
			if (hDeviceRegistryKey == INVALID_HANDLE_VALUE) {
				Error = GetLastError();
				break; //Not able to open registry
			} else {
				// Read in the name of the port
				wchar_t pszPortName[BUFF_LEN];
				DWORD dwSize = sizeof(pszPortName);
				DWORD dwType = 0;
				if ((RegQueryValueEx(hDeviceRegistryKey, L"PortName", NULL, &dwType, (LPBYTE)pszPortName, &dwSize) == ERROR_SUCCESS) && (dwType == REG_SZ)) {
					// Check if it really is a com port
					if (_tcsnicmp(pszPortName, _T("COM"), 3) == 0) {
						int nPortNr = _ttoi(pszPortName + 3);
						if (nPortNr != 0) {
							_tcscpy_s(pszComePort, BUFF_LEN, pszPortName);
							sCom.Format(_T("%s"), pszPortName);
						}
					}
				}
				// Close the key now that we are finished with it
				RegCloseKey(hDeviceRegistryKey);
			}
		}
	}
	if (DeviceInfoSet) {
		SetupDiDestroyDeviceInfoList(DeviceInfoSet);
	}

	return sCom;
}

CString CFaceMegSerialPort02Prcs::getUsbCom4VidPidC(TCHAR * vid, TCHAR * pid)
{
	//Store com port information
	TCHAR pszPortName[BUFF_LEN] = { 0 };
	//function to get com id
	getComPort(pszPortName, vid, pid);

	//Print available com port
	CString sCom(pszPortName);
	//wprintf(L"\n\n COM Port ID = %s\n", pszPortName);

	return sCom;
}

CString CFaceMegSerialPort02Prcs::getUsbCom4VidPidI(unsigned short vid, unsigned short pid)
{
	//Store com port information
	TCHAR pszPortName[BUFF_LEN] = { 0 };


	TCHAR bufv[BUFF_LEN], bufp[BUFF_LEN];
	memset(bufv, 0, sizeof(bufv));
	memset(bufp, 0, sizeof(bufp));
	_stprintf_s(bufv, sizeof(bufv), TEXT("%d"), vid);//_itoa_s(vid, bufv, BUFF_LEN);
	_stprintf_s(bufp, sizeof(bufp), TEXT("%d"), pid);

	//function to get com id
	CString sCom = getComPort(pszPortName, bufv, bufp);

	////Print available com port
	//(pszPortName);
	//wprintf(L"\n\n COM Port ID = %s\n", pszPortName);

	return sCom;
}


CMegSerialPortxj* CFaceMegSerialPort02Prcs::findUsbCom4VidPidI0(unsigned short vid, unsigned short pid)
{
	CString sPort = getUsbCom4VidPidI(vid, pid);
	if (sPort.IsEmpty()) {
		return NULL;
	}

	CMegSerialPortxj*pSp = new CMegSerialPortxj(); 
	if (!pSp) {
		return NULL;
	}

	if (!pSp->openSynRW(sPort,false)) {
		delete pSp;

		return NULL;
	}

	return pSp;
}


CString CFaceMegSerialPort02Prcs::getDbcInfo(const DCB* pDcb)
{
	if (!pDcb) return "No DCB!";

	CString sDcbInfo, sAll;
	sDcbInfo.Format(_T("DCB Size:dcb.DCBlength %d \n"), pDcb->DCBlength); sAll += sDcbInfo;
	sDcbInfo.Format(_T("dcb.BaudRate:%d \n"), pDcb->BaudRate); sAll += sDcbInfo;
	if (pDcb->fBinary)
		sDcbInfo.Format(_T("binary mode is enabled\n"));
	else
		sDcbInfo.Format(_T("non-binary mode: Win32 API does not support nonbinary \n"));
	sAll += sDcbInfo;

	sDcbInfo.Format(_T("parity checking is :%d \n"), pDcb->fParity);sAll += sDcbInfo;
	sDcbInfo.Format(_T("CTS (clear-to-send) signal is monitored for output flow control.%d  \n"), pDcb->fOutxCtsFlow);sAll += sDcbInfo;
	sDcbInfo.Format(_T("DSR (data-set-ready) signal is monitored for output flow control:%d \n"), pDcb->fOutxDsrFlow);sAll += sDcbInfo;
	if (pDcb->fDtrControl & DTR_CONTROL_DISABLE)
		sDcbInfo.Format(_T("Disables the DTR line when the device is opened and leaves it disabled\n"));sAll += sDcbInfo;
	if (pDcb->fDtrControl & DTR_CONTROL_ENABLE)
		sDcbInfo.Format(_T("Enables the DTR line when the device is opened and leaves it on.\n"));sAll += sDcbInfo;
	if (pDcb->fDtrControl &  DTR_CONTROL_HANDSHAKE)
		sDcbInfo.Format(_T("Enables DTR handshaking. If handshaking is enabled, it is an error for the application to adjust the line by using the EscapeCommFunction function\n"));
	sAll += sDcbInfo;

	sDcbInfo.Format(_T("fDsrSensitivity TRUE, the driver ignores any bytes received, unless the DSR modem input line is high:%d\n"), pDcb->fDsrSensitivity);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies whether transmission stops when the input buffer is full and the driver has transmitted the XoffChar character:%d \n"), pDcb->fTXContinueOnXoff);sAll += sDcbInfo;

	sDcbInfo.Format(_T("Specifies whether XON/XOFF flow control is used during transmission:%d \n"), pDcb->fOutX);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies whether XON/XOFF flow control is used during reception:%d \n"), pDcb->fInX);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies whether bytes received with parity errors are replaced with the character specified by the ErrorChar member:%d \n"), pDcb->fErrorChar);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies whether null bytes are discarded:%d \n"), pDcb->fNull);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies the RTS (request-to-send) flow control:%d \n"), pDcb->fRtsControl);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies whether read and write operations are terminated if an error occurs:%d \n"), pDcb->fAbortOnError);sAll += sDcbInfo;
	sDcbInfo.Format(_T("fDummy2 Reserved:%d \n"), pDcb->fDummy2);sAll += sDcbInfo;
	sDcbInfo.Format(_T("wReserved Not used; must be set to zero:%d \n"), pDcb->wReserved1);//.wReserved);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies the minimum number of bytes allowed in the input buffer before the XON character is sent:%d \n"), pDcb->XonLim);sAll += sDcbInfo;
	sDcbInfo.Format(_T("xOffLim Specifies the maximum number of bytes allowed in the input buffer before the XOFF character is sent:%d \n"), pDcb->XoffLim);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies the number of bits in the bytes transmitted and received:%d \n"), pDcb->ByteSize);sAll += sDcbInfo;
	sDcbInfo.Format(_T("Specifies the parity scheme to be used. This member can be one of the following values:%d \n"), pDcb->fParity);sAll += sDcbInfo;
	sDcbInfo.Format(_T("StopBits :%d\n"), pDcb->StopBits);sAll += sDcbInfo;
	sDcbInfo.Format(_T("XonChar :%d \n"), pDcb->XonChar);sAll += sDcbInfo;
	sDcbInfo.Format(_T("XoffChar :%d \n"), pDcb->XoffChar);sAll += sDcbInfo;
	sDcbInfo.Format(_T("ErrorChar :%d \n"), pDcb->ErrorChar);sAll += sDcbInfo;
	sDcbInfo.Format(_T("EofChar :%d \n "), pDcb->EofChar);sAll += sDcbInfo;
	sDcbInfo.Format(_T("EvtChar :%d \n "), pDcb->EvtChar);sAll += sDcbInfo;
	sDcbInfo.Format(_T("wReserved1 :%d \n "), pDcb->wReserved1);sAll += sDcbInfo;


	return sAll;
}


int CFaceMegSerialPort02Prcs::getAllComConfig()
{

 	COMMCONFIG CommConfig;
	DWORD size=0;
 
	// COM port exists if GetDefaultCommConfig returns TRUE
	// or changes <size> to indicate COMMCONFIG buffer too small.
	for (int i = 0; i < ME_NUM_COM_MAX; i++) {
		if (0 == GetDefaultCommConfig(m_sPortNameAll[i], &CommConfig, &size)) {
			DWORD err = GetLastError();
			TRACE("Error:%d \n", err);
		} else {
			//process

		}
	}
		 
	return true;
}


int CFaceMegSerialPort02Prcs::availableComs()
{
	static const struct GuidFlag {
		GUID guid; DWORD flags;
	};
	
	GuidFlag setupTokens[] = {
		{ GUID_DEVCLASS_PORTS, DIGCF_PRESENT },
		{ GUID_DEVCLASS_MODEM, DIGCF_PRESENT },
		{ GUID_DEVINTERFACE_COMPORT, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE }
		//{ GUID_DEVINTERFACE_MODEM, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE }
	};

	enum { SetupTokensCount = sizeof(setupTokens) / sizeof(setupTokens[0]) };

	m_sQPortName.clear(); //QList<QSerialPortInfo> serialPortInfoList;
	m_qQPortInfo.clear(); //CStringArray sComAll;
 
	for (int i = 0; i < SetupTokensCount; ++i) {
		const HDEVINFO deviceInfoSet = ::SetupDiGetClassDevs(&setupTokens[i].guid, nullptr, nullptr, setupTokens[i].flags);
		if (deviceInfoSet == INVALID_HANDLE_VALUE)
			return false;// serialPortInfoList;

		SP_DEVINFO_DATA deviceInfoData;
		::memset(&deviceInfoData, 0, sizeof(deviceInfoData));
		deviceInfoData.cbSize = sizeof(deviceInfoData);

		DWORD index = 0;
		while (::SetupDiEnumDeviceInfo(deviceInfoSet, index++, &deviceInfoData)) {
			const CString portName = devicePortName(deviceInfoSet, &deviceInfoData);
			if (portName.IsEmpty() || (-1 != portName.Find(_T("LPT"))))
				continue;

			m_sQPortName.push_back(portName);// if (anyOfPorts(serialPortInfoList, portName)) continue;

			QSerialPortInfoPrivate priv;

			priv.portName = portName;
			priv.device = portNameToSystemLocation(portName);//portName; QSerialPortInfoPrivate::
			priv.description = "description"; //deviceDescription(deviceInfoSet, &deviceInfoData);
			priv.manufacturer = deviceRegistryProperty(deviceInfoSet, &deviceInfoData, SPDRP_MFG);// deviceManufacturer(deviceInfoSet, &deviceInfoData);

			const CString instanceIdentifier = deviceInstanceIdentifier(deviceInfoData.DevInst);

			priv.serialNumber = deviceSerialNumber(instanceIdentifier, deviceInfoData.DevInst);
			priv.vendorIdentifier = deviceVendorIdentifier(instanceIdentifier, priv.hasVendorIdentifier);
			priv.productIdentifier = deviceProductIdentifier(instanceIdentifier, priv.hasProductIdentifier);

			m_qQPortInfo.push_back(priv);// serialPortInfoList.append(priv);
		}
		::SetupDiDestroyDeviceInfoList(deviceInfoSet);
	}

	//const auto portNames = portNamesFromHardwareDeviceMap();
	//for (const QString &portName : portNames) {
	//	if (!anyOfPorts(serialPortInfoList, portName)) {
	//		QSerialPortInfoPrivate priv;
	//		priv.portName = portName;
	//		priv.device = QSerialPortInfoPrivate::portNameToSystemLocation(portName);
	//		serialPortInfoList.append(priv);
	//	}
	//}

	//return serialPortInfoList;
}
CMegSerialPortxj* CFaceMegSerialPort02Prcs::findUsbCom4VidPidI(unsigned short vid, unsigned short pid)
{
	int nR = availableComs();

	const int numPorts = m_qQPortInfo.size();
	for (int i = 0; i < numPorts; ++i) {
		// check if ids match
		if (m_qQPortInfo[i].productIdentifier == pid && // productID.productIdentifier()
			m_qQPortInfo[i].vendorIdentifier == vid) { // vendorIdentifier()
			CMegSerialPortxj* pCom = new CMegSerialPortxj(m_sQPortName[i]);
			if (pCom) {
				m_paSerialPort.Add(pCom);

				return pCom;
			}
		}
	}

	return NULL;
			//vendorID
			// add found serial port name
			//String name = FromQtString(portInfos[i].portName());
			//foundPorts.Add(name);

}
