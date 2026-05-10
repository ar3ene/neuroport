#include "stdafx.h"
#include "MeSocketServerTcp.h"

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Mswsock.lib")
#pragma comment(lib, "AdvApi32.lib")

CMeSocketServerTcp::CMeSocketServerTcp()
{
 	 ZeroMemory(m_cIpHostServ80, strlen(m_cIpHostServ80));
	m_nPortHostServ = 0;
	m_sockBind2Serv4Listen = INVALID_SOCKET;
	m_sockHostServAcceptDevcClient = INVALID_SOCKET;
	m_bDevcClient2HostServ = false;

	ZeroMemory(&m_adrInfo4SetHint, sizeof(m_adrInfo4SetHint));
	m_adrInfo4SetHint.ai_flags = AI_PASSIVE;
	m_adrInfo4SetHint.ai_family = AF_INET;
	m_adrInfo4SetHint.ai_socktype = SOCK_STREAM;
	m_adrInfo4SetHint.ai_protocol = IPPROTO_TCP;

}

CMeSocketServerTcp::CMeSocketServerTcp(const char *local_ip, int local_port)
{
	strcpy_s(m_cIpHostServ80, local_ip);
	m_nPortHostServ = local_port;
	m_sockBind2Serv4Listen = INVALID_SOCKET;
	m_sockHostServAcceptDevcClient = INVALID_SOCKET;
	m_bDevcClient2HostServ = false;
}
CMeSocketServerTcp::CMeSocketServerTcp(const char *local_ip, int local_port, bool recv_all_or_nothing)
{
	strcpy_s(m_cIpHostServ80, local_ip);
	m_nPortHostServ = local_port;
	m_bRecvAllOrNothing = recv_all_or_nothing;
	m_sockBind2Serv4Listen = INVALID_SOCKET;
	m_sockHostServAcceptDevcClient = INVALID_SOCKET;
	m_bDevcClient2HostServ = false;
}
CMeSocketServerTcp::~CMeSocketServerTcp()
{
	closeListenClientSocks();

}
int CMeSocketServerTcp::bindListen2Socket(int nMinByte)
{
	closeListenClientSocks();	//shall we call this?

	//initialize;
	WSADATA wsadata;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return (int)SocketServerTCPReturnCodes::WSA_STARTUP_ERROR;
	}

	m_sockBind2Serv4Listen = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_sockBind2Serv4Listen == INVALID_SOCKET) {
		return (int)SocketServerTCPReturnCodes::CREATE_SOCKET_ERROR;
	}

	//Prepare the sockaddr_in structure
	ZeroMemory(&m_adrHostServ, sizeof(m_adrHostServ));
	m_adrHostServ.sin_family = AF_INET; //for IPv4, AF_INET6 for IPv6
	//m_adrHostServ.sin_addr.s_addr = INADDR_ANY;
	//m_adrHostServ.sin_port = htons(8888);
	m_adrHostServ.sin_port = htons(m_nPortHostServ);
	if (inet_pton(AF_INET, m_cIpHostServ80, &m_adrHostServ.sin_addr) == 0) {
		return (int)SocketServerTCPReturnCodes::PTON_ERROR;
	}

	int iResult = bind(m_sockBind2Serv4Listen, ( struct sockaddr *)&m_adrHostServ, sizeof(m_adrHostServ));//const
	if (SOCKET_ERROR == iResult){//iResult != 0) {
		TRACE("Bind failed with error code : %d \n", WSAGetLastError());
		return (int)SocketServerTCPReturnCodes::CONNECT_ERROR;
	}
	getSockInfo(m_sockBind2Serv4Listen, "ServerTcpListen");

	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 3000;
	//DWORD value = 1;
	DWORD buf_size = 65536 * 4;
	int nRes = setsockopt(m_sockBind2Serv4Listen, IPPROTO_TCP, TCP_NODELAY, (const char *)&m_nTcpNodelay, sizeof(m_nTcpNodelay));	  checkSetSockOptCode(nRes, _T("TCP_NODELAY"));
	nRes = setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));	 checkSetSockOptCode(nRes, _T("SO_RCVTIMEO"));
	nRes = setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof(timeout));	  checkSetSockOptCode(nRes, _T("SO_SNDTIMEO"));
	nRes = setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_RCVBUF, (const char *)&buf_size, sizeof(buf_size));	   checkSetSockOptCode(nRes, _T("SO_RCVBUF"));
	// set linger timeout to 1s to handle time_wait state gracefully
	struct linger sl;
	sl.l_onoff = 1;
	sl.l_linger = 1;
	nRes = setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_LINGER, (const char *)&sl, sizeof(sl)); checkSetSockOptCode(nRes, _T("SO_LINGER"));

	if ((listen(m_sockBind2Serv4Listen, 1)) != 0) {
		return (int)SocketServerTCPReturnCodes::CONNECT_ERROR;
	}

	return (int)SocketServerTCPReturnCodes::STATUS_OK;

	//WSADATA wsadata;
	//int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	//if (res != 0) {
	//	return (int)SocketServerTCPReturnCodes::WSA_STARTUP_ERROR;
	//}
	//server_addr.sin_family = AF_INET;
	//server_addr.sin_port = htons(local_port);
	//if (inet_pton(AF_INET, local_ip, &server_addr.sin_addr) == 0) {
	//	return (int)SocketReturnCodes::PTON_ERROR;
	//}
	//m_sockBind2Serv4Listen = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	//if (m_sockBind2Serv4Listen == INVALID_SOCKET) {
	//	return (int)SocketReturnCodes::CREATE_SOCKET_ERROR;
	//}

	//if (::bind(m_sockBind2Serv4Listen, (const struct sockaddr *)&server_addr, sizeof(server_addr)) != 0) {
	//	return (int)SocketReturnCodes::CONNECT_ERROR;
	//}

	//// ensure that library will not hang in blocking recv/send call
	//DWORD timeout = 3000;
	//DWORD value = 1;
	//setsockopt(m_sockBind2Serv4Listen, IPPROTO_TCP, TCP_NODELAY, (char *)&value, sizeof(value));
	//setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	//setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));
	//// set linger timeout to 1s to handle time_wait state gracefully
	//struct linger sl;
	//sl.l_onoff = 1;
	//sl.l_linger = 1;
	//setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_LINGER, (char *)&sl, sizeof(sl));
	//// to simplify parsing code and make it uniform for udp and tcp set min bytes for tcp to
	//// package size
	//setsockopt(m_sockBind2Serv4Listen, SOL_SOCKET, SO_RCVLOWAT, (char *)&min_bytes, sizeof(min_bytes));

	//if ((listen(m_sockBind2Serv4Listen, 1)) != 0) {
	//	return (int)SocketReturnCodes::CONNECT_ERROR;
	//}

	//return (int)SocketReturnCodes::STATUS_OK;
}

