#include "stdafx.h"
#include "MeMultiCastClient.h"

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Mswsock.lib")
#pragma comment(lib, "AdvApi32.lib")

CMeMultiCastClient::CMeMultiCastClient()
{

}

CMeMultiCastClient::CMeMultiCastClient(const char *port_name, int port)
{
	strcpy_s(this->ip_addr, ip_addr);
	this->port = port;
	client_socket = INVALID_SOCKET;
	memset(&socket_addr, 0, sizeof(socket_addr));
}

CMeMultiCastClient::~CMeMultiCastClient()
{
	close();

}

int CMeMultiCastClient::init()
{
	WSADATA wsadata;
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
	if (res != 0) {
		return (int)MultiCastReturnCodes::WSA_STARTUP_ERROR;
	}
	socket_addr.sin_family = AF_INET;
	socket_addr.sin_port = htons(port);
	socket_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	client_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (client_socket == INVALID_SOCKET) {
		return (int)MultiCastReturnCodes::CREATE_SOCKET_ERROR;
	}

	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	DWORD value = 1;
	setsockopt(client_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&value, sizeof(value));
	setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	setsockopt(client_socket, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

	if (bind(client_socket, (const struct sockaddr *)&socket_addr, sizeof(socket_addr)) != 0) {
		return (int)MultiCastReturnCodes::BIND_ERROR;
	}

	struct ip_mreq mreq;
	if (inet_pton(AF_INET, ip_addr, &mreq.imr_multiaddr.s_addr) == 0) {
		return (int)MultiCastReturnCodes::PTON_ERROR;
	}
	mreq.imr_interface.s_addr = htonl(INADDR_ANY);
	if (setsockopt(client_socket, IPPROTO_IP, IP_ADD_MEMBERSHIP, (char *)&mreq, sizeof(mreq)) !=
		0) {
		return (int)MultiCastReturnCodes::SET_OPT_ERROR;
	}

	return (int)MultiCastReturnCodes::STATUS_OK;
}

int CMeMultiCastClient::recv(void *data, int size)
{
	int len = sizeof(socket_addr);
	int res = recvfrom(client_socket, (char *)data, size, 0, (sockaddr *)&socket_addr, &len);
	if (res == SOCKET_ERROR) {
		return -1;
	}
	return res;
}

void CMeMultiCastClient::close()
{
	closesocket(client_socket);
	client_socket = INVALID_SOCKET;
	WSACleanup();
}
 