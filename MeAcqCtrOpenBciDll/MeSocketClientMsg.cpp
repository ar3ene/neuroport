#include "stdafx.h"
#include "MeSocketClientMsg.h"
#ifdef _IA64_
#pragma warning (disable: 4311)
#pragma warning (disable: 4312)
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif


#include <winsock2.h>
#include <ws2ipdef.h>
#include <ws2tcpip.h>
#include <mstcpip.h>
#include <mswsock.h>
#include <stdio.h>
#include <stdlib.h>
// Constants
#define MALLOC(x) \
        HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,x)

#define FREE(p) \
        if(NULL != p) {HeapFree(GetProcessHeap(),0,p); p = NULL;}

#define MSIZE(p) \
        HeapSize(GetProcessHeap(),0,p)
#define CLOSESOCK(s) \
        if(INVALID_SOCKET != s) {closesocket(s); s = INVALID_SOCKET;}

#define CLOSESOCKEVENT(h) \
        if(WSA_INVALID_EVENT != h) {WSACloseEvent(h); h = WSA_INVALID_EVENT;}

#define TRACEERR(e) \
										        { \
        TRACE("%s:%s failed: %d [%s@%ld]\n",__FUNCTION__,e,WSAGetLastError(),__FILE__,__LINE__); \
										        }

#define WS_VER 0x0202
#define DEFAULT_PORT 12345
#define DEFAULT_WAIT 5000
#define CONNECT_TIMEOUT_VAL 30000
#define DATA_SIZE 100
//#define TST_MSG "Hello\0"
#define IN6_ADDR_STRING_LEN 65
#define GETWIFISHIELD_HTTP1a "GET / HTTP/1.1\r\n\r\n"

CMeSocketClientMsg::CMeSocketClientMsg()
{
}


CMeSocketClientMsg::~CMeSocketClientMsg()
{
}

int CMeSocketClientMsg::InitOverlap(LPWSAOVERLAPPED pOver)
{
	CLOSESOCKEVENT(pOver->hEvent);

	ZeroMemory(pOver, sizeof(WSAOVERLAPPED));

	if (WSA_INVALID_EVENT == (pOver->hEvent = WSACreateEvent())) {
		TRACE("WSACreateEvent");
	}

	return true;
}


int CMeSocketClientMsg::sockaddrToString(PSOCKADDR pSockaddr, DWORD dwSize, LPSTR szString, DWORD dwStringSize)
{
	if (SOCKET_ERROR == WSAAddressToStringA(pSockaddr, dwSize, NULL, szString, &dwStringSize)) {
		TRACEERR("WSAAddressToString");
		return FALSE;
	}
	return TRUE;
}


