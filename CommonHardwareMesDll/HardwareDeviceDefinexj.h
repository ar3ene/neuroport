#pragma once
#include "../CommonDIDllxj/Fiducialxj.h"	
#include "../CommonSnsElectricDll/EEGelectrodexj.h" 
#include "../CommonSnsElectricDll/StimTrigxj.h"
#include "../CommonSnsElectricDll/MisceSnsrxj.h"
#include "..\CommonSnsMagneticDll\MegOpmxj.h"
#include "..\CommonSnsMagneticDll\MEGSensorxj.h" //'MEGSensorxj.h"
#include "..\CommonSnsElectricDll\SensorAcceleratorxj.h"

//24bit integer typically used in digitization;
#define INT24B_MIN  ?8388608
#define INT24B_MAX  8388607

#define UINT24B_MIN  0
#define UINT24B_MAX  16777215


#define MAX_ME_CHNL 499

#define ACQCHNL_RE_ORDER_EXCHANGE 0
#define ACQCHNL_RE_ORDER_SET_POS  1

#define WMU_MEACQ_INIT            (WM_APP+300)
#define WMU_MEACQ_FIND_HDWR       (WM_APP+320)

#define WMU_IMPEDANCE_MEA_START      (WM_APP+400)
#define WMU_IMPEDANCE_CHECK_CHNL      (WM_APP+401)
#define WMU_IMPEDANCE_MEA_EXAM       (WM_APP+402)
#define WMU_IMPEDANCE_MEA_STOP        (WM_APP+410)

#define WMU_MEACQ_START			   (WM_APP+500)

#define WMU_MEACQ_MONIT_BEGIN      (WM_APP+601)
#define WMU_MEACQ_MONIT_NEWDATA   (WM_APP+602)
#define WMU_MEACQ_MONIT_END        (WM_APP+609)

#define WMU_MEACQ_RECORD_BEGIN       (WM_APP+610)

#define WMU_MEACQ_RECORD_NEWDATA     (WM_APP+611)
#define WMU_MEACQRCD_TIMLMT_CMP_TRL  (WM_APP+612)
#define WMU_MEACQRCD_CONTNU_CMP_TRL  (WM_APP+613)
#define WMU_MEACQRCD_TRGEVK_CMP_TRL  (WM_APP+614)

#define WMU_MEACQ_RECORD_END         (WM_APP+619)

#define WMU_MEACQ_STOP			   (WM_APP+700)

//openbci;
#define OPENBCI_CYTON_ARDUINO_LEADOFFDRIVE_AMPS 6.0e-9 //6 nA, set by its Arduino code
static  int fsHzSerialCyton = 250;  //sample rate used by OpenBCI board...set by its Arduino code
static  int fsHzSerialCytonDaisy = 125;  //sample rate used by OpenBCI board...set by its Arduino code
static  int fsHzWifi = 1000;  //sample rate used by OpenBCI board...set by its Arduino code
static  float ADS1299_Vref = 4.5f;  //reference voltage for ADC in ADS1299.  set by its hardware
static  float ADS1299_gain = 24.0;  //assumed gain setting for ADS1299.  set by its Arduino code
static  float openBCI_series_resistor_ohms = 2200; // Ohms. There is a series resistor on the 32 bit board.
static  float scale_fac_uVolts_per_count = ADS1299_Vref / ((float)(pow(2.0, 23.0) - 1)) / ADS1299_gain  * 1000000.f; //ADS1299 datasheet Table 7, confirmed through experiment
static  float scale_fac_accel_G_per_count = 0.002 / ((float)pow(2.0, 4.0));  //assume set to +/4G, so 2 mG per digit (datasheet). Account for 4 bits unused
//private  float scale_fac_accel_G_per_count = 1.0;  //to test stimulations  //final float scale_fac_accel_G_per_count = 1.0;
static  float leadOffDrive_amps = 6.0e-9;  //6 nA, set by its Arduino code


enum ACQ_DRIVER_TYP { //similar to EDriverTypeID
	ACQ_DRIVER_INVALIDE = -1,

	ACQ_DRIVER_VIRTUAL = 0,
	ACQ_DRIVER_OPENBCICOM,
	ACQ_DRIVER_OPENBCIWIFI,
	ACQ_DRIVER_QUSPIN,
	ACQ_DRIVER_NBCIBO,
	ACQ_DRIVER_NI9205cDAQ9171,

	ACQ_DRIVER_NOT_IMPLEMENT
};
static CString ACQ_DRIVER_NAME[] =
{
	_T("Virtual MEG/EEG"),

	_T("OpenBci EEGc"),
	_T("OpenBci EEGw"),

	_T("QuSpin Magnetometers"),

	_T("Nbcibo Magnetometers"),

	_T("NI9205cDAQ9171"),

};
enum DEVICE_LINK_TYPE { //similar to device type;
	HDWR_MODE_INVALIDE = -1,

	HDWR_VIRT_MEG19S2R =0,
	HDWR_VIRT_EEG19C2R,

