#pragma once
#include "MegGrdBscxj.h"
#include "megcoilxj.h"


class AFX_EXT_CLASS CMegSquid : public CMegGrdBscxj {
public:
	CMegSquid();
	~CMegSquid();
public:

	//int m_nOriginRunNum;

	//double m_dPolarity;  //neuromag;
	//double m_dIoOffset;
	//double m_dGainRatio;// for unit change?
	//double m_dProperGain;// may be corrected 
	//double m_dqGain;
	//double m_dIoGain;    //double scale = 1.0 / ( qGain * ioGain * properGain  );
	//double m_dSnsGain;	   //GainOfSensor == SensorGain ?

	//int m_nGradOrderNo;
	//int m_nStimpolarity;//add to stim geom in the future

	//bool m_bRealCoefficient;
	//bool m_bAdaptiveBalance;

	////double	m_dSnsGain_obsolete;		// sensor gain (T/V)
	//double  m_dRvcb;       // the radius to the volume conductor boundary
	//double  m_dRRvcb;      // the radius to the volume conductor boundary

	//double	m_dOffset[4];	// Offset[] -- coil baseline array
	//double	m_dRadius[4];	// Radius[] -- coil radius array
	//int		m_nSenseTurns[4];	// SenseTurns[] -- sense-turn array

	//BOOL    m_bW12Evaluat;        //weights for forward compute;
	//int     m_nIntOrder;         //integration order for forward compute;
	//int     m_nW12Pts;            //integration points for forward compute;
	//double  m_dW12[12];           //weights for forward compute;
	
	int m_bIsPlanarGrad;

	int m_nTotalCoils;
	int m_nCurrentCoils;
	CMagCoilxj m_megCoilDewa[MAX_COILS4SQUIDSNS];   //relative to dewar coordinate
	CMagCoilxj m_megCoilHead[MAX_COILS4SQUIDSNS];   //relative to head coordinate?
	CMagCoilxj m_megCoilWork[MAX_COILS4SQUIDSNS];   //for head movement correction or other issue

public:
	int resetSensors();
	int initSensorInfo(int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset);

};

//calculated by xj;
//double m_dAcqGain; //fT;//=m_dProgerGain * m_dqGain;