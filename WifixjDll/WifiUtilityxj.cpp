#include "stdafx.h"
#include "WifiUtilityxj.h"
#include "WifiUtilityxj.h"
#include "DlgMeWifiSettings.h"

CWifiUtilityxj::CWifiUtilityxj()
	: m_pDlgMeWifiSet(NULL)
{
}


CWifiUtilityxj::~CWifiUtilityxj()
{
}



int CWifiUtilityxj::findWifiServer()
{
	return 0;
}


int CWifiUtilityxj::showDlgWifiSet()
{
	//show the dialoge;
	CDlgMeWifiSettings *pSPmt;
	if (!this->m_pDlgMeWifiSet) {
		pSPmt = new CDlgMeWifiSettings();
		if (!pSPmt) return false;
		pSPmt->m_pWuHelp = this;
		if (!pSPmt->Create(IDD_MEWIFI_SETTINGS)) {
			return false;
		}
		this->m_pDlgMeWifiSet = pSPmt;
	} else {
		pSPmt = (CDlgMeWifiSettings *)this->m_pDlgMeWifiSet;
	}

	if (!m_pMeWifiSet) {
		m_pMeWifiSet = new CMeWifiSettings();
	}
	pSPmt->m_pWuHelp = this;
	pSPmt->m_pMeWifiSet = m_pMeWifiSet;
	pSPmt->ShowWindow(SW_SHOWNORMAL);
	pSPmt->data2dlg();
	//pSPmt->m_listOpenBciElectrodes.updateListSrPortItem();

	return true;

	return 0;
}

