#include "stdafx.h"
#include "WifiUtility.h"
//#include <pthread.h> //for threading , link with lpthread

CWifiUtility::CWifiUtility()
	: m_pMeWifiSet(NULL)
{
	m_hWiAdptNtwk = NULL;
	m_pWifiLan = NULL;
	m_pBsslist = NULL;
}


CWifiUtility::~CWifiUtility()
{
	if (m_pWifiLan != NULL) {
		WlanFreeMemory(m_pWifiLan);
		m_pWifiLan = NULL;
	}
	if (m_pBsslist != NULL) {
		WlanFreeMemory(m_pBsslist);
		m_pBsslist = NULL;
	}
}


int CWifiUtility::enumerateWlan()
{
	//variables used for WlanEnumInterfaces ready
	if (m_pWifiLan != NULL) {
		WlanFreeMemory(m_pWifiLan);
		m_pWifiLan = NULL;
	}

	// Declare and initialize variables.
 	HANDLE hClient = NULL;
	DWORD dwMaxClient = 2;   //    
	DWORD dwCurVersion = 0;
  	WCHAR GuidString[40] = { 0 };
  
	DWORD dwResult = WlanOpenHandle(dwMaxClient, NULL, &dwCurVersion, &hClient);
	if (dwResult != ERROR_SUCCESS) {
		TRACE(L"WlanOpenHandle failed with error: %u\n", dwResult);
		// FormatMessage can be used to find out why the function failed
		return 1;
	}

	dwResult = WlanEnumInterfaces(hClient, NULL, &m_pWifiLan);
	if (dwResult != ERROR_SUCCESS) {
		TRACE(L"WlanEnumInterfaces failed with error: %u\n", dwResult);
		// FormatMessage can be used to find out why the function failed
		return 1;
	} else {
		TRACE(L"Num Entries: %lu\n", m_pWifiLan->dwNumberOfItems);
		TRACE(L"Current Index: %lu\n", m_pWifiLan->dwIndex);
		for (int i = 0; i < (int)m_pWifiLan->dwNumberOfItems; i++) {
			PWLAN_INTERFACE_INFO pIfInfo = (WLAN_INTERFACE_INFO *)&m_pWifiLan->InterfaceInfo[i];
			TRACE(L"  Interface Index[%d]:\t %lu\n", i, i);
			int iRet = StringFromGUID2(pIfInfo->InterfaceGuid, (LPOLESTR)&GuidString, 39);
			// For c rather than C++ source code, the above line needs to be
			// iRet = StringFromGUID2(&pIfInfo->InterfaceGuid, (LPOLESTR) &GuidString, 39); 
			if (iRet == 0)
				TRACE(L"StringFromGUID2 failed\n");
			else {
				TRACE(L"  InterfaceGUID[%d]: %ws\n", i, GuidString);
			}
			TRACE(L"  Interface Description[%d]: %ws \n", i, pIfInfo->strInterfaceDescription);
			//TRACE(L"\n");
			TRACE(L"  Interface State[%d]:\t \n", i);
			switch (pIfInfo->isState) {
				case wlan_interface_state_not_ready:
					TRACE(L"Not ready\n");
					break;
				case wlan_interface_state_connected:
					TRACE(L"Connected\n");
					break;
				case wlan_interface_state_ad_hoc_network_formed:
					TRACE(L"First node in a ad hoc network\n");
					break;
				case wlan_interface_state_disconnecting:
					TRACE(L"Disconnecting\n");
					break;
				case wlan_interface_state_disconnected:
					TRACE(L"Not connected\n");
					break;
				case wlan_interface_state_associating:
					TRACE(L"Attempting to associate with a network\n");
					break;
				case wlan_interface_state_discovering:
					TRACE(L"Auto configuration is discovering settings for the network\n");
					break;
				case wlan_interface_state_authenticating:
					TRACE(L"In process of authenticating\n");
					break;
				default:
					TRACE(L"Unknown state %ld\n", pIfInfo->isState);
					break;
			}
			TRACE(L"\n");
		}
	}

	//if (pIfList != NULL) {
	//	WlanFreeMemory(pIfList);
	//	pIfList = NULL;
	//}

	return true;
}


int CWifiUtility::checkWifi_obsolete()
{


	using namespace std;

	ofstream xmlFile;
	ifstream xmlFile1;

	string name = "", pass = "";
	string ntyp = "Wi-Fi", netType, fileTest = ">test.txt", check, ntype, fil, xfileName, fileName = "myWlan.xml";
	char c = '"', cho = '2', cho1 = '1', c1;
	netType = c + ntyp + c + fileTest;
	xfileName = c + fileName + c;
	int succ = 0;

	do {
		system("netsh wlan show networks");
		cout << "   >--------------------         TO REFRESS PRESS :1       \n\n   >--------------------         TO CHOOSE NETWORK PRESS : 2              \n\n   >   ";
		cho = _getch();
	} while (cho != '2');

	cout << "\n    Enter the desired network name-------:       ";
	cin >> name;
	do {
		cout << "\n    Enter wifi Password------:        ";
		cin >> pass;
		xmlFile.open(fileName.c_str());

		//Writing a xml file .....................

		xmlFile << "<?xml version=" << c << "1.0" << c << "?>\n";
		xmlFile << "<WLANProfile xmlns=" << c << "http://www.microsoft.com/networking/WLAN/profile/v1" << c << ">\n";
		xmlFile << "<name>";
		xmlFile << name;
		xmlFile << "</name>\n<SSIDConfig>\n<SSID>\n<hex>";
		for (int i = 0; i < name.length(); i++)
			xmlFile << hex << (int)name.at(i);
		xmlFile << "</hex>\n<name>";
		xmlFile << name;
		xmlFile << "</name>\n</SSID>\n</SSIDConfig>\n<connectionType>ESS</connectionType>\n<connectionMode>auto</connectionMode>\n<MSM>\n<security>\n<authEncryption>";
		xmlFile << "\n<authentication>WPA2PSK</authentication>\n<encryption>AES</encryption>\n<useOneX>false</useOneX>\n</authEncryption>\n<sharedKey>";
		xmlFile << "\n<keyType>passPhrase</keyType>\n<protected>false</protected>\n<keyMaterial>";
		xmlFile << pass;
		xmlFile << "</keyMaterial>\n</sharedKey>\n</security>\n</MSM>\n";
		xmlFile << "<MacRandomization xmlns=" << c << "http://www.microsoft.com/networking/WLAN/profile/v3" << c << ">\n";
		xmlFile << "<enableRandomization>false</enableRandomization>\n</MacRandomization>\n</WLANProfile>";
		xmlFile.close();

		//addd the xml file to system profile.............
		system(("netsh wlan add profile filename=" + xfileName).c_str());
		//to let system realize what changes have been made...............
		system("timeout /t 2");
		//to check if connected...........
		system(("netsh interface show interface name=" + netType).c_str());

		xmlFile1.open("test.txt");
		while (!xmlFile1.eof()) {
			xmlFile1 >> c1;
			if (c1 == ':') {
				for (int i = 0; i < 9; i++) {
					xmlFile1 >> c1;
					check = check + c1;
				}
			}
			if (check == "Connected") {
				cout << "...............................................You are connected!!.................................";
				succ = 1; break;
			}
			if (check != "Connected")check = "";



		}
		xmlFile1.close();
		if (succ == 1)break;
	} while (succ != 1);

	return true;
}


