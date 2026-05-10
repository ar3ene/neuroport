#include "stdafx.h"
#include "MeSocketClientUdp.h"
#include "AcqBoardConstant.h"


CMeSocketClientUdp::CMeSocketClientUdp()
{
	memset(m_cIpDevc32, 0, strlen(m_cIpDevc32));
 	this->m_nPortDevc = 0;
	m_sockHostClient2Devc = INVALID_SOCKET;
	memset(&m_adrHost, 0, sizeof(m_adrHost));
	memset(&m_adrDevc, 0, sizeof(m_adrDevc));

}

CMeSocketClientUdp::CMeSocketClientUdp(const char *ip_addr, int port)
{
	int a = _countof(m_cIpDevc32);
	int b = strlen(ip_addr);
	memset(m_cIpDevc32, 0, _countof(m_cIpDevc32));
	if (0 != strcpy_s(m_cIpDevc32,a, ip_addr)){// _countof(m_cIpDevc32), ip_addr)) {
		TRACE("Copy ip address error \n");//strcpy(this->m_cIpDevc32, ip_addr);
	}
	this->m_nPortDevc = port;
	m_sockHostClient2Devc = INVALID_SOCKET;
	memset(&m_adrHost, 0, sizeof(m_adrHost));
	memset(&m_adrDevc, 0, sizeof(m_adrDevc));

}


CMeSocketClientUdp::~CMeSocketClientUdp()
{
	close();
}

int CMeSocketClientUdp::makeSocketBind2Host()
{
	WSADATA wsadata;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return (int)SocketClientUDPReturnCodes::WSA_STARTUP_ERROR;
	}
	m_sockHostClient2Devc = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (m_sockHostClient2Devc == INVALID_SOCKET) {
		return (int)SocketClientUDPReturnCodes::CREATE_SOCKET_ERROR;
	}

	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

	//bind or sentTo
	// for socket clients which dont call sendto before recvfrom, bind should be called on client side
	// https://stackoverflow.com/questions/3057029/do-i-have-to-bind-a-udp-socket-in-my-client-program-to-receive-data-i-always-g

	//bind
	memset(&m_adrHost, 0, sizeof(m_adrHost));
	m_adrHost.sin_family = AF_INET;
	m_adrHost.sin_port = htons(m_nPortDevc);
	if (inet_pton(AF_INET, m_cIpDevc32, &m_adrHost.sin_addr) == 0) {
		return (int)SocketClientUDPReturnCodes::PTON_ERROR;
	}

	if (::bind(m_sockHostClient2Devc, (const struct sockaddr *)&m_adrHost, sizeof(m_adrHost)) != 0) {
		return (int)SocketClientUDPReturnCodes::CONNECT_ERROR;
	}
	return (int)SocketClientUDPReturnCodes::STATUS_OK;

}

int CMeSocketClientUdp::makeSocket()
{
	WSADATA wsadata;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return (int)SocketClientUDPReturnCodes::WSA_STARTUP_ERROR;
	}

	m_sockHostClient2Devc = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (m_sockHostClient2Devc == INVALID_SOCKET) {
		return (int)SocketClientUDPReturnCodes::CREATE_SOCKET_ERROR;
	}

	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof(timeout));

	return (int)SocketClientUDPReturnCodes::STATUS_OK;
}

int CMeSocketClientUdp::bind2Host()
{
	// for socket clients which dont call sendto before recvfrom bind should be called on client side
	// https://stackoverflow.com/questions/3057029/do-i-have-to-bind-a-udp-socket-in-my-client-program-to-receive-data-i-always-g
	if (m_sockHostClient2Devc == INVALID_SOCKET) {
		return (int)SocketClientUDPReturnCodes::CREATE_SOCKET_ERROR;
	}

	//
	memset(&m_adrHost, 0, sizeof(m_adrHost));
	m_adrHost.sin_family = AF_INET;
	m_adrHost.sin_port = htons(m_nPortHost);
	if (inet_pton(AF_INET, m_cIpHost32, &m_adrHost.sin_addr) == 0) {
		return (int)SocketClientUDPReturnCodes::PTON_ERROR;
	}
	if (::bind(m_sockHostClient2Devc, (const struct sockaddr *)&m_adrHost, sizeof(m_adrHost)) != 0) {
		return (int)SocketClientUDPReturnCodes::CONNECT_ERROR;
	}
	return (int)SocketClientUDPReturnCodes::STATUS_OK;
}

int CMeSocketClientUdp::send2devc(const char *data, int size)
{
	if (m_sockHostClient2Devc == INVALID_SOCKET) {
		return -1;// (int)SocketClientUDPReturnCodes::CREATE_SOCKET_ERROR;
	}
	if (0 == m_adrDevc.sin_port) { //not initialized?
		memset(&m_adrDevc, 0, sizeof(m_adrDevc));
		m_adrDevc.sin_family = AF_INET;
		m_adrDevc.sin_port = htons(m_nPortDevc);
		if (inet_pton(AF_INET, m_cIpDevc32, &m_adrDevc.sin_addr) == 0) {
			return -1;// (int)SocketClientUDPReturnCodes::PTON_ERROR;
		}
	}

	int len = sizeof(m_adrHost);
	int res = sendto(m_sockHostClient2Devc, data, size, 0, (sockaddr *)&m_adrDevc, len);
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;
}

int CMeSocketClientUdp::recv4devc(void *data, int size)
{
	if (m_sockHostClient2Devc == INVALID_SOCKET) {
		return -1;// (int)SocketClientUDPReturnCodes::CREATE_SOCKET_ERROR;
	}
	if (0 == m_adrDevc.sin_port) { //not initialized?
		memset(&m_adrDevc, 0, sizeof(m_adrDevc));
		m_adrDevc.sin_family = AF_INET;
		m_adrDevc.sin_port = htons(m_nPortDevc);
		if (inet_pton(AF_INET, m_cIpDevc32, &m_adrHost.sin_addr) == 0) {
			return -1;// (int)SocketClientUDPReturnCodes::PTON_ERROR;
		}
	}
	int len = sizeof(m_adrDevc);
	int res = recvfrom(m_sockHostClient2Devc, (char *)data, size, 0, (sockaddr *)&m_adrDevc, &len);
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;
}

void CMeSocketClientUdp::close()
{
	if (INVALID_SOCKET != m_sockHostClient2Devc) {
		closesocket(m_sockHostClient2Devc);
		m_sockHostClient2Devc = INVALID_SOCKET;
	}
	WSACleanup();
}

char *CMeSocketClientUdp::get_ip_addr()
{
	return m_cIpDevc32;
}
int CMeSocketClientUdp::get_port()
{
	return m_nPortDevc;
}