int CWifiUtilityxj::findWifiAddressTcp(CStringA sNodeName, CStringA sServiceName, CComboBox* pCmbWifiAdressTcp)
{
	//-----------------------------------------
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult;
	INT iRetval;

	DWORD dwRetval;

	int i = 1;

	struct addrinfo *result = NULL;
	struct addrinfo *ptr = NULL;
	struct addrinfo hints;

	struct sockaddr_in  *sockaddr_ipv4;
	//    struct sockaddr_in6 *sockaddr_ipv6;
	LPSOCKADDR sockaddr_ip;

	TCHAR ipstringbuffer[46];
	DWORD ipbufferlength = 46;

	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage: %s <hostname> <servicename>\n", sNodeName);// argv[0]);
		TRACE("getaddrinfo provides protocol-independent translation\n");
		TRACE("   from an ANSI host name to an IP address\n");
		//TRACE("%s example usage\n", argv[0]);
		//TRACE("   %s www.contoso.com 0\n", argv[0]);
		return 1;
	}

	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return false;
	}

	//--------------------------------
	// Setup the hints address info structure
	// which is passed to the getaddrinfo() function
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	TRACE("Calling getaddrinfo with following parameters:\n");
	//TRACE("\tnodename = %s\n", argv[1]);
	//TRACE("\tservname (or port) = %s\n\n", argv[2]);

	//--------------------------------
	// Call getaddrinfo(). If the call succeeds,
	// the result variable will hold a linked list
	// of addrinfo structures containing response
	// information
	dwRetval = getaddrinfo(sNodeName, sServiceName, &hints, &result); // argv[1], argv[2], &hints, &result);
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return false;
	}
	m_pTcpHostNodeAdress =  result;
	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	int nTcp = 0, nA=0;
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next, nA++) {

		TRACE("getaddrinfo response %d\n", i++);
		TRACE("\tFlags: 0x%x\n", ptr->ai_flags);
		TRACE("\tFamily: ");
		char str1[INET_ADDRSTRLEN];

		switch (ptr->ai_family) {
			case AF_UNSPEC:
				TRACE("Unspecified\n");
				break;
			case AF_INET:
				TRACE("AF_INET (IPv4)\n");
				sockaddr_ipv4 = (struct sockaddr_in *) ptr->ai_addr;
				//TRACE("\tIPv4 address %s\n", inet_ntoa(sockaddr_ipv4->sin_addr));
				TRACE("\tIPv4 address %s\n", inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, str1, INET_ADDRSTRLEN));
				if (pCmbWifiAdressTcp) {
					pCmbWifiAdressTcp->AddString(CString(inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, str1, INET_ADDRSTRLEN)));
				}
				break;
			case AF_INET6:
				TRACE("AF_INET6 (IPv6)\n");
				// the InetNtop function is available on Windows Vista and later
				// sockaddr_ipv6 = (struct sockaddr_in6 *) ptr->ai_addr;
				// TRACE("\tIPv6 address %s\n",
				//    InetNtop(AF_INET6, &sockaddr_ipv6->sin6_addr, ipstringbuffer, 46) );

				// We use WSAAddressToString since it is supported on Windows XP and later
				sockaddr_ip = (LPSOCKADDR)ptr->ai_addr;
				// The buffer length is changed by each call to WSAAddresstoString
				// So we need to set it for each iteration through the loop for safety
				ipbufferlength = 46;
				iRetval = WSAAddressToString(sockaddr_ip, (DWORD)ptr->ai_addrlen, NULL, ipstringbuffer, &ipbufferlength);
				if (iRetval) {
					TRACE("WSAAddressToString failed with %u\n", WSAGetLastError());
				} else {
 					TRACE("\tIPv6 address %s\n", ipstringbuffer);
					if (pCmbWifiAdressTcp) {
						pCmbWifiAdressTcp->AddString(CString(ipstringbuffer));
					}
 				}
				break;
			case AF_NETBIOS:
				TRACE("AF_NETBIOS (NetBIOS)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_family);
				break;
		}

		TRACE("\tSocket type: ");
		switch (ptr->ai_socktype) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case SOCK_STREAM:
				TRACE("SOCK_STREAM (stream)\n");
				break;
			case SOCK_DGRAM:
				TRACE("SOCK_DGRAM (datagram) \n");
				break;
			case SOCK_RAW:
				TRACE("SOCK_RAW (raw) \n");
				break;
			case SOCK_RDM:
				TRACE("SOCK_RDM (reliable message datagram)\n");
				break;
			case SOCK_SEQPACKET:
				TRACE("SOCK_SEQPACKET (pseudo-stream packet)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_socktype);
				break;
		}

		TRACE("\tProtocol: ");
		switch (ptr->ai_protocol) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case IPPROTO_TCP:
				nTcp = nA;
				TRACE("IPPROTO_TCP (TCP)\n");
				break;
			case IPPROTO_UDP:
				TRACE("IPPROTO_UDP (UDP) \n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_protocol);
				break;
		}
		TRACE("\tLength of this sockaddr: %d\n", ptr->ai_addrlen);
		TRACE("\tCanonical name: %s\n", ptr->ai_canonname);
	}

	//freeaddrinfo(result);
	WSACleanup();
	if (pCmbWifiAdressTcp) {
		pCmbWifiAdressTcp->SetCurSel(nTcp);
	}

	return nTcp;
}

int CWifiUtilityxj::findWifiAddressUdp(CStringA sNodeName, CStringA sServiceName, CComboBox* pCmbWifiAdressUdp)
{
	//-----------------------------------------
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult;
	INT iRetval;

	DWORD dwRetval;

	int i = 1;

	struct addrinfo *result = NULL;
	struct addrinfo *ptr = NULL;
	struct addrinfo hints;

	struct sockaddr_in  *sockaddr_ipv4;
	//    struct sockaddr_in6 *sockaddr_ipv6;
	LPSOCKADDR sockaddr_ip;

	TCHAR ipstringbuffer[46];
	DWORD ipbufferlength = 46;

	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage: %s <hostname> <servicename>\n", sNodeName);// argv[0]);
		TRACE("getaddrinfo provides protocol-independent translation\n");
		TRACE("   from an ANSI host name to an IP address\n");
		//TRACE("%s example usage\n", argv[0]);
		//TRACE("   %s www.contoso.com 0\n", argv[0]);
		return 1;
	}

	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return false;
	}

	//--------------------------------
	// Setup the hints address info structure
	// which is passed to the getaddrinfo() function
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_UDP;

	TRACE("Calling getaddrinfo with following parameters:\n");
	//TRACE("\tnodename = %s\n", argv[1]);
	//TRACE("\tservname (or port) = %s\n\n", argv[2]);

	//--------------------------------
	// Call getaddrinfo(). If the call succeeds,
	// the result variable will hold a linked list
	// of addrinfo structures containing response
	// information
