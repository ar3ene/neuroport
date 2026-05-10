#include "stdafx.h"
#include "MeSocket.h"
#include <winsock2.h>
#include <ws2tcpip.h>
//#include <windows.h>
//#include <wlanapi.h>
//#include <objbase.h>
//#include <wtypes.h>

CMeSocket::CMeSocket()
	: m_nTcpNodelay(true)
	, m_nRecvBufSz(262144)	 //65536*4
	, m_nSockTimeOut(3000)
{
	m_linger.l_onoff = 1;
	m_linger.l_linger = 1;
}


CMeSocket::~CMeSocket()
{
}


int CMeSocket::checkSetSockOptCode(const int nResult, CString msg)
{
	if (0 == nResult) {
		TRACE(L"setCockOption %s ok \n", msg);
		return true; //  If the operation completes successfully, setsockopt returns zero.
	}
	if (SOCKET_ERROR == nResult) {
		TRACE(L"setsockopt for %s failed with error: %u\n", msg, WSAGetLastError());
		return false;
	}

	TRACE("SetSockOpt error:%d \n", WSAGetLastError());

	return false;
}


int CMeSocket::getSockInfo(SOCKET& socket, CStringA info)
{
	// Some info on socket
	SOCKADDR_IN          myAddr;
	int len = sizeof(myAddr);
	memset(&myAddr, 0, len);// sizeof(myAddr));

	int iRes = getsockname(socket, (struct sockaddr *)&myAddr, &len);// (int *)sizeof(myAddr));//The local association is returned
	if (iRes !=  NO_ERROR) {
		TRACE("getsockname error %d\n", WSAGetLastError());// ntohs(sa_in.sin_port));
	}
	TRACE("%s sock IP(s) : %s\n",info, inet_ntoa(myAddr.sin_addr));
 	TRACE("%s sock port : %d\n", info, htons(myAddr.sin_port));
	//TRACE("%s sock Name: %s\n", inet_ntoa((in_addr)(*(in_addr*)&myAddr.sin_addr.S_un.S_addr)));

	char myIP[250] = { 0 };
	inet_ntop(AF_INET, &myAddr.sin_addr, myIP, sizeof(myIP)); //myIP[249] = '\n';
	int myPort = ntohs(myAddr.sin_port);
	TRACE("%s sock IP: %s port : %d\n",info,  CStringA(myIP), myPort);

	sockaddr_in peerAdr = { 0 };
	len = sizeof(peerAdr);
	iRes = getpeername(socket, (sockaddr*)&peerAdr, &len);// &size); foreign protocol address associated with a 
	if (0 == iRes) {
		TRACE("getpeername() failed with error:%d \n", WSAGetLastError());
 	}
	TRACE("%s peer IP(s) : %s\n", info, inet_ntoa(peerAdr.sin_addr));
	TRACE("%s peer port : %d\n", info, htons(peerAdr.sin_port));
	//TRACE("%s Peear Name: %s\n", inet_ntoa((in_addr)(*(in_addr*)&peerAdr.sin_addr.S_un.S_addr)));


	return true;
	/*


	After connect successfully returns in a TCP client that does not call bind, getsockname returns the local IP address and local port number assigned to the connection by the kernel.

	After calling bind with a port number of 0 (telling the kernel to choose the local port number), getsockname returns the local port number that was assigned.

	getsockname can be called to obtain the address family of a socket, as we show in Figure 4.19.

	In a TCP server that binds the wildcard IP address (Figure 1.9), once a connection is established with a client (accept returns successfully), the server can call getsockname to obtain the local IP address assigned to the connection. The socket descriptor argument in this call must be that of the connected socket, and not the listening socket.

	When a server is execed by the process that calls accept, the only way the server can obtain the identity of the client is to call getpeername. This is what happens whenever inetd (Section 13.5) forks and execs a TCP server. Figure 4.18 shows this scenario. inetd calls accept (top left box) and two values are returned: the connected socket descriptor, connfd, is the return value of the function, and the small box we label "peer's address" (an Internet socket address structure) contains the IP address and port number of the client. fork is called and a child of inetd is created. Since the child starts with a copy of the parent's memory image, the socket address structure is available to the child, as is the connected socket descriptor (since the descriptors are shared between the parent and child). But when the child execs the real server (say the Telnet server that we show), the memory image of the child is replaced with the new program file for the Telnet server (i.e., the socket address structure containing the peer's address is lost), and the connected socket descriptor remains open across the exec. One of the first function calls performed by the Telnet server is getpeername to obtain the IP address and port number of the client.
	
	*/
}

