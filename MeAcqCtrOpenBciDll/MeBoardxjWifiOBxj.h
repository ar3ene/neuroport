#pragma once
#include "MeBoardxjWifiOB.h"
class   AFX_EXT_CLASS CMeBoardxjWifiOBxj : public CMeBoardxjWifiOB
{
public:
	CMeBoardxjWifiOBxj();
	CMeBoardxjWifiOBxj(int num_channels, struct BrainFlowInputParams params, int board_id);
	~CMeBoardxjWifiOBxj();
public:
	int acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial);

	int shutdownSend();
	int isPrepared();
	int recvData(void* pData, int nSize);

};