int CMeSocketClientMsg::wsaSendMsg()
{
	WSADATA             wsd = { 0 };
	INT                 nErr = 0, nStartup = 0, nRet = 0;
	SOCKET              sock = INVALID_SOCKET;
	SOCKADDR_STORAGE    localaddr = { 0 }, destaddr = { 0 }, remoteaddr = { 0 };
	OVERLAPPED      over = { 0 };  //== WSAOVERLAPPED
	WSABUF              wsabuf = { 0 };
	WSAMSG              wsamsg = { 0 };
	DWORD               dwBytes = 0, dwFlags = 0;
	LPFN_WSARECVMSG     WSARecvMsg = NULL;
	LPFN_WSASENDMSG     WSASendMsg = NULL;

	__try {
		nErr = WSAStartup(WS_VER, &wsd);
		if (nErr) {
			WSASetLastError(nErr);
			TRACEERR("WSAStartup");
			__leave;
		} else
			nStartup++;

		if (INVALID_SOCKET == (sock = socket(AF_INET, SOCK_DGRAM, 0))) {
			TRACEERR("socket");
			__leave;
		}

		localaddr.ss_family = AF_INET;// AF_INET;
		((SOCKADDR_IN*)&localaddr)->sin_port = DEFAULT_PORT; //setPort2Adrs((SOCKADDR*)&localaddr, DEFAULT_PORT);
		if (SOCKET_ERROR == bind(sock, (SOCKADDR*)&localaddr, sizeof localaddr)) {
			TRACEERR("bind");
			__leave;
		}

		// data buffer

		wsabuf.buf = (CHAR*)MALLOC(DATA_SIZE);

		if (NULL == wsabuf.buf) {
			TRACEERR("HeapAlloc");
			__leave;
		}

		wsabuf.len = (ULONG)MSIZE(wsabuf.buf);
		wsamsg.lpBuffers = &wsabuf;
		wsamsg.dwBufferCount = 1;

		// source address of packet
		wsamsg.name = (SOCKADDR*)&remoteaddr;
		wsamsg.namelen = sizeof remoteaddr;

		//Post overlapped RcvMsg
		InitOverlap(&over);

		//if (NULL == (WSARecvMsg = GetWSARecvMsgFunctionPointer())) {
		//	TRACEERR("GetWSARecvMsgFunctionPointer");
		//	__leave;
		//}
		GUID                guidWSARecvMsg = WSAID_WSARECVMSG;
		dwBytes = 0;
		if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
			&guidWSARecvMsg,
			sizeof(guidWSARecvMsg),
			&WSARecvMsg,
			sizeof(WSARecvMsg),
			&dwBytes, NULL, NULL)) {
			TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
			return NULL;
		}

		if (SOCKET_ERROR == WSARecvMsg(sock, &wsamsg, &dwBytes, &over, NULL)) {
			if (WSA_IO_PENDING != WSAGetLastError()) {
				TRACEERR("WSARecvMsg");
				__leave;
			}
		}

		//set destination address

		destaddr.ss_family = AF_INET;//AF_INET6;
		INETADDR_SETLOOPBACK((SOCKADDR*)&destaddr);
		setPort2Adrs((SOCKADDR*)&destaddr, DEFAULT_PORT);

		//send some data
		nRet = sendto(sock, GETWIFISHIELD_HTTP1a, strlen(GETWIFISHIELD_HTTP1a), 0, (SOCKADDR*)&destaddr, sizeof(destaddr));
		if (SOCKET_ERROR == nRet) {
			TRACEERR("sendto");
			__leave;
		}

		//check RecvMsg result
		if (SOCKET_ERROR == WSAGetOverlappedResult(sock, &over, &dwBytes, TRUE, &dwFlags)) {
			TRACEERR("WSAGetOverlappedResult");
			__leave;
		}

		printf("WSARecvMsg %d bytes\n", dwBytes);

		//Display address 

		//if (SOCKET_ERROR == ProcessIpv6Msg(&wsamsg)) {
		//	printf("Coult not process IPv6 message.\n");
		//}

		//SendMsg with WSAMSG returned from RecvMsg
		GUID                guidWSASendMsg = WSAID_WSASENDMSG;
		DWORD               dwBytes = 0;
		if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER, &guidWSASendMsg,
			sizeof(guidWSASendMsg),
			&WSASendMsg, //lpfnWSASendMsg,
			sizeof(WSASendMsg),//lpfnWSASendMsg),
			&dwBytes, NULL, NULL)) {
			TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
			CLOSESOCK(sock);
			return NULL;
		}

		//if (NULL == (WSASendMsg = GetWSASendMsgFunctionPointer())) {
		//	TRACEERR("GetWSARecvMsgFunctionPointer");
		//	__leave;
		//}
		nRet = WSASendMsg(sock, &wsamsg, 0, &dwBytes, NULL, NULL);
		if (SOCKET_ERROR == nRet) {
			TRACEERR("WSASendMsg");
			__leave;
		}
		TRACE("WSASendMsg %d bytes\n", dwBytes);

		//RecvMsg to consume SendMsg data
		if (SOCKET_ERROR == WSARecvMsg(sock, &wsamsg, &dwBytes, NULL, NULL)) {
			TRACEERR("WSARecvMsg");
			__leave;
		}
		TRACE("WSARecvMsg %d bytes\n", dwBytes);
		return true;
	} __finally {
		CLOSESOCK(sock);
		FREE(wsabuf.buf);
		FREE(wsamsg.Control.buf);
		CLOSESOCKEVENT(over.hEvent);
		if (nStartup) WSACleanup();
		return false;
	}
}

