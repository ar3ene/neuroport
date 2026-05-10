#pragma once
#include "Streamer.h"
class  AFX_EXT_CLASS CStreamerFile : public CStreamer
{
public:
	CStreamerFile();
	CStreamerFile(const char *file, const char *file_mode);
	~CStreamerFile();
public:
private:
	char file[128];
	char file_mode[128];
	FILE *fp;
public:
	int init_streamer();
	void stream_data(double *data, int len, double timestamp);

};

