#pragma once
#include "Streamer.h"

class  AFX_EXT_CLASS CStreamerStub : public CStreamer
{
public:
	CStreamerStub();
	~CStreamerStub();
public:

	int init_streamer()
	{
		return STATUS_OK;
	}
	void stream_data(double *data, int size, double timestamp)
	{
	}

};