int CMeSocketClientMsg::wsaRecvMsg()
{
	WSADATA             wsd = { 0 };
	INT                 nErr = 0, nStartup = 0, nRet = 0;
	SOCKET              sock = INVALID_SOCKET;
	SOCKADDR_STORAGE    localaddr = { 0 }, destaddr = { 0 }, remoteaddr = { 0 };
	WSAOVERLAPPED       over = { 0 };
	WSABUF              wsabuf = { 0 };
	WSAMSG              wsamsg = { 0 };
	DWORD               dwBytes = 0, dwFlags = 0;
	LPFN_WSARECVMSG     WSARecvMsg = NULL;
	LPFN_WSASENDMSG     WSASendMsg = NULL;

	__try {
		nErr = WSAStartup(WS_VER, &wsd);
		if (nErr) {
			WSASetLastError(nErr);
			TRACEERR("WSAStartup");
			__leave;
		} else
			nStartup++;

		if (INVALID_SOCKET == (sock = socket(AF_INET, SOCK_DGRAM, 0))) {
			TRACEERR("socket");
			__leave;
		}

		localaddr.ss_family = AF_INET;// AF_INET;
		((SOCKADDR_IN*)&localaddr)->sin_port = DEFAULT_PORT; //setPort2Adrs((SOCKADDR*)&localaddr, DEFAULT_PORT);
		if (SOCKET_ERROR == bind(sock, (SOCKADDR*)&localaddr, sizeof localaddr)) {
			TRACEERR("bind");
			__leave;
		}


		// data buffer
		wsabuf.buf = (CHAR*)MALLOC(DATA_SIZE);
		if (NULL == wsabuf.buf) {
			TRACEERR("HeapAlloc");
			__leave;
		}
		wsabuf.len = (ULONG)MSIZE(wsabuf.buf);
		wsamsg.lpBuffers = &wsabuf;
		wsamsg.dwBufferCount = 1;

		// source address of packet
		wsamsg.name = (SOCKADDR*)&remoteaddr;
		wsamsg.namelen = sizeof(remoteaddr);

		//Post overlapped RcvMsg
		InitOverlap(&over);

		//if (NULL == (WSARecvMsg = GetWSARecvMsgFunctionPointer())) {
		//	TRACEERR("GetWSARecvMsgFunctionPointer");
		//	__leave;
		//}
		GUID                guidWSARecvMsg = WSAID_WSARECVMSG;
		dwBytes = 0;
		if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
			&guidWSARecvMsg,
			sizeof(guidWSARecvMsg),
			&WSARecvMsg,
			sizeof(WSARecvMsg),
			&dwBytes, NULL, NULL)) {
			TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
			return NULL;
		}

		if (SOCKET_ERROR == WSARecvMsg(sock, &wsamsg, &dwBytes, &over, NULL)) {
			if (WSA_IO_PENDING != WSAGetLastError()) {
				TRACEERR("WSARecvMsg");
				__leave;
			}
		}

		//set destination address
		destaddr.ss_family = AF_INET;//AF_INET6;
		INETADDR_SETLOOPBACK((SOCKADDR*)&destaddr);
		setPort2Adrs((SOCKADDR*)&destaddr, DEFAULT_PORT);

		//send some data
		nRet = sendto(sock, GETWIFISHIELD_HTTP1a, strlen(GETWIFISHIELD_HTTP1a), 0, (SOCKADDR*)&destaddr, sizeof(destaddr));
		if (SOCKET_ERROR == nRet) {
			TRACEERR("sendto");
			__leave;
		}

		//check RecvMsg result
		if (SOCKET_ERROR == WSAGetOverlappedResult(sock, &over, &dwBytes, TRUE, &dwFlags)) {
			TRACEERR("WSAGetOverlappedResult");
			__leave;
		}
		TRACE("WSARecvMsg %d bytes\n", dwBytes);

		//Display address 
		//SendMsg with WSAMSG returned from RecvMsg
		GUID                guidWSASendMsg = WSAID_WSASENDMSG;
		DWORD               dwBytes = 0;
		if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER, &guidWSASendMsg,
			sizeof(guidWSASendMsg),
			&WSASendMsg, //lpfnWSASendMsg,
			sizeof(WSASendMsg),//lpfnWSASendMsg),
			&dwBytes, NULL, NULL)) {
			TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
			CLOSESOCK(sock);
			return NULL;
		}

		nRet = WSASendMsg(sock, &wsamsg, 0, &dwBytes, NULL, NULL);
		if (SOCKET_ERROR == nRet) {
			TRACEERR("WSASendMsg");
			__leave;
		}
		TRACE("WSASendMsg %d bytes\n", dwBytes);

		//RecvMsg to consume SendMsg data
		if (SOCKET_ERROR == WSARecvMsg(sock, &wsamsg, &dwBytes, NULL, NULL)) {
			TRACEERR("WSARecvMsg");
			__leave;
		}

		printf("WSARecvMsg %d bytes\n", dwBytes);
		return true;
	} __finally {
		CLOSESOCK(sock);
		FREE(wsabuf.buf);
		FREE(wsamsg.Control.buf);
		CLOSESOCKEVENT(over.hEvent);
		if (nStartup) WSACleanup();
		return false;
	}
}