	HDWR_COM_OPENBCI_CYTON,
	HDWR_COM_OPENBCI_DAISY,

	HDWR_WIFI_OPENBCI_CYTON,
	HDWR_WIFI_OPENBCI_DAISY,
	HDWR_WIFI_OPENBCI_GANGLION,

	HDWR_COM_QUSPIN_MAGSNS, 

	HDWR_COM_NBCIBO_MAGSNS, 

 	HDWR_NI9205cDAQ9171_SINGL2COM32EEG,
 	HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG,
 	HDWR_NI9205cDAQ9171_SINGL2COM32MEG,
 	HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG,

	HDWR_WIFI_NET_STREAMER,

	HDWR_MODE_NOT_IMPLEMENT
};

static CString DEVICE_LINK_NAME[] =
{
	//_T("Unknown or Invalide"),

	_T("OPM21 vMEG"),
	_T("Wireless21 vEEG"),

	_T("OpenBci8c Cyton EEG"),
	_T("OpenBci16c Daisy EEG"),

	_T("OpenBci8w Cyton EEG"),
	_T("OpenBci16w Daisy EEG"),
	_T("OpenBci4w Ganglion EEG"),

	_T("QuSpin Magnetometers"),

	_T("Nbcibo Magnetometers"),


	_T("NI9205cDAQ9171 EEG32 Unipolar"),
	_T("NI9205cDAQ9171 EEG16 Bipolar"),
	_T("NI9205cDAQ9171 MEG32"),
	_T("NI9205cDAQ9171 MEG16"),

	_T("WIFI Data Streamer"),


	_T("Unimplemented")

};

enum ME_MODALITY4USAGEX { //similar to device type;
	MODALITY4USAGE_NONE = -1,

	MODALITY4USAGE_EEG = 0,
	MODALITY4USAGE_EKG,
	MODALITY4USAGE_EMG,

	MODALITY4USAGE_MEG,
	MODALITY4USAGE_MKG,
	MODALITY4USAGE_MMG,  //Magnetomuscularography

	MODALITY4USAGE_FMEG,  //fetal MEG

	MODALITY4USAGE_NOT_IMPLEMNT
};
static CString ME_MODALITY4USE_NAME[] =
{
	_T("EEG"),
	_T("EKG"),
	_T("EMG"),

	_T("MEG"),
	_T("MKG"),
	_T("MMG"),

	_T("FMEG"),

};
//
// Device State
//

enum EState {
	HWSTATE_DISCONNECTED,		// startup state
	HWSTATE_IDLE,				// connected, but doing nothing
	HWSTATE_STREAMING,		// streaming data (main mode)
	HWSTATE_TEST,				// test mode (depends on the device, for BCIs this it impedance test)
	HWSTATE_TIMEOUT,			// device didn't send any data for too long
	HWSTATE_ERROR,			// some known error happened // TODO maybe implement getter for error message
};

//
// Power mode, Battery state and Wireless state
//

enum EPowerSupplyType {
	POWERSUPPLY_BATTERY,		// powered by battery
	POWERSUPPLY_LINE,			// powered by static powersupply (usb or wallplug etc)
	POWERSUPPLY_UNKNOWN			// not really sure if we need this, it's the startup state
};

union CHNL_GEOM00{	 //=MED_GEOMETRY
	CMEGSensorxj*    pMsns;	// MEG sensor geometry, including balance coefficients
	CEEGelectrodexj* pEetd;	// EEG sensor geometry structure
	CStimTrigxj* pStimTrig; //Stimulation*	 pVcmp;  // 'TRUE' if no sensor geometry (as in either MEG or EEG)
	CMisceSnsrxj*	 pMisc;  //other miscesensors;
};// m_Geom;

union CHNL_GEOM01 {
	CMEGSensorxj*    pMsns;	// MEG sensor geometry, including balance coefficients
	CEEGelectrodexj* pEetd;	// EEG sensor geometry structure
	CStimTrigxj* pStimTrig; //Stimulation*	 pVcmp;  //CStimTrigxj  
	CSensorAcceleratorxj* pAcc; //Accelerator 
	CMisceSnsrxj*	 pMisc;  //other miscesensors;
};// m_Geom;



class   AFX_EXT_CLASS CHardwareDeviceDefinexj {
public:
	CHardwareDeviceDefinexj();
	~CHardwareDeviceDefinexj();
};


