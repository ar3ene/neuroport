#include "stdafx.h"
#include "StreamerMultiCast.h"


CStreamerMultiCast::CStreamerMultiCast()
{

}

CStreamerMultiCast::CStreamerMultiCast(const char *ip, int port)
{
	strcpy_s(this->ip, ip);
	this->port = port;
	server = NULL;
}

CStreamerMultiCast::~CStreamerMultiCast()
{
	if (server != NULL) {
		delete server;
		server = NULL;
	}
}

int CStreamerMultiCast::init_streamer()
{
	server = new CMeMultiCastServer(ip, port);
	int res = server->init();
	if (res != (int)MultiCastReturnCodes::STATUS_OK) {
		//Board::board_logger->error("failed to init server multicast socket {}", res);
		return GENERAL_ERROR;
	}
	return STATUS_OK;
}

void CStreamerMultiCast::stream_data(double *data, int len, double timestamp)
{
	double *send_array = new double[len + 1];
	memcpy(send_array, data, sizeof(double) * len);
	send_array[len] = timestamp;
	server->send(send_array, sizeof(double) * (len + 1));
	delete[] send_array;
}
