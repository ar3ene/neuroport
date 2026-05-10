#include "stdafx.h"
#include "MeSocketClientTcp.h"

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Mswsock.lib")
#pragma comment(lib, "AdvApi32.lib")

CMeSocketClientTcp::CMeSocketClientTcp()
{
 	memset(m_cIpDevc32, 0,strlen(m_cIpDevc32));
 	m_nPortDevc = 0;
 	m_sockHostClient2Devc = INVALID_SOCKET;
	memset(&m_adrHost, 0, sizeof(m_adrHost));
}


CMeSocketClientTcp::CMeSocketClientTcp(const char *ip_addr, int port)
{
 	strcpy_s(m_cIpDevc32, ip_addr);
 	m_nPortDevc = port;
 	m_sockHostClient2Devc = INVALID_SOCKET;
	memset(&m_adrHost, 0, sizeof(m_adrHost));
}

CMeSocketClientTcp::~CMeSocketClientTcp()
{
	close();

}

int CMeSocketClientTcp::makeSocketConnect2Devc() // int min_bytes)
{
	WSADATA wsadata;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return (int)SocketClientTCPReturnCodes::WSA_STARTUP_ERROR;
	}
	m_sockHostClient2Devc = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_sockHostClient2Devc == INVALID_SOCKET) {
		TRACE(L"socket function failed with error: %ld\n", WSAGetLastError());
		return (int)SocketClientTCPReturnCodes::CREATE_SOCKET_ERROR;
	}

	// ensure that library will not hang in blocking recv/send call
	//DWORD m_nSockTimeOut = 5000;
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_RCVTIMEO, (const char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_SNDTIMEO, (const char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));

	//Jing, connection?
	DWORD value = 1;
	setsockopt(m_sockHostClient2Devc, IPPROTO_TCP, TCP_NODELAY, (const char *)&value, sizeof(value));
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_KEEPALIVE, (const char *)&value, sizeof(value));
	
	m_adrDevc.sin_family = AF_INET;
	m_adrDevc.sin_port = htons(m_nPortDevc);
	res = inet_pton(AF_INET, m_cIpDevc32, &m_adrDevc.sin_addr);
	if (1 != res) {//m_adrDevc.sin_addr.s_addr = inet_addr(m_cIpDevc32); //old style
		TRACE(L" failed with error:%d  %ld\n", res, WSAGetLastError());
		return (int)SocketClientTCPReturnCodes::PTON_ERROR;
	}

	res = ::connect(m_sockHostClient2Devc, (sockaddr *)&m_adrDevc, sizeof(m_adrDevc));
	if (res == SOCKET_ERROR) {
 		TRACE(L"connect function failed with error: %ld\n", WSAGetLastError());
 		return (int)SocketClientTCPReturnCodes::CONNECT_ERROR;
	}

	return (int)SocketClientTCPReturnCodes::STATUS_OK;

	//m_adrHost.sin_family = AF_INET;
	//m_adrHost.sin_port = htons(m_nPortDevc);
	//if (inet_pton(AF_INET, m_cIpDevc32, &m_adrHost.sin_addr) == 0) {
	//	return (int)SocketClientTCPReturnCodes::PTON_ERROR;
	//}
	//if (::connect(m_sockHostClient2Devc, (sockaddr *)&m_adrHost, sizeof(m_adrHost)) == SOCKET_ERROR) {
	//	return (int)SocketClientTCPReturnCodes::CONNECT_ERROR;
	//}
	//// to simplify parsing code and make it uniform for udp and tcp set min bytes for tcp to  package size ?
	////setsockopt( m_sockHostClient2Devc, SOL_SOCKET, SO_RCVLOWAT, (char *)&min_bytes, sizeof(min_bytes));

	//return (int)SocketClientTCPReturnCodes::STATUS_OK;
	/*
	WSADATA wsadata;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return (int)SocketClientTCPReturnCodes::WSA_STARTUP_ERROR;
	}
	m_adrHost.sin_family = AF_INET;
	m_adrHost.sin_port = htons(m_nPortDevc);
	if (inet_pton(AF_INET, m_cIpDevc32, &m_adrHost.sin_addr) == 0) {
		return (int)SocketClientTCPReturnCodes::PTON_ERROR;
	}
	if (m_nSocketType == (int)SocketType::UDP) {
		m_sockHostClient2Devc = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	} else {
		m_sockHostClient2Devc = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	}
	if (m_sockHostClient2Devc == INVALID_SOCKET) {
		return (int)SocketClientTCPReturnCodes::CREATE_SOCKET_ERROR;
	}

	// ensure that library will not hang in blocking recv/send call
	DWORD m_nSockTimeOut = 5000;
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_RCVTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_SNDTIMEO, (char *)&m_nSockTimeOut, sizeof(m_nSockTimeOut));
	if (m_nSocketType == (int)SocketType::TCP) {
		DWORD value = 1;
		setsockopt(m_sockHostClient2Devc, IPPROTO_TCP, TCP_NODELAY, (char *)&value, sizeof(value));
		setsockopt(m_sockHostClient2Devc, SOL_SOCKET, SO_KEEPALIVE, (char *)&value, sizeof(value));
		if (::connect(m_sockHostClient2Devc, (sockaddr *)&m_adrHost, sizeof(m_adrHost)) ==
			SOCKET_ERROR) {
			return (int)SocketClientTCPReturnCodes::CONNECT_ERROR;
		}
		// to simplify parsing code and make it uniform for udp and tcp set min bytes for tcp to
		// package size
		setsockopt(
			m_sockHostClient2Devc, SOL_SOCKET, SO_RCVLOWAT, (char *)&min_bytes, sizeof(min_bytes));
	}

	return (int)SocketClientTCPReturnCodes::STATUS_OK;
	 */
}

int CMeSocketClientTcp::send2devc(const char *data, int size)
{
	int len = sizeof(m_adrHost);
	int res = ::send(m_sockHostClient2Devc, data, size, 0); //tcp is connected
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;
	/*
	int len = sizeof(m_adrHost);
	int res = 0;
	if (m_nSocketType == (int)SocketType::UDP) {
		res = sendto(m_sockHostClient2Devc, data, size, 0, (sockaddr *)&m_adrHost, len);
	} else {
		res = ::send(m_sockHostClient2Devc, data, size, 0);
	}
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;	
	*/

}

int CMeSocketClientTcp::recv(void *data, int size)
{
	int res = ::recv(m_sockHostClient2Devc, (char *)data, size, 0);
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;
	//int len = sizeof(m_adrHost);
	/*
	int len = sizeof(m_adrHost);
	int res;
	if (m_nSocketType == (int)SocketType::UDP) {
		res = recvfrom(m_sockHostClient2Devc, (char *)data, size, 0, (sockaddr *)&m_adrHost, &len);
	} else {
		res = ::recv(m_sockHostClient2Devc, (char *)data, size, 0);
	}
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;	
	*/

}

void CMeSocketClientTcp::close()
{
	closesocket(m_sockHostClient2Devc);
	m_sockHostClient2Devc = INVALID_SOCKET;
	WSACleanup();
}

char* CMeSocketClientTcp::get_ip_addr()
{
	return m_cIpDevc32;
}

int CMeSocketClientTcp::get_port()
{
	return m_nPortDevc;
}

int CMeSocketClientTcp::sendMsg()
{
	return 0;
}
