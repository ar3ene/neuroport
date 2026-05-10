#pragma once
#include "..\CommonHardwareMesDll\AcqDriverxj.h"

////record mode
//#define RECORD_MODE_TIME_LIMIT  0 //JUST VIEW, NO RECORD;
//#define RECORD_MODE_CONTINUE  1 //CONTINUE recording, for Epilepsy;
//#define RECORD_MODE_TRIG_EVOK 2 //Triggered recording, for evoked potential;

#define ACQ_TRIAL_MIN 1
#define ACQ_CHANL_MIN 1


#define ACQ_TRIAL 1
#define ACQ_CHANL 21
#define ACQ_SAMPL 20480
#define ACQ_SAMPL_MIN 1024


class  AFX_EXT_CLASS  CAcqProtocolData
{
public:
	CAcqProtocolData();
	~CAcqProtocolData();
public:
 	int m_nRecordMode;       //monitor, continue, evoked
 	int m_nSampleRateScale;  //shall determined by hardware?
	double m_fSampleRate;
	__int64 m_nSoftSampleRate;
	__int64		m_nTrial;
	__int64	m_nTrialPoints;
	double	m_fTrialTime;
	double	m_fIntervalTime;
	__int64 m_nIntervalPoints;
	__int64 m_nPreTrigPoints;
	double m_dPreTrigTime;
	int m_nTotalTest;

public:

};

