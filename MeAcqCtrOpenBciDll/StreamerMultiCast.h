#pragma once
#include "Streamer.h"
#include "MeMultiCastServer.h"

class  AFX_EXT_CLASS CStreamerMultiCast : public CStreamer
{
public:
	CStreamerMultiCast();
	CStreamerMultiCast(const char *ip, int port);
	~CStreamerMultiCast();
public:
 	char ip[128];
	int port;
	CMeMultiCastServer *server;
public:

	int init_streamer();
	void stream_data(double *data, int len, double timestamp);

};

