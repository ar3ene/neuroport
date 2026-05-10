#include "stdafx.h"
#include "MeMulticastxj.h"
#include <regex>
//#include <WinSock2.h> //<wsrm.h>
#include "Wsa\wsrm.h"

CMeMulticastxj::CMeMulticastxj()
{
}


CMeMulticastxj::~CMeMulticastxj()
{
}


int CMeMulticastxj::winSocket()
{
	SOCKET sd = WSASocket(AF_INET, SOCK_DGRAM, 0, 0, 0, 0);
	if (sd == SOCKET_ERROR) {
		TRACE("Failed to get a socket. Error %d \n", WSAGetLastError());
		return false;
	}

	INTERFACE_INFO InterfaceList[20];
	unsigned long nBytesReturned;
	if (WSAIoctl(sd, SIO_GET_INTERFACE_LIST, 0, 0, &InterfaceList,
		sizeof(InterfaceList), &nBytesReturned, 0, 0) == SOCKET_ERROR) {
		TRACE("Failed calling WSAIoctl: error %d \n", WSAGetLastError());
		return false;
	}

	int nNumInterfaces = nBytesReturned / sizeof(INTERFACE_INFO);
	TRACE("There are %d  interfaces \n", nNumInterfaces);

	for (int i = 0; i < nNumInterfaces; ++i) {
		TRACE("\t");

		sockaddr_in *pAddress;
		pAddress = (sockaddr_in *)& (InterfaceList[i].iiAddress);
		TRACE("%s \n", inet_ntoa(pAddress->sin_addr));

		pAddress = (sockaddr_in *)& (InterfaceList[i].iiBroadcastAddress);
		TRACE(" has bcast %s \n", inet_ntoa(pAddress->sin_addr));

		pAddress = (sockaddr_in *)& (InterfaceList[i].iiNetmask);
		TRACE(" and netmask %s \n", inet_ntoa(pAddress->sin_addr));

 		u_long nFlags = InterfaceList[i].iiFlags;
		if (nFlags & IFF_UP) TRACE("face is up \n");
		else                 TRACE("face is down\n");
		if (nFlags & IFF_POINTTOPOINT) TRACE(" face is , is point-to-point\n");
		if (nFlags & IFF_LOOPBACK)     TRACE("face is , is a loopback iface\n");
		if (nFlags & IFF_BROADCAST) TRACE("Iface is , and can do: face is bcast \n");
		if (nFlags & IFF_MULTICAST) TRACE("Iface is , and can do: face is multicast \n");
		TRACE("\n");
	}
	WSACleanup();
	return true;
}
 
int CMeMulticastxj::findWifiShieldOpenBci()
{

 
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP); //IPPROTO_UDP  imply UDP
	if (INVALID_SOCKET == sock) {
		TRACE("Could not create socket : %d", WSAGetLastError());
		return false;
	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	int status=setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	if (status < 0) {
		TRACE("setsockopt error \n");
 	}
	status = setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));
	if (status < 0) {
		TRACE("setsockopt error \n");
 	}

	//bind local address for broad case;
 	struct sockaddr_in adrs4bind;
	memset(&adrs4bind, 0, sizeof(struct sockaddr_in));
	adrs4bind.sin_family = PF_INET;
	adrs4bind.sin_port = htons(0); // Use the first free port
	adrs4bind.sin_addr.s_addr = htonl(INADDR_ANY); // bind socket to any interface
	status = bind(sock, (struct sockaddr *)&adrs4bind, sizeof(struct sockaddr_in));
	if (status < 0) {
		perror("Error binding socket to interface");
		return false;
	}


	struct sockaddr_in multiCastAdrs;
	ZeroMemory(&multiCastAdrs, sizeof(sockaddr_in));
	multiCastAdrs.sin_family = AF_INET;
	multiCastAdrs.sin_addr.s_addr = inet_addr("239.255.255.250");// );
	multiCastAdrs.sin_port = htons(1900);

	std::string  m_sIpAdrs;
	BOOL m_bFindWifiShield = 0;

	TRACE("Using search request %s \n", mWifiShieldOpenBci);//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());
 	int nSnd = sendto(sock, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr*)&multiCastAdrs, sizeof(struct sockaddr_in));
	if (nSnd > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&multiCastAdrs, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("OpenBci Wifi Recv %d %s \n", nRcv, rcvdbuff);//safe_logger(spdlog::level::err, "Recv res {}", res);
				std::string response((const char *)rcvdbuff);
				std::regex rgx("LOCATION: http://([0-9]+\.[0-9]+\.[0-9]+\.[0-9]+)");
				std::smatch matches;
				if (std::regex_search(response, matches, rgx) == true) {
					if (matches.size() == 2) {
						m_sIpAdrs = matches.str(1);
						m_bFindWifiShield = true;
						TRACE("Found IP address1:%s \n", m_sIpAdrs.c_str());
						//break;
					} else {
						TRACE("invalid number of groups found \n");//safe_logger(spdlog::level::err, "invalid number of groups found");
					}
				} else {
					TRACE("failed to find shield ip address \n");//safe_logger(spdlog::level::err, "failed to find shield ip address");
				}
			}
			Sleep(1000);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", nSnd, int(strlen(mWifiShieldOpenBci)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}
 
	closesocket(sock);
	WSACleanup();

	return TRUE;
}
 
