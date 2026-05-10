#include "stdafx.h"
#include "MegSquidxj.h"


CMegSquidxj::CMegSquidxj()
{
}


CMegSquidxj::~CMegSquidxj()
{
}


CMegSquidxj& CMegSquidxj::operator=(const CMegSquidxj& squid)
{
	this->m_nOriginRunNum = squid.m_nOriginRunNum;
	this->m_dProperGain = squid.m_dProperGain;// may be corrected 
	this->m_dqGain = squid.m_dqGain;
	this->m_dIoGain = squid.m_dIoGain;
	this->m_dIoOffset = squid.m_dIoOffset;
	this->m_nGradOrderNo = squid.m_nGradOrderNo;
	this->m_nStimpolarity = squid.m_nStimpolarity;//add
	this->m_dGainRatio = squid.m_dGainRatio;// for unit change?
	this->m_dSnsGain = squid.m_dSnsGain;
	this->m_bRealCoefficient = squid.m_bRealCoefficient;
	this->m_bAdaptiveBalance = squid.m_bAdaptiveBalance;

 	//this->m_dSnsGain_old = squid.m_dSnsGain_old;	 
	this->m_dRvcb = squid.m_dRvcb;  // the radius to the volume conductor boundary
	this->m_dRRvcb = squid.m_dRRvcb; // the radius to the volume conductor boundary

	for (int i = 0; i < 4; i++) {
 		this->m_dOffset[i] = squid.m_dOffset[i];	// Offset[] -- coil baseline array
		this->m_dRadius[i] = squid.m_dRadius[i];	// Radius[] -- coil radius array
		this->m_nSenseTurns[i] = squid.m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
	}

	//this->m_nW12Pts = squid.m_nW12Pts;
	//for (int i = 0; i < 12; i++) {
	//	this->m_dW12[i] = squid.m_dW12[i];
	//}

	this->m_nTotalCoils = squid.m_nTotalCoils;
	this->m_nCurrentCoils = squid.m_nCurrentCoils;
	for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
		m_megCoilDewa[i] = squid.m_megCoilDewa[i];
		m_megCoilHead[i] = squid.m_megCoilHead[i];
		m_megCoilWork[i] = squid.m_megCoilWork[i];
	}


	return *this;
}
