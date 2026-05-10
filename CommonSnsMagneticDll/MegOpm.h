#pragma once
#include "MegGrdBscxj.h"
#include "AmOpmxj.h"
 

class AFX_EXT_CLASS CMegOpm : public CMegGrdBscxj {
public:
	CMegOpm();
	~CMegOpm();
public:

	int m_nTotalOpms;
	int m_nCurrentOpm;
	CMagVaporxj m_megOpmDewa[MAX_OPM4GRDMGSNS];   //relative to dewar coordinate
	CMagVaporxj m_megOpmHead[MAX_OPM4GRDMGSNS];   //relative to head coordinate?
	CMagVaporxj m_megOpmWork[MAX_OPM4GRDMGSNS];   //for head movement correction or other issue
public:
	int resetSensors();
	int initSensorInfo(int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset);
	int checkInitVapors(int nT);
};
//int m_nOriginRunNum;

//double m_dPolarity;  //neuromag;
//double m_dIoOffset;
//double m_dGainRatio;// for unit change?
//double m_dProperGain;// may be corrected 
//double m_dqGain;
//double m_dIoGain;    //double scale = 1.0 / ( qGain * ioGain * properGain  );
//double m_dSnsGain;	   //GainOfSensor == SensorGain ?

//int m_nGradOrderNo;

//bool m_bRealCoefficient;
//bool m_bAdaptiveBalance;

////double	m_dSnsGain_obsolete;		// sensor gain (T/V)
//double  m_dRvcb;       // the radius to the volume conductor boundary
//double  m_dRRvcb;      // the radius to the volume conductor boundary

//double	m_dOffset[4];	// Offset[] -- coil baseline array
//double	m_dRadius[4];	// Radius[] -- coil radius array
//int		m_nSenseTurns[4];	// SenseTurns[] -- sense-turn array