int CMeMulticastxj::findWifiShieldOpenBcix()
{
  
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP); //IPPROTO_UDP  imply UDP
	if (INVALID_SOCKET == sock) {
		TRACE("Could not create socket : %d", WSAGetLastError());
		return false;
	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	int status=setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	if (status < 0) {
		TRACE("setsockopt error \n");
 	}
	status = setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));
	if (status < 0) {
		TRACE("setsockopt error \n");
 	}

	//bind local address for broad case;
 	struct sockaddr_in adrs4bind;
	memset(&adrs4bind, 0, sizeof(struct sockaddr_in));
	adrs4bind.sin_family = PF_INET;
	adrs4bind.sin_port = htons(0); // Use the first free port
	adrs4bind.sin_addr.s_addr = htonl(INADDR_ANY); // bind socket to any interface
	status = bind(sock, (struct sockaddr *)&adrs4bind, sizeof(struct sockaddr_in));
	if (status < 0) {
		perror("Error binding socket to interface");
		return false;
	}


	struct sockaddr_in multiCastAdrs;
	ZeroMemory(&multiCastAdrs, sizeof(sockaddr_in));
	multiCastAdrs.sin_family = AF_INET;
	multiCastAdrs.sin_addr.s_addr = inet_addr("239.255.255.250");// );
	multiCastAdrs.sin_port = htons(1900);

 	BOOL m_bFindWifiShield = false;

	TRACE("Using search request %s \n", mWifiShieldOpenBci);//safe_logger(spdlog::level::trace, "Using search request {}", msearch.str().c_str());
 	int nSnd = sendto(sock, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr*)&multiCastAdrs, sizeof(struct sockaddr_in));
	if (nSnd > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&multiCastAdrs, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("\n%s\n", rcvdbuff);

				CStringA s(rcvdbuff);
				if (-1 != s.Find(WIFISHIELD_UUIDs)) {
					m_bFindWifiShield = true;
					break;
				}
 			}
			Sleep(1000);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", nSnd, int(strlen(mWifiShieldOpenBci)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}
 
	closesocket(sock);
	WSACleanup();

	return m_bFindWifiShield;
}

