#pragma once
#include "WifiUtility06WinSock.h"

class  AFX_EXT_CLASS CWifiUtilityxj : public CWifiUtility06WinSock
{
public:
	CWifiUtilityxj();
	~CWifiUtilityxj();
public:
	CDialog* m_pDlgMeWifiSet;

public:
	int showDlgWifiSet();
	
	int findWifiServer();
	int findWifiAddressTcp(CStringA sNodeName, CStringA sServiceName, CComboBox* pCmbWifiAdressTcp);
	int findWifiAddressUdp(CStringA sNodeName, CStringA sServiceName, CComboBox* pCmbWifiAdressUdp);
	int findWifiAddressAll(CStringA sNodeName, CComboBox* pCmbWifiAdressAll);
	int findWifiAddressAllx(CStringA sNodeName, CStringA sServiceName, int nAdrsHintFlat, int nAdrsHintFamily, int nAdrsHitSocktype, CComboBox* pCmbWifiAdressAll, CString& sIpInfo);
	int findWifiAddressAlls(CStringA sNodeName, CStringA sServiceName, int nAdrsHintFlat, int nAdrsHintFamily, int nAdrsHitSocktype, CComboBox* pCmbWifiAdressAll, CString& sIpInfo);
	int findWifiAddressAllp(CStringA sNodeName, CStringA sServiceName, struct addrinfo hints, CComboBox* pCmbWifiAdressAll, CString& sIpInfo);
};

