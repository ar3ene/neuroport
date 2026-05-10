#include "stdafx.h"
#include "MeSsdpServerxj.h"
#include <stdio.h>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <mstcpip.h>
#include <MSWSock.h>
#include <iphlpapi.h>
#include <stdio.h>
#include <strsafe.h>


// Need to link with Ws2_32.lib, Mswsock.lib, and Advapi32.lib
#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")

#define CLOSESOCK(s) \
        if(INVALID_SOCKET != s) {closesocket(s); s = INVALID_SOCKET;}

#define ERR(e) \
		        { \
        TRACE("%s:%s failed: %d [%s@%ld]\n",__FUNCTION__,e,WSAGetLastError(),__FILE__,__LINE__); \
		        }


// Constants

#define WS_VER 0x0202

#define CONNECT_TIMEOUT_VAL 30000

#define TST_MSG "Hello\0"

CMeSsdpServerxj::CMeSsdpServerxj()
{
}


CMeSsdpServerxj::~CMeSsdpServerxj()
{
}


int CMeSsdpServerxj::connectbyName()
{
	WSADATA                 wsd;
	INT                     nStartup = 0,  err = 0, nAddrSize = 0, rc = 0;
	SOCKET                  listenSock = INVALID_SOCKET, clientSock = INVALID_SOCKET,	 acceptSock = INVALID_SOCKET;
	SOCKADDR_STORAGE        listenAddr = { 0 }, localAddr = { 0 },  remoteAddr = { 0 };
	USHORT                  uport = 0;
	CHAR                    szPort[MAX_PATH] = { 0 }, hostname[MAX_PATH] = { 0 }, buf[MAX_PATH] = { 0 };
	DWORD                   dwLocalAddrLen = sizeof localAddr, dwRemoteAddrLen = sizeof remoteAddr;
	TIMEVAL                 timeval = { CONNECT_TIMEOUT_VAL, 0 };
	//LPFN_WSACONNECTBYNAME   WSAConnectByName = GetWSAConnectByNameFunctionPointer();

	__try {
		err = WSAStartup(WS_VER, &wsd);	//MAKEWORD(2,2)
		if (err) {
			WSASetLastError(err);
			ERR("WSAStartup");
			__leave;
		} else
			nStartup++;

		//Setup listener
		if (INVALID_SOCKET == (listenSock = socket(AF_INET, SOCK_STREAM,  0	 ))) {
			ERR("socket");
			__leave;
		}

		listenAddr.ss_family = (ADDRESS_FAMILY)AF_INET;
 		INETADDR_SETANY((SOCKADDR*)&listenAddr);
 		if (SOCKET_ERROR == bind(listenSock, (SOCKADDR*)&listenAddr,	 sizeof listenAddr )) {
			ERR("bind");
			__leave;
		}

 		//get listening socket name and  port
		nAddrSize = sizeof listenAddr;
 		if (SOCKET_ERROR == getsockname(listenSock, (SOCKADDR*)&listenAddr, &nAddrSize )) {
			ERR("getsockname");
			__leave;
		}
		uport = htons((USHORT)INETADDR_PORT((SOCKADDR*)&listenAddr));
		//convert uport to string for WSAConnectByName
		StringCbPrintfA(szPort, sizeof szPort, "%u", uport);
 		TRACE("Listening on port %s\n", szPort);


		if (SOCKET_ERROR == listen(listenSock, 1 )) {
			ERR("listen");
			__leave;
		}

		//client WSAConnectByName
 		if (INVALID_SOCKET == (clientSock = socket(AF_INET, SOCK_STREAM, 0 ))) {
			ERR("socket");
			__leave;
		}

		if (SOCKET_ERROR == gethostname(hostname, sizeof hostname)) {//host name for the local computer
			ERR("gethostname");
			__leave;
		}

		if (!WSAConnectByNameA(clientSock,  hostname, szPort,
			&dwLocalAddrLen,
			(SOCKADDR*)&localAddr,
			&dwRemoteAddrLen,
			(SOCKADDR*)&remoteAddr,
			&timeval, NULL )) {
			ERR("WSAConnectByName");
			__leave;
		}

		//send some data
		if (SOCKET_ERROR == (rc = send(clientSock, TST_MSG, lstrlenA(TST_MSG), 0 ))) {
			ERR("send");
			__leave;
		}

		TRACE("Sent %d bytes to listener after WSAConnectByName.\n", rc);

		TRACE("Addresses returned after WSAConnectByName:\n");
		TRACE("Local address: ");
		printSockaddr((SOCKADDR*)&localAddr, sizeof localAddr);

		TRACE("Remote address: ");
		printSockaddr((SOCKADDR*)&remoteAddr, sizeof remoteAddr);
		TRACE("\n");

		//accept connection
		if (INVALID_SOCKET == (acceptSock = accept(listenSock, NULL, NULL ))) {
			ERR("accept");
			__leave;
		}

		//recv client data
		if (SOCKET_ERROR == (rc = recv(acceptSock,  buf,	 sizeof buf,  0 ))) {
			ERR("recv");
			__leave;
		}
		TRACE("Received %d bytes after accept.\n", rc);

	} __finally {
		CLOSESOCK(listenSock);
		CLOSESOCK(clientSock);
		CLOSESOCK(acceptSock);
		if (nStartup) WSACleanup();
	}

	return 0;
}


