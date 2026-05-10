#pragma once
#include "MeBoard03OpenBciSerial.h"
class  AFX_EXT_CLASS CMeBoardxjSerialOBxj : public CMeBoardxjSerialOB
{
public:
	CMeBoardxjSerialOBxj();
	CMeBoardxjSerialOBxj(int num_channels, struct BrainFlowInputParams params, int board_id);
	~CMeBoardxjSerialOBxj();
};

