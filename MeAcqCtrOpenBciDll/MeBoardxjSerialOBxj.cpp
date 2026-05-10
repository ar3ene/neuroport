#include "stdafx.h"
#include "MeBoardxjSerialOBxj.h"


CMeBoardxjSerialOBxj::CMeBoardxjSerialOBxj()
{
}
CMeBoardxjSerialOBxj::CMeBoardxjSerialOBxj(int num_channels, struct BrainFlowInputParams params, int board_id)
	:CMeBoardxjSerialOB(num_channels,params,board_id)

{
}

CMeBoardxjSerialOBxj::~CMeBoardxjSerialOBxj()
{
}