int CMeSsdpServerxj::printSockaddr(PSOCKADDR pSockaddr, DWORD dwSiz)
{
	CHAR szString[MAX_PATH] = { 0 };
	DWORD dwStringSize = sizeof szString;

	if (SOCKET_ERROR == WSAAddressToStringA(pSockaddr, dwSiz, NULL, szString, &dwStringSize)) {
		ERR("WSAAddressToString");
		return false;
	}

	TRACE("%s\n", szString);

	return true;
}


int CMeSsdpServerxj::load_mswsock()
{
	struct mswsock_s
	{
		LPFN_CONNECTEX ConnectEx;
	} mswsock;

	SOCKET sock;
	DWORD dwBytes;
	int rc;

	/* Dummy socket needed for WSAIoctl */
	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == INVALID_SOCKET)
		return FALSE;

	{
		GUID guid = WSAID_CONNECTEX;
		rc = WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
					  &guid, sizeof(guid),
					  &mswsock.ConnectEx, sizeof(mswsock.ConnectEx),
					  &dwBytes, NULL, NULL);
		if (rc != 0)
			return FALSE;
	}

	rc = closesocket(sock);
	if (rc != 0)
		return FALSE;

	return TRUE;
}


int CMeSsdpServerxj::connect()
{
	int rc;
	BOOL ok;
	WSADATA wsaData;
	SOCKET sock;
	LPFN_CONNECTEX ConnectEx=NULL;

	rc = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (rc != 0) {
		printf("WSAStartup failed: %d\n", rc);
		return 1;
	}
	if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2) {
		printf("Your computer is from the wrong millenium.\n");
		WSACleanup();
		return 1;
	}

	//if (!load_mswsock()) {
	//	printf("Error loading mswsock functions: %d\n", WSAGetLastError());
	//	return 1;
	//}
			{
				SOCKET sockDummy = socket(AF_INET, SOCK_STREAM, 0);
				if (sockDummy == INVALID_SOCKET)
					return FALSE;
				DWORD 	dwBytes = 0;
				GUID guid = WSAID_CONNECTEX;
				rc = WSAIoctl(sockDummy, SIO_GET_EXTENSION_FUNCTION_POINTER,
							  &guid, sizeof(guid),
							  &ConnectEx, sizeof(ConnectEx),
							  &dwBytes, NULL, NULL);
				if (rc != 0)
					return FALSE;
				closesocket(sockDummy);
			}

	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == INVALID_SOCKET) {
		printf("socket: %d\n", WSAGetLastError());
		return 1;
	}

	/* ConnectEx requires the socket to be initially bound. */
	{
		struct sockaddr_in addr;
		ZeroMemory(&addr, sizeof(addr));
		addr.sin_family = AF_INET;
		addr.sin_addr.s_addr = INADDR_ANY;
		addr.sin_port = 0;
		rc = bind(sock, (SOCKADDR*)&addr, sizeof(addr));
		if (rc != 0) {
			printf("bind failed: %d\n", WSAGetLastError());
			return 1;
		}
	}





	/* Issue ConnectEx and wait for the operation to complete. */
	{
		OVERLAPPED ol;
		ZeroMemory(&ol, sizeof(ol));

		sockaddr_in addr;
		ZeroMemory(&addr, sizeof(addr));
		addr.sin_family = AF_INET;
		addr.sin_addr.s_addr = inet_addr("173.194.37.36"); // google.com
		addr.sin_port = htons(80);
		ok = ConnectEx(sock, (SOCKADDR*)&addr, sizeof(addr), NULL, 0, NULL, &ol);
		if (ok) {
			printf("ConnectEx succeeded immediately\n");
		} else if (WSAGetLastError() == ERROR_IO_PENDING) {
			printf("ConnectEx pending\n");

			DWORD numBytes;
			ok = GetOverlappedResult((HANDLE)sock, &ol, &numBytes, TRUE);
			if (ok)
				printf("ConnectEx succeeded\n");
			else
				printf("ConnectEx failed: %d\n", WSAGetLastError());
		} else {
			printf("ConnectEx failed: %d\n", WSAGetLastError());
			return 1;
		}
	}

	/* Make the socket more well-behaved. */
	rc = setsockopt(sock, SOL_SOCKET, SO_UPDATE_CONNECT_CONTEXT, NULL, 0);
	if (rc != 0) {
		printf("SO_UPDATE_CONNECT_CONTEXT failed: %d\n", WSAGetLastError());
		return 1;
	}

	/* This will fail if SO_UPDATE_CONNECT_CONTEXT was not performed. */
	rc = shutdown(sock, SD_BOTH);
	if (rc != 0) {
		printf("shutdown failed: %d\n", WSAGetLastError());
		return 1;
	}

	printf("Done\n");
	return 0;
}