//	DEFAULT_PORT
	dwRetval = getaddrinfo(sNodeName, sServiceName, &hints, &result); // argv[1], argv[2], &hints, &result);
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return false;
	}
	m_pTcpHostNodeAdress =  result;
	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	int nUdp = 0, nA=0;
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next, nA++) {

		TRACE("getaddrinfo response %d\n", i++);
		TRACE("\tFlags: 0x%x\n", ptr->ai_flags);
		TRACE("\tFamily: ");
		char str1[INET_ADDRSTRLEN];

		switch (ptr->ai_family) {
			case AF_UNSPEC:
				TRACE("Unspecified\n");
				break;
			case AF_INET:
				TRACE("AF_INET (IPv4)\n");
				sockaddr_ipv4 = (struct sockaddr_in *) ptr->ai_addr;
				//TRACE("\tIPv4 address %s\n", inet_ntoa(sockaddr_ipv4->sin_addr));
				TRACE("\tIPv4 address %s\n", inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, str1, INET_ADDRSTRLEN));
				if (pCmbWifiAdressUdp) {
					pCmbWifiAdressUdp->AddString(CString(inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, str1, INET_ADDRSTRLEN)));
				}
				break;
			case AF_INET6:
				TRACE("AF_INET6 (IPv6)\n");
				// the InetNtop function is available on Windows Vista and later
				// sockaddr_ipv6 = (struct sockaddr_in6 *) ptr->ai_addr;
				// TRACE("\tIPv6 address %s\n",
				//    InetNtop(AF_INET6, &sockaddr_ipv6->sin6_addr, ipstringbuffer, 46) );

				// We use WSAAddressToString since it is supported on Windows XP and later
				sockaddr_ip = (LPSOCKADDR)ptr->ai_addr;
				// The buffer length is changed by each call to WSAAddresstoString
				// So we need to set it for each iteration through the loop for safety
				ipbufferlength = 46;
				iRetval = WSAAddressToString(sockaddr_ip, (DWORD)ptr->ai_addrlen, NULL, ipstringbuffer, &ipbufferlength);
				if (iRetval) {
					TRACE("WSAAddressToString failed with %u\n", WSAGetLastError());
				} else {
 					TRACE("\tIPv6 address %s\n", ipstringbuffer);
					if (pCmbWifiAdressUdp) {
						pCmbWifiAdressUdp->AddString(CString(ipstringbuffer));
					}
 				}
				break;
			case AF_NETBIOS:
				TRACE("AF_NETBIOS (NetBIOS)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_family);
				break;
		}

		TRACE("\tSocket type: ");
		switch (ptr->ai_socktype) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case SOCK_STREAM:
				TRACE("SOCK_STREAM (stream)\n");
				break;
			case SOCK_DGRAM:
				TRACE("SOCK_DGRAM (datagram) \n");
				break;
			case SOCK_RAW:
				TRACE("SOCK_RAW (raw) \n");
				break;
			case SOCK_RDM:
				TRACE("SOCK_RDM (reliable message datagram)\n");
				break;
			case SOCK_SEQPACKET:
				TRACE("SOCK_SEQPACKET (pseudo-stream packet)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_socktype);
				break;
		}

		TRACE("\tProtocol: ");
		switch (ptr->ai_protocol) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case IPPROTO_TCP:
				TRACE("IPPROTO_TCP (TCP)\n");
				break;
			case IPPROTO_UDP:
				nUdp = nA;  
				TRACE("IPPROTO_UDP (UDP) \n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_protocol);
				break;
		}
		TRACE("\tLength of this sockaddr: %d\n", ptr->ai_addrlen);
		TRACE("\tCanonical name: %s\n", ptr->ai_canonname);
	}

	//freeaddrinfo(result);
	WSACleanup();
	if (pCmbWifiAdressUdp) {
		pCmbWifiAdressUdp->SetCurSel(nUdp);
	}

	return nUdp;


}

