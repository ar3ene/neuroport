#pragma once
#include "MeSocketClient.h"


enum class SocketClientTCPReturnCodes : int
{
	STATUS_OK = 0,
	WSA_STARTUP_ERROR = 1,
	CREATE_SOCKET_ERROR = 2,
	CONNECT_ERROR = 3,
	PTON_ERROR = 4
};

class   AFX_EXT_CLASS CMeSocketClientTcp : public   CMeSocketClient
{
public:
	CMeSocketClientTcp();
	CMeSocketClientTcp(const char *port_name, int port);
	~CMeSocketClientTcp();
protected:
 

public:
	int makeSocketConnect2Devc();// int min_bytes = 1); // makes sense only for tcp
	int send2devc(const char *data, int size);
	int recv(void *data, int size);
	void close();
	char *get_ip_addr();
	int get_port();
	int sendMsg();
};
//
//CMeSocketClientTcp::CMeSocketClientTcp(const char *ip_addr, int port, int socket_type)
//{
//	strcpy_s(m_cIpAddr32, ip_addr);
//	m_nPort = port;
//	m_socketConnect = INVALID_SOCKET;
//	memset(&m_socketAddr, 0, sizeof(m_socketAddr));
//	this->m_nSocketType = socket_type;
//}
//	CMeSocketClientTcp(const char *ip_addr, int port, int socket_type);
// 	int m_nSocketType;// _type;
 //	static int get_local_ip_addr(char *connect_ip, int port, char *local_ip);
//
//int CMeSocketClientTcp::get_local_ip_addr(char *connect_ip, int port, char *local_ip)
//{
//	WSADATA wsadata;
//	int return_value = (int)SocketClientTCPReturnCodes::STATUS_OK;
//	struct sockaddr_in serv;
//	char buffer[80];
//	SOCKET sock = INVALID_SOCKET;
//	struct sockaddr_in name;
//	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
//	if (res != 0) {
//		return_value = (int)SocketClientTCPReturnCodes::WSA_STARTUP_ERROR;
//	}
//
//	if (return_value == (int)SocketClientTCPReturnCodes::STATUS_OK) {
//		sock = socket(AF_INET, SOCK_DGRAM, 0);
//		if (sock == INVALID_SOCKET) {
//			return_value = (int)SocketClientTCPReturnCodes::CREATE_SOCKET_ERROR;
//		}
//	}
//
//	if (return_value == (int)SocketClientTCPReturnCodes::STATUS_OK) {
//		memset(&serv, 0, sizeof(serv));
//		serv.sin_family = AF_INET;
//		if (inet_pton(AF_INET, connect_ip, &serv.sin_addr) == 0) {
//			return_value = (int)SocketClientTCPReturnCodes::PTON_ERROR;
//		}
//		serv.sin_port = htons(port);
//	}
//
//	if (return_value == (int)SocketClientTCPReturnCodes::STATUS_OK) {
//		if (::connect(sock, (const struct sockaddr *)&serv, sizeof(serv)) == SOCKET_ERROR) {
//			return_value = (int)SocketClientTCPReturnCodes::CONNECT_ERROR;
//		}
//	}
//
//	if (return_value == (int)SocketClientTCPReturnCodes::STATUS_OK) {
//		int namelen = sizeof(name);
//		int err = getsockname(sock, (struct sockaddr *)&name, &namelen); //local name;
//		if (err != 0) {
//			return_value = (int)SocketClientTCPReturnCodes::CONNECT_ERROR;
//		}
//	}
//
//	if (return_value == (int)SocketClientTCPReturnCodes::STATUS_OK) {
//		const char *p = inet_ntop(AF_INET, &name.sin_addr, buffer, 80);
//		if (p != NULL) {
//			strcpy_s(local_ip, 80, buffer);
//		} else {
//			return_value = (int)SocketClientTCPReturnCodes::PTON_ERROR;
//		}
//	}
//
//	closesocket(sock);
//	WSACleanup();
//	return return_value;
//}
//
//	int get_local_ip_addr(char *local_ip);
//private:
//	char ip_addr[32];
//	int port;
//	int socket_type;
//#ifdef _WIN32
//	SOCKET connect_socket;
//	struct sockaddr_in socket_addr;
//#else
//	int connect_socket;
//	struct sockaddr_in socket_addr;
//#endif