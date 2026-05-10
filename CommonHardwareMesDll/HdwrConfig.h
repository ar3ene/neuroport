#pragma once
#include "HardwareDeviceDefinexj.h"
#include "..\CommonToolDll\NeuromoreArray.h"
#define IP_ADDRESS_SIZE INET6_ADDRSTRLEN //80

//#define INET_ADDRSTRLEN  22
//#define INET6_ADDRSTRLEN 65 //(48)

class    AFX_EXT_CLASS CHdwrConfig {
public:
	CHdwrConfig();
	~CHdwrConfig();
public:
	// preparsed values for faster searching of definitions
	CString m_sSectionHdwrModel;//this is set by each devicetype;
	
	CString m_sDriverTypeName;
	ACQ_DRIVER_TYP m_nDriverType;
	int m_nDriverID;

	CString m_sDeviceTypeName;
	DEVICE_LINK_TYPE m_nDeviceType;
	int m_nDeviceID;

	//wifi shield;
	char m_cIpAdress[IP_ADDRESS_SIZE];
	int m_nPort; 

	//dynamic change during run time?
 	BOOL m_bIsValid;
	BOOL m_bIsEnabled;

public:
	int init();
 	int isDriverValide();
	int isDeviceValide();
	int isDriverDeviceValide();
};

