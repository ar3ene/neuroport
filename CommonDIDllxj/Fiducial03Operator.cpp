#include "stdafx.h"
#include "Fiducial03Operator.h"

CFiducial03Operator::CFiducial03Operator(void)
{
}

CFiducial03Operator::~CFiducial03Operator(void)
{
}
int CFiducial03Operator::setNasionf(double x, double y, double z)
{
	this->NLRITB[0].m_posXYZW[0] = x;
	this->NLRITB[0].m_posXYZW[1] = y;
	this->NLRITB[0].m_posXYZW[2] = z;
	if(!this->NLRITB[0].m_bSet){
		this->m_nSetFdpTotal++;
		this->NLRITB[0].m_bSet = true;
	}

	return true;
}

int CFiducial03Operator::setLeftEarf(double x, double y, double z)
{
	this->NLRITB[1].m_posXYZW[0] = x;
	this->NLRITB[1].m_posXYZW[1] = y;
	this->NLRITB[1].m_posXYZW[2] = z;
	if(!NLRITB[1].m_bSet){
		this->NLRITB[1].m_bSet = true;
		this->m_nSetFdpTotal++;
	}
	return true;
}

int CFiducial03Operator::setRightEarf(double x, double y, double z)
{
	this->NLRITB[2].m_posXYZW[0] = x;
	this->NLRITB[2].m_posXYZW[1] = y;
	this->NLRITB[2].m_posXYZW[2] = z;
	if(!NLRITB[2].m_bSet){
		this->NLRITB[2].m_bSet = true;
		this->m_nSetFdpTotal++;
	}
	return true;
}

int CFiducial03Operator::setInionf(double x, double y, double z)
{
	this->NLRITB[3].m_posXYZW[0] = x;
	this->NLRITB[3].m_posXYZW[1] = y;
	this->NLRITB[3].m_posXYZW[2] = z;
	if(!NLRITB[3].m_bSet){
		this->NLRITB[3].m_bSet = true;
		this->m_nSetFdpTotal++;
	}
	return true;
}

int CFiducial03Operator::setBottomf(double x, double y, double z)
{
	this->NLRITB[5].m_posXYZW[0] = x;
	this->NLRITB[5].m_posXYZW[1] = y;
	this->NLRITB[5].m_posXYZW[2] = z;
	if(!NLRITB[5].m_bSet){
		this->NLRITB[5].m_bSet = true;
		this->m_nSetFdpTotal++;
	}
	return true;
}

int CFiducial03Operator::setTopf(double x, double y, double z)
{
	this->NLRITB[4].m_posXYZW[0] = x;
	this->NLRITB[4].m_posXYZW[1] = y;
	this->NLRITB[4].m_posXYZW[2] = z;
	if(!NLRITB[5].m_bSet){
		this->NLRITB[5].m_bSet = true;
		this->m_nSetFdpTotal++;
	}
	return true;
}


bool CFiducial03Operator::getNasion(double &x, double &y, double &z)
{
	x = this->NLRITB[0].m_posXYZW[0];
	y = this->NLRITB[0].m_posXYZW[1];
	z = this->NLRITB[0].m_posXYZW[2];
	return this->NLRITB[0].m_bSet;
}

bool CFiducial03Operator::getLeftEar(double &x, double &y, double &z)
{
	x = this->NLRITB[1].m_posXYZW[0];
	y = this->NLRITB[1].m_posXYZW[1];
	z = this->NLRITB[1].m_posXYZW[2];

	return this->NLRITB[1].m_bSet;
}

bool CFiducial03Operator::getRightEar(double &x, double &y, double &z)
{
	x = this->NLRITB[2].m_posXYZW[0];
	y = this->NLRITB[2].m_posXYZW[1];
	z = this->NLRITB[2].m_posXYZW[2];

	return this->NLRITB[2].m_bSet;
}