//
//enum EDeviceTypeID {
//	INVALID_DEVICE_TYPEID = 0,		// zero denotes invalid device type
//	DEVICE_TYPEID_TEST = 0x0023,	// 00XX = Test devices
//	DEVICE_TYPEID_INTERAXON_MUSE = 0x0101,	// 01XX = InteraXon
//	DEVICE_TYPEID_NEUROSKY_MINDWAVE = 0x0201,   // 02XX = Neurosky
//	DEVICE_TYPEID_EMOTIV_EPOC = 0x0301,	// 03XX = Emotiv
//	DEVICE_TYPEID_EMOTIV_INSIGHT = 0x0302,
//	DEVICE_TYPEID_OPENBCI_CYTON = 0x0401,	// 04XX = OpenBCI
//	DEVICE_TYPEID_OPENBCI_DAISY = 0x0402,
//	DEVICE_TYPEID_OPENBCI_GANGLION = 0x0403,
//	DEVICE_TYPEID_MITSAR_EEG201M = 0x0501,	// 05XX = Mitsar
//	DEVICE_TYPEID_ABM_BALERT_X24 = 0x0601,	// 06XX = ABM
//	DEVICE_TYPEID_ABM_BALERT_X10 = 0x0602,
//	DEVICE_TYPEID_ABM_BALERT_X4 = 0x0603,
//	DEVICE_TYPEID_SENSELABS_VERSUS = 0x0701,	// 07XX = Senselabs
//	DEVICE_TYPEID_BRAINQUIRY_PET2 = 0x0801,	// 08XX = Brainquiry
//	DEVICE_TYPEID_BRAINQUIRY_PET4 = 0x0802,	//
//	DEVICE_TYPEID_MINDFIELD_ESENSEGSR = 0x0901,	// 09XX = Mindfield
//	DEVICE_TYPEID_BRAINPRODUCTS_ACTICHAMP = 0x0911,   // 091X = BrainProducts
//
//	// A0XX = Generic Vital Sensor (Sub)Devices
//	DEVICE_TYPEID_GENERIC_HEARTRATE = 0xA001,	// Heartrate sensors (Pulse + RR)
//	DEVICE_TYPEID_GENERIC_RESPIRATION = 0xA002,	// Respiration sensors (rate, volume)
//	DEVICE_TYPEID_GENERIC_THERMOMETER = 0xA003,	// Temperature sensors (single channel w/ Degree Celcius)
//	DEVICE_TYPEID_GENERIC_BAROMETER = 0xA004,	// Air pressure sensor // TODO define unit
//
//	// B0XX = Generic Platform (Sub)Devices
//	DEVICE_TYPEID_GENERIC_ACCELEROMETER = 0xB001,	// 3axis Accelerometer
//	DEVICE_TYPEID_GENERIC_GYROSCOPE = 0xB002,	// 3axis Gyroscope 	
//	DEVICE_TYPEID_GENERIC_AMBIENT_LIGHT = 0xB003,	// ambient light in lux (//TODO or lumen??)
//	DEVICE_TYPEID_GENERIC_PROXIMITY = 0xB004,	// proximity detector 0.0 .. 1.0
//	DEVICE_TYPEID_GENERIC_VIBRATOR = 0xB005,	// single channel output (probably bool)
//	DEVICE_TYPEID_GENERIC_GEOPOSITION = 0xB006,	// lat, long, altitude
//	DEVICE_TYPEID_GENERIC_GAMEPAD = 0xB007,	// gamepad
//
//	DEVICE_TYPEID_GENERIC_MICROPHONE = 0xC001,	// one channel audio input	
//	DEVICE_TYPEID_GENERIC_AUDIO_IN = 0xC002,	// two channel audio input	
//	DEVICE_TYPEID_GENERIC_AUDIO_OUT = 0xC003,	// two channel audio output	
//
//	DEVICE_TYPEID_GENERIC_CAMERA = 0xD001,	// TODO probably need several types of camera
//
//	// eyetracker
//	DEVICE_TYPEID_TOBII_EYEX = 0xE001
//
//};
//
//
//enum EDriverTypeID {
//	DRIVER_TYPEID_TEST = 0x0000,	// 00XX = Test devices
//	DRIVER_TYPEID_NEUROSKY = 0x0200,   // 02XX = Neurosky
//	DRIVER_TYPEID_EMOTIV = 0x0300,	// 03XX = Emotiv
//	DRIVER_TYPEID_OPENBCI = 0x0400,	// 04XX = OpenBCI
//	DRIVER_TYPEID_MITSAR = 0x0500,	// 05XX = Mitsar
//	DRIVER_TYPEID_ABM_BALERT = 0x0600,	// 06XX = ABM
//	DRIVER_TYPEID_SENSELABS = 0x0700,	// 07XX = Senselabs
//	DRIVER_TYPEID_BRAINQUIRY = 0x0800,	// 08XX = Brainquiry
//	DRIVER_TYPEID_BRAINPRODUCTS = 0x0900,   // 09xx = BrainProducts
//	DRIVER_TYPEID_AUDIO = 0xC000,	// C000 = Audio Driver
//	DRIVER_TYPEID_CAMERA = 0xD000,	// D000 = Camera Driver
//	DRIVER_TYPEID_BLUETOOTH = 0xE000,	// E000 = Bluetooth Driver
//};


//#define HDW_MODE_DEFAULT   -1
//#define HDWR_VIRT_MEG19S2R  0
//#define HDW_MODE_EEG19C2R  1
//#define HDW_MODE_MEG32C  2
//#define HDW_MODE_EEG32C  3
//#define HDW_MODE_MEGEEG16C  4
//#define HDW_MODE_MEGEEG32C  5