int CMeSocket::tracesockAdr(struct sockaddr *s, CStringA info)
{
	struct sockaddr_in *sin = (struct sockaddr_in *)s;
	if (!sin) return false;

	TRACE("%s peer IP(s) : %s\n", info, inet_ntoa(sin->sin_addr));
	TRACE("%s peer port : %d\n", info, htons(sin->sin_port));

	char IPString[250] = { 0 };
	char PortString[250] = { 0 };
	int source = 0, dest = 0;
	wchar_t byte_string[4] = { 0 };
	wchar_t word_string[6] = { 0 };
	for (int nByte = 2; nByte < 6; nByte++) {
		_itow_s((unsigned char)s->sa_data[nByte], byte_string, 10);
		source = 0;
		while (byte_string[source] != 0) {
			IPString[dest] = byte_string[source]; source++; dest++;
		}
		if (nByte < 5)IPString[dest++] = L'.';
		else IPString[dest] = 0;
	}

	DWORD hByte = (unsigned char)(s->sa_data[0]); 
	DWORD lByte = (unsigned char)(s->sa_data[1]);

		WORD port = (hByte * 256) + lByte;
	_itow_s(port, word_string, 10);
	source = 0;
	while (word_string[source] != 0) {
		PortString[source] = word_string[source];
		source++;
	}
	PortString[source] = 0;
	TRACE("Ip:%s  port:%s \n", IPString, PortString);

	return true;
	//char ip[INET_ADDRSTRLEN];
	//USHORT port;

	//inet_pton(AF_INET, sin->sin_addr, ip, sizeof(ip));
	//port = htons(sin->sin_port);

	//printf("host %s:%d\n", ip, port);
}


