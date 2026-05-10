#pragma once
#include "MeBoardxjSerialOBxj.h"

#define ADS1299_Vref 4.5
#define ADS1299_gain 24.0

class  AFX_EXT_CLASS CMeBoardxjSerialOBxjCytonDaisy : public CMeBoardxjSerialOBxj
{
public:
	CMeBoardxjSerialOBxjCytonDaisy();
	CMeBoardxjSerialOBxjCytonDaisy(struct BrainFlowInputParams params);
	~CMeBoardxjSerialOBxjCytonDaisy();
public:
	float eeg_scale = ADS1299_Vref / float((pow(2, 23) - 1)) / ADS1299_gain * 1000000.;
	float accel_scale = 0.002 / (pow(2, 4));

public:
	void read_thread();

};

