#pragma once
#include "WifiUtility02Help.h"
class  AFX_EXT_CLASS CWifiUtility03AdaptorNetwork : public CWifiUtility02Help {
public:
	CWifiUtility03AdaptorNetwork();
	~CWifiUtility03AdaptorNetwork();
public:
	int findWifiAdaptor(CComboBox* pCmbWifiAdaptor);
	int findWifiAdaptorNetwk(PWLAN_INTERFACE_INFO_LIST pAdaptor, CComboBox* pCmbWaNetwork);
	int findWifiNtwkConnectInfo(PWLAN_INTERFACE_INFO_LIST pAdaptor, CComboBox* pCmbWnConnectInfo);

};