int CMeSocketServerTcp::acceptClientThread()
{
	if ((m_sockHostServAcceptDevcClient != INVALID_SOCKET) ||
		(m_bDevcClient2HostServ)){
		TRACE("Has already accepted connection? \n");
		m_sockHostServAcceptDevcClient = INVALID_SOCKET;
		m_bDevcClient2HostServ = false;
	}

	m_threadAccept = std::thread([this] { this->acceptClientWorker(); });
	return (int)SocketServerTCPReturnCodes::STATUS_OK;
}

void CMeSocketServerTcp::acceptClientWorker()
{
	if (m_sockBind2Serv4Listen == INVALID_SOCKET) {
		return;
	}

	int len = sizeof(m_adrDevcClient);
	m_sockHostServAcceptDevcClient = ::accept(m_sockBind2Serv4Listen, (struct sockaddr *)&m_adrDevcClient, &len);
	//if (m_sockHostServAcceptDevcClient != INVALID_SOCKET) {
	if (INVALID_SOCKET == m_sockHostServAcceptDevcClient) return;
	getSockInfo(m_sockHostServAcceptDevcClient, "ServerTcpAccept");

	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 3000;
	DWORD value = 1;
	DWORD buf_size = 65536 * 4;
	int nRes = setsockopt(m_sockHostServAcceptDevcClient, IPPROTO_TCP, TCP_NODELAY, (const char *)&value, sizeof(value));  checkSetSockOptCode(nRes, _T("TCP_NODELAY"));

	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_KEEPALIVE, (const char *)&value, sizeof(value));	checkSetSockOptCode(nRes, _T("SO_KEEPALIVE"));
 	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));  checkSetSockOptCode(nRes, _T("SO_RCVTIMEO"));
	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof(timeout));  checkSetSockOptCode(nRes, _T("SO_SNDTIMEO"));
	nRes = setsockopt(m_sockHostServAcceptDevcClient, SOL_SOCKET, SO_RCVBUF, (const char *)&buf_size, sizeof(buf_size));	checkSetSockOptCode(nRes, _T("SO_RCVBUF"));

	m_bDevcClient2HostServ = true;

	// No longer need server socket	   //added by jing
	closesocket(m_sockBind2Serv4Listen);
	m_sockBind2Serv4Listen = INVALID_SOCKET;

	//}
}

int CMeSocketServerTcp::recv_old(void *data, int size)
{
	if (m_sockHostServAcceptDevcClient == INVALID_SOCKET) {
		return -1;
	}
	int res = ::recv(m_sockHostServAcceptDevcClient, (char *)data, size, 0);
	if (res == SOCKET_ERROR) {
		return -1;
	}
	for (int i = 0; i < res; i++) {
		m_cTempBuffer.push(((char *)data)[i]);
	}
	// before we used SO_RCVLOWAT but it didnt work well
	// and we were not sure that it works correctly with timeout
	if (m_bRecvAllOrNothing) {
		if (m_cTempBuffer.size() < size) {
			return 0;
		}
		for (int i = 0; i < size; i++) {
			((char *)data)[i] = m_cTempBuffer.front();
			m_cTempBuffer.pop();
		}
		return size;
	} else {
		for (int i = 0; i < res; i++) {
			((char *)data)[i] = m_cTempBuffer.front();
			m_cTempBuffer.pop();
		}
		return res;
	}

	/*
	if (m_sockHostServAcceptDevcClient == INVALID_SOCKET) {
		return -1;
	}
	int res = ::recv(m_sockHostServAcceptDevcClient, (char *)data, size, 0);
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;	  
	*/
}

int CMeSocketServerTcp::recv4AcceptCliient(void *data, int size)
{
 	if (m_sockHostServAcceptDevcClient == INVALID_SOCKET) {
		return -1;
	}
	int res = ::recv(m_sockHostServAcceptDevcClient, (char *)data, size, 0);
	if (res == SOCKET_ERROR) {
		TRACE("socket server TCP recv error :%d \n", WSAGetLastError());
		return SOCKET_ERROR;
	}
	return res;
	 
}

void CMeSocketServerTcp::closeListenClientSocks()
{
	if (m_sockBind2Serv4Listen != INVALID_SOCKET) {
		closesocket(m_sockBind2Serv4Listen);
		m_sockBind2Serv4Listen = INVALID_SOCKET;
	}
	if (m_threadAccept.joinable()) {
		m_threadAccept.join();
	}
	if (m_sockHostServAcceptDevcClient != INVALID_SOCKET) {
		closesocket(m_sockHostServAcceptDevcClient);
		m_sockHostServAcceptDevcClient = INVALID_SOCKET;
	}
	WSACleanup();
}
