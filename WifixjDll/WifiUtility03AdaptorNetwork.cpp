#include "stdafx.h"
#include "WifiUtility03AdaptorNetwork.h"


CWifiUtility03AdaptorNetwork::CWifiUtility03AdaptorNetwork()
{
}


CWifiUtility03AdaptorNetwork::~CWifiUtility03AdaptorNetwork()
{
}

int CWifiUtility03AdaptorNetwork::findWifiAdaptor(CComboBox* pCmbWifiAdaptor)
{
	//variables used for WlanEnumInterfaces ready
	cleanWifiAdaptor();
	if (pCmbWifiAdaptor) {
		pCmbWifiAdaptor->ResetContent();
	}

	// Declare and initialize variables.
	DWORD dwMaxClient = 2;   //    
	DWORD dwCurVersion = 0;
	WCHAR GuidString[40] = { 0 };

	DWORD dwResult = WlanOpenHandle(dwMaxClient, NULL, &dwCurVersion, &m_hWiAdptNtwk);
	if (dwResult != ERROR_SUCCESS) {
		TRACE(L"WlanOpenHandle failed with error: %u\n", dwResult);
		// FormatMessage can be used to find out why the function failed
		return 1;
	}

	dwResult = WlanEnumInterfaces(m_hWiAdptNtwk, NULL, &m_pWifiLan);
	if (dwResult != ERROR_SUCCESS) {
		TRACE(L"WlanEnumInterfaces failed with error: %u\n", dwResult);
		// FormatMessage can be used to find out why the function failed
		cleanWifiAdaptor();
		return false;
	} else {
		TRACE(L"Num Entries: %lu\n", m_pWifiLan->dwNumberOfItems);
		TRACE(L"Current Index: %lu\n", m_pWifiLan->dwIndex);
		int nConnect = 0;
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
			if (pCmbWifiAdaptor) {
				pCmbWifiAdaptor->AddString(CString(pIfInfo->strInterfaceDescription));
			}
			//TRACE(L"\n");
			TRACE(L"  Interface State[%d]:\t \n", i);
			switch (pIfInfo->isState) {
				case wlan_interface_state_not_ready:
					TRACE(L"Not ready\n");
					break;
				case wlan_interface_state_connected:
					TRACE(L"Connected\n");
					nConnect = i;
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
		if (pCmbWifiAdaptor) {
			pCmbWifiAdaptor->SetCurSel(nConnect);
		}
	}

	return true;

	//if (pIfList != NULL) {
	//	WlanFreeMemory(pIfList);
	//	pIfList = NULL;
	//}

}

int CWifiUtility03AdaptorNetwork::findWifiAdaptorNetwk(PWLAN_INTERFACE_INFO_LIST pAdaptor, CComboBox* pCmbWaNetwork)
{
	if (pCmbWaNetwork) {
		pCmbWaNetwork->ResetContent();
	}
	if (!pAdaptor) {
		pAdaptor = m_pWifiLan;
		if (!pAdaptor) return false;
	}
	if (NULL == m_hWiAdptNtwk) return false;




	//1.  available networks for this adapter.
	ASSERT(pAdaptor->dwIndex < pAdaptor->dwNumberOfItems);
	PWLAN_INTERFACE_INFO pIfInfo = (WLAN_INTERFACE_INFO *)&pAdaptor->InterfaceInfo[pAdaptor->dwIndex];
	if (!pIfInfo) return false;

	DWORD dwResult = WlanGetAvailableNetworkList(m_hWiAdptNtwk,
												 &pIfInfo->InterfaceGuid,
												 0,
												 NULL,
												 &m_pBsslist);

	if (dwResult != ERROR_SUCCESS) { //FAILED(dwResult)
		TRACE(L"WlanGetAvailableNetworkList   error: %u PC in Airplan mode or Wifi turned out? \n", dwResult);
		cleanWifiNetwork();
		return false;
	}

	//5. enumerating networks;
	TRACE(L"WLAN_AVAILABLE_NETWORK_LIST for this interface\n");
	TRACE(L"  Num Entries: %lu\n\n", m_pBsslist->dwNumberOfItems);
	int iRSSI = 0;
	int nConnect = 0;
	for (DWORD j = 0; j < m_pBsslist->dwNumberOfItems; j++) {

		//6. get network from the list;
		WLAN_AVAILABLE_NETWORK* pNetwork = (WLAN_AVAILABLE_NETWORK *)& m_pBsslist->Network[j];

		//7. get SSID (network name)
		TRACE(L"  Profile Name[%u]:  %ws\n", j, pNetwork->strProfileName);
		TRACE(L"  SSID[%u]:\t\t \n", j);
		if (pNetwork->dot11Ssid.uSSIDLength == 0) {
			TRACE(L" unkown network name \n");
		} else {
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
				TRACE(L"Default AuthAlgorithm[%u]:802.11 Shared (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
				break;
			case DOT11_AUTH_ALGO_WPA:
				TRACE(L"Default AuthAlgorithm[%u]:WPA (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
				break;
			case DOT11_AUTH_ALGO_WPA_PSK:
				TRACE(L"Default AuthAlgorithm[%u]:WPA-PSK (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
				break;
			case DOT11_AUTH_ALGO_WPA_NONE:
				TRACE(L"Default AuthAlgorithm[%u]:WPA-None (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
				break;
			case DOT11_AUTH_ALGO_RSNA:
				TRACE(L"Default AuthAlgorithm[%u]:RSNA (%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
				break;
			case DOT11_AUTH_ALGO_RSNA_PSK:
				TRACE(L"Default AuthAlgorithm[%u]:RSNA with PSK(%u)\n", j, pNetwork->dot11DefaultAuthAlgorithm);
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
			if (pNetwork->dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED) {
				TRACE(L"  Flags[%u]: 0x%x - Currently connected \n", j, pNetwork->dwFlags);
				nConnect = j;
			}
			if (pNetwork->dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE)
				TRACE(L"  Flags[%u]: 0x%x - Has profile \n", j, pNetwork->dwFlags);
		}
		TRACE(L"\n \n");

		if (pCmbWaNetwork) {
			CString sName(pNetwork->strProfileName);
			if (sName.IsEmpty()) {
				sName = CString(pNetwork->dot11Ssid.ucSSID);
			}
			pCmbWaNetwork->AddString(sName);
		}
	}

	if (pCmbWaNetwork) {
		pCmbWaNetwork->SetCurSel(nConnect);
	}

	return true;
}

int CWifiUtility03AdaptorNetwork::findWifiNtwkConnectInfo(PWLAN_INTERFACE_INFO_LIST pAdaptor, CComboBox* pCmbWnConnectInfo)
{
	if (pCmbWnConnectInfo) {
		pCmbWnConnectInfo->ResetContent();
	}
	if (!pAdaptor) {
		pAdaptor = m_pWifiLan;
		if (!pAdaptor) return false;
	}

	if (NULL == m_hWiAdptNtwk) return false;
	cleanWifiNetworkConnectInfo();



	//1.  available networks for this adapter.
	int nConnect = 0;
	for (DWORD nWa = 0; nWa < pAdaptor->dwNumberOfItems; nWa++) {
		PWLAN_INTERFACE_INFO pIfInfo = (WLAN_INTERFACE_INFO *)&pAdaptor->InterfaceInfo[nWa];
		if (!pIfInfo) return false;

		// If interface state is connected, call WlanQueryInterface
		// to get current connection attributes
		if (wlan_interface_state_connected != pIfInfo->isState) {
			TRACE("Wifi Adaptor is not connected \n");
			return false;
		}

		// variables used for WlanQueryInterfaces for opcode = wlan_intf_opcode_current_connection
		PWLAN_CONNECTION_ATTRIBUTES WnConnect = NULL;
		DWORD connectInfoSize = sizeof(WLAN_CONNECTION_ATTRIBUTES);
		WLAN_OPCODE_VALUE_TYPE opCode = wlan_opcode_value_type_invalid;

		DWORD dwResult = WlanQueryInterface(m_hWiAdptNtwk,
											&pIfInfo->InterfaceGuid,
											wlan_intf_opcode_current_connection,
											NULL,
											&connectInfoSize,
											(PVOID *)&WnConnect,
											&opCode);

		if (dwResult != ERROR_SUCCESS) {
			TRACE(L"WlanQueryInterface failed with error: %u\n", dwResult);
			// You can use FormatMessage to find out why the function failed
			continue;
		}
		TRACE(L"  WLAN_CONNECTION_ATTRIBUTES for this interface\n");

		TRACE(L"  Interface State:\t ");
		switch (WnConnect->isState) {
			case wlan_interface_state_not_ready:
				TRACE(L"Not ready\n");
				break;
			case wlan_interface_state_connected:
				nConnect = nWa;
				m_pWifiNtwkConnectInfo = WnConnect;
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
				TRACE
					(L"Auto configuration is discovering settings for the network\n");
				break;
			case wlan_interface_state_authenticating:
				TRACE(L"In process of authenticating\n");
				break;
			default:
				TRACE(L"Unknown state %ld\n", pIfInfo->isState);
				break;
		}

		TRACE(L"  Connection Mode:\t ");
		switch (WnConnect->wlanConnectionMode) {
			case wlan_connection_mode_profile:
				TRACE(L"A profile is used to make the connection\n");
				break;
			case wlan_connection_mode_temporary_profile:
				TRACE(L"A temporary profile is used to make the connection\n");
				break;
			case wlan_connection_mode_discovery_secure:
				TRACE(L"Secure discovery is used to make the connection\n");
				break;
			case wlan_connection_mode_discovery_unsecure:
				TRACE(L"Unsecure discovery is used to make the connection\n");
				break;
			case wlan_connection_mode_auto:
				TRACE
					(L"connection initiated by wireless service automatically using a persistent profile\n");
				break;
			case wlan_connection_mode_invalid:
				TRACE(L"Invalid connection mode\n");
				break;
			default:
				TRACE(L"Unknown connection mode %ld\n", WnConnect->wlanConnectionMode);
				break;
		}

		TRACE(L"  Profile name used:\t %ws\n", WnConnect->strProfileName);
		if (pCmbWnConnectInfo) {
			pCmbWnConnectInfo->AddString(WnConnect->strProfileName);
		}

		TRACE(L"  Association Attributes for this connection\n");
		TRACE(L"    SSID:\t\t ");
		if (WnConnect->wlanAssociationAttributes.dot11Ssid.uSSIDLength == 0) {
			TRACE(L"\n");
		} else {
			for (ULONG k = 0; k < WnConnect->wlanAssociationAttributes.dot11Ssid.uSSIDLength; k++) {
				TRACE(L"%c", (int)WnConnect->wlanAssociationAttributes.dot11Ssid.ucSSID[k]);
			}
			TRACE(L"\n");
		}

		TRACE(L"    BSS Network type:\t ");
		switch (WnConnect->wlanAssociationAttributes.dot11BssType) {
			case dot11_BSS_type_infrastructure:
				TRACE(L"Infrastructure\n");
				break;
			case dot11_BSS_type_independent:
				TRACE(L"Infrastructure\n");
				break;
			default:
				TRACE(L"Other = %lu\n", WnConnect->wlanAssociationAttributes.dot11BssType);
				break;
		}

		TRACE(L"    MAC address:\t ");
		for (ULONG k = 0; k < sizeof(WnConnect->wlanAssociationAttributes.dot11Bssid);
			 k++) {
			if (k == 5)
				TRACE(L"%.2X\n",
				WnConnect->wlanAssociationAttributes.dot11Bssid[k]);
			else
				TRACE(L"%.2X-",
				WnConnect->wlanAssociationAttributes.dot11Bssid[k]);
		}

		TRACE(L"    PHY network type:\t ");
		switch (WnConnect->wlanAssociationAttributes.dot11PhyType) {
			case dot11_phy_type_fhss:
				TRACE(L"Frequency-hopping spread-spectrum (FHSS)\n");
				break;
			case dot11_phy_type_dsss:
				TRACE(L"Direct sequence spread spectrum (DSSS)\n");
				break;
			case dot11_phy_type_irbaseband:
				TRACE(L"Infrared (IR) baseband\n");
				break;
			case dot11_phy_type_ofdm:
				TRACE(L"Orthogonal frequency division multiplexing (OFDM)\n");
				break;
			case dot11_phy_type_hrdsss:
				TRACE(L"High-rate DSSS (HRDSSS) = \n");
				break;
			case dot11_phy_type_erp:
				TRACE(L"Extended rate PHY type\n");
				break;
			case dot11_phy_type_ht:
				TRACE(L"802.11n PHY type\n");
				break;
			default:
				TRACE(L"Unknown = %lu\n",
					  WnConnect->wlanAssociationAttributes.dot11PhyType);
				break;
		}

		TRACE(L"    PHY index:\t\t %u\n",
			  WnConnect->wlanAssociationAttributes.uDot11PhyIndex);

		TRACE(L"    Signal Quality:\t %d\n",
			  WnConnect->wlanAssociationAttributes.wlanSignalQuality);

		TRACE(L"    Receiving Rate:\t %ld\n",
			  WnConnect->wlanAssociationAttributes.ulRxRate);

		TRACE(L"    Transmission Rate:\t %ld\n",
			  WnConnect->wlanAssociationAttributes.ulTxRate);
		TRACE(L"\n");

		TRACE(L"  Security Attributes for this connection\n");

		TRACE(L"    Security enabled:\t ");
		if (WnConnect->wlanSecurityAttributes.bSecurityEnabled == 0)
			TRACE(L"No\n");
		else
			TRACE(L"Yes\n");

		TRACE(L"    802.1X enabled:\t ");
		if (WnConnect->wlanSecurityAttributes.bOneXEnabled == 0)
			TRACE(L"No\n");
		else
			TRACE(L"Yes\n");

		TRACE(L"    Authentication Algorithm: ");
		switch (WnConnect->wlanSecurityAttributes.dot11AuthAlgorithm) {
			case DOT11_AUTH_ALGO_80211_OPEN:
				TRACE(L"802.11 Open\n");
				break;
			case DOT11_AUTH_ALGO_80211_SHARED_KEY:
				TRACE(L"802.11 Shared\n");
				break;
			case DOT11_AUTH_ALGO_WPA:
				TRACE(L"WPA\n");
				break;
			case DOT11_AUTH_ALGO_WPA_PSK:
				TRACE(L"WPA-PSK\n");
				break;
			case DOT11_AUTH_ALGO_WPA_NONE:
				TRACE(L"WPA-None\n");
				break;
			case DOT11_AUTH_ALGO_RSNA:
				TRACE(L"RSNA\n");
				break;
			case DOT11_AUTH_ALGO_RSNA_PSK:
				TRACE(L"RSNA with PSK\n");
				break;
			default:
				TRACE(L"Other (%lu)\n", WnConnect->wlanSecurityAttributes.dot11AuthAlgorithm);
				break;
		}

		TRACE(L"    Cipher Algorithm:\t ");
		switch (WnConnect->wlanSecurityAttributes.dot11CipherAlgorithm) {
			case DOT11_CIPHER_ALGO_NONE:
				TRACE(L"None\n");
				break;
			case DOT11_CIPHER_ALGO_WEP40:
				TRACE(L"WEP-40\n");
				break;
			case DOT11_CIPHER_ALGO_TKIP:
				TRACE(L"TKIP\n");
				break;
			case DOT11_CIPHER_ALGO_CCMP:
				TRACE(L"CCMP\n");
				break;
			case DOT11_CIPHER_ALGO_WEP104:
				TRACE(L"WEP-104\n");
				break;
			case DOT11_CIPHER_ALGO_WEP:
				TRACE(L"WEP\n");
				break;
			default:
				TRACE(L"Other (0x%x)\n", WnConnect->wlanSecurityAttributes.dot11CipherAlgorithm);
				break;
		}

		TRACE(L"\n");

		if (pCmbWnConnectInfo) {
			CString sName(WnConnect->strProfileName);
			if (sName.IsEmpty()) {
				sName = CString(WnConnect->wlanAssociationAttributes.dot11Ssid.ucSSID);
			}
			pCmbWnConnectInfo->AddString(sName);
		}
	}

	if (pCmbWnConnectInfo) {
		pCmbWnConnectInfo->SetCurSel(nConnect);
	}

	return true;

}
