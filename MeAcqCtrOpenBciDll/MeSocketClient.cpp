#include "stdafx.h"
#include "MeSocketClient.h"


CMeSocketClient::CMeSocketClient()
{
	memset(m_cIpDevc32, 0, sizeof(m_cIpDevc32));
	m_nPortDevc = 0;
	m_sockHostClient2Devc = INVALID_SOCKET;
	memset(&m_adrHost, 0, sizeof(m_adrHost));
}


CMeSocketClient::~CMeSocketClient()
{
}

int CMeSocketClient::get_local_ip_addr(char *connect_ip, int port, char *local_ip)
{
	WSADATA wsadata;
	int return_value = SOCKET_STATUS_OK;
	struct sockaddr_in serv;
	struct sockaddr_in sockAdrsLocal;
	char buffer[80];
	SOCKET sock = INVALID_SOCKET;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return_value = WSA_STARTUP_ERROR;
	}

	if (return_value ==  SOCKET_STATUS_OK) {
		sock = socket(AF_INET, SOCK_DGRAM, 0);
		if (sock == INVALID_SOCKET) {
			return_value =  CREATE_SOCKET_ERROR;
		}
	}

	if (return_value == SOCKET_STATUS_OK) {
		memset(&serv, 0, sizeof(serv));
		serv.sin_family = AF_INET;
		if (inet_pton(AF_INET, connect_ip, &serv.sin_addr) == 0) {
			return_value = PTON_ERROR;
		}
		serv.sin_port = htons(port);
	}

	if (return_value == SOCKET_STATUS_OK) {
		if (::connect(sock, (const struct sockaddr *)&serv, sizeof(serv)) == SOCKET_ERROR) {
			return_value = CONNECT_ERROR;
		}
	}

	if (return_value == SOCKET_STATUS_OK) {
		int name_len = sizeof(sockAdrsLocal);
		int err = getsockname(sock, (struct sockaddr *)&sockAdrsLocal, &name_len);
		if (err != 0) {
			return_value = CONNECT_ERROR;
		}
	}

	if (return_value == SOCKET_STATUS_OK) {
		const char *p = inet_ntop(AF_INET, &sockAdrsLocal.sin_addr, buffer, 80);
		if (p != NULL) {
			strcpy(local_ip, buffer);
		} else {
			return_value = PTON_ERROR;
		}
	}

	closesocket(sock);
	WSACleanup();
	return return_value;
	/*
	WSADATA wsadata;
	SOCKET sock = INVALID_SOCKET;
	struct sockaddr_in serv;
	int return_value = SOCKET_STATUS_OK;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
	return_value = WSA_STARTUP_ERROR;
	}

	if (return_value != SOCKET_STATUS_OK) {
	WSACleanup();
	return int(SocketClientUDPReturnCodes::WSA_STARTUP_ERROR);
	}
	sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock == INVALID_SOCKET) {
	return_value = CREATE_SOCKET_ERROR;
	}

	if (return_value != SOCKET_STATUS_OK) return CREATE_SOCKET_ERROR;
	memset(&serv, 0, sizeof(serv));
	serv.sin_family = AF_INET;
	if (inet_pton(AF_INET, connect_ip, &serv.sin_addr) == 0) {
	return_value = PTON_ERROR;
	}
	serv.sin_port = htons(port);

	if (return_value != SOCKET_STATUS_OK) return PTON_ERROR;
	if (::connect(sock, (const struct sockaddr *)&serv, sizeof(serv)) == SOCKET_ERROR) {
	return_value = CONNECT_ERROR;
	}


	if (return_value != SOCKET_STATUS_OK) return CONNECT_ERROR;
	char buffer[80];
	struct sockaddr_in name;
	int name_len = sizeof(name);
	int err = getsockname(sock, (struct sockaddr *)&name, &name_len);
	if (err != 0) {
	return_value = CONNECT_ERROR;
	}


	if (return_value != SOCKET_STATUS_OK)  return  CONNECT_ERROR;
	const char *p = inet_ntop(AF_INET, &name.sin_addr, buffer, 80);
	if (p != NULL) {
	strcpy(local_ip, buffer);
	} else {
	return_value = PTON_ERROR;
	}

	closesocket(sock);
	WSACleanup();
	return return_value;

	ErrorEnd:
	closesocket(sock);
	WSACleanup();

	return return_value;
	*/
}

