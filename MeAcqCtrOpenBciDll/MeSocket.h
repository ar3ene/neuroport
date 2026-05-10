#pragma once
typedef union sockAdrsX
{
	struct sockaddr s;
	struct sockaddr_in s4;
	struct sockaddr_in6 s6;
	struct sockaddr_storage ss;
}  sockAdrsX_t;

enum class SocketType
{
	UDP = 0,
	TCP = 1
};

#define ME_CLOSESOCKET(s)  {closesocket(x); x=INVALID_SOCKET}

enum SocketReturnCodes
{
	SOCKET_STATUS_OK = 0,
	WSA_STARTUP_ERROR = 1,
	CREATE_SOCKET_ERROR = 2,
	CONNECT_ERROR = 3,
	PTON_ERROR = 4
};
class    AFX_EXT_CLASS CMeSocket
{
public:
	CMeSocket();
	~CMeSocket();
public:
	struct addrinfo m_adrInfo4SetHint;

	DWORD m_nSockTimeOut;
	int m_nTcpNodelay;
	DWORD m_nRecvBufSz;
	struct linger m_linger;	 //socket remains open for a specified amount of time after a closesocket function call to enable queued data to be sent
	int m_bSendRecvMsg;

public:
	static int checkSetSockOptCode(const int nResult, CString msg);
	static int getSockInfo(SOCKET& socket, CStringA info);
	static int tracesockAdr(struct sockaddr *s, CStringA info);
	static int findIpAdrs4NodeName(const char* nodeName, sockaddr_in*& pIpV4, sockaddr_in6*& pIpV6);
	static int getHost4adress(CStringA sAdress);
	static int getServiByName(CStringA node_name);
	static int getServiByPort(CStringA node_name);

};