int CWifiUtilityxj::findWifiAddressAll(CStringA sNodeName, CComboBox* pCmbWifiAdressAll)
{
	if (m_pHostNodeAdressAll) {
		freeaddrinfo(m_pHostNodeAdressAll);
		m_pHostNodeAdressAll = NULL;
	}
	m_sHostnodeAll.Empty();

	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage:  <IP Address String> is empty\n" );
		TRACE("  getaddrinfo determines the IP binary network address\n");
 		return false;
	}
	// Initialize Winsock
	//-----------------------------------------
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return false;
	}

	//--------------------------------
	// Setup the hints address info structure which is passed to the getaddrinfo() function
	struct addrinfo hints, *result = NULL, *ptr = NULL;
 	ZeroMemory(&hints, sizeof(hints));
	hints.ai_flags = AI_ALL;// AI_NUMERICHOST;	
	hints.ai_family = AF_UNSPEC;
	//    hints.ai_socktype = SOCK_STREAM;
	//    hints.ai_protocol = IPPROTO_TCP;


	//--------------------------------
	//  If the call succeeds,the result variable will hold a linked list
	// of addrinfo structures containing response information
	DWORD dwRetval = getaddrinfo(sNodeName, NULL, &hints, &result);
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return FALSE;
	}

	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	CString s, ss;
	int i = 0;
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {

		TRACE("getaddrinfo response %d Flags: 0x%x \n", i++, ptr->ai_flags);
 		switch (ptr->ai_family) {
			case AF_UNSPEC:
				TRACE("Family:Unspecified\n");
				ss += "AiFamilyNone";
				break;
			case AF_INET:
				{
					TRACE("Family:AF_INET (IPv4)\n");
					char str1[INET_ADDRSTRLEN];
					sockaddr_in  *sockaddr_ipv4 = (sockaddr_in *)ptr->ai_addr;
					ss += CString(inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, str1, INET_ADDRSTRLEN));
				}
				break;
			case AF_INET6:
				{
					TRACE("Family:AF_INET6 (IPv6)\n");
					DWORD ipbufferlength = 46;
					TCHAR ipstringbuffer[46];
					int iRetval = WSAAddressToString((LPSOCKADDR)ptr->ai_addr, (DWORD)ptr->ai_addrlen, NULL, ipstringbuffer, &ipbufferlength);
					if (iRetval) {
						ss += "WSAAddressToString failed";
					} else {
						s.Format(_T("IPv6 address %s\n"), ipstringbuffer);  ss += s;
					}
				}
				break;
			case AF_NETBIOS:
				TRACE("Family:AF_NETBIOS (NetBIOS)\n");
				ss += "AF_netbios";
				break;
			default:
				TRACE("Family:Other %ld\n", ptr->ai_family);
				ss += "Family: other";
				break;
		}

		switch (ptr->ai_socktype) {
			case 0:
				TRACE("Socket type: Unspecified\n");
				ss += "Socket_None";
				break;
			case SOCK_STREAM:
				TRACE("Socket type: SOCK_STREAM (stream)\n");
				ss += "Sock_stream";
				break;
			case SOCK_DGRAM:
				TRACE("Socket type: SOCK_DGRAM (datagram) \n");
				ss += "Sock_Dgram";
				break;
			case SOCK_RAW:
				TRACE("Socket type: SOCK_RAW (raw) \n");
				ss += "Sock_Raw";
				break;
			case SOCK_RDM:
				TRACE("Socket type: SOCK_RDM (reliable message datagram)\n");
				ss += "Sock_Rdm";
				break;
			case SOCK_SEQPACKET:
				TRACE("Socket type: SOCK_SEQPACKET (pseudo-stream packet)\n");
				ss += "Sock_Seqpacket";
				break;
			default:
				TRACE("Socket type: Other %ld\n", ptr->ai_socktype);
				ss += "Sock_Other";
				break;
		}
		switch (ptr->ai_protocol) {
			case 0:
				TRACE("Protocol: Unspecified\n");
				ss += "Protocol_none";
				break;
			case IPPROTO_TCP:
				TRACE("Protocol: IPPROTO_TCP (TCP)\n");
				ss += "Protocol_TCP";
				break;
			case IPPROTO_UDP:
				TRACE("Protocol: IPPROTO_UDP (UDP) \n");
				ss += "Protocol_UDP";
				break;
			default:
				TRACE("Protocol: Other %ld\n", ptr->ai_protocol);
				ss += "Protocol_Other";
				break;
		}
		TRACE("\tLength of this sockaddr: %d\n", ptr->ai_addrlen);
		TRACE("\tCanonical name: %s\n", ptr->ai_canonname);
		s.Format(_T("Canonical_%s"), CStringA(ptr->ai_canonname)); ss += s;

		if (pCmbWifiAdressAll) {
			pCmbWifiAdressAll->AddString(ss);
		}
	}

	//freeaddrinfo(result);
	m_pHostNodeAdressAll = result;
	m_sHostnodeAll = sNodeName;
	WSACleanup();

	return true;
}

