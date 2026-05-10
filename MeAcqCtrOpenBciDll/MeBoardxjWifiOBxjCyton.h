#pragma once
#include "MeBoardxjWifiOBxj.h"

class   AFX_EXT_CLASS CMeBoardxjWifiOBxjCyton : public CMeBoardxjWifiOBxj
{
public:
	CMeBoardxjWifiOBxjCyton();
	CMeBoardxjWifiOBxjCyton(struct BrainFlowInputParams params);
	~CMeBoardxjWifiOBxjCyton();
public:

private:
	void read_threadOld();

public:
	void read_thread();
	int prepare_session();

public:
	int initDefault();
	int makeAcgSns();

};

