#pragma once

#include <windows.h>
#include <wlanapi.h>
#include <objbase.h>
#include <wtypes.h>

#include <stdio.h>
#include <stdlib.h>

#include <iostream>
#include<stdlib.h>
#include<fstream>
#include<string>
#include<conio.h>

#include "MeWifiSettings.h"

// Need to link with Wlanapi.lib and Ole32.lib
#pragma comment(lib, "wlanapi.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")
#pragma comment(lib, "IPHLPAPI.lib")
//#pragma comment(lib, "Mqrt.lib")

#define WIFI_DEFAULT_BUFLEN 512
#define DEFAULT_PORT "27015"

#define MAXBUFLEN 1024
#define SER_IP "176.180.226.0" 
#define SER_PORT "1212"

struct IpAddresses{
	std::vector<std::string> uniCastIpv4;// std::string uniCastIpv4;
	std::vector<std::string> uniCastIpv6;// std::string uniCastIpv6;

	std::vector<std::string> anyCastIpv4;// std::string uniCastIpv6;
	std::vector<std::string> anyCastIpv6;// std::string uniCastIpv6;

 	std::vector<std::string> multiCastIpv4;// std::string uniCastIpv6;
	std::vector<std::string> multiCastIpv6;// std::string uniCastIpv6;

 	std::vector<std::string> dnsIpv4;// std::string uniCastIpv6;
	std::vector<std::string> dnsIpv6;// std::string uniCastIpv6;

 	std::vector<std::string> prefixIpv4;// std::string uniCastIpv6;
	std::vector<std::string> prefixIpv6;// std::string uniCastIpv6;

	int reset()
	{
		uniCastIpv4.clear();
		uniCastIpv6.clear();
		return true;
	}

	int isIp6LinkLocal(int i)
	{
		int nT = uniCastIpv6.size();
		if (i < 0) return false;
		if (i >= nT) return false;

		if (0 == uniCastIpv6[i].find("fe")) {
			char c = uniCastIpv6[i][2];
			if (c == '8' || c == '9' || c == 'a' || c == 'b') {
				return true;
			}
		}
		return false;
	}

	int isIp6SpecialUse(int i)
	{
		int nT = uniCastIpv6.size();
		if (i < 0) return false;
		if (i >= nT) return false;

		if (0 == uniCastIpv6[i].find("2001:0:")) {
			return true;
		}
		return false;

	}

	int isIp6LinkLocals(const std::string mIp6)
	{
		if (0 == mIp6.find("fe")) {
			char c = mIp6[2];
			if (c == '8' || c == '9' || c == 'a' || c == 'b') {
				return true;
			}
		}
		return false;
	}
	int isIp6SpecialUse(const std::string mIp6)
	{
		if (0 == mIp6.find("2001:0:")) {
			return true;
		}
		return false;
	}

	int setCmb(CComboBox& cmb)
	{
		cmb.ResetContent();
		cmb.AddString(_T("--UnicastIpV4--"));
		for (int i = 0; i < uniCastIpv4.size(); i++) {
			cmb.AddString(CString(uniCastIpv4[i].c_str()));
		}
		cmb.AddString(_T("--UnicastIpV6--"));
		for (int i = 0; i < uniCastIpv6.size(); i++) {
			cmb.AddString(CString(uniCastIpv6[i].c_str()));
		}

		cmb.AddString(_T("--AnycastIpV4--"));
		for (int i = 0; i < anyCastIpv4.size(); i++) {
			cmb.AddString(CString(anyCastIpv4[i].c_str()));
		}
		cmb.AddString(_T("--AnycastIpV6--"));
		for (int i = 0; i < anyCastIpv6.size(); i++) {
			cmb.AddString(CString(anyCastIpv6[i].c_str()));
		}

		cmb.AddString(_T("--MulticastIpV4--"));
		for (int i = 0; i < multiCastIpv4.size(); i++) {
			cmb.AddString(CString(multiCastIpv4[i].c_str()));
		}
		cmb.AddString(_T("--MulticastIpV6--"));
		for (int i = 0; i < multiCastIpv6.size(); i++) {
			cmb.AddString(CString(multiCastIpv6[i].c_str()));
		}

		cmb.AddString(_T("--DnsServerIpV4--"));
		for (int i = 0; i < dnsIpv4.size(); i++) {
			cmb.AddString(CString(dnsIpv4[i].c_str()));
		}
		cmb.AddString(_T("--DnsServerIpV6--"));
		for (int i = 0; i < dnsIpv6.size(); i++) {
			cmb.AddString(CString(dnsIpv6[i].c_str()));
		}

		cmb.AddString(_T("--PrefixIpV4--"));
		for (int i = 0; i < prefixIpv4.size(); i++) {
			cmb.AddString(CString(prefixIpv4[i].c_str()));
		}
		cmb.AddString(_T("--PrefixIpV6--"));
		for (int i = 0; i < prefixIpv6.size(); i++) {
			cmb.AddString(CString(prefixIpv6[i].c_str()));
		}

		cmb.SetCurSel(1);
		return true;
	}
};

class AFX_EXT_CLASS CWifiUtility
{
public:
	CWifiUtility();
	~CWifiUtility();
public:
	HANDLE m_hWiAdptNtwk;// AdaptorNetwork = NULL;
	PWLAN_INTERFACE_INFO_LIST m_pWifiLan; //wifi adapter
	PWLAN_AVAILABLE_NETWORK_LIST m_pBsslist;
	PWLAN_CONNECTION_ATTRIBUTES  m_pWifiNtwkConnectInfo;
	CMeWifiSettings* m_pMeWifiSet;


	CStringA m_sHostnode;
	CStringA m_sService;
	addrinfo *m_pTcpHostNodeAdress;
	addrinfo *m_pUdpHostNodeAdress;


	CStringA m_sHostnodeAll;
	addrinfo *m_pHostNodeAdressAll;

	IpAddresses m_ipAddresses;

	std::vector<addrinfo> m_listAddrx;//all network addresses related to Wifishield?

private:
	int checkWifi_obsolete();

public:
	int cleanWifiAdaptor();
	int cleanWifiNetwork();

	int enumerateWlan();
	int checkWifi2();
	CString getWifiProfile(CString sProfileName);
	USHORT getInPort(sockaddr* sa);
	int cleanWifiNetworkConnectInfo();
	int listIpAddresses();// IpAddresses& ipAddrs);
	int listNtwkAdaptorInfo(int nFamily);
	int listNtwkAdaptorInfox();
	SOCKET getLListenSockLocal();
	int getNameInfo(char* hostName,  u_short port);
	int getLocalHostNameIp(CString& sName, CString& sIpAdrs);
	sockaddr_in* findSockAdrs(CStringA sNode, CStringA sService);

};

