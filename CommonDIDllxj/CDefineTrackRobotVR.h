#pragma once


//#define STDSP_SYSTEM		0x00	/* type of system, POLARS */
#define POLHEM_FASTRAK1999		0X00	/*  or Pohemus POLHEM_SYSTEM*/
#define POLHEM_FASTRAK2020		0x01	/*  or Pohemus POLHEM_SYSTEM*/
#define POLHEM_FASTSCAN		0x02	/*  or Pohemus POLHEM_SYSTEM*/
#define ACCEDO_SYSTEM		0x03	/*  or ACCEDO */
#define AURORA_SYSTEM		0x04	/*  or AURORA */
#define POLARIS_SYSTEM		0x05	/* type of system, POLARS */



class CDefineTrackRobotVR  
{
public:
	CDefineTrackRobotVR();
	virtual ~CDefineTrackRobotVR();
};


