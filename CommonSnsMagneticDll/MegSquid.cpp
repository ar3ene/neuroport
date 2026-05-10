#include "stdafx.h"
#include "MegSquid.h"


CMegSquid::CMegSquid()
{
}


CMegSquid::~CMegSquid()
{
}


int CMegSquid::resetSensors()
{
	this->m_nOriginRunNum = 0;
	this->m_dProperGain = 1.0;
	this->m_dPolarity = 1.0;
	this->m_dqGain = 1.0;
	this->m_dIoGain = 1.0;
	this->m_dIoOffset = 0;
	this->m_nGradOrderNo = 0;
	this->m_nStimpolarity = 0;
	this->m_dGainRatio = 100000000000000000.0;
	this->m_dSnsGain = 1.0;
	this->m_bRealCoefficient = false;
	this->m_bAdaptiveBalance = false;
	//this->m_dSnsGain_old = 0;1. 
	this->m_dRvcb = 0;
	this->m_dRRvcb = 0;

	for (int i = 0; i < 4; i++) {
		m_dOffset[i] = 0;
		m_dRadius[i] = 0;
		m_nSenseTurns[i] = 0;
	}

	//this->m_nIntOrder = 0;
	//this->m_nW12Pts = 0;
	//for (int i = 0; i < 12; i++) {
	//	this->m_dW12[i] = 0;
	//}
	//this->m_bW12Evaluat = false;

	this->m_nTotalCoils = 0;
	this->m_nCurrentCoils = 0;

	for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
		this->m_megCoilDewa[i].reset();
		this->m_megCoilHead[i].reset();
		this->m_megCoilWork[i].reset();
	}

	return true;
}

int CMegSquid::initSensorInfo(int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset)
{
	 
	//this->m_nSnsrType = nSnsrTypeIndex;
	this->m_nOriginRunNum = nOriginalRunNum;
	this->m_nGradOrderNo = nGradOrderNo;
	this->m_dProperGain = dProperGain;
	this->m_dqGain = dQGain;
	this->m_dIoGain = dIoGain;
	this->m_dIoOffset = dIoOffset;

	//link to MEG data reading;
	this->m_dSnsGain = (m_dProperGain*m_dqGain*m_dIoGain);/// 100000000000000000.0; ; //change to fT; 10^18?;

	return true;
}