int CMeSocket::findIpAdrs4NodeName(const char* nodeName, sockaddr_in*& pIpV4, sockaddr_in6*& pIpV6)
{
	pIpV4 = NULL;
	pIpV6 = NULL;

	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(1, 1), &wsaData) != 0) {
		TRACE("WSAStartup() failed miserably! With error code %ld\n", WSAGetLastError());
		return false;
	}
	TRACE("WSAStartup() looks fine!\n");

	// Initialization
	int status = false;
	struct addrinfo hints, *res = NULL, *p = NULL;
	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_UNSPEC; // AF_INET or AF_INET6 to force version
	hints.ai_socktype = SOCK_STREAM;
	if ((status = getaddrinfo(nodeName, NULL, &hints, &res)) != 0) {//OPENBCI_WIFI_IPADRES
		TRACE("getaddrinfo() failed lor! with error code %ld\n", WSAGetLastError());
		WSACleanup();
		return false;
	}


	//WSACleanup();


	// Provide big enough buffer, ipv6 should be the biggest
	char ipstr[INET6_ADDRSTRLEN];
	char ipstr2[INET6_ADDRSTRLEN];
	TRACE("The IP addresses for %s:\n", nodeName);

	//struct sockaddr_in *ipv4 = NULL;
	//struct sockaddr_in6 *ipv6 = NULL;
	for (p = res; p != NULL; p = p->ai_next) {
		void *addr;
		char *ipver;
		// Get the pointer to the address itself, different fields in IPv4 and IPv6
		switch (p->ai_family) {
			case AF_INET:// IPv4
				{
					pIpV4 = (struct sockaddr_in *)p->ai_addr;
					addr = &(pIpV4->sin_addr);
					ipver = "IPv4";
					return 4;
				}
				break;
			case  AF_INET6:	// IPv6
				{
					pIpV6 = (struct sockaddr_in6 *)p->ai_addr;
					addr = &(pIpV6->sin6_addr);
					ipver = "IPv6";
					return 6;
				}
				break;
			default:
				continue;
		}

		// Convert the IP to a string and print it
		// InetNtop(address_family, IP_address_in_network_byte_to_convert_to_a_string,
		// buffer_to_store_the_IP_address_string, the_IP_string_length_in_character);
		inet_ntop(p->ai_family, addr, (PSTR)ipstr, sizeof(ipstr));
		TRACE("String format: %s: %s ::%d \n", ipver, ipstr, ntohs(pIpV4->sin_port));
		// InetPton(address_family, string_to_be_converted, buffer_to_store_the_converted_string);
		//inet_pton(p->ai_family, (PCSTR)ipstr, ipstr2);
		//TRACE("Value format: %s: %ul\n", ipver, ipstr2);
	}

	return true;
	//char  *host_name = OPENBCI_WIFI_IPADRESv4;// "www.google.com"; //OPENBCI_WIFI_IPADRES;
	//struct hostent *remoteHost = NULL;
	//struct in_addr addr;
	//if (isalpha(host_name[0])) {    // host address is a name instead og IP
	//	TRACE("Calling gethostbyname() with %s\n", host_name);
	//	remoteHost = gethostbyname(host_name);
	//} else {// host address is an IP
	//	TRACE("Calling gethostbyaddr() with %s\n", host_name);
	//	addr.s_addr = inet_addr(host_name);
	//	if (addr.s_addr == INADDR_NONE) {
	//		TRACE("The IPv4 address entered must be a legal address!\n");
	//		WSACleanup();
	//		return false;
	//	} else { // gethostbyaddr() is OK
	//		// Should provide both the Ipv6 and IPv4. Just IPv4 shown here
	//		remoteHost = gethostbyaddr((char *)&addr, 4, AF_INET);
	//	}
	//}
	//if (remoteHost == NULL) {
	//	DWORD dwError = WSAGetLastError();
	//	if (dwError != 0) {
	//		if (dwError == WSAHOST_NOT_FOUND) {
	//			TRACE("Host not found!\n");
	//			WSACleanup();
	//			return FALSE;
	//		} else if (dwError == WSANO_DATA) {
	//			TRACE("No data record found!\n");
	//			WSACleanup();
	//			return FALSE;
	//		} else {
	//			TRACE("Function failed with error code %ld\n", dwError);
	//			WSACleanup();
	//			return FALSE;
	//		}
	//	}
	//} else {
	//	TRACE("Function returned successfully!\n");
	//	TRACE("\tOfficial name: %s\n", remoteHost->h_name);
	//	// Extract all the cname/aliases if any
	//	int i = 0;
	//	for (char **pAlias = remoteHost->h_aliases; *pAlias != 0; pAlias++) {
	//		TRACE("\tAlternate name (if any) #%d: %s\n", ++i, *pAlias);
	//	}
	//	// Check the address family type
	//	TRACE("\tAddress type: ");
	//	switch (remoteHost->h_addrtype) {
	//		case AF_INET:
	//			TRACE("AF_INET family\n");
	//			break;
	//		case AF_INET6:
	//			TRACE("AF_INET6 family\n");
	//			break;
	//		case AF_NETBIOS:
	//			TRACE("AF_NETBIOS - Windows NetBIOS\n");
	//			break;
	//		default:
	//			TRACE(" %d\n", remoteHost->h_addrtype);
	//			break;
	//	}

	//	// Check the address family type
	//	TRACE("\tAddress length: %d\n", remoteHost->h_length);
	//	// Traverse the hostent address list and print the IP address(s)
	//	i = 0; // Reset counter
	//	while (remoteHost->h_addr_list[i] != 0) {
	//		addr.s_addr = *(u_long *)remoteHost->h_addr_list[i++];
	//		TRACE("\tIP Address #%d: %s\n", i, inet_ntoa(addr));
	//	}

	//}

	//// Deallocate the resource...

	//freeaddrinfo(res);
	//	WSACleanup();

	//return true;
}


