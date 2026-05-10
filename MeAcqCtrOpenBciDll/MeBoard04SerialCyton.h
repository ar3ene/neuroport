#pragma once
#include "MeBoardxjSerialOBxj.h"

#define ADS1299_Vref 4.5
#define ADS1299_gain 24.0

class  AFX_EXT_CLASS CMeBoardxjSerialOBxjCyton : public CMeBoardxjSerialOBxj
{
public:
	CMeBoardxjSerialOBxjCyton();
	CMeBoardxjSerialOBxjCyton(struct BrainFlowInputParams params);
	~CMeBoardxjSerialOBxjCyton();
public:

protected:
	void read_thread();

};

