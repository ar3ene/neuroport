#pragma once
#include <stdio.h>
#include <string>
#include <iostream>
#include <vector>

#include "..\SerialPortxjDll\MegSerialPortxj.h" //NeuromoreSerialPort.h"
#include "..\SerialPortxjDll\FaceMegSerialPortxj.h"
#include "..\CommonSnsElectricDll\EEGelectrodexj.h"
#include "..\CommonSnsElectricDll\ManageEelectrodesxj.h"
#include "..\CommonToolDll\NeuromoreSensor.h" //NeuromoreSensor.h"
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\CommonToolDll\MeColor.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonHardwareMesDll\HdwrConfigxj.h"

using namespace std;


#define QSPNKV1_SNS_STATUS     '#'     //QuSpin datatype, sensor status;from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). Figure 1 shows the sensor stream during firmware boot up.
#define QSPNKV1_RSPNS_MSG      '#'     //QuSpin datatype, response message;
#define QSPNKV1_LED_INDICATOR  '|'     //LED indicators (|10 is Laser Off, |11 is Laser On, |20/|21 is Cell Temperature Lock Off/On, |30/|31 is Laser Lock Off/On, |40/|41 is Field Zero Off/On, and |50/|51 indicates Master/Slave sensor).
#define QSPNKV1_OPM_PARAMETER  '~'     //~04 is cell temp error, ~05 is cell temp control voltage, ~07 is Bz field,~08 is By field, ~09 is B0 field). To convert the raw field values, subtract 32768 from the 7-digit number following the two digit identifier. For example, ~0733582.50 = (33582.50 ?32768) = 814.5 pT applied Bz field  
#define QUSPINV1_DATASTRM_BGN  '!'     //24-bit numbers shown in Figure 6). To convert the raw output to pT, subtract 8388608 and then multiply by 0.01.  For example, !8400953 = (8400953 ?8388608 ) x 0.01 = 123.45

#define QUSPINV1_DATAPKGSZ_10BYTES  10	//!1234567\r\n
#define QUSPIN_MEG_CHNL_MAX 32	   //16 x 2 = 32?
#define READBUFSZ_QUSPIN    330000 //=33*10000 big enough for better performance?
#define SNS_SIZE4INTEGRATE   1000 //=33*10000 big enough for better performance?

#define BOOT_TIME_QUSPINV1 5000	  //experimental time, too small, too big are troublesome;
#define DETECT_TIME_QUSPINV1 100

#define QUSPIN_CMD_TIME 20
#define QUSPIN_CMD_TIME_MIN 10
#define QUSPIN_CMD_TIME_MAX 200

#define QUSPIN_DATA_TIME 10
#define QUSPIN_DATA_TIME_MIN 0
#define QUSPIN_DATA_TIME_MAX 20

#define QSPN_DRVWORK_UNKNOWN      0
#define QSPN_DRVWORK_FINDHDWR     1
#define QSPN_DRVWORK_READY2READ     2
#define QSPN_DRVWORK_READSNSSTAT     3
#define QSPN_DRVWORK_READ2STREAMDATA   4
 
#define MEACQMANAGE_DRIVER_QUSPIN _T("MeAcqDeviceQuSpinV1ConfigSection")

 
enum  QUSPIN_ACQ_STAGEX
{
	QSPN_ACQ_STATE_NOTBGN = -1,

	QSPN_ACQ_STATE_PORT_READY,
	QSPN_ACQ_STATE_PORT_OPENING,
	QSPN_ACQ_STATE_PORT_OPENED,

	QSPN_ACQ_STATE_HDWR00,
	QSPN_ACQ_STATE_HDWR_FINDING,
	QSPN_ACQ_STATE_HDWR_FOUND,
 
	QSPN_ACQ_STATE_AUTOSTART00,
	QSPN_ACQ_STATE_AUTOSTARTING,
	QSPN_ACQ_STATE_AUTOSTARTED,
 
	QSPN_ACQ_STATE_FIELDZERO00,
	QSPN_ACQ_STATE_FIELDZEROING,
	QSPN_ACQ_STATE_FIELDZEROED,
 
	QSPN_ACQ_STATE_CALIBRATEO00,
	QSPN_ACQ_STATE_CALIBRATING,
	QSPN_ACQ_STATE_CALIBRATED,
 
	QSPN_ACQ_STATE_SENSAXIS00,
	QSPN_ACQ_STATE_SENSAXISING,
	QSPN_ACQ_STATE_SENSAXISED,



	QSPN_ACQ_STATE_READY2RECORD,
	QSPN_ACQ_STATE_RECORDING,
	QSPN_ACQ_STATE_RECORDDONE,

 	QSPN_ACQ_STATE_ACQ_COMPLETED

};

enum  QuSpinMagAnalogOutGains
{
	QspAnaOutGain033 = 0,
	QspAnaOutGain1,
	QspAnaOutGain3,
};

enum  QuSpinSensitiveAxis
{
	QuSpinSensitiveAxisNone = -1,
	QuSpinSensitiveAxisYZ = 0,
	QuSpinSensitiveAxisZ,
	QuSpinSensitiveAxisY,
};


