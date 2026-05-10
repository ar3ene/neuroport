#pragma once
#include "MeSocket.h"

#undef UNICODE

#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdlib.h>
#include <stdio.h>

#define DEFAULT_SERVER_PORT "27015"
#define DEFAULT_SERVER_PORT9  9930

class AFX_EXT_CLASS CMeSocketServer : public 	CMeSocket
{
public:
	CMeSocketServer();
	~CMeSocketServer();
public:
	char m_cIpHostServ80[80];	 //
	int m_nPortHostServ;// local_port;
	sockaddr_in m_adrHostServ;  //local address 

	sockaddr_in m_adrDevcClient;	//struct
	bool m_bDevcClient2HostServ;// client_connected; // idea - stop accept blocking call by calling close in

 	SOCKET m_sockBind2Serv4Listen;
	SOCKET m_sockHostServAcceptDevcClient;

	int m_nListenbacklog;	//	< SOMAXCONN
public:
	int setsockaddr2Server(sockaddr& sockAdrs);
	int setupSockAcceptClient();
 	int shutDownSend();
 	int shutDownRecv();

	int isReady4Stream();
};