int CWifiUtilityxj::findWifiAddressAllx(CStringA sNodeName, CStringA sServiceName, int nAdrsHintFlat, int nAdrsHintFamily, int nAdrsHitSocktype, CComboBox* pCmbWifiAdressAll, CString& sIpInfo)
{
	if (m_pHostNodeAdressAll) {
		freeaddrinfo(m_pHostNodeAdressAll);
		m_pHostNodeAdressAll = NULL;
	}
	m_sHostnodeAll.Empty();
	sIpInfo.Empty();

	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage:  <IP Address String> is empty\n" );
		TRACE("  getaddrinfo determines the IP binary network address\n");
 		return false;
	}
	// Initialize Winsock
	//-----------------------------------------
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return false;
	}

	// Setup the hints address info structure which is passed to the getaddrinfo() function
	struct addrinfo hints, *result = NULL, *ptr = NULL;
 	ZeroMemory(&hints, sizeof(hints));
	hints.ai_flags = nAdrsHintFlat;// AI_ALL;// AI_NUMERICHOST;	
	hints.ai_family = nAdrsHintFamily;// AF_UNSPEC;
	hints.ai_socktype = nAdrsHitSocktype;// SOCK_STREAM;
	//    hints.ai_protocol = IPPROTO_TCP;

	//  If the call succeeds,the result variable will hold a linked list
	// of addrinfo structures containing response information
	DWORD dwRetval = 0;
	if (sServiceName.IsEmpty()) {
		getaddrinfo(sNodeName, NULL, &hints, &result);
	} else {
		getaddrinfo(sNodeName, sServiceName, &hints, &result);
	}
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return FALSE;
	}

	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	CString s, ss;
	int i = 0;
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {
		ss.Empty();		 

		TRACE("getaddrinfo response %d Flags: 0x%x \n", i++, ptr->ai_flags);
 		switch (ptr->ai_family) {
			case AF_UNSPEC:	 //== PF_UNSPEC
				TRACE("Family:Unspecified\n");
				ss += "AiFamily:None";
				break;
			case AF_INET:
				{
					TRACE("Family:AF_INET (IPv4)\n");
					char str1[INET_ADDRSTRLEN];
					sockaddr_in  *sockaddr_ipv4 = (sockaddr_in *)ptr->ai_addr;
					ss += CString(inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, str1, INET_ADDRSTRLEN));
				}
				break;
			case AF_INET6:
				{
					TRACE("Family:AF_INET6 (IPv6)\n");
					DWORD ipbufferlength = 46;
					TCHAR ipstringbuffer[46];
					int iRetval = WSAAddressToString((LPSOCKADDR)ptr->ai_addr, (DWORD)ptr->ai_addrlen, NULL, ipstringbuffer, &ipbufferlength);
					if (iRetval) {
						ss += "WSAAddressToString failed";
					} else {
						s.Format(_T("IPv6 address %s"), ipstringbuffer);  ss += s;
					}
				}
				break;
			case AF_NETBIOS:
				TRACE("Family:AF_NETBIOS (NetBIOS)\n");
				ss += "AF_netbios";
				break;
			default:
				TRACE("Family:Other %ld\n", ptr->ai_family);
				ss += "Family: other";
				break;
		}

		switch (ptr->ai_socktype) {
			case 0:
				TRACE("Socket type: Unspecified\n");
				ss += " Socket_None ";
				break;
			case SOCK_STREAM:
				TRACE("Socket type: SOCK_STREAM (stream)\n");
				ss += " Sock_stream ";
				break;
			case SOCK_DGRAM:
				TRACE("Socket type: SOCK_DGRAM (datagram) \n");
				ss += " Sock_Dgram ";
				break;
			case SOCK_RAW:
				TRACE("Socket type: SOCK_RAW (raw) \n");
				ss += " Sock_Raw";
				break;
			case SOCK_RDM:
				TRACE("Socket type: SOCK_RDM (reliable message datagram)\n");
				ss += " Sock_Rdm";
				break;
			case SOCK_SEQPACKET:
				TRACE("Socket type: SOCK_SEQPACKET (pseudo-stream packet)\n");
				ss += " Sock_Seqpacket";
				break;
			default:
				TRACE("Socket type: Other %ld\n", ptr->ai_socktype);
				ss += " Sock_Other";
				break;
		}
		switch (ptr->ai_protocol) {
			case 0:
				TRACE("Protocol: Unspecified\n");
				ss += " Protocol_none";
				break;
			case IPPROTO_TCP:
				TRACE("Protocol: IPPROTO_TCP (TCP)\n");
				ss += " Protocol_TCP";
				break;
			case IPPROTO_UDP:
				TRACE("Protocol: IPPROTO_UDP (UDP) \n");
				ss += " Protocol_UDP";
				break;
			default:
				TRACE("Protocol: Other %ld\n", ptr->ai_protocol);
				ss += " Protocol_Other";
				break;
		}
		TRACE("\tLength of this sockaddr: %d\n", ptr->ai_addrlen);
		TRACE("\tCanonical name: %s\n", ptr->ai_canonname);
		s.Format(_T(" Canonical_%s"), CStringA(ptr->ai_canonname)); ss += s;

		if (pCmbWifiAdressAll) {
			pCmbWifiAdressAll->AddString(ss);
		}

		sIpInfo += ss;
	}

	//freeaddrinfo(result);
	m_pHostNodeAdressAll = result;
	m_sHostnodeAll = sNodeName;
	WSACleanup();

	return true;
}