enum QspLedIndict {
	LedEmpt = 0,

	LedIndicator = '|',

	LaserOff = '10',
	LaserOn = '11',

	CellTempLockOff = '20',
	CellTempLockOn = '21',

	LaserLockOff = '30', 
	LaserLockOn = '31',

	FieldZeroOff = '40',
	FieldZeroOn = '41',

	MasterSns = '50',
	SlaveSns = '51'

};

enum QspOpmParam {
	OpmEmpty = 0,

	OpmParamKey = '~',

	CellTempError = '04',
	CellTempCtrlVoltage = '05',

	BzField = '07',
	ByField = '08',
	B0field = '09'
 
};
struct QuspinMagDataV1 {
	unsigned char cKey; //== "!'
	unsigned char cData[3]; //24 bits == 3 bytes;
};

struct Quspin4DataType {
	DWORD uVersion;
	CStringA snsStatMsg; //'#' 
	QspLedIndict Led; // "|"
	QspOpmParam opmParam; // "~"
	QuspinMagDataV1 magSignal;
};

enum ME_SNS_STATX
{
	ME_SNS_STATX_UNKOWN = -1,
	ME_SNS_STATX_NO_OFF = 0,
	ME_SNS_STATX_YES_ON = 1,
	ME_SNS_STATX_ON_GOING = 2

};
struct QZFM4DTParamV1 {
	DWORD uVersion;
 
	//a set of state
	CStringA sStatus;	  //sensor status
	CStringA sRspMsg;	  //response message;

	int nBootStart;		//# -1, 0, 1
	int nBootDspLoad;
	int nBootInit;
 	int nLedMasterSlaveSns;

	int nAutoStarting;
	int nAutoStarted;

	int nCellHeating;
	CStringA sHeatTemperature;

	int nLedLaserOffOn;
	int nLedCellTempLockOffOn;
	int nLedLaserLockOffOn;
 
	int nOpmCellTempError;	//
	double dCellTempError;
	int nOpmCellTempCtlVtg;
	double dCellTempCtlVtg;

	int nLedZeroFieldOffOn;
	int nLedFieldZeroing;  //indicating;
	int nSensitiveAxis;  //indicating;
 
	int nFieldZeroXYZ;  //indicating;

	int nOpmFieldB0;  //To convert the raw field values, subtract 32768 from the 7-digit number following the two digit identifier. For example, ~0733582.50 = (33582.50 ?32768) = 814.5 pT applied Bz field
	double dOpmFieldB0;

	int nOpmFieldBy;
	double dOpmFieldBy;
  
	int nOpmFieldBz;
	double dOpmFieldBz;


	int    nMagSignalStream; //To convert the raw output to pT, subtract 8388608 and then multiply by 0.01.  For example, !8400953 = (8400953 ?8388608 ) x 0.01 = 123.45 pT.
	double dMagSignal; //To convert the raw output to pT, subtract 8388608 and then multiply by 0.01.  For example, !8400953 = (8400953 ?8388608 ) x 0.01 = 123.45 pT.

	CString sRead4show;

	CMegSerialPortxj* pCom2Qzfm;// one port one channel? 
	unsigned char	  ucBuf[READBUFSZ_QUSPIN]; //=COMREADERBUFLEN, READBUFSZ_OPENBCI
	
	//status reading
	CStringA sDvcMsg;
	CStringA sTmp;
	DWORD nStatRead;
	DWORD nStatPos;

	//stream data;
	BOOL m_bFirstSample4Record;
	DWORD nBufPos4Read;
	DWORD nBufPos4Parse;
	unsigned _int64  nParsPkg2Chnl;// outpos, processed, sent;

	void* pAcqChnl;

	int nListID;

	QZFM4DTParamV1()
	{
		pAcqChnl = NULL;

 		reset();
	}

	int reset()
	{
		uVersion = 1;
 
		nBootStart = ME_SNS_STATX_NO_OFF;
		nBootDspLoad = ME_SNS_STATX_NO_OFF;
		nBootInit = ME_SNS_STATX_NO_OFF;

		nLedLaserOffOn = ME_SNS_STATX_NO_OFF;
		nLedCellTempLockOffOn = ME_SNS_STATX_NO_OFF;
		nLedLaserLockOffOn=ME_SNS_STATX_NO_OFF;
		nLedZeroFieldOffOn=ME_SNS_STATX_NO_OFF;
		nLedMasterSlaveSns=ME_SNS_STATX_NO_OFF;

		nOpmCellTempError=ME_SNS_STATX_NO_OFF;	//
		nOpmCellTempCtlVtg=ME_SNS_STATX_NO_OFF;
		dCellTempError = 0;
		dCellTempCtlVtg = 0;

		nOpmFieldBz=ME_SNS_STATX_NO_OFF;
		nOpmFieldBy=ME_SNS_STATX_NO_OFF;
		nOpmFieldB0=ME_SNS_STATX_NO_OFF;  
		dOpmFieldB0 = 0;
		dOpmFieldBy = 0;
		dOpmFieldBz = 0;
 
		nSensitiveAxis = QuSpinSensitiveAxisNone;

		nMagSignalStream=ME_SNS_STATX_NO_OFF; 
 
		pCom2Qzfm = NULL;

		nListID = -1;
 		return true;
	}
};
 
