#pragma once
#include "AcqBoardConstant.h"

class  AFX_EXT_CLASS CStreamer
{
public:
	CStreamer();
	~CStreamer();
public:
	virtual int init_streamer() = 0;
	virtual void stream_data(double *data, int len, double timestamp) = 0;

};

