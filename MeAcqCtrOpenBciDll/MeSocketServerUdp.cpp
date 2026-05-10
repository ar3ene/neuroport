#include "stdafx.h"
#include "MeSocketServerUdp.h"
#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Mswsock.lib")
#pragma comment(lib, "AdvApi32.lib")

CMeSocketServerUdp::CMeSocketServerUdp()
{
}

CMeSocketServerUdp::CMeSocketServerUdp(int local_port)
{
	this->m_nPortHostServ = local_port;
	m_sockBind2Serv4Listen = INVALID_SOCKET;
	memset(&m_adrHostServ, 0, sizeof(m_adrHostServ));
}

CMeSocketServerUdp::~CMeSocketServerUdp()
{
	close();

}

int CMeSocketServerUdp::makeSocketBind2Hostserv()
{
	WSADATA wsadata;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return (int)SocketServerUDPReturnCodes::WSA_STARTUP_ERROR;
	}
	m_sockBind2Serv4Listen = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (m_sockBind2Serv4Listen == INVALID_SOCKET) {
		return (int)SocketServerUDPReturnCodes::CREATE_SOCKET_ERROR;
	}

	m_adrHostServ.sin_family = AF_INET;
	m_adrHostServ.sin_port = htons(m_nPortHostServ);
	m_adrHostServ.sin_addr.s_addr = htonl(INADDR_ANY);

	int iResult = bind(m_sockBind2Serv4Listen, (const struct sockaddr *)&m_adrHostServ, sizeof(m_adrHostServ));
	if (iResult != 0) {
		return (int)SocketServerUDPReturnCodes::BIND_ERROR;
	}
	//keep the IP adres and port;
 	strcpy_s(m_cIpHostServ80, strlen(m_cIpHostServ80), inet_ntoa(m_adrHostServ.sin_addr));
	m_nPortHostServ = ntohs(m_adrHostServ.sin_port);


	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 3000;
	DWORD value = 1;
	setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

	return (int)SocketServerUDPReturnCodes::STATUS_OK;
}

int CMeSocketServerUdp::recvFromClient(char *data, int size)
{
	//struct sockaddr_in client_addr;
	memset(&m_adrDevcClient, 0, sizeof(m_adrDevcClient));
	socklen_t len = sizeof(m_adrDevcClient);
	int res = recvfrom(m_sockBind2Serv4Listen, data, size, 0, (struct sockaddr *)&m_adrDevcClient, &len);
	if (res == SOCKET_ERROR) {
		TRACE("Received packet from %s:%d\nData: %s\n\n",
			  inet_ntoa(m_adrDevcClient.sin_addr), ntohs(m_adrDevcClient.sin_port), data);
		return -1;
	}
	return res;
	//struct sockaddr_in client_addr;
	//memset(&client_addr, 0, sizeof(client_addr));
	//socklen_t len = sizeof(client_addr);
	//int res =  recvfrom(m_sockBind2Serv4Listen, (char *)data, size, 0, (struct sockaddr *)&client_addr, &len);
	//if (res == SOCKET_ERROR) {
	//	return -1;
	//}
	//return res;
}

void CMeSocketServerUdp::close()
{
	if (m_sockBind2Serv4Listen != INVALID_SOCKET) {
		closesocket(m_sockBind2Serv4Listen);
		m_sockBind2Serv4Listen = INVALID_SOCKET;
	}
	WSACleanup();
}