struct QZFM4DTreadV1
{
	CMegSerialPortxj* pCom2Qzfm;// one port one channel? 
	unsigned char	  ucBuf[READBUFSZ_QUSPIN]; //=COMREADERBUFLEN, READBUFSZ_OPENBCI

	BOOL clearflag = false;
	string sBootStat = "Sensor Power ON";
	vector<int> nLedIndicator;// (5, 0);
	vector<double> dOpmParameter;// (5, 0.0);
	vector<double> dMagData;

	QZFM4DTreadV1()
	{
		reset();// ZeroMemory(ucBuf, READBUFSZ_QUSPIN);
	}
	int reset()
	{
		ZeroMemory(ucBuf, READBUFSZ_QUSPIN);
		clearflag = true;
		sBootStat.clear();
		nLedIndicator.clear();
		dOpmParameter.clear();
		dMagData.clear();
		for (int i = 0; i < 5; i++) {
			nLedIndicator.push_back(-1);  
			dOpmParameter.push_back(0.0);
		}
	 
	}

};

//big ending;
inline int quspin24bit_to_int32B(unsigned char *byte_array) //int32_t
{
	int prefix = 0;
	if (byte_array[0] > 127) {
		prefix = 255;
	}
	return (prefix << 24) | (byte_array[0] << 16) | (byte_array[1] << 8) | byte_array[2];
}

//small ending;
inline int quspin24bit_to_int32S(unsigned char *byte_array) //int32_t
{
	int prefix = 0;
	if (byte_array[2] > 127) {
		prefix = 255;
	}
	return (prefix << 24) | (byte_array[2] << 16) | (byte_array[1] << 8) | byte_array[0];
}


static std::string QDRpend;   

inline int QspnDataDecrypt(char *data, int data_l, string &status, vector<int> &indicator,
				  vector<double> &parameter, vector<double> &data_read, long buf_size, long &write_ptr)
{
	QDRpend.clear();// empty();//add by jing 

	int cursor = 0;
	TCHAR str[501];
	if (data_l == 0)
		return false;
	wsprintf(str, _T("%hs"), data);
	OutputDebugString(str);
	while (cursor < data_l) {

		QDRpend += data[cursor];
		cursor++;
	}
	bool flag = true;
	while (flag) {
		if (QDRpend[0] != '#' && QDRpend[0] != '~' && QDRpend[0] != '|' && QDRpend[0] != '!')
			QDRpend.erase(QDRpend.begin());
		std::size_t found = QDRpend.find("\r\n");
		if (found != std::string::npos) {
			switch (QDRpend[0]) {
				case '#': 	//Boot on
					{
						status.assign(QDRpend.begin(), QDRpend.begin() + found);
						QDRpend = QDRpend.substr(found + 2);
						break;
					}
				case '|': 		//LED indicator;
					{
						std::string temp;
						temp.assign(QDRpend.begin() + 1, QDRpend.begin() + found);
						if ((int)temp[0] - '9' <= 0) {
							indicator[(int)(temp[0] - '0') - 1] = (int)(temp[0] - '0') * 10 + (int)(temp[1] - '0');
						}
						QDRpend = QDRpend.substr(found + 2);
						break;
					}
				case '~': 		//OPM parameters;
					{
						int type = QDRpend[2] - '0';
						std::string temp;
						temp.assign(QDRpend.begin() + 3, QDRpend.begin() + found);
						if (type < 10) {
							if (type < 7) {
								parameter[type - 4] = (stod(temp) - 8388608) / 524288;
							} else {
								parameter[type - 5] = stod(temp) - 32768;
							}
						}
						QDRpend = QDRpend.substr(found + 2);
						break;
					}
				case '!': 	  //21-bit data
					{
						std::string temp;
						temp.assign(QDRpend.begin() + 1, QDRpend.begin() + found);
						if (temp.find("\n"))
							data_read.push_back((double)((stod(temp) - 8388608) / 100));
						//if (write_ptr == buf_size - 1) {
						//	write_ptr = 0;
						//}
						//else
						//	write_ptr++;
						QDRpend = QDRpend.substr(found + 2);
						break;
					}
			}
		} else {
			flag = false;
		}
	}

	return true;
}


class    AFX_EXT_CLASS CQuSpinDevice : public CHardWareInfoxj {
public:
	CQuSpinDevice();
	~CQuSpinDevice();
public:

public:
	int configure(CHdwrConfigxj* pHwConfig);
	int addAcgSns(int nID, QZFM4DTParamV1* pQzfm);
	int makeAcgSns(DEVICE_LINK_TYPE nDeviceType);
	int acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial);

	int cleanSns();
};

//void setSensorParam(CMeAcgChannelxj* sensor); 

//enum QspAcqState {
//	QspnStageUnknown = -1,
//	QspnBootupStatMsg = 0,
//	QspnLedIndictCheck,
//	QspnOpmParamReadout,
//	QspnMagStream
//};
