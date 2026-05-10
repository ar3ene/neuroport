#pragma once
#include "SerialPortxjPolhemus.h"

/*****************************************************************
Structures
https://www.ndigital.com/
*****************************************************************/
/* POSITION 3D Structure */
typedef struct Position3dStruct
{
    float   x;
    float   y;
    float   z;
} Position3d;

/* QUATERNION Structure */
typedef struct QuatRotationStruct
{
    float   q0;
    float   qx;
    float   qy;
    float   qz;
}  QuatRotation;
/* Transformation Information Structure */
typedef struct TransformInformation
{
	unsigned long
		ulFlags,
		ulFrameNumber;
	QuatRotation
		rotation;
	Position3d
		translation;
	float
		fError;
}TransformInformation;

/* Handle Status Structure */
typedef struct HandleStatus
{
	int
		bToolInPort,
		bGPIO1,
		bGPIO2,
		bGPIO3,
		bInitialized,
		bEnabled,
		bOutOfVolume,
		bPartiallyOutOfVolume,
		bDisturbanceDet,
		bSignalTooSmall,
		bSignalTooBig,
		bProcessingException,
		bHardwareFailure,
		bTIPCurrentSensing;
}HandleStatus;
/* Handle Information Structure */
typedef struct HandleInformation
{
	char
		szPhysicalPort[5],
		szToolType[9],
		szManufact[13],
		szSerialNo[9],
		szRev[4],
		szChannel[3];
	TransformInformation
		Xfrms;
	HandleStatus
		HandleInfo;
}HandleInformation;

/*System Information Structure*/
typedef struct SystemInformation
{
	int
		nTypeofSystem;
	char
		szVersionInfo[1024];
	int
		bActivePortsAvail,
		bPassivePortsAvail,
		bMultiVolumeParms,
		bTIPSensing,
		bActiveWirelessAvail,
		bMagneticPortsAvail,
		bFieldGeneratorAvail;
	/* POLARIS ONLY FIELDS */
	int
		nNoActivePorts,
		nNoPassivePorts,
		nNoActTIPPorts,
		nNoActWirelessPorts;
	/* AURORA ONLY FIELDS */
	int
		nNoMagneticPorts,
		nNoFGCards,
		nNoFGs;
	/* TRACKING INFORMATION */
	int	bCommunicationSyncError;
	int bTooMuchInterference;
	int bSystemCRCError;
	int bRecoverableException;
	int bHardwareFailure;
	int bHardwareChange;
	int bPortOccupied;
	int bPortUnoccupied;
}SystemInformation;

//
static unsigned int CrcTable[256];
static int bFirst=1;

#define LO_OPTION "Logging Options"

// CDigTrkCommandHandl command target
class   AFX_EXT_CLASS CDigTrkCommandHandl : public CObject
{
public:
	CDigTrkCommandHandl();
	virtual ~CDigTrkCommandHandl();

protected:
	bool m_bLogToFile;				/* log to file */
	bool m_bDateTimeStampFile;		/* include date and time stamp in log file */
	char m_szLogFile[_MAX_PATH];	/* log file name */
	SystemInformation m_dtSystemInformation;		/* System Information variable - structure */
	HandleInformation m_dtHandleInformation[NO_HANDLES];	/* Handle Information varaible - structure */

	CSerialPortxjx* m_pSerialPortxjx;//[NUM_PORTNAME];
	bool bComPortOpen[NUM_COM_PORTS];	/* array of com ports - if true they are open */
	//Comm32Port *pCOMPort;				/* pointer to the Comm32 class */

	int  m_nPortCurrent;                /* current port */
	int  m_nPortsEnabled;				/* the number of port enable by nEnableAllPorts */
	
	char m_szLastReply[MAX_REPLY_MSG];	/* Last reply recieved from the system */
	char m_szCommand[MAX_COMMAND_MSG];	/* command to send to the system */
	bool m_bClearLogFile;				/* clear log file on intialization */
	bool m_bDisplayErrorsWhileTracking;	/* display the error while tracking */
	int  m_nTimeout;					/* timeout value in seconds */

	bool m_bResetHardware;
	int m_nTrackingMode;
	int m_bIsTracking;
	BOOL m_bTrackOOV;
	BOOL m_bStopTracking;
	BOOL m_bSystemInitialized;
	BOOL m_bPortsActivated;

	friend class CDlgDigitrackSettings;
};


