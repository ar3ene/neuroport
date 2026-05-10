#pragma once
#include "FaceBoardShim.h"
class  AFX_EXT_CLASS CFaceBoardShim01Bsc : public CFaceBoardShim
{
public:
	CFaceBoardShim01Bsc();
	~CFaceBoardShim01Bsc();
public:
	void print_head(double **data_buf, int num_channels, int num_data_points);
	bool parse_args(int argc, char **argv, struct BrainFlowInputParams *params, int *board_id);

	int stream2socket();
	int getChannels();
	int readData(int argc, char** argv);
	int writeData2File(int argc, char** argv);
	int writeData2File2(int argc, char** argv);


};

