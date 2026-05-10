#pragma once
#include <mutex>
#include <vector>
#include <string>
#include <list>
#include <utility>
#include <winioctl.h>

#ifndef _INC_SETUPAPI
#include <setupapi.h>
#endif //#ifndef _INC_SETUPAPI

#include "MegSerialPortxj.h"
struct QSerialPortInfoPrivate {
 	//static CString portNameToSystemLocation(const CString &source);
	//static CString portNameFromSystemLocation(const CString &source);

	CString portName;
	CString device;
	CString description;
	CString manufacturer;
	CString serialNumber;

	int vendorIdentifier = 0;
	int productIdentifier = 0;

	bool hasVendorIdentifier = false;
	bool hasProductIdentifier = false;
};

class   AFX_EXT_CLASS  CFaceMegSerialPort {
public:
	CFaceMegSerialPort();
	~CFaceMegSerialPort();

public:
	 CString m_sPortNameAll[ME_NUM_COM_MAX];
 
	CPtrArray m_paSerialPort;
	int m_nSerialPortCurrent;
	int m_bOpenAllSyn;

	std::vector<UINT> m_uPortA;
	std::vector<CString> m_sNameA; //ATL::CAtlString  identified com
	std::vector<COMMCONFIG> m_comFigA;

	std::vector<CString> m_sQPortName; //ATL::CAtlString  identified com
	std::vector<QSerialPortInfoPrivate> m_qQPortInfo;


	std::mutex m_mutex;
	std::mutex m_mutexLIst;

	CDialog* m_pDlgSerialPortManager;

public:
	int findAllPortIdNames();
	int clearAllPortIdNames();

	CMegSerialPortxj*  openSelectID(int nID, BOOL bSyn);
	CMegSerialPortxj*  openSelectName(CString sName, BOOL bSyn);

	int openAllPorts(BOOL bSyn);
	int closeAllPorts();

	int lockList();
	int unlockList();
	int acquireCom(CString sPortName);
	int releaseCom(CString sPortName);
	int isLocked(CString sPortName);
	int getAllPortConfig();

	int getCurrentSPNameID(void);
	CString getSelectPortName(int nSelect);

	CMegSerialPortxj* getSerialPort4Id(int nId, BOOL bFlex);
	int setCurrentSerialPort(int nId);
	CMegSerialPortxj* findPort4Name(CString sName);

};


//std::vector<std::wstring> m_sNameAry;
//std::vector<std::pair<UINT, std::wstring>> m_usPortNameAry;
