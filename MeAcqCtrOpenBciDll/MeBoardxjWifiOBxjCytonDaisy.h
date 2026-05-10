#pragma once
#include "MeBoardxjWifiOBxj.h"
#include "MeBoardxjWifiOBxjCyton.h"
//
//#define ADS1299_Vref 4.5
//#define ADS1299_gain 24.0

class   AFX_EXT_CLASS CMeBoardxjWifiOBxjCytonDaisy : public CMeBoardxjWifiOBxj
{
public:
	CMeBoardxjWifiOBxjCytonDaisy();
	CMeBoardxjWifiOBxjCytonDaisy(struct BrainFlowInputParams params);
	~CMeBoardxjWifiOBxjCytonDaisy();
public:
private:
	void read_thread_Old();

public:
	void read_thread();
	int prepare_session();

	int initDefault();

	int makeAcgSns();
};

