#pragma once
#include <float.h>

// define the basic types
#ifndef ME_INTEGER_STANDARD_TYPEDEFS
typedef unsigned long long	uint64;		// a 64 bit unsigned integer
typedef unsigned int		uint32;		// a 32-bit unsigned integer
typedef unsigned short int	uint16;		// a 16-bit unsigned integer
typedef unsigned char		uint8;		// an 8-bit unsigned integer
typedef signed long long	int64;		// a signed 64 bit integer
typedef signed int			int32;		// a signed 32-bit integer
typedef signed short int	int16;		// a signed 16-bit integer
typedef signed char			int8;		// a signed 8-bit integer
#endif

#define epsilonx 0.000001f

#define OPENBCI_WORKMODALITY_EEG 0
#define OPENBCI_WORKMODALITY_EKG 1 
#define OPENBCI_WORKMODALITY_EMG 2 

#define OPENBCI_EEGCHNL_MAX 32	   //16 x 2 = 32?
#define READBUFSZ_OPENBCI  330000 //=33*10000 big enough for better performance?


#define NCHAN_CYTON 8 
#define NCHAN_CYTON_DAISY 16 
#define NCHAN_GANGLION 4 

#define OPENBCI_DATAPKGSZ_33BYTES 33

#define BGN_BYTE 0xA0         //start byte - > header;
#define END_BYTE_STANDARD 0xC0 //stop byte->footer, version 1 only support this;
#define END_BYTE_ANALOG 0xC1
#define END_BYTE_MIN 0xC0      //version 2, 0xCX (where X is 0-F in hex)
#define END_BYTE_MAX 0xCF     //version 2, 0xCX (where X is 0-F in hex)
//#define END_BYTE_MAX 0xC6

#define MAX_EEG_CHNL_OPENBCI 16 //Cyton + daisy;

#define BOOT_TIME_OPENBCI 5000
#define DETECT_TIME_OPENBCI 500

#define OPENBCI_CMD_TIME 20 //For firmware v0 and v1 it is required that you allow a time delay (>10mS) when setting the channel and parameters
#define OPENBCI_CMD_TIMEMIN 10 //	As of v2.0.0, you may stack multiple channel settings together
#define OPENBCI_CMD_TIMEMAX 160 //For firmware v0 and v1 it is required that you allow a time delay (>10mS) when setting the channel and parameters
#define OPENBCI_CMD_TIMEWAIT 600 //experimental time;
#define OPENBCI_CMD_SETUPTIME 1000 //copy from Radio_config;

#define OPENBCI_DATA_TIME 8 //Sample rate = 125->250 Hz (sps) == 8->4 ms
#define OPENBCI_DATA_TIMEMIN  4 //Sample rate = 125->250 Hz (sps) == 8->4 ms
#define OPENBCI_DATA_TIMEMAX 16 //Sample rate = 125->250 Hz (sps) == 8->4 ms

#define MEACQMANAGE_DRIVER_OPENBCI _T("MeAcqDriverOpenBciConfigSection")

#define OPENBCI_CYTON_MSG_V0 ("OpenBCI V3 8bit Board\n Setting ADS1299 Channel Values\n ADS1299 Device ID : 0x3E \n LIS3DH Device ID : 0x33\n $$$")
#define OPENBCI_CYTON_MSG_V1 ("OpenBCI V3 16 channel\n ADS1299 Device ID: 0x3E\n LIS3DH Device ID: 0x33\n $$$")
#define OPENBCI_CYTON_MSG_V2 ("OpenBCI V3 8-16 channel\n ADS1299 Device ID: 0x3E\n LIS3DH Device ID: 0x33\n Firmware: v2.0.0\n $$$")

#define OPENBCI_CYTON_ERROR  ("Failure: Communications timeout - Device failed to poll Host$$$")

#define OPENBCI_TEST_SIGNAL_MSG ("Success: Configured internal test signal.$$$")


#define SD_CARD_LOGTIME_14SEC  'a' //14 SECONDS TEST;
#define SD_CARD_LOGTIME_5M  'A'
#define SD_CARD_LOGTIME_15M  'S'
#define SD_CARD_LOGTIME_30M  'F'
#define SD_CARD_LOGTIME_1HR  'G'
#define SD_CARD_LOGTIME_2HR  'H'
#define SD_CARD_LOGTIME_4HR  'J'
#define SD_CARD_LOGTIME_12HR  'K'
#define SD_CARD_LOGTIME_24HR  'L'

