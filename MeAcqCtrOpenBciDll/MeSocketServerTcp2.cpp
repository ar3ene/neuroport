#include "stdafx.h"
#include "MeSocketServerTcp2.h"


CMeSocketServerTcp2::CMeSocketServerTcp2()
{
	ZeroMemory(m_cIpHostServ80, strlen(m_cIpHostServ80));
	m_nPortHostServ = 0;
	m_sockBind2Serv4Listen = INVALID_SOCKET;
	m_sockHostServAcceptDevcClient = INVALID_SOCKET;
	m_bDevcClient2HostServ = false;

	ZeroMemory(&m_adrInfo4SetHint, sizeof(m_adrInfo4SetHint));
	m_adrInfo4SetHint.ai_flags = AI_PASSIVE;
	m_adrInfo4SetHint.ai_family = AF_INET;
	m_adrInfo4SetHint.ai_socktype = SOCK_STREAM;
	m_adrInfo4SetHint.ai_protocol = IPPROTO_TCP;

}


CMeSocketServerTcp2::~CMeSocketServerTcp2()
{
	acq6closeClean();

}


int CMeSocketServerTcp2::acq1BindListenAccept(int nProtocol)
{
	acq6closeClean();

	// Initialize Winsock
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed with error: %d\n", iResult);
		return 1;
	}

	// Resolve the server address and port
	ZeroMemory(&m_adrInfo4SetHint, sizeof(m_adrInfo4SetHint));
	m_adrInfo4SetHint.ai_flags = AI_PASSIVE;
	m_adrInfo4SetHint.ai_family = AF_INET;
	if (IPPROTO_TCP == nProtocol) {
		m_adrInfo4SetHint.ai_socktype = SOCK_STREAM;
		m_adrInfo4SetHint.ai_protocol = IPPROTO_TCP;
	} else {
		m_adrInfo4SetHint.ai_socktype = SOCK_DGRAM;
		m_adrInfo4SetHint.ai_protocol = IPPROTO_UDP;
	}

	struct addrinfo *result = NULL, *ptr = NULL;// m_adrInfo4SetHint;
	iResult = getaddrinfo(NULL, DEFAULT_SERVER_PORT, &m_adrInfo4SetHint, &result);
	if (iResult != 0) {
		TRACE("getaddrinfo failed with error: %d\n", iResult);
		WSACleanup();
		return 1;
	}

	// Create a SOCKET for connecting to server,Attempt to connect to an address until one succeeds
	BOOL bBind = false;
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {//add by jing, originally just one
		m_sockBind2Serv4Listen = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
		if (m_sockBind2Serv4Listen == INVALID_SOCKET) {
			TRACE("socket failed with error: %ld\n", WSAGetLastError());
			continue;
			//freeaddrinfo(result);
			//WSACleanup();
			//return 1;
		}

		// Setup the TCP listening socket
		iResult = bind(m_sockBind2Serv4Listen, ptr->ai_addr, (int)ptr->ai_addrlen);
		if (iResult == SOCKET_ERROR) {
			TRACE("bind failed with error: %d\n", WSAGetLastError());
			continue;
			//freeaddrinfo(result);

		}

		//reach here is successful!
		ASSERT(AF_INET == ptr->ai_family);
		if ((AF_INET == ptr->ai_family) && (ptr->ai_addr)) {
			setsockaddr2Server(*ptr->ai_addr);
		}

		bBind = true;
		break;
	}

	freeaddrinfo(result);
	if (!bBind) {
		acq6closeClean();
		return false;
	}

	// ensure that library will not hang in blocking recv/send call
	//DWORD value = 1;
	//DWORD buf_size = 65536 * 4;
	m_nTcpNodelay = true;
	iResult = setsockopt(m_sockBind2Serv4Listen, IPPROTO_TCP, TCP_NODELAY, (char *)&m_nTcpNodelay, sizeof(m_nTcpNodelay));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"setsockopt for TCP_NODELAY failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"TCP_NODELAY Value: %ld\n", m_nTcpNodelay);
	}

	//DWORD timeout = 3000;
	ASSERT(m_nSockTimeOut > 0);
	iResult = setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_RCVTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"getsockopt for SO_RCVTIMEO failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"SO_RCVTIMEO Value: %ld\n", m_nSockTimeOut);
	}
	iResult = setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_SNDTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"getsockopt for SO_SNDTIMEO failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"SO_SNDTIMEO Value: %ld\n", m_nSockTimeOut);
	}

	ASSERT(m_nRecvBufSz > 0);
	iResult = setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_RCVBUF, (char *)&m_nRecvBufSz, sizeof(m_nRecvBufSz));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"getsockopt for SO_RCVBUF failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"SO_RCVBUF Value: %ld\n", m_nTcpNodelay);
	}
	// set linger timeout to 1s to handle time_wait state gracefully
	setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_LINGER, (const char *)&m_linger, sizeof(m_linger));
	if (iResult == SOCKET_ERROR) {
		TRACE(L"getsockopt for SO_LINGER failed with error: %u\n", WSAGetLastError());
	} else {
		TRACE(L"SO_LINGER Value: %ld\n", m_nTcpNodelay);
	}



	//ASSERT((m_nListenbacklog >= 1) && (m_nListenbacklog <= SOMAXCONN));
	if (m_nListenbacklog < 1) m_nListenbacklog = 1;
	if (m_nListenbacklog > SOMAXCONN) m_nListenbacklog = SOMAXCONN;
	iResult = listen(m_sockBind2Serv4Listen, m_nListenbacklog);// SOMAXCONN);
	if (iResult == SOCKET_ERROR) {
		TRACE("listen failed with error: %d\n", WSAGetLastError());
		acq6closeClean();
		return false;
	}

	// Accept a client socket
	int len = sizeof(m_adrDevcClient);
	m_sockHostServAcceptDevcClient = accept(m_sockBind2Serv4Listen, (struct sockaddr *)&m_adrDevcClient, &len);// NULL, NULL);
	if (m_sockHostServAcceptDevcClient == INVALID_SOCKET) {
		TRACE("accept failed with error: %d\n", WSAGetLastError());
		acq6closeClean();
		return false;
	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 3000;
	DWORD value = 1;
	DWORD buf_size = 65536 * 4;
	int nRes = setsockopt(m_sockHostServAcceptDevcClient, IPPROTO_TCP, TCP_NODELAY, (const char *)&value, sizeof(value));  checkSetSockOptCode(nRes, _T("TCP_NODELAY"));

	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_KEEPALIVE, (const char *)&value, sizeof(value));	checkSetSockOptCode(nRes, _T("SO_KEEPALIVE"));
	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));  checkSetSockOptCode(nRes, _T("SO_RCVTIMEO"));
	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof(timeout));  checkSetSockOptCode(nRes, _T("SO_SNDTIMEO"));
	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_RCVBUF, (const char *)&buf_size, sizeof(buf_size));	checkSetSockOptCode(nRes, _T("SO_RCVBUF"));

	m_bDevcClient2HostServ = true;
 
	// No longer need server socket
	closesocket(m_sockBind2Serv4Listen);
	m_sockBind2Serv4Listen = INVALID_SOCKET;

	return true;

}


