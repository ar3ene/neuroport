#pragma once
#include "MeSsdpServer.h"
class   AFX_EXT_CLASS CMeSsdpServerxj : public CMeSsdpServer {
public:
	CMeSsdpServerxj();
	~CMeSsdpServerxj();
public:
	int connectbyName();
	int printSockaddr(PSOCKADDR pSockaddr, DWORD dwSiz);
	int load_mswsock();
	int connect();
};


/*
typedef BOOL (WSAAPI * LPFN_WSACONNECTBYNAME) (SOCKET s,
LPCSTR name,
LPCSTR port,
LPDWORD LocalAddressLength,
LPSOCKADDR LocalAddress,
LPDWORD RemoteAddressLength,
LPSOCKADDR RemoteAddress,
TIMEVAL* timeout,
LPOVERLAPPED reserved);

LPFN_WSACONNECTBYNAME GetWSAConnectByNameFunctionPointer()
{
LPFN_WSACONNECTBYNAME WSAConnectByName = NULL;
HMODULE hWs2_32 = LoadLibraryA("ws2_32");

WSAConnectByName = (LPFN_WSACONNECTBYNAME)GetProcAddress(hWs2_32,"WSAConnectByNameA");

FreeLibrary(hWs2_32);

return WSAConnectByName;
}




*/