int CMeMulticastxj::ssdp()
{
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(1, 1), &wsaData) != 0) {
		TRACE("WSAStartup() failed miserably! With error code %ld\n", WSAGetLastError());
		return false;
	}
	TRACE("WSAStartup() looks fine!\n");
	//In order to implement the SSDP your application needs to be able to 
	//	send the NOTIFY and M - SEARCH header to the designated multicast address 
	//	and also should be able to receive these messages.
	//	In order to do so you will need to create a specialized UDP Socket.

	// Create the Socket
	SOCKET udpSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP); //0 == IPPROTO_IP
	if (INVALID_SOCKET == udpSocket) {
		TRACE("Could not create socket : %d", WSAGetLastError());
		return false;
	}

	// Enable SO_REUSEADDR to allow multiple instances of this application to receive copies of the multicast datagrams.
	int reuse = 1;
	int iResult = setsockopt(udpSocket, SOL_SOCKET, SO_REUSEADDR, (char *)&reuse, sizeof(reuse));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"getsockopt for SO_REUSEADDR failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"SO_REUSEADDR Value: %ld ok \n", reuse);
	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	iResult = setsockopt(udpSocket, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	if (iResult < 0) {
		TRACE("setsockopt rcv time error %d \n", iResult);
	}
	iResult = setsockopt(udpSocket, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));
	if (iResult < 0) {
		TRACE("setsockopt snd time error:%d \n", iResult);
	}

	// Disable loopback so you do not receive your own datagrams.
	char loopch = true;
	iResult = setsockopt(udpSocket, IPPROTO_IP, IP_MULTICAST_LOOP, (char *)&loopch, sizeof(loopch));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"getsockopt for loopback failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"loopback Value: %ld ok\n", loopch);
	}

	// Set local interface for outbound multicast datagrams. The IP address specified must be associated with a local, multicast capable interface.
	char ipLocal[] = "192.168.4.2";
	struct in_addr localInterface;
	memset((char *)&localInterface, 0, sizeof(localInterface));
	localInterface.s_addr = inet_addr(ipLocal);	//InetPton(AF_INET, _T("192.168.0.1"), &localInterface.s_addr);
	iResult = setsockopt(udpSocket, IPPROTO_IP, IP_MULTICAST_IF, (char *)&localInterface, sizeof(localInterface));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"setsockopt for IP_MULTICAST_IF failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"IP_MULTICAST_IF Value: %s ok \n", CString(ipLocal));
	}

	// Bind to the proper port number with the IP address specified as INADDR_ANY.
	struct sockaddr_in localSock;
	memset((char *)&localSock, 0, sizeof(localSock));
	localSock.sin_family = AF_INET;
	localSock.sin_port = htons(1901);
	localSock.sin_addr.s_addr = INADDR_ANY;
	iResult = bind(udpSocket, (struct sockaddr*)&localSock, sizeof(localSock));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"bind failed with error %u\n", WSAGetLastError());
		//closesocket(udpSocket);
		//WSACleanup();
		//return false;
	}

	// Join the multicast group on the local interface. Note that this IP_ADD_MEMBERSHIP option must be called for each local interface over which the multicast datagrams are to be received.
	struct ip_mreq group;
	group.imr_multiaddr.s_addr = inet_addr("239.255.255.250");
	group.imr_interface.s_addr = inet_addr(ipLocal);// "192.168.0.1");
	iResult = setsockopt(udpSocket, IPPROTO_IP, IP_ADD_MEMBERSHIP, (char *)&group, sizeof(group));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"setsockopt for IP_ADD_MEMBERSHIP failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"IP_ADD_MEMBERSHIP Value: %s ok\n", CString(ipLocal));
	}

	//// Initialize the group sockaddr structure with a group address of 239.255.255.250 and port 1900.
	//use this socket to send your Data to the multicast group with
	struct sockaddr_in groupSock;
	memset((char *)&groupSock, 0, sizeof(groupSock));
	groupSock.sin_family = AF_INET;
	groupSock.sin_addr.s_addr = inet_addr("239.255.255.250");//InetPton(AF_INET, _T("239.255.255.250"), &groupSock.sin_addr.s_addr);
	groupSock.sin_port = htons(1900);
	//int message_length = 10;
	//char message[] = "0123456789";
	iResult = sendto(udpSocket, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr*)&groupSock, sizeof(groupSock));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"sendto failed with error: %d\n", WSAGetLastError());
		//closesocket(udpSocket);
		//WSACleanup();
		//return false;
	}

	int m_bFindWifiShield = false;
	char rcvdbuff[1000] = { 0 };
	memset(rcvdbuff, 0, sizeof(rcvdbuff));
 	int nAdrSz = sizeof(struct sockaddr_in);
	int nRcv = recvfrom(udpSocket, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&groupSock, &nAdrSz);
	if (nRcv > 0) {
		rcvdbuff[nRcv - 1] = '\0';
		TRACE("\n%s\n", rcvdbuff);

		CStringA s(rcvdbuff);
		if (-1 != s.Find(WIFISHIELD_UUIDs)) {
			m_bFindWifiShield = true;
		}
	}


	// Close the socket when finished receiving datagrams
	iResult = closesocket(udpSocket);
	if (iResult == SOCKET_ERROR) {
		TRACE(L"closesocket failed with error %d\n", WSAGetLastError());
	}

	WSACleanup();
	return true;

	//send a M-SEARCH
	//HTTP / 1.1 200 OK
	//SERVER : Linux / 2.6.15.2 UPnP / 1.0 Mediaserver / 1.0
	//		 CACHE - CONTROL : max - age = 1200
	//	 LOCATION : http ://192.168.0.223:5001/description.xml 
	//			ST : urn : schemas - upnp - org : device : MediaServer : 4
	// USN : uuid : 550e8400 - e29b - 11d4 - a716 - 446655440000::urn : schemas - upnp - org : device : MediaServer : 4
	//				   Content - Length : 0
	//			   EXT :
	//NOTIFY * HTTP/1.1 
	// HOST:239.255.255.250:1900 
	// NT:urn:schemas-microsoft-com:nhed:presence:1
	// NTS:ssdp:byebye 
	// LOCATION:* 
	// USN:uuid:00000000-0000-0000-0200-00125A8A0960::urn:schemas-microsoft-
	// com:nhed:presence:1
	//  
	//  
	// NOTIFY * HTTP/1.1 
	// HOST:239.255.255.250:1900 
	// NT:urn:schemas-microsoft-com:nhed:presence:1
	// NTS:ssdp:alive 
	// LOCATION:* 
	// CACHE-CONTROL:max-age=4 
	// AL:<urn:schemas-microsoft-com:nhed:attributes?type=X02&firmwarever=
	// 5766.0&udn=uuid:10000000-0000-0000-0200-00125A8A0960>
	// USN:uuid:00000000-0000-0000-0200-00125A8A0960::urn:schemas-microsoft-
	// com:nhed:presence:1
	// SERVER:dashboard/1.0 UpnP/1.0 xbox/2.0


	////to receive message 
	//struct sockaddr_in si_other;
	//socklen_t slen = sizeof(si_other);
	//char buffer[1024];
	//iResult = recvfrom(udpSocket, buffer, 1024, 0, (struct sockaddr *) &si_other, &slen);
	//if (iResult == SOCKET_ERROR) {
	//	TRACE(L"recvfrom failed with error %d\n", WSAGetLastError());
	//}
	//to response to a specific request (received as above)
	//message = "anaser"
	//sendto(udpSocket, message, message_length, 0, (struct sockaddr*)&si_other, sizeof(si_other));

}


