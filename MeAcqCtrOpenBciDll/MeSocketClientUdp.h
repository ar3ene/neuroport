#pragma once
#include "MeSocketClient.h"

enum class SocketClientUDPReturnCodes : int
{
	STATUS_OK = 0,
	WSA_STARTUP_ERROR = 1,
	CREATE_SOCKET_ERROR = 2,
	CONNECT_ERROR = 3,
	PTON_ERROR = 4
};

class  AFX_EXT_CLASS CMeSocketClientUdp	 : public CMeSocketClient
{
public:
	CMeSocketClientUdp();
	CMeSocketClientUdp(const char *ip_addr, int port);
	~CMeSocketClientUdp();
protected:
	int makeSocketBind2Host();

public:
	int makeSocket();
	int bind2Host();
	int send2devc(const char *data, int size);
	int recv4devc(void *data, int size);
	void close();
	char *get_ip_addr();
	int get_port();

};

	//char m_cIpAddr32[32];// ip_addr[32];
	//int m_nPort;// port;
	//sockaddr_in m_socketAddr;//inet_pton or getaddrinfo can get the m_socketAddr (socket_addr);  //struct 
 //	SOCKET m_socketConnect;// connect_socket;
	//int get_local_ip_addr(char *local_ip);