int CMeSocketClientMsg::wsaSendRecvMsg()
{
	WSADATA             wsd = { 0 };
	INT                 nErr = 0, nStartup = 0, nRet = 0;
	SOCKET              sock = INVALID_SOCKET;
	SOCKADDR_STORAGE    localaddr = { 0 }, destaddr = { 0 }, remoteaddr = { 0 };
	WSAOVERLAPPED       over = { 0 };
	WSABUF              wsabuf = { 0 };
	WSAMSG              wsamsg = { 0 };
	DWORD               dwBytes = 0,
		dwFlags = 0;
	LPFN_WSARECVMSG     WSARecvMsg = NULL;
	LPFN_WSASENDMSG     WSASendMsg = NULL;

	__try {
		nErr = WSAStartup(WS_VER, &wsd);
		if (nErr) {
			WSASetLastError(nErr);
			TRACEERR("WSAStartup");
			__leave;
		} else
			nStartup++;

		if (INVALID_SOCKET == (sock = socket(AF_INET, SOCK_DGRAM, 0))) {
			TRACEERR("socket");
			__leave;
		}

		localaddr.ss_family = AF_INET;// AF_INET;
		((SOCKADDR_IN*)&localaddr)->sin_port = DEFAULT_PORT; //setPort2Adrs((SOCKADDR*)&localaddr, DEFAULT_PORT);

		if (SOCKET_ERROR == bind(sock, (SOCKADDR*)&localaddr, sizeof localaddr)) {
			TRACEERR("bind");
			__leave;
		}

		// data buffer

		wsabuf.buf = (CHAR*)MALLOC(DATA_SIZE);
		if (NULL == wsabuf.buf) {
			TRACEERR("HeapAlloc");
			__leave;
		}
		wsabuf.len = (ULONG)MSIZE(wsabuf.buf);
		wsamsg.lpBuffers = &wsabuf;
		wsamsg.dwBufferCount = 1;

		// source address of packet
		wsamsg.name = (SOCKADDR*)&remoteaddr;
		wsamsg.namelen = sizeof(remoteaddr);

		//Post overlapped RcvMsg
		InitOverlap(&over);
		GUID                guidWSARecvMsg = WSAID_WSARECVMSG;
		dwBytes = 0;
		if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
			&guidWSARecvMsg,
			sizeof(guidWSARecvMsg),
			&WSARecvMsg,
			sizeof(WSARecvMsg),
			&dwBytes, NULL, NULL)) {
			TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
			return NULL;
		}

		if (SOCKET_ERROR == WSARecvMsg(sock, &wsamsg, &dwBytes, &over, NULL)) {
			if (WSA_IO_PENDING != WSAGetLastError()) {
				TRACEERR("WSARecvMsg");
				__leave;
			}
		}

		//set destination address
		destaddr.ss_family = AF_INET;//AF_INET6;
		INETADDR_SETLOOPBACK((SOCKADDR*)&destaddr);
		setPort2Adrs((SOCKADDR*)&destaddr, DEFAULT_PORT);

		//send some data
		nRet = sendto(sock, GETWIFISHIELD_HTTP1a, strlen(GETWIFISHIELD_HTTP1a), 0, (SOCKADDR*)&destaddr, sizeof(destaddr));
		if (SOCKET_ERROR == nRet) {
			TRACEERR("sendto");
			__leave;
		}

		//check RecvMsg result
		if (SOCKET_ERROR == WSAGetOverlappedResult(sock, &over, &dwBytes, TRUE, &dwFlags)) {
			TRACEERR("WSAGetOverlappedResult");
			__leave;
		}
		TRACE("WSARecvMsg %d bytes\n", dwBytes);

		//Display address 

		//if (SOCKET_ERROR == ProcessIpv6Msg(&wsamsg)) {
		//	printf("Coult not process IPv6 message.\n");
		//}

		//SendMsg with WSAMSG returned from RecvMsg
		GUID                guidWSASendMsg = WSAID_WSASENDMSG;
		DWORD               dwBytes = 0;
		if (SOCKET_ERROR == WSAIoctl(sock, SIO_GET_EXTENSION_FUNCTION_POINTER, &guidWSASendMsg,
			sizeof(guidWSASendMsg),
			&WSASendMsg, //lpfnWSASendMsg,
			sizeof(WSASendMsg),//lpfnWSASendMsg),
			&dwBytes, NULL, NULL)) {
			TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
			CLOSESOCK(sock);
			return NULL;
		}

		nRet = WSASendMsg(sock, &wsamsg, 0, &dwBytes, NULL, NULL);
		if (SOCKET_ERROR == nRet) {
			TRACEERR("WSASendMsg");
			__leave;
		}
		TRACE("WSASendMsg %d bytes\n", dwBytes);

		//RecvMsg to consume SendMsg data
		if (SOCKET_ERROR == WSARecvMsg(sock, &wsamsg, &dwBytes, NULL, NULL)) {
			TRACEERR("WSARecvMsg");
			__leave;
		}

		printf("WSARecvMsg %d bytes\n", dwBytes);
		return true;
	} __finally {
		CLOSESOCK(sock);
		FREE(wsabuf.buf);
		FREE(wsamsg.Control.buf);
		CLOSESOCKEVENT(over.hEvent);
		if (nStartup) WSACleanup();
		return false;
	}
}


int CMeSocketClientMsg::test()
{
	//WSAConnectByName();

	return 0;
}



int CMeSocketClientMsg::traceSockAddr(PSOCKADDR pSockaddr, DWORD dwSize)
{
	CHAR szString[MAX_PATH] = { 0 };
	DWORD dwStringSize = sizeof szString;

	if (SOCKET_ERROR == WSAAddressToStringA(pSockaddr, dwSize, NULL, szString, &dwStringSize)) {
		TRACEERR("WSAAddressToString");
		return FALSE;
	}

	TRACE("%s\n", szString);

	return true;
}


