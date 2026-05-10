#pragma once
#include <ws2tcpip.h>
#include <string.h>
#include "MeSocketServer.h"

enum class SocketServerUDPReturnCodes
{
	STATUS_OK = 0,
	WSA_STARTUP_ERROR = 1,
	CREATE_SOCKET_ERROR = 2,
	BIND_ERROR = 3
};

class  AFX_EXT_CLASS CMeSocketServerUdp : public   CMeSocketServer
{
public:
	CMeSocketServerUdp();
	CMeSocketServerUdp(int local_port);
	~CMeSocketServerUdp();
protected:
	//int m_nPortHostServ;// local_port;
//	sockaddr_in m_sockAddr4Server;// server_addr;	  //struct 
//	SOCKET m_socket4Server;// server_socket;


public:
	int makeSocketBind2Hostserv();
	int recvFromClient(char *data, int size);
	void close();

};