int CMeSocket::getHost4adress(CStringA sAdress)
{
	// Initialize Winsock
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		TRACE("WSAStartup() failed with error code %ld\n", WSAGetLastError());
		return false;
	}
	char  *host_name = (char*)sAdress.GetString();// OPENBCI_WIFI_IPADRES;
	struct hostent *remoteHost = NULL;
	struct in_addr addr;
	if (isalpha(host_name[0])) {    // host address is a name instead og IP
		TRACE("Calling gethostbyname() with %s\n", host_name);
		remoteHost = gethostbyname(host_name);
	} else {// host address is an IP

		TRACE("Calling gethostbyaddr() with %s\n", host_name);
		addr.s_addr = inet_addr(host_name);
		if (addr.s_addr == INADDR_NONE) {
			TRACE("The IPv4 address entered must be a legal address!\n");
			WSACleanup();
			//return false;
		} else { // gethostbyaddr() is OK
			// Should provide both the Ipv6 and IPv4. Just IPv4 shown here
			remoteHost = gethostbyaddr((char *)&addr, 4, AF_INET);
		}
	}
	if (NULL == remoteHost) {//try again;
		remoteHost = gethostbyname(host_name);
	}
	if (remoteHost == NULL) {
		DWORD dwError = WSAGetLastError();
		if (dwError != 0) {
			if (dwError == WSAHOST_NOT_FOUND) {
				TRACE("Host not found!\n");
				WSACleanup();
				//return FALSE;
			} else if (dwError == WSANO_DATA) {
				TRACE("No data record found!\n");
				WSACleanup();
				//return FALSE;
			} else {
				TRACE("Function failed with error code %ld\n", dwError);
				WSACleanup();
				//return FALSE;
			}
		}
	} else {
		TRACE("Function returned successfully!\n");
		TRACE("\tOfficial name: %s\n", remoteHost->h_name);
		// Extract all the cname/aliases if any
		int i = 0;
		for (char **pAlias = remoteHost->h_aliases; *pAlias != 0; pAlias++) {
			TRACE("\tAlternate name (if any) #%d: %s\n", ++i, *pAlias);
		}
		// Check the address family type
		TRACE("\tAddress type: ");
		switch (remoteHost->h_addrtype) {
			case AF_INET:
				TRACE("AF_INET family\n");
				break;
			case AF_INET6:
				TRACE("AF_INET6 family\n");
				break;
			case AF_NETBIOS:
				TRACE("AF_NETBIOS - Windows NetBIOS\n");
				break;
			default:
				TRACE(" %d\n", remoteHost->h_addrtype);
				break;
		}

		// Check the address family type
		TRACE("\tAddress length: %d\n", remoteHost->h_length);
		// Traverse the hostent address list and print the IP address(s)
		i = 0; // Reset counter
		while (remoteHost->h_addr_list[i] != 0) {
			addr.s_addr = *(u_long *)remoteHost->h_addr_list[i++];
			TRACE("\tIP Address #%d: %s\n", i, inet_ntoa(addr));
		}

	}
	WSACleanup();
	return true;

	//// https://www.iana.org/assignments/port-numbers
	//struct servent *servptr = NULL;
	//char services[12][10] = { "http", "ftp", "ssh", "telnet", "imap4", "smtp", "gopher", "finger", "pop3", "tftp", "mysql" };
	//for (int i = 0; i <= 10; i++) {
	//	// The proto pointer is NULL, the getservbyname() will returns
	//	// the first service entry where name matches the s_name member
	//	// of the servent struct or the s_aliases member of the servent struct.
	//	servptr = getservbyname(services[i], NULL);

	//	if (servptr == NULL) {
	//		TRACE("\ngetservbyname() - %s failed with error code %ld\n", services[i], WSAGetLastError());
	//	} else {
	//		// Print the related info
	//		TRACE("\ngetservbyname() is OK - %s\n", services[i]);
	//		TRACE(" Service name is %s\n", servptr->s_name);
	//		// Need to cast to host-byte order
	//		TRACE(" Port number is %u\n", ntohs(servptr->s_port));
	//		TRACE(" Protocol is %s\n", servptr->s_proto);
	//	}
	//}
	//TRACE("\n\n");
}

