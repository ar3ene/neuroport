#include "stdafx.h"
#include "MegOpmxj.h"


CMegOpmxj::CMegOpmxj()
{
}


CMegOpmxj::~CMegOpmxj()
{

}


CMegOpmxj& CMegOpmxj::operator=(const CMegOpmxj& meOpm)
{
	this->m_nOriginRunNum = meOpm.m_nOriginRunNum;
	this->m_dProperGain = meOpm.m_dProperGain;// may be corrected 
	this->m_dqGain = meOpm.m_dqGain;
	this->m_dIoGain = meOpm.m_dIoGain;
	this->m_dIoOffset = meOpm.m_dIoOffset;
	this->m_nGradOrderNo = meOpm.m_nGradOrderNo;
	this->m_dGainRatio = meOpm.m_dGainRatio;// for unit change?
	this->m_dSnsGain = meOpm.m_dSnsGain;
	this->m_bRealCoefficient = meOpm.m_bRealCoefficient;
	this->m_bAdaptiveBalance = meOpm.m_bAdaptiveBalance;

	//this->m_dSnsGain_old = meOpm.m_dSnsGain_old;	 
	this->m_dRvcb = meOpm.m_dRvcb;  // the radius to the volume conductor boundary
	this->m_dRRvcb = meOpm.m_dRRvcb; // the radius to the volume conductor boundary

	for (int i = 0; i < 4; i++) {
		this->m_dOffset[i] = meOpm.m_dOffset[i];	// Offset[] -- coil baseline array
		this->m_dRadius[i] = meOpm.m_dRadius[i];	// Radius[] -- coil radius array
		this->m_nSenseTurns[i] = meOpm.m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
	}

	//this->m_nW12Pts = meOpm.m_nW12Pts;
	//for (int i = 0; i < 12; i++) {
	//	this->m_dW12[i] = meOpm.m_dW12[i];
	//}

	this->m_nTotalOpms = meOpm.m_nTotalOpms;
	this->m_nCurrentOpm = meOpm.m_nCurrentOpm;
	for (int i = 0; i < MAX_OPM4GRDMGSNS; i++) {
		m_megOpmDewa[i] = meOpm.m_megOpmDewa[i];
		m_megOpmHead[i] = meOpm.m_megOpmHead[i];
		m_megOpmWork[i] = meOpm.m_megOpmWork[i];
	}


	return *this;
}