int CWifiUtility::checkWifi2()
{


	//variables used for WlanEnumInterfaces ready
	if (m_pWifiLan != NULL) {
		WlanFreeMemory(m_pWifiLan);
		m_pWifiLan = NULL;
	}
	if (m_pBsslist != NULL) {
		WlanFreeMemory(m_pBsslist);
		m_pBsslist = NULL;
	}
	// Declare and initialize variables.
 	HANDLE hClient = NULL;
	DWORD dwMaxClient = 2;      //    
	DWORD dwCurVersion = 0;
	DWORD dwResult = 0;
	DWORD dwRetVal = 0;
	int iRet = 0;

	WCHAR GuidString[39] = { 0 };

	unsigned int i, j, k;

	int iRSSI = 0;

	//1. connecting Wifi
	dwResult = WlanOpenHandle(dwMaxClient, NULL, &dwCurVersion, &hClient);
	if (dwResult != ERROR_SUCCESS) { //FAILED(dwResult)
		TRACE(L"WlanOpenHandle failed with error: %u\n", dwResult);
		return 1;
		// You can use FormatMessage here to find out why the function failed
	}

	//2. Enumerating WiFi adapters (interfaces)
	dwResult = WlanEnumInterfaces(hClient, NULL, &m_pWifiLan);
	if (dwResult != ERROR_SUCCESS) {
		TRACE(L"WlanEnumInterfaces failed with error: %u\n", dwResult);
		return false; // You can use FormatMessage here to find out why the function failed
	}
	if (m_pWifiLan->dwNumberOfItems == 0) {
		TRACE(L"No WiFi adapter found.");
		return false;
	}

	TRACE(L"Num Entries: %lu \n", m_pWifiLan->dwNumberOfItems);
	TRACE(L"Current Index: %lu \n", m_pWifiLan->dwIndex);

	for (i = 0; i < (int)m_pWifiLan->dwNumberOfItems; i++) {

		//3.get Wifi adapter;
		PWLAN_INTERFACE_INFO pIfInfo = (WLAN_INTERFACE_INFO *)&m_pWifiLan->InterfaceInfo[i];
		TRACE(L"  Interface Index[%u]:\t %lu\n", i, i);
		iRet = StringFromGUID2(pIfInfo->InterfaceGuid, (LPOLESTR)&GuidString,  sizeof(GuidString) / sizeof(*GuidString));
		// For c rather than C++ source code, the above line needs to be
		// iRet = StringFromGUID2(&pIfInfo->InterfaceGuid, (LPOLESTR) &GuidString, sizeof(GuidString)/sizeof(*GuidString)); 
		
		if (iRet == 0)
			TRACE(L"StringFromGUID2 failed\n");
		else {
			TRACE(L"  InterfaceGUID[%d]: %ws\n", i, GuidString);
		}
		TRACE(L"  Interface Description[%d]: %ws \n", i, pIfInfo->strInterfaceDescription);
		//TRACE(L"\n");
		TRACE(L"  Interface State[%d]:\t \n", i);
		switch (pIfInfo->isState) {
			case wlan_interface_state_not_ready:
				TRACE(L"Not ready\n");
				break;
			case wlan_interface_state_connected:
				TRACE(L"Connected\n");
				break;
			case wlan_interface_state_ad_hoc_network_formed:
				TRACE(L"First node in a ad hoc network\n");
				break;
			case wlan_interface_state_disconnecting:
				TRACE(L"Disconnecting\n");
				break;
			case wlan_interface_state_disconnected:
				TRACE(L"Not connected\n");
				break;
			case wlan_interface_state_associating:
				TRACE(L"Attempting to associate with a network\n");
				break;
			case wlan_interface_state_discovering:
				TRACE(L"Auto configuration is discovering settings for the network\n");
				break;
			case wlan_interface_state_authenticating:
				TRACE(L"In process of authenticating\n");
				break;
			default:
				TRACE(L"Unknown state %ld\n", pIfInfo->isState);
				break;
		}
		TRACE(L"\n");

		//4.  available networks for this adapter.
		dwResult = WlanGetAvailableNetworkList(hClient,
											   &pIfInfo->InterfaceGuid,
											   0,
											   NULL,
											   &m_pBsslist);

		if (dwResult != ERROR_SUCCESS) { //FAILED(dwResult)
			TRACE(L"WlanGetAvailableNetworkList   error: %u PC in Airplan mode or Wifi turned out? \n", dwResult);
			dwRetVal = 1;
			continue;
 		}

		//5. enumerating networks;
		TRACE(L"WLAN_AVAILABLE_NETWORK_LIST for this interface\n");
		TRACE(L"  Num Entries: %lu\n\n", m_pBsslist->dwNumberOfItems);
		for (j = 0; j < m_pBsslist->dwNumberOfItems; j++) {

			//6. get network from the list;
			WLAN_AVAILABLE_NETWORK* pNetwork = (WLAN_AVAILABLE_NETWORK *)& m_pBsslist->Network[j];

			//7. get SSID (network name)
			TRACE(L"  Profile Name[%u]:  %ws\n", j, pNetwork->strProfileName);
 			TRACE(L"  SSID[%u]:\t\t \n", j);
			if (pNetwork->dot11Ssid.uSSIDLength == 0) {
				 TRACE(L" unkown network name \n");
			}else {
				TRACE("dot11Ssid: %s \n", CString(pNetwork->dot11Ssid.ucSSID));
				//for (k = 0; k < m_pBsslist->dot11Ssid.uSSIDLength; k++) {
				//	TRACE(L"%c", (int)m_pBsslist->dot11Ssid.ucSSID[k]);
				//}
				//TRACE(L"\n");
			}

			//8. Network info
			//TRACE(L"  BSS Network type[%u]:\t ", j);
			switch (pNetwork->dot11BssType) {
				case dot11_BSS_type_infrastructure:
					TRACE(L"BSS Network type[%u]:Infrastructure (%u)\n", j, pNetwork->dot11BssType);
					break;
				case dot11_BSS_type_independent:
					TRACE(L"BSS Network type[%u]:Infrastructure (%u)\n", j, pNetwork->dot11BssType);
					break;
				default:
					TRACE(L"BSS Network type[%u]:Other (%lu)\n", j, pNetwork->dot11BssType);
					break;
			}

			TRACE(L"  Number of BSSIDs[%u]:\t %u\n", j, pNetwork->uNumberOfBssids);

			//TRACE(L"  Connectable[%u]:\t ", j);
			if (pNetwork->bNetworkConnectable)
				TRACE(L"Connectable [%u]: Yes\n", j);
			else {
				TRACE(L"Connectable [%u]: No\n", j);
				TRACE(L"  Not connectable WLAN_REASON_CODE value[%u]:\t %u\n", j, pNetwork->wlanNotConnectableReason);
			}

			TRACE(L"  Number of PHY types supported[%u]:\t %u\n", j, pNetwork->uNumberOfPhyTypes);

			if (pNetwork->wlanSignalQuality == 0)
				iRSSI = -100;
			else if (pNetwork->wlanSignalQuality == 100)
				iRSSI = -50;
			else
				iRSSI = -100 + (pNetwork->wlanSignalQuality / 2);

			TRACE(L"  Signal Quality[%u]:\t %u (RSSI: %i dBm)\n", j, pNetwork->wlanSignalQuality, iRSSI);

			//TRACE(L"  Security Enabled[%u]:\t ", j);
			if (pNetwork->bSecurityEnabled)
				TRACE(L"Security Enabled[%u]:Yes\n", j);
			else
				TRACE(L"Security Enabled[%u]:No\n", j);

			//TRACE(L"  Default AuthAlgorithm[%u]: ", j);
			switch (pNetwork->dot11DefaultAuthAlgorithm) {
				case DOT11_AUTH_ALGO_80211_OPEN:
					TRACE(L"Default AuthAlgorithm[%u]:802.11 Open (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
					break;
				case DOT11_AUTH_ALGO_80211_SHARED_KEY:
					TRACE(L"Default AuthAlgorithm[%u]:802.11 Shared (%u)\n",j,  pNetwork->dot11DefaultAuthAlgorithm);
					break;
				case DOT11_AUTH_ALGO_WPA:
					TRACE(L"Default AuthAlgorithm[%u]:WPA (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
					break;
				case DOT11_AUTH_ALGO_WPA_PSK:
					TRACE(L"Default AuthAlgorithm[%u]:WPA-PSK (%u)\n",j,  pNetwork->dot11DefaultAuthAlgorithm);
					break;
				case DOT11_AUTH_ALGO_WPA_NONE:
					TRACE(L"Default AuthAlgorithm[%u]:WPA-None (%u)\n",j,  pNetwork->dot11DefaultAuthAlgorithm);
					break;
				case DOT11_AUTH_ALGO_RSNA:
					TRACE(L"Default AuthAlgorithm[%u]:RSNA (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
					break;
				case DOT11_AUTH_ALGO_RSNA_PSK:
					TRACE(L"Default AuthAlgorithm[%u]:RSNA with PSK(%u)\n",j,  pNetwork->dot11DefaultAuthAlgorithm);
					break;
				default:
					TRACE(L"Default AuthAlgorithm[%u]:Other (%lu)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
					break;
			}

			//TRACE(L"  Default CipherAlgorithm[%u]: ", j);
			switch (pNetwork->dot11DefaultCipherAlgorithm) {
				case DOT11_CIPHER_ALGO_NONE:
					TRACE(L" Default CipherAlgorithm[%u]:None (0x%x)\n", j, pNetwork->dot11DefaultCipherAlgorithm);
					break;
				case DOT11_CIPHER_ALGO_WEP40:
					TRACE(L" Default CipherAlgorithm[%u]:WEP-40 (0x%x)\n", j, pNetwork->dot11DefaultCipherAlgorithm);
					break;
				case DOT11_CIPHER_ALGO_TKIP:
					TRACE(L" Default CipherAlgorithm[%u]:TKIP (0x%x)\n", j, pNetwork->dot11DefaultCipherAlgorithm);
					break;
				case DOT11_CIPHER_ALGO_CCMP:
					TRACE(L" Default CipherAlgorithm[%u]:CCMP (0x%x)\n", j, pNetwork->dot11DefaultCipherAlgorithm);
					break;
				case DOT11_CIPHER_ALGO_WEP104:
					TRACE(L" Default CipherAlgorithm[%u]:WEP-104 (0x%x)\n", j, pNetwork->dot11DefaultCipherAlgorithm);
					break;
				case DOT11_CIPHER_ALGO_WEP:
					TRACE(L" Default CipherAlgorithm[%u]:WEP (0x%x)\n", j, pNetwork->dot11DefaultCipherAlgorithm);
					break;
				default:
					TRACE(L"Default CipherAlgorithm[%u]:Other (0x%x)\n", j, pNetwork->dot11DefaultCipherAlgorithm);
					break;
			}

			//TRACE(L"  Flags[%u]:\t 0x%x", j, pNetwork->dwFlags);
			if (pNetwork->dwFlags) {
				if (pNetwork->dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED)
					TRACE(L"  Flags[%u]: 0x%x - Currently connected \n", j, pNetwork->dwFlags);
				if (pNetwork->dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE)
					TRACE(L"  Flags[%u]: 0x%x - Has profile \n", j, pNetwork->dwFlags);
			}
			TRACE(L"\n \n");
 		}
	}
 
	//if (pBssList != NULL) {
	//	WlanFreeMemory(pBssList);
	//	pBssList = NULL;
	//}

	//if (m_pWifiLan != NULL) {
	//	WlanFreeMemory(m_pWifiLan);
	//	m_pWifiLan = NULL;
	//}

	return dwRetVal;
}


CString CWifiUtility::getWifiProfile(CString sProfileName)
{

	if (sProfileName.IsEmpty()) {
		if (m_pWifiNtwkConnectInfo) {
			sProfileName = m_pWifiNtwkConnectInfo->strProfileName;
		}
	}
	CString sR, s;

	HANDLE hClient = NULL;
	DWORD dwMaxClient = 2;      //    
	DWORD dwCurVersion = 0;
	DWORD dwResult = 0;
	DWORD dwRetVal = 0;
	int iRet = 0;

	WCHAR GuidString[39] = { 0 };

	unsigned int i;

	/* variables used for WlanEnumInterfaces  */

	PWLAN_INTERFACE_INFO_LIST pIfList = NULL;
	PWLAN_INTERFACE_INFO pIfInfo = NULL;

	LPCWSTR pProfileName = sProfileName; // argv[1];
	LPWSTR pProfileXml = NULL;
	DWORD dwFlags = 0;
	DWORD dwGrantedAccess = 0;

	// Validate the parameters


	

	s.Format(L"Information for profile: %ws\n\n", pProfileName);    sR += s;

	dwResult = WlanOpenHandle(dwMaxClient, NULL, &dwCurVersion, &hClient);
	if (dwResult != ERROR_SUCCESS) {
		s.Format(L"WlanOpenHandle failed with error: %u\n", dwResult);	 sR += s;
		return _T("OpenError");
	}

	dwResult = WlanEnumInterfaces(hClient, NULL, &pIfList);
	if (dwResult != ERROR_SUCCESS) {
		s.Format(L"WlanEnumInterfaces failed with error: %u\n", dwResult);	 sR += s;
		return _T("EnumWifi Face error!");
		// You can use FormatMessage here to find out why the function failed
	}

	s.Format(L"WLAN_INTERFACE_INFO_LIST for this system\n");   sR += s;

	s.Format(L"Num Entries: %lu\n", pIfList->dwNumberOfItems);	sR += s;
	s.Format(L"Current Index: %lu\n\n", pIfList->dwIndex);	sR += s;
	for (i = 0; i < (int)pIfList->dwNumberOfItems; i++) {
		pIfInfo = (WLAN_INTERFACE_INFO *)&pIfList->InterfaceInfo[i];
		s.Format(L"  Interface Index[%u]:\t %lu\n", i, i);
		iRet = StringFromGUID2(pIfInfo->InterfaceGuid, (LPOLESTR)&GuidString, sizeof(GuidString) / sizeof(*GuidString));
		// For c rather than C++ source code, the above line needs to be
		// iRet = StringFromGUID2(&pIfInfo->InterfaceGuid, (LPOLESTR) &GuidString, 
		//     sizeof(GuidString)/sizeof(*GuidString)); 
		if (iRet == 0) {
			s.Format(L"StringFromGUID2 failed\n");	  sR += s;
		}else {
			s.Format(L"  InterfaceGUID[%d]: %ws\n", i, GuidString);	sR += s;
		}																					 
		s.Format(L"  Interface Description[%d]: %ws \n", i, pIfInfo->strInterfaceDescription);	 	sR += s;
 		s.Format(L"  Interface State[%d]:\t ", i); sR += s;
		switch (pIfInfo->isState) {
			case wlan_interface_state_not_ready:
				s.Format(L"Not ready\n");	sR += s;
				break;
			case wlan_interface_state_connected:
				s.Format(L"Connected\n");  sR += s;
				break;
			case wlan_interface_state_ad_hoc_network_formed:
				s.Format(L"First node in a ad hoc network\n"); sR += s;
				break;
			case wlan_interface_state_disconnecting:
				s.Format(L"Disconnecting\n");	sR += s;
				break;
			case wlan_interface_state_disconnected:
				s.Format(L"Not connected\n"); sR += s;
				break;
			case wlan_interface_state_associating:
				s.Format(L"Attempting to associate with a network\n"); sR += s;
				break;
			case wlan_interface_state_discovering:
				s.Format(L"Auto configuration is discovering settings for the network\n");sR += s;
				break;																	   
			case wlan_interface_state_authenticating:
				s.Format(L"In process of authenticating\n");   sR += s;
				break;
			default:
				s.Format(L"Unknown state %ld\n", pIfInfo->isState);	 sR += s;
				break;
		}
		s.Format(L"\n\n");	   sR += s;

		dwResult = WlanGetProfile(hClient,
								  &pIfInfo->InterfaceGuid,
								  pProfileName,
								  NULL,
								  &pProfileXml,
								  &dwFlags,
								  &dwGrantedAccess);

		if (dwResult != ERROR_SUCCESS) {
			s.Format(L"WlanGetProfile failed with error: %u\n", dwResult);	 sR += s;
			TRACE(sR);
			continue;
		}

		s.Format(L"  Profile Name:  %ws\n", pProfileName);

		s.Format(L"  Profile XML string:\n");
		s.Format(L"%ws\n\n", pProfileXml);

		s.Format(L"  dwFlags:\t    0x%x", dwFlags);
		//                    if (dwFlags & WLAN_PROFILE_GET_PLAINTEXT_KEY)
		//                        s.Format(L"   Get Plain Text Key");
		if (dwFlags & WLAN_PROFILE_GROUP_POLICY)
			s.Format(L"  Group Policy");
		if (dwFlags & WLAN_PROFILE_USER)
			s.Format(L"  Per User Profile");
		s.Format(L"\n");

		s.Format(L"  dwGrantedAccess:  0x%x", dwGrantedAccess);
		if (dwGrantedAccess & WLAN_READ_ACCESS)
			s.Format(L"  Read access");
		if (dwGrantedAccess & WLAN_EXECUTE_ACCESS)
			s.Format(L"  Execute access");
		if (dwGrantedAccess & WLAN_WRITE_ACCESS)
			s.Format(L"  Write access");
		s.Format(L"\n");

		s.Format(L"\n");
	}



	if (pProfileXml != NULL) {
		WlanFreeMemory(pProfileXml);
		pProfileXml = NULL;
	}

	if (pIfList != NULL) {
		WlanFreeMemory(pIfList);
		pIfList = NULL;
	}

	return sR;

}

USHORT  CWifiUtility::getInPort(sockaddr* sa)
{
	if (sa->sa_family == AF_INET) {
		return (((struct sockaddr_in*)sa)->sin_port);
	}

	return (((struct sockaddr_in6*)sa)->sin6_port);

}


 int CWifiUtility::cleanWifiAdaptor()
 {
	 if (m_pWifiLan != NULL) {
		 WlanFreeMemory(m_pWifiLan);
		 m_pWifiLan = NULL;
	 }
	 m_hWiAdptNtwk = NULL;
	 return true;
 }


 int CWifiUtility::cleanWifiNetwork()
 {
	 if (m_pBsslist != NULL) {
		 WlanFreeMemory(m_pBsslist);
		 m_pBsslist = NULL;
	 }
	 return true;
 }


 int CWifiUtility::cleanWifiNetworkConnectInfo()
 {

	 if (m_pWifiNtwkConnectInfo != NULL) {
		 WlanFreeMemory(m_pWifiNtwkConnectInfo);
		 m_pWifiNtwkConnectInfo = NULL;
	 }

	 return true;
 }


 int CWifiUtility::listIpAddresses()// IpAddresses& ipAddrs)
 {
	 m_ipAddresses.reset();

	 IP_ADAPTER_ADDRESSES* adapter_addresses(NULL);
	 IP_ADAPTER_ADDRESSES* adapter(NULL);
	 ULONG flags = GAA_FLAG_SKIP_ANYCAST |GAA_FLAG_SKIP_MULTICAST |GAA_FLAG_SKIP_DNS_SERVER | GAA_FLAG_SKIP_FRIENDLY_NAME;

	 // Start with a 16 KB buffer and resize if needed - multiple attempts in case interfaces change while
	 // we are in the middle of querying them.
	 DWORD adapter_addresses_buffer_size = 16 * 1024;// KB;
	 for (int attempts = 0; attempts != 3; ++attempts) {
		 adapter_addresses = (IP_ADAPTER_ADDRESSES*)malloc(adapter_addresses_buffer_size);
		 ASSERT(adapter_addresses);

		 DWORD error = ::GetAdaptersAddresses(
			 AF_UNSPEC,
			 flags,
			 NULL,
			 adapter_addresses,
			 &adapter_addresses_buffer_size);

		 if (ERROR_SUCCESS == error) {
			 // We're done here, people!
			 break;
		 } else if (ERROR_BUFFER_OVERFLOW == error) {
			 // Try again with the new size
			 free(adapter_addresses);
			 adapter_addresses = NULL;

			 continue;
		 } else {
			 // Unexpected error code - log and throw
			 free(adapter_addresses);
			 adapter_addresses = NULL;

			 continue;
			 //return false;
			 //LOG_AND_THROW_HERE();
		 }
	 }

	 // Iterate through all of the adapters
	 for (adapter = adapter_addresses; NULL != adapter; adapter = adapter->Next) {
		 // Skip loopback adapters
		 if (IF_TYPE_SOFTWARE_LOOPBACK == adapter->IfType) {
			 continue;
		 }

		 // Parse all IPv4 and IPv6 addresses
		 for ( IP_ADAPTER_UNICAST_ADDRESS* address = adapter->FirstUnicastAddress; NULL != address;address = address->Next) {
			 auto family = address->Address.lpSockaddr->sa_family;
			 if (AF_INET == family) {
				 // IPv4
				 SOCKADDR_IN* ipv4 = reinterpret_cast<SOCKADDR_IN*>(address->Address.lpSockaddr);

				 char str_buffer[INET_ADDRSTRLEN] = { 0 };
				 inet_ntop(AF_INET, &(ipv4->sin_addr), str_buffer, INET_ADDRSTRLEN);
				 m_ipAddresses.uniCastIpv4.push_back(str_buffer);
			 } else if (AF_INET6 == family) {
				 // IPv6
				 SOCKADDR_IN6* ipv6 = reinterpret_cast<SOCKADDR_IN6*>(address->Address.lpSockaddr);

				 char str_buffer[INET6_ADDRSTRLEN] = { 0 };
				 inet_ntop(AF_INET6, &(ipv6->sin6_addr), str_buffer, INET6_ADDRSTRLEN);

				 std::string ipv6_str(str_buffer);

				 // Detect and skip non-external addresses
				 bool is_link_local(false);
				 bool is_special_use(false);

				 if (0 == ipv6_str.find("fe")) {
					 char c = ipv6_str[2];
					 if (c == '8' || c == '9' || c == 'a' || c == 'b') {
						 is_link_local = true;
					 }
				 } else if (0 == ipv6_str.find("2001:0:")) {
					 is_special_use = true;
				 }

				 if (!(is_link_local || is_special_use)) {
					 m_ipAddresses.uniCastIpv6.push_back(ipv6_str);
				 }
			 } else {
				 // Skip all other types of addresses
				 continue;
			 }
		 }
	 }

	 // Cleanup
	 free(adapter_addresses);
	 adapter_addresses = NULL;

	 for (int i = 0; i < m_ipAddresses.uniCastIpv4.size(); i++) {
		 TRACE("IPv4:%s \n", m_ipAddresses.uniCastIpv4[i].c_str());
		 //TRACE("%s \n", CString(m_ipAddresses.uniCastIpv4[i].c_str()));
	 }
	 for (int i = 0; i < m_ipAddresses.uniCastIpv6.size(); i++) {
		 TRACE("IPv6:%s \n", m_ipAddresses.uniCastIpv6[i].c_str());
		 //TRACE("%s \n", CString(m_ipAddresses.uniCastIpv6[i].c_str()));
	 }
	 // Cheers!
	 return true;
 }


 int CWifiUtility::listNtwkAdaptorInfo(int nFamily)
 {
	 /* Declare and initialize variables */
#define WORKING_BUFFER_SIZE 15000
#define MAX_TRIES 3
#define MALLOC(x) HeapAlloc(GetProcessHeap(), 0, (x))
#define FREE(x) HeapFree(GetProcessHeap(), 0, (x))

	 m_ipAddresses.reset();

	 DWORD dwSize = 0;
	 DWORD dwRetVal = 0;

	 unsigned int i = 0;

	 // Set the flags to pass to GetAdaptersAddresses
	 ULONG flags = GAA_FLAG_INCLUDE_PREFIX;

	 // default to unspecified address family (both)
	 ULONG family = AF_UNSPEC;

	 LPVOID lpMsgBuf = NULL;

	 PIP_ADAPTER_ADDRESSES pAddresses = NULL;
	 ULONG outBufLen = 0;
	 ULONG Iterations = 0;

	 PIP_ADAPTER_ADDRESSES pCurrAddresses = NULL;
	 PIP_ADAPTER_UNICAST_ADDRESS pUnicast = NULL;
	 PIP_ADAPTER_ANYCAST_ADDRESS pAnycast = NULL;
	 PIP_ADAPTER_MULTICAST_ADDRESS pMulticast = NULL;
	 IP_ADAPTER_DNS_SERVER_ADDRESS *pDnServer = NULL;
	 IP_ADAPTER_PREFIX *pPrefix = NULL;

	 //if (argc != 2) {
		// TRACE(" Usage: getadapteraddresses family\n");
		// TRACE("        getadapteraddresses 4 (for IPv4)\n");
		// TRACE("        getadapteraddresses 6 (for IPv6)\n");
		// TRACE("        getadapteraddresses A (for both IPv4 and IPv6)\n");
		// exit(1);
	 //}

	 switch (nFamily) {
		 case 0:
 		 family = AF_INET;
		 break;
		 case 1:
			 family = AF_INET6;
			 break;
		 default:
			 family == AF_UNSPEC;
 	 }

	 if (family == AF_INET)
		 TRACE("AF_INET\n");
	 if (family == AF_INET6)
		 TRACE("AF_INET6\n");
	 if (family == AF_UNSPEC)
		 TRACE("AF_UNSPEC\n\n");

	 // Allocate a 15 KB buffer to start with.
	 outBufLen = WORKING_BUFFER_SIZE;

	 do {

		 pAddresses = (IP_ADAPTER_ADDRESSES *)  MALLOC(outBufLen);
		 if (pAddresses == NULL) {
			 TRACE ("Memory allocation failed for IP_ADAPTER_ADDRESSES struct\n");
			 return false;// exit(1);
		 }

		 dwRetVal =	  GetAdaptersAddresses(family, flags, NULL, pAddresses, &outBufLen);

		 if (dwRetVal == ERROR_BUFFER_OVERFLOW) {
			 FREE(pAddresses);
			 pAddresses = NULL;
		 } else {
			 break;
		 }

		 Iterations++;

	 } while ((dwRetVal == ERROR_BUFFER_OVERFLOW) && (Iterations < MAX_TRIES));

	 if (dwRetVal == NO_ERROR) {
		 // If successful, output some information from the data we received
		 CStringA s, ss;
		 pCurrAddresses = pAddresses;
		 for (pCurrAddresses = pAddresses; NULL != pCurrAddresses; pCurrAddresses = pCurrAddresses->Next) {// while (pCurrAddresses) {
			 TRACE("\tLength of the IP_ADAPTER_ADDRESS struct: %ld\n", pCurrAddresses->Length);
			 TRACE("\tIfIndex (IPv4 interface): %u\n", pCurrAddresses->IfIndex);
			 TRACE("\tAdapter name: %s\n", pCurrAddresses->AdapterName);

			 pUnicast = pCurrAddresses->FirstUnicastAddress;
			 if (pUnicast != NULL) {
				 for (i = 0; pUnicast != NULL; i++) {
					 auto family = pUnicast->Address.lpSockaddr->sa_family;
					 if (AF_INET == family) {
						 // IPv4
						 SOCKADDR_IN* ipv4 = reinterpret_cast<SOCKADDR_IN*>(pUnicast->Address.lpSockaddr);

						 char str_buffer[INET_ADDRSTRLEN] = { 0 };
						 inet_ntop(AF_INET, &(ipv4->sin_addr), str_buffer, INET_ADDRSTRLEN);
						 m_ipAddresses.uniCastIpv4.push_back(str_buffer);
					 } else if (AF_INET6 == family) {
						 // IPv6
						 SOCKADDR_IN6* ipv6 = reinterpret_cast<SOCKADDR_IN6*>(pUnicast->Address.lpSockaddr);

						 char str_buffer[INET6_ADDRSTRLEN] = { 0 };
						 inet_ntop(AF_INET6, &(ipv6->sin6_addr), str_buffer, INET6_ADDRSTRLEN);

						 std::string ipv6_str(str_buffer);

						 // Detect and skip non-external addresses
						 bool is_link_local(false);
						 bool is_special_use(false);

						 if (0 == ipv6_str.find("fe")) {
							 char c = ipv6_str[2];
							 if (c == '8' || c == '9' || c == 'a' || c == 'b') {
								 is_link_local = true;
							 }
						 } else if (0 == ipv6_str.find("2001:0:")) {
							 is_special_use = true;
						 }

						 if (!(is_link_local || is_special_use)) {
							 m_ipAddresses.uniCastIpv6.push_back(ipv6_str);
						 }
					 } else {
						 // Skip all other types of addresses
						 ;// continue;
					 }
					 pUnicast = pUnicast->Next;
 				 }
				 TRACE("\tNumber of Unicast Addresses: %d\n", i);
			 } else {
				 TRACE("\tNo Unicast Addresses\n");
 			 }

			 pAnycast = pCurrAddresses->FirstAnycastAddress;
			 if (pAnycast) {
				 for (i = 0; pAnycast != NULL; i++)
					 pAnycast = pAnycast->Next;
				 TRACE("\tNumber of Anycast Addresses: %d\n", i);
			 } else
				 TRACE("\tNo Anycast Addresses\n");

			 pMulticast = pCurrAddresses->FirstMulticastAddress;
			 if (pMulticast) {
				 for (i = 0; pMulticast != NULL; i++)
					 pMulticast = pMulticast->Next;
				 TRACE("\tNumber of Multicast Addresses: %d\n", i);
			 } else
				 TRACE("\tNo Multicast Addresses\n");

			 pDnServer = pCurrAddresses->FirstDnsServerAddress;
			 if (pDnServer) {
				 for (i = 0; pDnServer != NULL; i++)
					 pDnServer = pDnServer->Next;
				 TRACE("\tNumber of DNS Server Addresses: %d\n", i);
			 } else
				 TRACE("\tNo DNS Server Addresses\n");

			 TRACE("\tDNS Suffix: %wS\n", pCurrAddresses->DnsSuffix);
			 TRACE("\tDescription: %wS\n", pCurrAddresses->Description);
			 TRACE("\tFriendly name: %wS\n", pCurrAddresses->FriendlyName);

			 if (pCurrAddresses->PhysicalAddressLength != 0) {
				// TRACE("\tPhysical address: ");
				 ss = "\tPhysical address: ";// .Empty();
				 for (i = 0; i < (int)pCurrAddresses->PhysicalAddressLength; i++) {
					 if (i == (pCurrAddresses->PhysicalAddressLength - 1)) {
  						 s.Format(" %.2X ", (int)pCurrAddresses->PhysicalAddress[i]); //TRACE("\tPhysical address:%.2X\n", (int)pCurrAddresses->PhysicalAddress[i]);
						 ss += s;
					 } else {
						 s.Format("%.2X-", (int)pCurrAddresses->PhysicalAddress[i]); //TRACE("\tPhysical address:%.2X-", (int)pCurrAddresses->PhysicalAddress[i]);
						 ss += s;
					 }
				 }
 				 TRACE(ss + "\n");
			 }
			 TRACE("\tFlags: %ld\n", pCurrAddresses->Flags);
			 TRACE("\tMtu: %lu\n", pCurrAddresses->Mtu);
			 TRACE("\tIfType: %ld\n", pCurrAddresses->IfType);
			 TRACE("\tOperStatus: %ld\n", pCurrAddresses->OperStatus);
			 TRACE("\tIpv6IfIndex (IPv6 interface): %u\n", pCurrAddresses->Ipv6IfIndex);
			 ss = ("\tZoneIndices (hex):");// TRACE("\tZoneIndices (hex): ");
			 for (i = 0; i < 16; i++) {
				 s.Format("%lx ", pCurrAddresses->ZoneIndices[i]); ss += s;//  TRACE("%lx ", pCurrAddresses->ZoneIndices[i]);
 			 }
			 TRACE(ss + "\n");// ss += "\n\n";// TRACE("\n");

			 TRACE("\tTransmit link speed: %I64u\n", pCurrAddresses->TransmitLinkSpeed);
			 TRACE("\tReceive link speed: %I64u\n", pCurrAddresses->ReceiveLinkSpeed);

			 pPrefix = pCurrAddresses->FirstPrefix;
			 if (pPrefix) {
				 for (i = 0; pPrefix != NULL; i++)
					 pPrefix = pPrefix->Next;
				 TRACE("\tNumber of IP Adapter Prefix entries: %d\n", i);
			 } else
				 TRACE("\tNumber of IP Adapter Prefix entries: 0\n");

			 TRACE("\n\n");

			 //me;

			// pCurrAddresses = pCurrAddresses->Next;
		 }
	 } else {
		 TRACE("Call to GetAdaptersAddresses failed with error: %d\n", dwRetVal);
		 if (dwRetVal == ERROR_NO_DATA)
			 TRACE("\tNo addresses were found for the requested parameters\n");
		 else {

			 if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER |
				 FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				 NULL, dwRetVal, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
				 // Default language
				 (LPTSTR)& lpMsgBuf, 0, NULL)) {
				 TRACE("\tError: %s", lpMsgBuf);
				 LocalFree(lpMsgBuf);
				 if (pAddresses)
					 FREE(pAddresses);
				 return false;// exit(1);
			 }
		 }
	 }

	 if (pAddresses) {
		 FREE(pAddresses);
	 }

	 //jing
	 for (int i = 0; i < m_ipAddresses.uniCastIpv4.size(); i++) {
		 TRACE("IPv4:%s \n", m_ipAddresses.uniCastIpv4[i].c_str());
		 //TRACE("%s \n", CString(m_ipAddresses.uniCastIpv4[i].c_str()));
	 }
	 for (int i = 0; i < m_ipAddresses.uniCastIpv6.size(); i++) {
		 TRACE("IPv6:%s \n", m_ipAddresses.uniCastIpv6[i].c_str());
		 //TRACE("%s \n", CString(m_ipAddresses.uniCastIpv6[i].c_str()));
	 }
	 return true;
 }

 int CWifiUtility::listNtwkAdaptorInfox()
 {
	 /* Declare and initialize variables */
#define WORKING_BUFFER_SIZE 15000
#define MAX_TRIES 3
#define MALLOC(x) HeapAlloc(GetProcessHeap(), 0, (x))
#define FREE(x) HeapFree(GetProcessHeap(), 0, (x))

	 m_ipAddresses.reset();

	 DWORD dwSize = 0;
	 DWORD dwRetVal = 0;
	 unsigned int i = 0;
	 // Set the flags to pass to GetAdaptersAddresses
	 ULONG flags = GAA_FLAG_INCLUDE_PREFIX;

	 // default to unspecified address family (both)
	 ULONG family = AF_UNSPEC;
	 LPVOID lpMsgBuf = NULL;
	 PIP_ADAPTER_ADDRESSES pAddresses = NULL;
	 ULONG outBufLen = 0;
	 ULONG Iterations = 0;

	 PIP_ADAPTER_ADDRESSES pCurrAddresses = NULL;
	 PIP_ADAPTER_UNICAST_ADDRESS pUnicast = NULL;
	 PIP_ADAPTER_ANYCAST_ADDRESS pAnycast = NULL;
	 PIP_ADAPTER_MULTICAST_ADDRESS pMulticast = NULL;
	 IP_ADAPTER_DNS_SERVER_ADDRESS *pDnServer = NULL;
	 IP_ADAPTER_PREFIX *pPrefix = NULL;


	 // Allocate a 15 KB buffer to start with.
	 outBufLen = WORKING_BUFFER_SIZE;

	 do {

		 pAddresses = (IP_ADAPTER_ADDRESSES *)  MALLOC(outBufLen);
		 if (pAddresses == NULL) {
			 TRACE ("Memory allocation failed for IP_ADAPTER_ADDRESSES struct\n");
			 return false;// exit(1);
		 }

		 dwRetVal =	  GetAdaptersAddresses(family, flags, NULL, pAddresses, &outBufLen);

		 if (dwRetVal == ERROR_BUFFER_OVERFLOW) {
			 FREE(pAddresses);
			 pAddresses = NULL;
		 } else {
			 break;
		 }

		 Iterations++;

	 } while ((dwRetVal == ERROR_BUFFER_OVERFLOW) && (Iterations < MAX_TRIES));

	 if (dwRetVal == NO_ERROR) {
		 // If successful, output some information from the data we received
		 CStringA s, ss;
		 pCurrAddresses = pAddresses;
		 for (pCurrAddresses = pAddresses; NULL != pCurrAddresses; pCurrAddresses = pCurrAddresses->Next) {// while (pCurrAddresses) {
			 TRACE("\tLength of the IP_ADAPTER_ADDRESS struct: %ld\n", pCurrAddresses->Length);
			 TRACE("\tIfIndex (IPv4 interface): %u\n", pCurrAddresses->IfIndex);
			 TRACE("\tAdapter name: %s\n", pCurrAddresses->AdapterName);

			 //unicast
			 int i = 0;
			 for (pUnicast = pCurrAddresses->FirstUnicastAddress; pUnicast != NULL; pUnicast = pUnicast = pUnicast->Next, i++) {
				 auto family = pUnicast->Address.lpSockaddr->sa_family;
				 if (AF_INET == family) {
					 // IPv4
					 SOCKADDR_IN* ipv4 = reinterpret_cast<SOCKADDR_IN*>(pUnicast->Address.lpSockaddr);

					 char str_buffer[INET_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET, &(ipv4->sin_addr), str_buffer, INET_ADDRSTRLEN);
					 m_ipAddresses.uniCastIpv4.push_back(str_buffer);
				 } else if (AF_INET6 == family) {
					 // IPv6
					 SOCKADDR_IN6* ipv6 = reinterpret_cast<SOCKADDR_IN6*>(pUnicast->Address.lpSockaddr);

					 char str_buffer[INET6_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET6, &(ipv6->sin6_addr), str_buffer, INET6_ADDRSTRLEN);
 					 m_ipAddresses.uniCastIpv6.push_back(str_buffer);
 				 } else {
					 TRACE("Skip all other family types of UnicastAddress :%d \n", i);
 				 }
 			 }
			 TRACE("\tNumber of Unicast Addresses: %d\n", i);


			 //any cast;
			 i = 0;
			 for (pAnycast = pCurrAddresses->FirstAnycastAddress; NULL != pAnycast; pAnycast = pAnycast->Next, i++) {
				 auto family = pAnycast->Address.lpSockaddr->sa_family;
				 if (AF_INET == family) {
					 // IPv4
					 SOCKADDR_IN* ipv4 = reinterpret_cast<SOCKADDR_IN*>(pAnycast->Address.lpSockaddr);

					 char str_buffer[INET_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET, &(ipv4->sin_addr), str_buffer, INET_ADDRSTRLEN);
					 m_ipAddresses.anyCastIpv4.push_back(str_buffer);
				 } else if (AF_INET6 == family) {
					 // IPv6
					 SOCKADDR_IN6* ipv6 = reinterpret_cast<SOCKADDR_IN6*>(pAnycast->Address.lpSockaddr);

					 char str_buffer[INET6_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET6, &(ipv6->sin6_addr), str_buffer, INET6_ADDRSTRLEN);
 					 m_ipAddresses.anyCastIpv6.push_back(str_buffer);
					 
				 } else {
					 TRACE("Skip all other family types of anycast :%d \n", i);
				 }
			 } 
			TRACE("\tNumber of Anycast Addresses: %d\n", i);
 
			i = 0;
			 for(pMulticast = pCurrAddresses->FirstMulticastAddress;  NULL != pMulticast;pMulticast = pMulticast->Next, i++){
				 auto family = pMulticast->Address.lpSockaddr->sa_family;
				 if (AF_INET == family) {
					 // IPv4
					 SOCKADDR_IN* ipv4 = reinterpret_cast<SOCKADDR_IN*>(pMulticast->Address.lpSockaddr);

					 char str_buffer[INET_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET, &(ipv4->sin_addr), str_buffer, INET_ADDRSTRLEN);
					 m_ipAddresses.multiCastIpv4.push_back(str_buffer);
				 } else if (AF_INET6 == family) {
					 // IPv6
					 SOCKADDR_IN6* ipv6 = reinterpret_cast<SOCKADDR_IN6*>(pMulticast->Address.lpSockaddr);

					 char str_buffer[INET6_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET6, &(ipv6->sin6_addr), str_buffer, INET6_ADDRSTRLEN);
					 m_ipAddresses.multiCastIpv6.push_back(str_buffer);

				 } else {
					 TRACE("Skip all other family types of multicast :%d \n", i);
				 }
			 } 
 			TRACE("\tNumber of Multicast Addresses: %d\n", i);

			i = 0;
			for (pDnServer = pCurrAddresses->FirstDnsServerAddress; NULL != pDnServer; pDnServer = pDnServer->Next, i++) {
				auto family = pDnServer->Address.lpSockaddr->sa_family;
				if (AF_INET == family) {
					// IPv4
					SOCKADDR_IN* ipv4 = reinterpret_cast<SOCKADDR_IN*>(pDnServer->Address.lpSockaddr);

					char str_buffer[INET_ADDRSTRLEN] = { 0 };
					inet_ntop(AF_INET, &(ipv4->sin_addr), str_buffer, INET_ADDRSTRLEN);
					m_ipAddresses.dnsIpv4.push_back(str_buffer);
				} else if (AF_INET6 == family) {
					// IPv6
					SOCKADDR_IN6* ipv6 = reinterpret_cast<SOCKADDR_IN6*>(pDnServer->Address.lpSockaddr);

					char str_buffer[INET6_ADDRSTRLEN] = { 0 };
					inet_ntop(AF_INET6, &(ipv6->sin6_addr), str_buffer, INET6_ADDRSTRLEN);
					m_ipAddresses.dnsIpv6.push_back(str_buffer);

				} else {
					TRACE("Skip all other family types of  DnsServer :%d \n", i);
				}
			}
			TRACE("\tNumber of DNS Server Addresses: %d\n", i);
 

			 TRACE("\tDNS Suffix: %wS\n", pCurrAddresses->DnsSuffix);
			 TRACE("\tDescription: %wS\n", pCurrAddresses->Description);
			 TRACE("\tFriendly name: %wS\n", pCurrAddresses->FriendlyName);

			 if (pCurrAddresses->PhysicalAddressLength != 0) {
				// TRACE("\tPhysical address: ");
				 ss = "\tPhysical address: ";// .Empty();
				 for (i = 0; i < (int)pCurrAddresses->PhysicalAddressLength; i++) {
					 if (i == (pCurrAddresses->PhysicalAddressLength - 1)) {
  						 s.Format(" %.2X ", (int)pCurrAddresses->PhysicalAddress[i]); //TRACE("\tPhysical address:%.2X\n", (int)pCurrAddresses->PhysicalAddress[i]);
						 ss += s;
					 } else {
						 s.Format("%.2X-", (int)pCurrAddresses->PhysicalAddress[i]); //TRACE("\tPhysical address:%.2X-", (int)pCurrAddresses->PhysicalAddress[i]);
						 ss += s;
					 }
				 }
 				 TRACE(ss + "\n");
			 }
			 TRACE("\tFlags: %ld\n", pCurrAddresses->Flags);
			 TRACE("\tMtu: %lu\n", pCurrAddresses->Mtu);
			 TRACE("\tIfType: %ld\n", pCurrAddresses->IfType);
			 TRACE("\tOperStatus: %ld\n", pCurrAddresses->OperStatus);
			 TRACE("\tIpv6IfIndex (IPv6 interface): %u\n", pCurrAddresses->Ipv6IfIndex);
			 ss = ("\tZoneIndices (hex):");// TRACE("\tZoneIndices (hex): ");
			 for (i = 0; i < 16; i++) {
				 s.Format("%lx ", pCurrAddresses->ZoneIndices[i]); ss += s;//  TRACE("%lx ", pCurrAddresses->ZoneIndices[i]);
 			 }
			 TRACE(ss + "\n");// ss += "\n\n";// TRACE("\n");

			 TRACE("\tTransmit link speed: %I64u\n", pCurrAddresses->TransmitLinkSpeed);
			 TRACE("\tReceive link speed: %I64u\n", pCurrAddresses->ReceiveLinkSpeed);

			 i = 0;
			 for(pPrefix = pCurrAddresses->FirstPrefix; NULL != pPrefix; pPrefix = pPrefix->Next, i++){
				 auto family = pPrefix->Address.lpSockaddr->sa_family;
				 if (AF_INET == family) {
					 // IPv4
					 SOCKADDR_IN* ipv4 = reinterpret_cast<SOCKADDR_IN*>(pPrefix->Address.lpSockaddr);

					 char str_buffer[INET_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET, &(ipv4->sin_addr), str_buffer, INET_ADDRSTRLEN);
					 m_ipAddresses.prefixIpv4.push_back(str_buffer);
				 } else if (AF_INET6 == family) {
					 // IPv6
					 SOCKADDR_IN6* ipv6 = reinterpret_cast<SOCKADDR_IN6*>(pPrefix->Address.lpSockaddr);

					 char str_buffer[INET6_ADDRSTRLEN] = { 0 };
					 inet_ntop(AF_INET6, &(ipv6->sin6_addr), str_buffer, INET6_ADDRSTRLEN);
					 m_ipAddresses.prefixIpv6.push_back(str_buffer);

				 } else {
					 TRACE("Skip all other family types of  Prefix :%d \n", i);
				 }
			 }  
 			TRACE("\tNumber of IP Adapter Prefix entries: %d\n", i);

			 TRACE("\n\n");

			 //me;

			// pCurrAddresses = pCurrAddresses->Next;
		 }
	 } else {
		 TRACE("Call to GetAdaptersAddresses failed with error: %d\n", dwRetVal);
		 if (dwRetVal == ERROR_NO_DATA)
			 TRACE("\tNo addresses were found for the requested parameters\n");
		 else {

			 if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER |
				 FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				 NULL, dwRetVal, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
				 // Default language
				 (LPTSTR)& lpMsgBuf, 0, NULL)) {
				 TRACE("\tError: %s", lpMsgBuf);
				 LocalFree(lpMsgBuf);
				 if (pAddresses)
					 FREE(pAddresses);
				 return false;// exit(1);
			 }
		 }
	 }

	 if (pAddresses) {
		 FREE(pAddresses);
	 }

	 //jing
	 for (int i = 0; i < m_ipAddresses.uniCastIpv4.size(); i++) {
		 TRACE("IPv4:%s \n", m_ipAddresses.uniCastIpv4[i].c_str());
		 //TRACE("%s \n", CString(m_ipAddresses.uniCastIpv4[i].c_str()));
	 }
	 for (int i = 0; i < m_ipAddresses.uniCastIpv6.size(); i++) {
		 TRACE("IPv6:%s \n", m_ipAddresses.uniCastIpv6[i].c_str());
		 //TRACE("%s \n", CString(m_ipAddresses.uniCastIpv6[i].c_str()));
	 }
	 return true;
 }


 SOCKET CWifiUtility::getLListenSockLocal()
 {

	 // Create a listening socket
	 SOCKET ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	 // Get the local host information
	 hostent* localHost = gethostbyname("");
	 //hostent* localHost = gethostname("");
	 char* localIP = inet_ntoa(*(struct in_addr *)*localHost->h_addr_list);

	 // Set up the sockaddr structure
	 struct sockaddr_in saServer;
	 saServer.sin_family = AF_INET;
	 saServer.sin_addr.s_addr = inet_addr(localIP);
	 saServer.sin_port = htons(5150);

	 // Bind the listening socket using the information in the sockaddr structure
	 bind(ListenSocket, (SOCKADDR*)&saServer, sizeof(saServer));

	 return ListenSocket;
 }

 int CWifiUtility::getNameInfo(char* hostName, u_short port)
 {
// #define NI_MAXHOST  1025
//#define NI_MAXSERV    32
	 WSADATA wsaData;
	 int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	 if (iResult != 0) {
		 TRACE("WSAStartup failed: %d\n", iResult);
		 return false;
	 }

	 hostent* remoteHost = gethostbyname(hostName);// );
	 if (remoteHost == NULL) {
		 TRACE("gethostbyname failed \n");
		 return false;
	 }


	char*  ip = inet_ntoa(*(struct in_addr *)*remoteHost->h_addr_list);
	 TRACE("IP address is: %s.\n", ip);
	 TRACE("Address type: %i.\n\n", remoteHost->h_addrtype);
 
	 // Declare and initialize variables
	 // Set up sockaddr_in structure which is passed
 	 struct sockaddr_in saGNI;
	 ZeroMemory(&saGNI, 0, sizeof(saGNI));
 	 saGNI.sin_family = AF_INET;
 	 saGNI.sin_addr.s_addr = inet_addr(ip);
	 saGNI.sin_port = htons(port);
	 // Call getnameinfo
	 char servName[NI_MAXHOST] = { 0 };
	 char servInfo[NI_MAXSERV] = { 0 };
	 iResult = getnameinfo((SOCKADDR *)&saGNI,
						   sizeof(sockaddr),
						   servName,
						   NI_MAXHOST,
						   servInfo,
						   NI_MAXSERV,
						   NI_NUMERICSERV);
	 if (iResult != 0) {
		 TRACE("getnameinfo failed with error # %ld\n", WSAGetLastError());
 	 } else {
		 TRACE("getnameinfo returned hostname = %s\n", servName);
 	 }
 
	 WSACleanup();

	 return TRUE;
 }


 int CWifiUtility::getLocalHostNameIp(CString& sName, CString& sIpAdrs)
 {
 	 // To retrieve hostname 
	 char hostbuffer[256];
	int  hostname = gethostname(hostbuffer, sizeof(hostbuffer));
	if (hostname == -1) {
		TRACE("gethostname failed \n");
		TCHAR infoBuf[256];
 		DWORD bufCharCount = 256;
		memset(infoBuf, 0, 256);
		if (GetComputerName(infoBuf, &bufCharCount)) {
			sName = CString(infoBuf);
 		}
		return false;
 	}
	 // To retrieve host information 
	 struct hostent *host_entry = gethostbyname(hostbuffer);
	 if (host_entry == NULL) {
		 TRACE("gethostbyname failed");
		 return false;
 	 }

	 // To convert an Internet network address into ASCII string 
	 char *IPbuffer = inet_ntoa(*((struct in_addr*) host_entry->h_addr_list[0]));

	 sName = CString(hostbuffer);// printf("Hostname: %s\n", hostbuffer);
	 sIpAdrs = CString(IPbuffer);// printf("Host IP: %s", IPbuffer);

	 return true;
 }

 sockaddr_in*  CWifiUtility::findSockAdrs(CStringA sNode, CStringA sService)
 {
	 //check prepare
	 if (sNode.IsEmpty()) {
		 return NULL;// sNode = CStringA(m_cIpDevc32);
	 }
	 if (sService.IsEmpty()) {
		 return NULL;// sService.Format("%d", m_nPortDevc);
	 }
	 m_listAddrx.clear();

	 //find address;
	 struct addrinfo hint, *serv = NULL, *rp = NULL;
	 memset(&hint, 0, sizeof(struct addrinfo));
	 hint.ai_family = AF_UNSPEC;
	 hint.ai_socktype = SOCK_DGRAM;
	 hint.ai_protocol = IPPROTO_UDP;

	 int ret = getaddrinfo(sNode, sService, &hint, &serv);
	 if (0 == ret) {
		 for (rp = serv; rp != NULL; rp = rp->ai_next) {
			 addrinfo addr = (*rp);
			 m_listAddrx.push_back(addr);
			 //switch (serv->ai_family) {
			 //	case AF_INET:
			 //		{
			 //			addr.s4 = *(sockaddr_in*)serv->ai_addr;
			 //			//Here I want to fill the address_t struct with information
			 //			//This line causes a segfault 
			 //		}
			 //		break;
			 //	case AF_INET6: {
			 //			addr.s6 = *(sockaddr_in6*)serv->ai_addr;
			 //			//Conversion here
			 //		}
			 //				   break;
			 //}
		 }
	 }

	 //find the one for OpenBci WifiShield;
	 sockaddr_in* pWifiSock = new sockaddr_in();
	 if (!pWifiSock) return NULL;

	 CString s, ss;
	 int n = m_listAddrx.size();
	 for (int i = 0; i < n; i++) {
		 char addrstrB[100];
		 ZeroMemory(addrstrB, 100);
		 inet_ntop(m_listAddrx[i].ai_family, m_listAddrx[i].ai_addr, addrstrB, 100);

		 s.Format(_T("IPv%d address: %s (%s)\n"), m_listAddrx[i].ai_family == PF_INET6 ? 6 : 4, CString(addrstrB), CString(m_listAddrx[i].ai_canonname));
		 TRACE(s);

		 switch (m_listAddrx[i].ai_family) {
			 case AF_INET:
				 {
					 (*pWifiSock) = *(sockaddr_in*)m_listAddrx[i].ai_addr;
					 inet_ntop(m_listAddrx[i].ai_family, &pWifiSock, addrstrB, 100);
					 s.Format(_T("IPv%d address: %s (%s)\n"), 4, CString(addrstrB), CString(m_listAddrx[i].ai_canonname));
					 TRACE(s);
				 }
				 break;
			 case AF_INET6: {
					 //sockaddr_in6 adrs6 = *(sockaddr_in6*)m_listAddrx[i].ai_addr;
					 //inet_ntop(m_listAddrx[i].ai_family, &adrs6, addrstrB, 100);
					 //s.Format(_T("IPv%d address: %s (%s)\n"), m_listAddrx[i].ai_family == PF_INET6 ? 6 : 4, CString(addrstrB), CString(m_listAddrx[i].ai_canonname));
					 //TRACE(s);
				 }
							break;
			 default:
				 TRACE("Not INET4 or 6 \n");
				 //sockaddr;	sockaddr_in6
		 }

	 }

	 return pWifiSock;
 }