int CWifiUtilityxj::findWifiAddressAlls(CStringA sNodeName, CStringA sServiceName, int nAdrsHintFlat, int nAdrsHintFamily, int nAdrsHitSocktype, CComboBox* pCmbWifiAdressAll, CString& sIpInfo)
{
	if (m_pHostNodeAdressAll) {
		freeaddrinfo(m_pHostNodeAdressAll);
		m_pHostNodeAdressAll = NULL;
	}
	m_sHostnodeAll.Empty();
	sIpInfo.Empty();

	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage:  <IP Address String> is empty\n" );
		TRACE("  getaddrinfo determines the IP binary network address\n");
 		return false;
	}
	// Initialize Winsock
	//-----------------------------------------
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return false;
	}

	// Setup the hints address info structure which is passed to the getaddrinfo() function
	struct addrinfo hints, *result = NULL, *pAdrsWk = NULL;
 	ZeroMemory(&hints, sizeof(hints));
	hints.ai_flags = nAdrsHintFlat;// AI_ALL;// AI_NUMERICHOST;	
	hints.ai_family = nAdrsHintFamily;// AF_UNSPEC;
	hints.ai_socktype = nAdrsHitSocktype;// SOCK_STREAM;
	//    hints.ai_protocol = IPPROTO_TCP;

	//  If the call succeeds,the result variable will hold a linked list
	// of addrinfo structures containing response information
	DWORD dwRetval = 0;
	if (sServiceName.IsEmpty()) {
		getaddrinfo(sNodeName, NULL, &hints, &result);
	} else {
		getaddrinfo(sNodeName, sServiceName, &hints, &result);
	}
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return FALSE;
	}

	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	void *ptr = NULL;
	char addrstrB[100], addrsN[100];
	CString s, ss;
	int i = 0;
	for (pAdrsWk = result; pAdrsWk != NULL; pAdrsWk = result->ai_next) {
		ZeroMemory(addrstrB, 100);
		ZeroMemory(addrsN, 100);
		ss.Empty();

		inet_ntop(pAdrsWk->ai_family, pAdrsWk->ai_addr->sa_data, addrstrB, 100);
		ss += (CString(addrstrB) + _T("\n"));

		switch (pAdrsWk->ai_family) {
			case AF_INET:
				ptr = &((struct sockaddr_in *) pAdrsWk->ai_addr)->sin_addr;
				break;
			case AF_INET6:
				ptr = &((struct sockaddr_in6 *) pAdrsWk->ai_addr)->sin6_addr;
				break;
		}
		inet_ntop(pAdrsWk->ai_family, ptr, addrsN, 100);

		TRACE("IPv%d address: %s (%s)\n", pAdrsWk->ai_family == PF_INET6 ? 6 : 4, addrsN, pAdrsWk->ai_canonname);
		s.Format(_T("IPv%d address: %s (%s)\n"), pAdrsWk->ai_family == PF_INET6 ? 6 : 4, CString(addrsN), CString(pAdrsWk->ai_canonname));
		ss += s;
 
		if (pCmbWifiAdressAll) {
			pCmbWifiAdressAll->AddString(ss);
		}

		sIpInfo += ss;
	}

	//freeaddrinfo(result);
	m_pHostNodeAdressAll = result;
	m_sHostnodeAll = sNodeName;
	WSACleanup();

	return true;
}

