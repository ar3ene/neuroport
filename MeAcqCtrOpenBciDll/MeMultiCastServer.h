#pragma once
#include "MeMultiCastClient.h"

class  AFX_EXT_CLASS CMeMultiCastServer
{
public:
	CMeMultiCastServer();
	CMeMultiCastServer(const char *local_ip, int local_port);
	~CMeMultiCastServer();
private:
	char local_ip[80];
	int local_port;
	struct sockaddr_in server_addr;
 	volatile SOCKET server_socket;
 
public:
	int init();
	int send(void *data, int size);
	void close();
};

//#ifdef _WIN32
//	volatile SOCKET server_socket;
//#else
//	volatile int server_socket;
//#endif