#define SD_CARD_LOGTIME_STOP  'j'

#define OPENBCI_STREAM_DATA_START  'b'
#define OPENBCI_STREAM_DATA_STOP  's'

#define OPENBCI_QUERY_REGISTER_SETTING  '?'
#define OPENBCI_RESET_BOARD  'v'

#define DAISY_MODULE_REMOVE 'c'
#define DAISY_MODULE_ATTACH 'C'


#define OPENBCI_NEWV2_CMDKEY  0xF0 // 0xF0
#define RFDUINO_DEVICE2DONGLE_STATUS  0x07

#define ADS1299_Vref 4.5
#define ADS1299_gain 24.0

static double eeg_scale = ADS1299_Vref / float((pow(2.0, 23.0) - 1)) / ADS1299_gain * 1000000.;
static double accel_scale = 0.002 / (pow(2.0, 4.0));


// final String command_startText = "x";
static char command_stop = 's';
static char command_startBinary = 'b';

static int OPENBCI_CMD_MAX = 16; //for cyton+daisy
static char ME_CMD_CHNL_TURN_ON[] = { '1', '2', '3', '4', '5', '6', '7', '8', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i' };
static char ME_CMD_CHNL_TURN_OFF[] = { '!', '@', '#', '$', '%', '^', '&', '*', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I' };

static char ME_CMD_CHNL_SETTING[] = { '1', '2', '3', '4', '5', '6', '7', '8',  'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I' };

enum ME_IMPEDANCE_CHNLTYPE
{	
	ME_OBI_NOCHNL = -1,
	ME_OBI_PCHNL = 0,
	ME_OBI_NCHNL,
	ME_OBI_BOTHPN
};

enum BoardModex
{
	DEFAULTx = 0,
	DEBUGx,
	ANALOGx,
	DIGITALx,
	MARKERx
};
//test SIGNAL CONTRO COMMENDS
#define TOTAL_TEST_SIGNAL_TYPE 6

#define ALLCHNL_CONNECT2INTGND  0 // '0'
#define ALLCHNL_1XAMP_SLOW_PULSE 1 // '-' 
#define ALLCHNL_1XAMP_FAST_PULSE 2 // '=' 
#define ALLCHNL_CONNECT2DC_SIGNAL 3 //'p' 
#define ALLCHNL_2XAMP_SLOW_PULSE  4 //'[' 
#define ALLCHNL_2XAMP_FAST_PULSE  5 //']' 

static unsigned char cTestSignalType[] = {
	'0',
	'-',
	'=',
	'p',
	'[',
	']'
};

static CStringA sTestSignalType[] = {
	"To inter GND(VDD-VSS",
	"1xAmp slow pulse",
	"1xAmp fast pulse",
	"DC signal",
	"2xAmp slow pulse",
	"2xAmp fast pulse"
};

#define SET_ALLCHNL2DEFAULT_SETTING  'd'
#define GET_ALLCHNL2DEFAULT_SETTING  'D'

//#define TOTAL_CHNL_GAIN_TYPE	7
#define CYTON_DAISY_GAIN_NUM 7
static int CytonDaisyGainx[] = { 1, 2, 4, 6, 8, 12, 24 };
 

#define CYTON_DAISY_ADSINPUT_TYPE_NUM   8
enum CYTON_ADSINPUT_TYPE
{
	ADSINPUT_NORMAL = 0, //(default)
	ADSINPUT_SHORTED,
	ADSINPUT_BIAS_MEAS,
	ADSINPUT_MVDD,
	ADSINPUT_TEMP,
	ADSINPUT_TESTSIG,
	ADSINPUT_BIAS_DRP,
	ADSINPUT_BIAS_DRN,
};
static CStringA CytonAdsInputTypex[] = {
	"ADSI Normal",
	"ADSI Shorted",
	"ADSI BIAS Meas",
	"ADSI MVDD",
	"ADSI Temp",
	"ADSI Test Signals",
	"ADSI BIAS DRP",
	"ADSI BIAS DRN"
};


//maximum different values for the different settings (Power Down, Gain, Input Type, BIAS, SRB2, SRB1) of
//refer to page 44 of ADS1299 Datasheet: http://www.ti.com/lit/ds/symlink/ads1299.pdf
struct cmds4ChnlSet
{
	BYTE cHeader = 'x';

	BYTE cChnl = 1; //(1,2,3,4,5,6,7,8, )
	BYTE cPowerDown = '1'; // Power Down :: (0)ON (default) (1)OFF
	BYTE cGain = '6';// Gain :: (0) x1, (1) x2, (2) x4, (3) x6, (4) x8, (5) x12, (6) x24 (default)
	BYTE cInpType = '7'; // Channel Input :: (0)Normal Electrode Input (default), (1)Input Shorted, 
	//(2)Used in conjunction with BIAS_MEAS, (3)MVDD for supply measurement, 
	//(4)Temperature Sensor, (5)Test Signal, (6)BIAS_DRP ... positive electrode is driver,
	//(7)BIAS_DRN ... negative electrode is driver
	BYTE cBias = '1';// BIAS :: (0) Yes (remove from BIAS), (1) No (include in BIAS, default)
	BYTE cSrb2 = '1';// SRB2 :: (0) Open (disconnect this inp0ut from SRB2), (1) Closed (connect this input to SRB2 (default);
	BYTE cSrb1 = '1';  // SRB1 :: (0) Disconnect ALL N inputs from SRB1 (default), (1) Connect ALL N inputs to SRB1

	BYTE cFooter = 'X';
}; //P pin->up raw pin (SRB1); N pin -> bottom raw pin (SRB2)


#define OPENBCI_DRVWORK_UNKNOWN      0
#define OPENBCI_DRVWORK_FINDHDWR     1
#define OPENBCI_DRVWORK_READY2READ     2
#define OPENBCI_DRVWORK_READSNSSTAT     3
#define OPENBCI_DRVWORK_READ2STREAMDATA   4


enum  OPENBCI_ACQ_STAGEX {
	OPENBCI_ACQ_STAGE_NOTBGN = -1,

	OPENBCI_ACQ_STAGE_PORT_READY,
	OPENBCI_ACQ_STAGE_PORT_OPENING,
	OPENBCI_ACQ_STAGE_PORT_OPENED,

	OPENBCI_ACQ_STAGE_HDWR00,
	OPENBCI_ACQ_STAGE_HDWR_FINDING,
	OPENBCI_ACQ_STAGE_HDWR_FOUND,

	OPENBCI_ACQ_STAGE_AUTOSTART00,
	OPENBCI_ACQ_STAGE_AUTOSTARTING,
	OPENBCI_ACQ_STAGE_AUTOSTARTED,

	OPENBCI_ACQ_STAGE_FIELDZERO00,
	OPENBCI_ACQ_STAGE_FIELDZEROING,
	OPENBCI_ACQ_STAGE_FIELDZEROED,

	OPENBCI_ACQ_STAGE_CALIBRATEO00,
	OPENBCI_ACQ_STAGE_CALIBRATING,
	OPENBCI_ACQ_STAGE_CALIBRATED,

	OPENBCI_ACQ_STAGE_SENSAXIS00,
	OPENBCI_ACQ_STAGE_SENSAXISING,
	OPENBCI_ACQ_STAGE_SENSAXISED,



	OPENBCI_ACQ_STAGE_READY2ACQ,

	OPENBCI_ACQ_STAGE_MONITORING,
	OPENBCI_ACQ_STAGE_MONITORDONE,

	OPENBCI_ACQ_STAGE_RECORDING,
	OPENBCI_ACQ_STAGE_RECORDDONE,

	OPENBCI_ACQ_STAGE_ACQ_COMPLETED

};

enum  OPENBCI_READSTREAM_MODE
{
	READSTREAM0FAST = 0,
	READSTREAM1BASIC,
	READSTREAM2STD,
	READSTREAM3PROF,

};

#define IMPEDANCE_MEASURE_DURATION_MIN 1000

static double minImpedance = DBL_MAX;
static double maxImpedance = -DBL_MAX;

inline int interpret24bitAsInt32(byte* byteArray)
{
	//little endian
	int newInt = (
		((0xFF & byteArray[0]) << 16) |
		((0xFF & byteArray[1]) << 8) |
		(0xFF & byteArray[2])
		);
	if ((newInt & 0x00800000) > 0) {
		newInt |= 0xFF000000;
	} else {
		newInt &= 0x00FFFFFF;
	}
	return newInt;
}

inline int interpret16bitAsInt32(byte* byteArray)
{
	int newInt = (
		((0xFF & byteArray[0]) << 8) |
		(0xFF & byteArray[1])
		);
	if ((newInt & 0x00008000) > 0) {
		newInt |= 0xFFFF0000;
	} else {
		newInt &= 0x0000FFFF;
	}
	return newInt;
}

// copypasted from OpenBCI_JavaScript_Utilities
inline int cast_24bit_to_int32(unsigned char *byte_array) //int32_t
{
	int prefix = 0;
	if (byte_array[0] > 127) {
		prefix = 255;
	}
	return (prefix << 24) | (byte_array[0] << 16) | (byte_array[1] << 8) | byte_array[2];
}

inline int  cast_16bit_to_int32(unsigned char *byte_array) //int32_t
{
	int prefix = 0;
	if (byte_array[0] > 127) {
		prefix = 65535;
	}
	return (prefix << 16) | (byte_array[0] << 8) | byte_array[1];
}

inline unsigned int cast_16bit_to_uint32(unsigned char *byte_array) //uint32_t
{
	return  (byte_array[0] << 8) | (byte_array[1]);
}

// stream packet data (one sensor)
struct OpenBCIStreamEEGData {
	BYTE  mEEGChannel[3];

	// Convert 24 bit integer to 32 bit integer
	int32 GetValue(){ //const
	
		int32 newInt = (
			((0xFF & mEEGChannel[0]) << 16) |
			((0xFF & mEEGChannel[1]) << 8) |
			(0xFF & mEEGChannel[2])
			);

		if ((newInt & 0x00800000) > 0) {
			newInt |= 0xFF000000;
		} else {
			newInt &= 0x00FFFFFF;
		}

		return newInt;
	}
};

// accelerometer stream packet data
struct OpenBCIStreamAccData {
	BYTE mAccelerationChannel[2]; //original char

	// Convert 16 bit integer to 32 bit integer
	int32 GetValue(){ //const
	
		int newInt = (
			((0xFF & mAccelerationChannel[0]) << 8) |
			(0xFF & mAccelerationChannel[1])
			);

		if ((newInt & 0x00008000) > 0) {
			newInt |= 0xFFFF0000;
		} else {
			newInt &= 0x0000FFFF;
 		}

		return newInt;
	}
};

// the complete stream packet
struct OpenBciCyton8c3aPacket {
	//static char GetProtocolHeader() { return (unsigned char)0xA0; }
	//static char GetProtocolFooter() { return (unsigned char)0xC0; }

	// The packet data:

	BYTE mHeader;			// header byte
	BYTE mSampleNumber;		// increasing sample number 0->127 || -128->0

	// 8X EEG Data
	OpenBCIStreamEEGData mSensors[8]; // int24 data

	// Accelerometer Data
	OpenBCIStreamAccData mAcceleration[3]; // int16 data (x=left,y=up,z=fwd)?

	BYTE mFooter;			// Footer byte

	bool Verify() {
		return ((0xA0 == mHeader) && (0xC0 == mFooter));  
	}
	bool VerifyFcx() {
		return ((0xA0 == mHeader) && (0xC0 & 0xF0) == (mFooter & 0xF0));  //Byte 33: 0xCX where X is 0-F in hex
	}
	BYTE GetSampleNumber() const { return mSampleNumber; }
}; //=1+1+3x8+2x3+1 = 33 bytes
//OpenBCi 8 channels = 33 bytes (firmware v3, fixed)
//OpenBci 16 channel = 66 bytes (firmware v3, fixed)//not 57 byte 

static int DATAMODE_BIN = 2;
static int DATAMODE_BIN_WAUX = 1;  //switched to this value so that receiving Accel data is now the default
typedef struct PACKETStructX {
	unsigned char	  readstate;
	unsigned int 	  extract_pos;
	unsigned int 	  info;
	unsigned int 	  requestedinfo;
	unsigned int 	  chn;
	unsigned char     number;
	unsigned char     old_number;
	unsigned char     switches;
	unsigned char     aux;

	int				  nSyncLoss; //by jing
	int				  nParsedChnl; //by jing
	int prevSampleIndex;
	int serialErrorCounter;
	int werePacketsDroppedSerial;
	int numPacketsDroppedSerial;
	int localByteCounter;
	int localChannelCounter;
	byte localAdsByteBuffer[3];// = { 0, 0, 0 };
	byte localAccelByteBuffer[2];// = { 0, 0 };
	int prefered_datamode; //
	int validAuxValues[3];// = { 0, 0, 0 };
	boolean freshAuxValuesAvailable[3];// = { false, false, false };
	boolean freshAuxValues = false;
	int nAuxValues;
	boolean isNewDataPacketAvailable = false;

	unsigned int      buffer[OPENBCI_EEGCHNL_MAX * 2];
	unsigned int      tempbuf[OPENBCI_EEGCHNL_MAX * 2];
} PACKETStructX;

struct OPENBCIPARAMV1{	//EEG openBci;
 	int nChnl;
	int bPowerDown;
	int nGain;
	int nInputType;
	CString sInputType;
	int bWithinBias;
	int bInput2Srb2;
	int bAllNs2Srb1;
	double dLatency;

	int bImpdnChking;
	ME_IMPEDANCE_CHNLTYPE	nImpChnl;
	int nImpdnSignalOn;

	CString sReadOut;
	int nListID;
	void* pAcqChnl;

	OPENBCIPARAMV1() {
		pAcqChnl = NULL;
		reset();
	}

	int reset()
	{
		nChnl = 0;
		bPowerDown = false;
		nGain = 6; //=24;
		nInputType = ADSINPUT_NORMAL;
		sInputType = CytonAdsInputTypex[nInputType];
		bWithinBias = true;
		bInput2Srb2 = true;
		bAllNs2Srb1 = false;
		dLatency = 0;

		bImpdnChking = false;
		nImpChnl = ME_OBI_PCHNL;

		sReadOut.Empty();
		//nListID = -1;

		return true;
	}

};// OPENBCIPARAMV1;


class  AFX_EXT_CLASS CExgCommandOpenBci {
public:
	CExgCommandOpenBci();
	~CExgCommandOpenBci();
};


/*
//copy from GUI
const int nEEGValuesPerPacket = 8; //defined by the data format sent by cyton boards
const int nAuxValuesPerPacket = 3; //defined by the data format sent by cyton boards
//const CDataPacketADS1299 rawReceivedDataPacket;
//const CDataPacketADS1299 missedDataPacket;
//const CDataPacketADS1299 dataPacket;

const  int fsHzSerialCyton = 250;  //sample rate used by OpenBCI board...set by its Arduino code
const  int fsHzSerialCytonDaisy = 125;  //sample rate used by OpenBCI board...set by its Arduino code
const  int fsHzWifi = 1000;  //sample rate used by OpenBCI board...set by its Arduino code
//const  float ADS1299_Vref = 4.5f;  //reference voltage for ADC in ADS1299.  set by its hardware
//const float ADS1299_gain = 24.0;  //assumed gain setting for ADS1299.  set by its Arduino code
const float openBCI_series_resistor_ohms = 2200; // Ohms. There is a series resistor on the 32 bit board.
const float scale_fac_uVolts_per_count = ADS1299_Vref / ((float)(pow(2, 23) - 1)) / ADS1299_gain  * 1000000.f; //ADS1299 datasheet Table 7, confirmed through experiment
const  float scale_fac_accel_G_per_count = 0.002 / ((float)pow(2, 4));  //assume set to +/4G, so 2 mG per digit (datasheet). Account for 4 bits unused
//const  float scale_fac_accel_G_per_count = 1.0;  //to test stimulations  //final float scale_fac_accel_G_per_count = 1.0;
const  float leadOffDrive_amps = 6.0e-9;  //6 nA, set by its Arduino code



static CStringA command_stop = "s";
static CStringA command_startText = "x";
static CStringA command_startBinary = "b";
static CStringA command_startBinary_wAux = "n";
static CStringA command_startBinary_4chan = "v";
static CStringA command_activateFilters = "F";
static CStringA command_deactivateFilters = "g";
static CStringA command_deactivate_channel[]  = { "1", "2", "3", "4", "5", "6", "7", "8" };
static CStringA command_activate_channel[] = { "q", "w", "e", "r", "t", "y", "u", "i" };
static CStringA command_activate_leadoffP_channel[] = { "!", "@", "#", "$", "%", "^", "&", "*" };  //shift + 1-8
static CStringA command_deactivate_leadoffP_channel[] = { "Q", "W", "E", "R", "T", "Y", "U", "I" };   //letters (plus shift) right below 1-8
static CStringA command_activate_leadoffN_channel[] = { "A", "S", "D", "F", "G", "H", "J", "K" }; //letters (plus shift) below the letters below 1-8
static CStringA command_deactivate_leadoffN_channel[] = { "Z", "X", "C", "V", "B", "N", "M", "<" };   //letters (plus shift) below the letters below the letters below 1-8
static CStringA command_biasAuto = "`";
static CStringA command_biasFixed = "~";


typedef enum {
EEMAGINE_SDK_CHANNEL_TYPE_REFERENCE,
EEMAGINE_SDK_CHANNEL_TYPE_BIPOLAR,
EEMAGINE_SDK_CHANNEL_TYPE_ACCELEROMETER,
EEMAGINE_SDK_CHANNEL_TYPE_GYROSCOPE,
EEMAGINE_SDK_CHANNEL_TYPE_MAGNETOMETER,
EEMAGINE_SDK_CHANNEL_TYPE_TRIGGER,
EEMAGINE_SDK_CHANNEL_TYPE_SAMPLE_COUNTER,
EEMAGINE_SDK_CHANNEL_TYPE_IMPEDANCE_REFERENCE,
EEMAGINE_SDK_CHANNEL_TYPE_IMPEDANCE_GROUND,
} eemagine_sdk_channel_type;
enum EState
{
STATE_DISCONNECTED,		// startup state
STATE_IDLE,				// connected, but doing nothing
STATE_STREAMING,		// streaming data (main mode)
STATE_TEST,				// test mode (depends on the device, for BCIs this it impedance test)
STATE_TIMEOUT,			// device didn't send any data for too long
STATE_ERROR,			// some known error happened // TODO maybe implement getter for error message
};
*/






//
//	OpenBciCyton8cPkg* pEonly = NULL;   //EEG only;

//struct OpenBciCyton8cPkg {
//	//static char GetProtocolHeader() { return (unsigned char)0xA0; }
//	//static char GetProtocolFooter() { return (unsigned char)0xC0; }
//
//	// The packet data:
//
//	BYTE mHeader;			// header byte
//	BYTE mSampleNumber;		// increasing sample number 0->127 || -128->0
//
//	// 8X EEG Data
//	OpenBCIStreamEEGData mSensors[8]; // int24 data
//
//	// Accelerometer Data may be optional
//	//OpenBCIStreamAccData mAcceleration[3]; // int16 data
//
//	BYTE mFooter;			// Footer byte
//
//	bool Verify()
//	{
//		return ((0xA0 == mHeader) && (0xC0 == mFooter));
//	}
//
//	BYTE GetSampleNumber() const { return mSampleNumber; }
//}; //=1+1+3x8+1 = 27 bytes; //+2x3
//
//

//
//// define the __cdecl 
//#if (CORE_COMPILER == CORE_COMPILER_MSVC)
//#define CORE_CDECL __cdecl
//#else
//#define CORE_CDECL
//#endif
//
//#define CORE_INVALIDINDEX32		0xFFFFFFFF
//#define CORE_INVALIDINDEX64		0xFFFFFFFFFFFFFFFF
//#define CORE_INVALIDINDEX16		0xFFFF
//#define CORE_INVALIDINDEX8		0xFF
//
//#define CORE_INT64_MAX			9223372036854775807L
//#define CORE_UINT64_MAX			0xFFFFFFFFFFFFFFFF
//#define CORE_INT32_MAX			2147483647
//#define CORE_UINT32_MAX			0xFFFFFFFF
//#define CORE_INT16_MAX			32767
//#define CORE_UINT16_MAX			0xFFFF
//#define CORE_FLOAT_MAX			FLT_MAX
//
////enum EState {
////	HWSTATE_DISABLED,
////	HWSTATE_INACTIVE,
////	HWSTATE_ENTERING,
////	HWSTATE_ACTIVE,
////	HWSTATE_EXITING
////};
//
//// stream packet data (one sensor)
//struct OpenBCIStreamEEGData {
//	char mEEGChannel[3];
//
//	// Convert 24 bit integer to 32 bit integer
//	int32 GetValue() const
//	{
//		int32 newInt = (
//			((0xFF & mEEGChannel[0]) << 16) |
//			((0xFF & mEEGChannel[1]) << 8) |
//			(0xFF & mEEGChannel[2])
//			);
//
//		if ((newInt & 0x00800000) > 0) {
//			newInt |= 0xFF000000;
//		} else {
//			newInt &= 0x00FFFFFF;
//		}
//
//		return newInt;
//	}
//};
//
//// accelerometer stream packet data
//struct OpenBCIStreamAccData {
//	char mAccelerationChannel[2];
//
//	// Convert 16 bit integer to 32 bit integer
//	int32 GetValue() const
//	{
//		int newInt = (
//			((0xFF & mAccelerationChannel[0]) << 8) |
//			(0xFF & mAccelerationChannel[1])
//			);
//
//		if ((newInt & 0x00008000) > 0) {
//			newInt |= 0xFFFF0000;
//		} else {
//			newInt &= 0x0000FFFF;
//		}
//
//		return newInt;
//	}
//};
//
//// the complete stream packet
//struct OpenBciCyton8c3aPacket {
//	static char GetProtocolHeader() { return (unsigned char)0xA0; }
//	static char GetProtocolFooter() { return (unsigned char)0xC0; }
//
//	// The packet data:
//
//	char mHeader;			// header byte
//	char mSampleNumber;		// increasing sample number 0->127 || -128->0
//
//	// 8X EEG Data
//	OpenBCIStreamEEGData mSensors[8]; // int24 data
//
//	// Accelerometer Data
//	OpenBCIStreamAccData mAcceleration[3]; // int16 data
//
//	char mFooter;			// Footer byte
//
//	bool Verify() { return (mHeader == GetProtocolHeader() && mFooter == GetProtocolFooter()); }
//
//	char GetSampleNumber() const { return mSampleNumber; }
//}; //=1+1+3x8+2x3+1 = 33 bytes


//
//#include <wchar.h>

//engine/core/config
//
//// compilers
//#define CORE_COMPILER_MSVC			0x01
//#define CORE_COMPILER_GCC			0x04
//
//// finds the compiler type and version
//#if (defined(__GNUC__) || defined(__GNUC) || defined(__gnuc))
//#define CORE_COMPILER CORE_COMPILER_GCC
//#define CORE_COMPILERVERSION __VERSION__
//#elif defined _MSC_VER
//#define CORE_COMPILER CORE_COMPILER_MSVC
//#define CORE_COMPILERVERSION _MSC_VER
//#else
//// unsupported compiler!
//#endif
//
//
//// disable conversion compile warning
//#if (CORE_COMPILER == CORE_COMPILER_MSVC)
//#pragma warning (disable : 4244)	// conversion from 'double' to 'float', possible loss of data
//#pragma warning (disable : 4800)	// 'int' : forcing value to bool 'true' or 'false' (performance warning)
//#pragma warning (disable : 4324)	// structure was padded due to __declspec(align())
//#pragma warning (disable : 4714)	// __forceinline function not expanded									  
//#pragma warning (disable : 4996)	// sprintf (etc) was declared deprecated (Visual Studio 2005)
//#pragma warning (disable : 4068)	// unknown pragma (for OpenMP support that isn't recognised by .NET 2003)
//#pragma warning (disable : 4100)	// unreferenced formal parameter
//#pragma warning (disable : 4251)	// class 'type' needs to have dll-interface to be used by clients of class 'type2'
//#pragma warning (disable : 4103)	// alignment changed after including header, may be due to missing #pragma pack(pop)
//#pragma warning (disable : 4530)	// C++ exception handler used, but unwind semantics are not enabled. Specify /EHsc (Visual Studio 2008)
//#endif