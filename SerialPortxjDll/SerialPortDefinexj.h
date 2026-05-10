#pragma once
#include "..\CommonDIDllxj\CDefineTrackRobotVR.h"
#include "SerialPortDefineBasic.h"

/*****************************************************************
Defines
*****************************************************************/
/* number of handles the system can support */
#define NO_HANDLES				0xFF

/* Reply definitions */
#define REPLY_ERROR				0x00
#define REPLY_OKAY				0x01
#define REPLY_RESET				0x02
#define REPLY_OTHER				0x04
#define REPLY_BADCRC			0x08
#define REPLY_WARNING			0x10
#define REPLY_INVALID			0x20

/* command variables */
#define CARRIAGE_RETURN			0xD

/*
 * Since the introduction of NDI enhanced Tool Interface Unit
 * and Tool Docking Station, upto 20 port handles can now be
 * allocated and maximum reply message length shall be increased.
 *
 * Command message length shall be made different from the reply
 * message and the command message is much shorter.
 */
#define MAX_REPLY_MSG			3072

#define MAX_COMMAND_MSG			1024
#define LINE_FEED    			0xA

/* transform return values */
#define TRANSFORM_VALID			0x0000
#define	TRANSFORM_MISSING		0x1000
#define TRANSFORM_UNOCCUPIED	0x2000
#define TRANSFORM_DISABLED		0x3000
#define TRANSFORM_ERROR			0x4000

/* timeout returns */
#define ERROR_TIMEOUT_CLOSE		0
#define ERROR_TIMEOUT_RESTART	1
#define ERROR_TIMEOUT_CONT		2

/* math numbers */
#define BAD_FLOAT    (float)-3.697314E28
#define MAX_NEGATIVE (float)-3.0E28




#define NDI_READ_BUFFER_SIZE		3000
#define NDI_WRITE_BUFFER_SIZE		200


/*****************************************************************
Defines
*****************************************************************/
#define NUM_PORTNAME		9 //original is 4, changed for NDI 
#define NUM_COM_PORTS		10 /* number of com ports */
#define NUM_TRCKSYST        4 //this number may change;


////#define STDSP_SYSTEM		0x00	/* type of system, POLARS */
//#define ACCEDO_SYSTEM		0x00	/*  or ACCEDO */
//#define AURORA_SYSTEM		0x01	/*  or AURORA */
//#define POLARIS_SYSTEM		0x02	/* type of system, POLARS */
//#define POLHEM_FASTRAK1999		0x03	/*  or Pohemus */
/*****************************************************************


Routine Definitions
*****************************************************************/
unsigned int uASCIIToHex( char szStr[], int nLen );
bool bExtractValue( char *pszVal, unsigned uLen,float fDivisor, float *pfValue );

int nGetHex2(char *sz);
int nGetHex1(char *sz);
int nGetHex4(char *sz);
float fGetFloat(char *sz);

void GetINIFileName();
void ReadINIParm( char * pszSection,char * pszVariableName,char * pszDefaultValue,int nSize,int * nValue );
void ReadINIParm( char * pszSection,char * pszVariableName,char * pszDefaultValue,int nSize,bool * bValue );
void ReadINIParm( char * pszSection,char * pszVariableName,char * pszDefaultValue,int nSize,char * pszValue );
void WriteINIParm( char * pszSection,char * pszVariableName,char * pszValue );
void WriteINIParm( char * pszSection,char * pszVariableName,int nValue );
void GetErrorResponse( char * pszReply, char * pszErrorMsg );

class CSerialPortDefinexj
{
public:
	CSerialPortDefinexj(void);
	~CSerialPortDefinexj(void);
};