int CMeMulticastxj::reliableMulticastSender()
{
 
	ULONG                      sendif;
 	SOCKADDR_IN       localif, multi;
 	char                             buf[1024];
 	int                                buflen = 1024;

	SOCKET s = socket(AF_INET, SOCK_RDM, IPPROTO_RM);// IPPROTO_PGM);// );

	// Bind to INADDR_ANY
	localif.sin_family = AF_INET;
	localif.sin_port = htons(0);
	localif.sin_addr.s_addr = htonl(INADDR_ANY);
	bind(s, (SOCKADDR *)&localif, sizeof(localif));



	// Set the outgoing interface
	sendif = inet_addr("157.124.22.104");
	setsockopt(s, IPPROTO_RM, RM_SET_SEND_IF, (char *)&sendif, sizeof(sendif));



	// Connect the socket to the multicast destination
	multi.sin_family = AF_INET;
	multi.sin_port = htons(5150);
	multi.sin_addr.s_addr = inet_addr("234.5.6.7");
	connect(s, (SOCKADDR *)&multi, sizeof(multi));

	// Send the data
	send(s, buf, buflen, 0);


	//receive data;
	recv(s, buf, buflen, 0);

	// Close up the session

	closesocket(s);
	return 0;
}


int CMeMulticastxj::reliableMulticastReceiver()
{
	SOCKET             s, ns;
	SOCKADDR_IN        multi, safrom;
	ULONG              localif;
	char               buf[1024];
	int                buflen = 1024, fromlen, rc;

	s = socket(AF_INET, SOCK_RDM, IPPROTO_RM);

	multi.sin_family = AF_INET;
	multi.sin_port = htons(5150);
	multi.sin_addr.s_addr = inet_addr("234.5.6.7");
	bind(s, (SOCKADDR *)&multi, sizeof(multi));

	listen(s, 10);

	localif = inet_addr("157.124.22.104");
	setsockopt(s, IPPROTO_RM, RM_ADD_RECEIVE_IF, (char *)&localif, sizeof(localif));

	fromlen = sizeof(safrom);
	ns = accept(s, (SOCKADDR *)&safrom, &fromlen);

	closesocket(s);  // Don't need to listen anymore
	// start receiving data . . .

	while (1) {
		rc = recv(ns, buf, buflen, 0);
		if (rc == SOCKET_ERROR) {
			if (WSAGetLastError() == WSAEDISCON)
				break;
			else {
				// An unexpected error
			}
		}
	}

	closesocket(ns);

	return true;
}