int CWifiUtilityxj::findWifiAddressAllp(CStringA sNodeName, CStringA sServiceName, struct addrinfo hints, CComboBox* pCmbWifiAdressAll, CString& sIpInfo)
{
	if (m_pHostNodeAdressAll) {
		freeaddrinfo(m_pHostNodeAdressAll);
		m_pHostNodeAdressAll = NULL;
	}
	m_sHostnodeAll.Empty();
	sIpInfo.Empty();

	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage:  <IP Address String> is empty\n");
		TRACE("  getaddrinfo determines the IP binary network address\n");
		return false;
	}

	// Initialize Winsock
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return false;
	}

	// Setup the hints address info structure which is passed to the getaddrinfo() function
	struct addrinfo *result = NULL, *pAdrsWk = NULL;

	//  If the call succeeds,the result variable will hold a linked list
	// of addrinfo structures containing response information
	DWORD dwRetval = 0;
	if (sServiceName.IsEmpty()) {
		getaddrinfo(sNodeName, NULL, &hints, &result);
	} else {
		getaddrinfo(sNodeName, sServiceName, &hints, &result);
	}
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return FALSE;
	}

	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	void *ptr = NULL;
	char addrstrB[100], addrsN[100];
	CString s, ss;
	int i = 0;
	for (pAdrsWk = result; pAdrsWk != NULL; pAdrsWk = result->ai_next) {
		ZeroMemory(addrstrB, 100);
		ZeroMemory(addrsN, 100);
		ss.Empty();

		inet_ntop(pAdrsWk->ai_family, pAdrsWk->ai_addr->sa_data, addrstrB, 100);
		ss += (CString(addrstrB) + _T("\n"));

		switch (pAdrsWk->ai_family) {
			case AF_INET:
				ptr = &((struct sockaddr_in *) pAdrsWk->ai_addr)->sin_addr;
				break;
			case AF_INET6:
				ptr = &((struct sockaddr_in6 *) pAdrsWk->ai_addr)->sin6_addr;
				break;
		}
		inet_ntop(pAdrsWk->ai_family, ptr, addrsN, 100);

		TRACE("IPv%d address: %s (%s)\n", pAdrsWk->ai_family == PF_INET6 ? 6 : 4, addrsN, pAdrsWk->ai_canonname);
		s.Format(_T("IPv%d address: %s (%s)\n"), pAdrsWk->ai_family == PF_INET6 ? 6 : 4, CString(addrsN), CString(pAdrsWk->ai_canonname));
		ss += s;

		if (pCmbWifiAdressAll) {
			pCmbWifiAdressAll->AddString(ss);
		}

		sIpInfo += ss;
	}

	//freeaddrinfo(result);
	m_pHostNodeAdressAll = result;
	m_sHostnodeAll = sNodeName;
	WSACleanup();

	return true;
}