int CMeSocketServerTcp2::acq2Recv(char* pData, int nSz)//, BOOL bReadAll)
{
	ASSERT(pData);
	ASSERT(nSz > 0);

	if ((NULL == pData) || (nSz <= 0)) return false;
	if (INVALID_SOCKET == m_sockHostServAcceptDevcClient) {
		return -1;
	}

	// Receive until the peer shuts down the connection
	int iResult = recv(m_sockHostServAcceptDevcClient, pData, nSz, 0);
	if (iResult > 0) {
		TRACE("Bytes received: %d\n", iResult);
		return iResult;
	} else if (iResult == 0) {
		TRACE("Connection closing...\n");
		return 0;
	} else if (SOCKET_ERROR == iResult) {
		TRACE("recv failed with error: %d\n", WSAGetLastError());
		//closesocket(ClientSocket);
		//WSACleanup();
		return -1;
	} else {
		TRACE("recv unknown error: %d\n", WSAGetLastError());
	}
	return -1;

}


int CMeSocketServerTcp2::acq3Send(char* pData, int nSz)
{
	ASSERT(pData);
	ASSERT(nSz > 0);

	if ((NULL == pData) || (nSz <= 0)) return false;
	if (INVALID_SOCKET == m_sockHostServAcceptDevcClient) {
		return false;
	}

	// Echo the buffer back to the sender
	int iSendResult = send(m_sockHostServAcceptDevcClient, pData, nSz, 0);
	if (iSendResult == SOCKET_ERROR) {
		TRACE("send failed with error: %d\n", WSAGetLastError());
		//closesocket(ClientSocket);
		//WSACleanup();
		return -1;
	} else if (iSendResult <= 0) {
		TRACE("send failed with error: %d\n", WSAGetLastError());
		return false;
	}

	TRACE("Bytes sent: %d\n", iSendResult);

	return iSendResult;
}
//
//
//int CMeSocketServerTcp2::acq4ShutdownSend()
//{
//	if (INVALID_SOCKET == m_sockHostServAcceptDevcClient) {
//		return false;
//	}
//	// shutdown the connection since we're done
//	int iResult = shutdown(m_sockHostServAcceptDevcClient, SD_SEND);
//	if (iResult == SOCKET_ERROR) {
//		TRACE("shutdown failed with error: %d\n", WSAGetLastError());
//		return false;
//	}
//
//	return true;
//}
//
//
//int CMeSocketServerTcp2::acq5ShutdownRecv()
//{
//	if (INVALID_SOCKET == m_sockHostServAcceptDevcClient) {
//		return false;
//	}
//	// shutdown the connection since we're done
//	int iResult = shutdown(m_sockHostServAcceptDevcClient, SD_RECEIVE);
//	if (iResult == SOCKET_ERROR) {
//		TRACE("shutdown failed with error: %d\n", WSAGetLastError());
//		return false;
//	}
//
//	return true;
//}


int CMeSocketServerTcp2::acq6closeClean()
{
	// cleanup
	if (INVALID_SOCKET != m_sockHostServAcceptDevcClient) {
		closesocket(m_sockHostServAcceptDevcClient);
		m_sockHostServAcceptDevcClient = INVALID_SOCKET;
	}
	if (INVALID_SOCKET != m_sockBind2Serv4Listen) {
		closesocket(m_sockBind2Serv4Listen);
		m_sockBind2Serv4Listen = INVALID_SOCKET;
	}
	WSACleanup();

	return true;
}

