#pragma once
#include "MeSocketClient.h"

class  AFX_EXT_CLASS CMeSocketClientMsg : public CMeSocketClient
{
public:
	CMeSocketClientMsg();
	~CMeSocketClientMsg();
public:
	int InitOverlap(LPWSAOVERLAPPED pOver);
	int sockaddrToString(PSOCKADDR pSockaddr, DWORD dwSize, LPSTR szString, DWORD dwStringSize);

	int wsaSendMsg();
	int wsaRecvMsg();
	int wsaSendRecvMsg();
	int test();

	int traceSockAddr(PSOCKADDR pSockaddr, DWORD dwSize);

};