sockaddr_in* CMeSocketClient::getIpAdrsLocal(char *connect_ip, int port)
{
	WSADATA wsadata;
	int return_value = SOCKET_STATUS_OK;
	struct sockaddr_in serv;
	char buffer[80];
	SOCKET sock = INVALID_SOCKET;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return_value = WSA_STARTUP_ERROR;
	}

	if (return_value == SOCKET_STATUS_OK) {
		sock = socket(AF_INET, SOCK_DGRAM, 0);
		if (sock == INVALID_SOCKET) {
			return_value = CREATE_SOCKET_ERROR;
		}
	}

	if (return_value == SOCKET_STATUS_OK) {
		memset(&serv, 0, sizeof(serv));
		serv.sin_family = AF_INET;
		if (inet_pton(AF_INET, connect_ip, &serv.sin_addr) == 0) {
			return_value = PTON_ERROR;
		}
		serv.sin_port = htons(port);
	}

	if (return_value == SOCKET_STATUS_OK) {
		if (::connect(sock, (const struct sockaddr *)&serv, sizeof(serv)) == SOCKET_ERROR) {
			return_value = CONNECT_ERROR;
		}
	}

	struct sockaddr_in* pSockAdrsLocal = NULL;
	if (return_value == SOCKET_STATUS_OK) {
		pSockAdrsLocal = new sockaddr_in(); ASSERT(pSockAdrsLocal);
		int name_len = sizeof(*pSockAdrsLocal);	 //retrieves the local name for a socket
		int err = getsockname(sock, (struct sockaddr *) pSockAdrsLocal, &name_len);
		if (err != 0) {
			return_value = CONNECT_ERROR;
		}
	}


	closesocket(sock);
	WSACleanup();
	if (return_value != (int)SOCKET_STATUS_OK) {
		delete pSockAdrsLocal;
		pSockAdrsLocal = NULL;
	}
	return pSockAdrsLocal;

}

sockaddr_in* CMeSocketClient::getIpAdrsLocal(sockaddr_in& sockAdrsRemote)
{

	SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock == INVALID_SOCKET) {
		NULL;
	}

	if (::connect(sock, (const struct sockaddr *)&sockAdrsRemote, sizeof(sockAdrsRemote)) == SOCKET_ERROR) {
		return NULL;
	}

	struct sockaddr_in* pSockAdrsLocal = new sockaddr_in(); ASSERT(pSockAdrsLocal);
	int name_len = sizeof(*pSockAdrsLocal);	 //retrieves the local name for a socket
	int err = getsockname(sock, (struct sockaddr *) pSockAdrsLocal, &name_len);
	if (err != 0) {
		delete pSockAdrsLocal;
		return NULL;
	}

	return pSockAdrsLocal;
}



int CMeSocketClient::adrs2IpStrPort(sockaddr_in& adrs, char*& pcIp, int& nPort)
{
	pcIp = inet_ntoa(adrs.sin_addr);
	nPort = ntohs(adrs.sin_port);

	return true;
}

int CMeSocketClient::setPort2Adrs(PSOCKADDR pAds, USHORT port)
{
	if (AF_INET6 == pAds->sa_family) {
		((SOCKADDR_IN6*)pAds)->sin6_port = port;
	} else {
		((SOCKADDR_IN*)pAds)->sin_port = port;
	}

	return true;
}

int CMeSocketClient::shutdownSend()
{
	// shutdown the connection for sending since no more data will be sent
	// the client can still use the ConnectSocket for receiving data
	if (INVALID_SOCKET != m_sockHostClient2Devc) {
		int iResult = shutdown(m_sockHostClient2Devc, SD_SEND);
		if (iResult == SOCKET_ERROR) {
			printf("shutdown socket client send failed with error: %d\n", WSAGetLastError());
			//closesocket(m_sockHostClient2Devc);
			//WSACleanup();
			return false;
		}
	}
 
	return true;
	/*

// shutdown the send half of the connection since no more data will be sent
iResult = shutdown(ConnectSocket, SD_SEND);
if (iResult == SOCKET_ERROR) {
    printf("shutdown failed: %d\n", WSAGetLastError());
    closesocket(ConnectSocket);
    WSACleanup();
    return 1;
}
// cleanup
closesocket(ConnectSocket);
WSACleanup();

	*/
}


int CMeSocketClient::isReady4Stream()
{
	if (INVALID_SOCKET == m_sockHostClient2Devc) return false;

	return true;
}
