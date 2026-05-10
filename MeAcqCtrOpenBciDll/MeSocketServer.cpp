#include "stdafx.h"
#include "MeSocketServer.h"


CMeSocketServer::CMeSocketServer()
	: m_nListenbacklog(1)
{
	m_sockBind2Serv4Listen = INVALID_SOCKET;
	m_sockHostServAcceptDevcClient = INVALID_SOCKET;
	m_nListenbacklog = 1;
}


CMeSocketServer::~CMeSocketServer()
{
}

int CMeSocketServer::setsockaddr2Server(sockaddr& sockAdrs)
{
	//ASSERT(AF_INET == ptr->ai_family);
	m_adrHostServ = *((struct sockaddr_in *)&sockAdrs);
	char s[INET_ADDRSTRLEN] = { 0 };
	inet_ntop(AF_INET, &(m_adrHostServ.sin_addr), s, INET_ADDRSTRLEN);
	m_nPortHostServ = htons(m_adrHostServ.sin_port);
	strcpy_s(m_cIpHostServ80, _countof(m_cIpHostServ80),  s);
  	TRACE("IP address: %s port:%d\n", s, m_nPortHostServ);

  	return true;

	//char clienthost[NI_MAXHOST];  //The clienthost will hold the IP address.
	//char clientservice[NI_MAXSERV];	//port address;
	//int theErrorCode = getnameinfo(&sockAdrs, sizeof(sockAdrs), clienthost, sizeof(clienthost), clientservice, sizeof(clientservice), NI_NUMERICHOST | NI_NUMERICSERV);

	//if (theErrorCode != 0) {
	//	TRACE("getnameinfo failed with error # %ld\n", WSAGetLastError());
	//} else {
	//	//Print the info.
	//	TRACE("The ip address is = %s ", clienthost);
	//	TRACE("The clientservice = %s", clientservice);
	//}

}


int CMeSocketServer::setupSockAcceptClient()
{
	if (INVALID_SOCKET == m_sockHostServAcceptDevcClient) {
		return false;
	}
	// ensure that library will not hang in blocking recv/send call
 
	m_nTcpNodelay = true;
	int iResult = setsockopt(m_sockHostServAcceptDevcClient, IPPROTO_TCP, TCP_NODELAY, (char *)&m_nTcpNodelay, sizeof(m_nTcpNodelay));
	if (iResult == SOCKET_ERROR) {
		wprintf(L"getsockopt for TCP_NODELAY failed with error: %u\n", WSAGetLastError());
	} else {
		wprintf(L"TCP_NODELAY Value: %ld\n", m_nTcpNodelay);
	}

	//DWORD timeout = 3000;
	ASSERT(m_nSockTimeOut > 0);
	iResult = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_RCVTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	if (iResult == SOCKET_ERROR) {
		wprintf(L"getsockopt for SO_RCVTIMEO failed with error: %u\n", WSAGetLastError());
	} else {
		wprintf(L"SO_RCVTIMEO Value: %ld\n", m_nSockTimeOut);
	}
	iResult = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_SNDTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	if (iResult == SOCKET_ERROR) {
		wprintf(L"getsockopt for SO_SNDTIMEO failed with error: %u\n", WSAGetLastError());
	} else {
		wprintf(L"SO_SNDTIMEO Value: %ld\n", m_nSockTimeOut);
	}

	ASSERT(m_nRecvBufSz > 0);
	iResult = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_RCVBUF, (char *)&m_nRecvBufSz, sizeof(m_nRecvBufSz));
	if (iResult == SOCKET_ERROR) {
		wprintf(L"getsockopt for SO_RCVBUF failed with error: %u\n", WSAGetLastError());
	} else {
		wprintf(L"SO_RCVBUF Value: %ld\n", m_nTcpNodelay);
	}
	// set linger timeout to 1s to handle time_wait state gracefully
	setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_LINGER, (const char *)&m_linger, sizeof(m_linger));
	if (iResult == SOCKET_ERROR) {
		wprintf(L"getsockopt for SO_LINGER failed with error: %u\n", WSAGetLastError());
	} else {
		wprintf(L"SO_LINGER Value: %ld %d \n", m_linger.l_onoff, m_linger.l_linger);

	}


	return true;
}

int CMeSocketServer::shutDownSend()
{
	// shutdown the connection since no more data will be sent
	int nErro = 0;
	if (INVALID_SOCKET != m_sockBind2Serv4Listen) {
		int iResult = shutdown(m_sockBind2Serv4Listen, SD_SEND);
		if (iResult == SOCKET_ERROR) {
			TRACE("shutdown SockServer send failed with error: %d\n", WSAGetLastError());
			nErro += 1;// return false;
			//closesocket(ConnectSocket);
			//WSACleanup();
		}
	}
	if (INVALID_SOCKET != m_sockHostServAcceptDevcClient) {
		int iResult = shutdown(m_sockHostServAcceptDevcClient, SD_SEND);
		if (iResult == SOCKET_ERROR) {
			TRACE("shutdown SockServer send failed with error: %d\n", WSAGetLastError());
			nErro += 1;
			//closesocket(ConnectSocket);
			//WSACleanup();
			//return false;
		}
	}
	if (nErro <= 0) return true;

	return false;
}

int CMeSocketServer::shutDownRecv()
{
	// shutdown the connection since no more data will be sent
	int nErro = 0;
	if (INVALID_SOCKET != m_sockBind2Serv4Listen) {
		int iResult = shutdown(m_sockBind2Serv4Listen, SD_RECEIVE);
		if (iResult == SOCKET_ERROR) {
			TRACE("shutdown SockServer recive failed with error: %d\n", WSAGetLastError());
			nErro += 1;// return false;
			//closesocket(ConnectSocket);
			//WSACleanup();
		}
	}
	if (INVALID_SOCKET != m_sockHostServAcceptDevcClient) {
		int iResult = shutdown(m_sockHostServAcceptDevcClient, SD_RECEIVE);
		if (iResult == SOCKET_ERROR) {
			TRACE("shutdown SockServer receive failed with error: %d\n", WSAGetLastError());
			nErro += 1;
			//closesocket(ConnectSocket);
			//WSACleanup();
			//return false;
		}
	}
	if (nErro <= 0) return true;

	return false;
}


int CMeSocketServer::isReady4Stream()
{
	if (INVALID_SOCKET == m_sockHostServAcceptDevcClient) return false;
	if (!m_bDevcClient2HostServ) return false;

	return true;
}
