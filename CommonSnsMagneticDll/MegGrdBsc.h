#pragma once
class AFX_EXT_CLASS CMegGrdBsc {
public:
	CMegGrdBsc();
	~CMegGrdBsc();
public:
	CString m_sNameGradSns;

	int m_nOriginRunNum;

	double m_dPolarity;  //neuromag;
	double m_dIoOffset;
	double m_dGainRatio;// for unit change?
	double m_dProperGain;// may be corrected 
	double m_dqGain;
	double m_dIoGain;    //double scale = 1.0 / ( qGain * ioGain * properGain  );
	double m_dSnsGain;	   //GainOfSensor == SensorGain ?

	int m_nGradOrderNo;
	int m_nStimpolarity;//add to stim geom in the future

	bool m_bRealCoefficient;
	bool m_bAdaptiveBalance;

	//double	m_dSnsGain_obsolete;		// sensor gain (T/V)
	double  m_dRvcb;       // the radius to the volume conductor boundary
	double  m_dRRvcb;      // the radius to the volume conductor boundary

	double	m_dOffset[4];	// Offset[] -- coil baseline array
	double	m_dRadius[4];	// Radius[] -- coil radius array
	int		m_nSenseTurns[4];	// SenseTurns[] -- sense-turn array
 
public:


};

