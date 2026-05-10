#pragma once
#include <queue>
#include <stdlib.h>
#include <string.h>
#include <thread>

#include "MeSocketServer.h"
#include "MeSocketClientTcp.h"
enum class SocketServerTCPReturnCodes : int
{
	STATUS_OK = 0,
	WSA_STARTUP_ERROR = 1,
	CREATE_SOCKET_ERROR = 2,
	CONNECT_ERROR = 3,
	PTON_ERROR = 4
};

class   AFX_EXT_CLASS CMeSocketServerTcp : public CMeSocketServer
{
public:
	CMeSocketServerTcp();
	CMeSocketServerTcp(const char *local_ip, int local_port);
	CMeSocketServerTcp(const char *local_ip, int local_port, bool recv_all_or_nothing);
	~CMeSocketServerTcp();
public:
	// another thread
	std::queue<char> m_cTempBuffer;// temp_buffer;
	bool m_bRecvAllOrNothing;// recv_all_or_nothing;

	std::thread m_threadAccept;// accept_thread;

private:
	int recv_old(void *data, int size);

public:

	int bindListen2Socket(int nMinByte = 1);
	int acceptClientThread();
	void acceptClientWorker();
	int recv4AcceptCliient(void *data, int size);
	void closeListenClientSocks();
};
//
//#ifdef _WIN32
//volatile SOCKET server_socket;
//volatile SOCKET connected_socket;
//#else
//volatile int server_socket;
//volatile int connected_socket;
//#endif

//volatile SOCKET m_socketServer;// server_socket to Wifi shield?;
//volatile SOCKET m_socketConnected;// connected_socket;

