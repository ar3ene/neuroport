#pragma once
#include "FaceMegSerialPort.h"
class   AFX_EXT_CLASS  CFaceMegSerialPort02Prcs : public CFaceMegSerialPort {
public:
	CFaceMegSerialPort02Prcs();
	~CFaceMegSerialPort02Prcs();
public:
	CString getComPort(TCHAR *pszComePort, TCHAR * vid, TCHAR * pid);
	CString getUsbCom4VidPidC(TCHAR * vid, TCHAR * pid); //vid (Vendor ID) and PID (Product ID) of a serial USB device
	CString getUsbCom4VidPidI(unsigned short vid, unsigned short pid);

	CMegSerialPortxj* findUsbCom4VidPidI0(unsigned short vid, unsigned short pid);
	CMegSerialPortxj* findUsbCom4VidPidI(unsigned short vid, unsigned short pid);
	
	CString getDbcInfo(const DCB* pDcb);
	int getAllComConfig();
	int availableComs();
};

