#pragma once

#include <algorithm>
#include <sstream>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

#include "..\CommonHardwareMesDll\AcqDriverxj.h"
#include "..\MeAcqCtrExgDll\ExgDriverBciOpenxj.h"
#include "..\WifixjDll\WifiUtilityxj.h"

#include "AcqBoardConstant.h"
#include "MeBoard06SerialCytonDaisy.h"
#include "MeBoardxjWifiOBxjCytonDaisy.h"

#define MAX_CHANNELS 512

class AFX_EXT_CLASS CFaceBoardShim : public CAcqDriverxj {
public:
	CFaceBoardShim();
	CFaceBoardShim(int board_id,  BrainFlowInputParams params);
	~CFaceBoardShim();
public:
	std::string serialized_params;	//just for compatible, should not use;

	BrainFlowInputParams m_BfParams;
	int m_nBoardID;				   //HDWR_WIFI_OPENBCI_DAISY
	CHdwrConfigxj* m_pHdwrCnfg;

	CMeBoardxjWifiOBxjCytonDaisy* m_pWifiCytonDaisy; //we have a cytonDaisy!!
	CMeBoardxjWifiOBxjCyton* m_pWifiCyton;

	int m_nTotalChnl;// total_channels;
	double m_dSampleRate;

	//link to MEG
	//CExgDriverBciOpenxj* m_pExgDriver;
	CWifiUtilityxj* m_pWifiUtility;

 	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CStimTrigxj* m_pStimTrigxj;
	CDialog* m_pDlgParent;

	int m_nWorkMode;
	int m_nAcqStage;

	int m_nPauseReading;
	int m_bStopReadStatus;
 	int m_bStopReadData;

	CWinThread* m_pWiThreadReadSnsStat;
	CWinThread* m_pWnThOpenBciMonit;
	CWinThread* m_pWnThOpenBciRecord;

	//reading data
	int m_nReadStreamMode;
 

	CStringA m_DvcMsg;
public: //originally, static
	std::string *get_eeg_names(int board_id, int *len);

	int get_sampling_rate(int board_id);

	int get_package_num_channel(int board_id);
 	int get_timestamp_channel(int board_id);
 	int get_battery_channel(int board_id);
  	int get_num_rows(int board_id);

 	int *get_eeg_channels(int board_id, int *len);
 	int *get_emg_channels(int board_id, int *len);
 	int *get_ecg_channels(int board_id, int *len);
 	int *get_eog_channels(int board_id, int *len);
 	int *get_ppg_channels(int board_id, int *len);
 	int *get_eda_channels(int board_id, int *len);
 	int *get_accel_channels(int board_id, int *len);
 	int *get_analog_channels(int board_id, int *len);
 	int *get_gyro_channels(int board_id, int *len);
 	int *get_other_channels(int board_id, int *len);
 	int *get_temperature_channels(int board_id, int *len);
	int *get_resistance_channels(int board_id, int *len);

public:
	void reshape_data(int data_points, double *linear_buffer, double **output_buf);
 	int get_master_board_id();

	
	double **get_current_board_data(int num_samples, int *num_data_points);/// get latest collected data, doesnt remove it from ringbuffer
	int get_board_data_count();/// get number of packages in ringbuffer
	double **get_board_data(int *num_data_points);/// get all collected data and flush it from internal buffer
	
	int config_board(char *config);/// send string to a board, use it carefully and only if you understand what you are doing
	int resetChnl();
	int cleanDevice();
	CMeBoardxjWifiOBxj* getDevice(BOOL bInit);
	int setDriverDevice2BoardId(CHdwrConfigxj* pHdwrCnfg);
	int setParams2string(BrainFlowInputParams params);
	int clean();
	int registDeviceBoardInfoInfo(int nSet);
};


/*
we currently use the com to setup all OpenBci device and only use Wifi-shield to stream data;

// clang-format on

For some boards like OpenBCI Cyton, OpenBCI Ganglion, etc we cannot separate EMG, EEG, EDA and ECG and in this case 
we return exactly the same array for all these methods
If board has no such data these methods throw an exception with UNSUPPORTED_BOARD_ERROR exit code.

*/