int CMeSocket::getServiByName(CStringA node_name)
{
	// Initialize Winsock
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		TRACE("WSAStartup() failed with error code %ld\n", WSAGetLastError());
		return false;
	}
	// Here, name of server computer is expected, it is better to add the server IP address functionality...
	struct hostent *hostptr = gethostbyname(node_name);
	if (hostptr == NULL) {
		TRACE("gethostbyname() failed with error code %ld\n", WSAGetLastError());
	} else {
		TRACE("gethostbyname() is OK.\n Host name is %s\n", hostptr->h_name);
	}

	// https://www.iana.org/assignments/port-numbers
	struct servent *servptr = NULL;
	char services[12][10] = { "http", "ftp", "ssh", "telnet", "imap4", "smtp", "gopher", "finger", "pop3", "tftp", "mysql" };
	for (int i = 0; i <= 10; i++) {
		// The proto pointer is NULL, the getservbyname() will returns
		// the first service entry where name matches the s_name member
		// of the servent struct or the s_aliases member of the servent struct.
		servptr = getservbyname(services[i], NULL);

		if (servptr == NULL) {
			TRACE("\ngetservbyname() - %s failed with error code %ld\n", services[i], WSAGetLastError());
		} else {
			// Print the related info
			TRACE("\ngetservbyname() is OK - %s\n", services[i]);
			TRACE(" Service name is %s\n", servptr->s_name);
			// Need to cast to host-byte order
			TRACE(" Port number is %u\n", ntohs(servptr->s_port));
			TRACE(" Protocol is %s\n", servptr->s_proto);
		}
	}
	TRACE("\n\n");
	WSACleanup();
	return true;
}

int CMeSocket::getServiByPort(CStringA node_name)
{
	// Initialize Winsock
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		TRACE("WSAStartup() failed with error code %ld\n", WSAGetLastError());
		return false;
	}
	// Here, name of server computer is expected, it is better to add the server IP address functionality...
	struct hostent *hostptr = gethostbyname(node_name);
	if (hostptr == NULL) {
		TRACE("gethostbyname() failed with error code %ld\n", WSAGetLastError());
	} else {
		TRACE("gethostbyname() is OK.\n Host name is %s\n", hostptr->h_name);
	}

	// http://www.iana.org/assignments/port-numbers
	int services[12] = { 23, 80, 25, 21, 53, 69, 110, 143, 70, 7, 13 };
	struct servent *servptr = NULL;
	for (int i = 0; i <= 10; i++) {
		// If this is null, getservbyport returns the first service
		// entry for which the port matches the s_port of the servent structure.
		servptr = getservbyport(ntohs(services[i]), NULL);
		if (servptr == NULL) {
			TRACE("\ngetservbyport() - %d failed with error code %ld\n", services[i], WSAGetLastError());
		} else {
			// Print the related info
			TRACE("\ngetservbyport() is OK - %d\n", services[i]);
			TRACE(" Service name is %s\n", servptr->s_name);
			// Need to cast to host-byte order
			TRACE(" Port number is %u\n", ntohs(servptr->s_port));
			TRACE(" Protocol is %s\n", servptr->s_proto);
		}
	}
	TRACE("\n\n");
	WSACleanup();
	return true;
}
