#include "stdafx.h"
#include "AcqProtocolData.h"


CAcqProtocolData::CAcqProtocolData()
{
//	m_bLengthSecond = TRUE;
	m_nIntervalPoints = 0;
	m_nPreTrigPoints = 0;
	m_dPreTrigTime = 0;
	m_nRecordMode = ACQRCDTYPE_TIME_LIMIT;
	m_nSampleRateScale = 1;


	m_nTotalTest = 0;
	m_fSampleRate = 300;
	m_nTrial = ACQ_TRIAL;
	m_nTrialPoints = ACQ_SAMPL;// *ACQ_CHANL;
	float length = 60 * 60;//1 hour;
	m_fTrialTime = length;
	m_fIntervalTime = 0.0f;

}


CAcqProtocolData::~CAcqProtocolData()
{
}
