#include "stdafx.h"
#include "Fiducial02Prcs.h"

CFiducial02Prcs::CFiducial02Prcs(void)
{
}

CFiducial02Prcs::~CFiducial02Prcs(void)
{
}
int CFiducial02Prcs::reverseZ()
{
	//this->NLRITB[5].m_posXYZW[0] -=x;
	//this->NLRITB[5].m_posXYZW[1] -=y;
	this->NLRITB[5].m_posXYZW[2] *=  -1;

	//this->NLRITB[3].m_posXYZW[0] -=x;
	//this->NLRITB[3].m_posXYZW[1] -=y;
	this->NLRITB[3].m_posXYZW[2] *=  -1;

	//this->NLRITB[1].m_posXYZW[0] -=x;
	//this->NLRITB[1].m_posXYZW[1] -=y;
	this->NLRITB[1].m_posXYZW[2] *=  -1;

	//this->NLRITB[0].m_posXYZW[0] -=x;
	//this->NLRITB[0].m_posXYZW[1] -=y;
	this->NLRITB[0].m_posXYZW[2] *=  -1;

	//this->NLRITB[2].m_posXYZW[0] -=x;
	//this->NLRITB[2].m_posXYZW[1] -=y;
	this->NLRITB[2].m_posXYZW[2] *=  -1;

	//this->NLRITB[4].m_posXYZW[0] -=x;
	//this->NLRITB[4].m_posXYZW[1] -=y;
	this->NLRITB[4].m_posXYZW[2] *=  -1;

	return true;
}

int CFiducial02Prcs::reverseY()
{
	//this->NLRITB[5].m_posXYZW[0] -=x;
	this->NLRITB[5].m_posXYZW[1] *=  -1;
	//this->NLRITB[5].m_posXYZW[2] *=  -1;

	//this->NLRITB[3].m_posXYZW[0] -=x;
	this->NLRITB[3].m_posXYZW[1] *=  -1;
	//this->NLRITB[3].m_posXYZW[2] *=  -1;

	//this->NLRITB[1].m_posXYZW[0] -=x;
	this->NLRITB[1].m_posXYZW[1] *=  -1;
	//this->NLRITB[1].m_posXYZW[2] *=  -1;

	//this->NLRITB[0].m_posXYZW[0] -=x;
	this->NLRITB[0].m_posXYZW[1] *=  -1;
	//this->NLRITB[0].m_posXYZW[2] *=  -1;

	//this->NLRITB[2].m_posXYZW[0] -=x;
	this->NLRITB[2].m_posXYZW[1] *=  -1;
	//this->NLRITB[2].m_posXYZW[2] *=  -1;

	//this->NLRITB[4].m_posXYZW[0] -=x;
	this->NLRITB[4].m_posXYZW[1] *=  -1;
	//this->NLRITB[4].m_posXYZW[2] *=  -1;
	return true;
}

int CFiducial02Prcs::reverseX()
{
	this->NLRITB[5].m_posXYZW[0] *=  -1;
	//this->NLRITB[5].m_posXYZW[1] *=  -1;
	//this->NLRITB[5].m_posXYZW[2] *=  -1;

	this->NLRITB[3].m_posXYZW[0] *=  -1;
	//this->NLRITB[3].m_posXYZW[1] *=  -1;
	//this->NLRITB[3].m_posXYZW[2] *=  -1;

	this->NLRITB[1].m_posXYZW[0] *=  -1;
	//this->NLRITB[1].m_posXYZW[1] *=  -1;
	//this->NLRITB[1].m_posXYZW[2] *=  -1;

	this->NLRITB[0].m_posXYZW[0] *=  -1;
	//this->NLRITB[0].m_posXYZW[1] *=  -1;
	//this->NLRITB[0].m_posXYZW[2] *=  -1;

	this->NLRITB[2].m_posXYZW[0] *=  -1;
	//this->NLRITB[2].m_posXYZW[1] *=  -1;
	//this->NLRITB[2].m_posXYZW[2] *=  -1;

	this->NLRITB[4].m_posXYZW[0] *=  -1;
	//this->NLRITB[4].m_posXYZW[1] *=  -1;
	//this->NLRITB[4].m_posXYZW[2] *=  -1;

	return true;
}

int CFiducial02Prcs::flipX2Y()
{
	this->NLRITB[0].flipX2Y();
	this->NLRITB[1].flipX2Y();
	this->NLRITB[2].flipX2Y();
	this->NLRITB[3].flipX2Y();
	this->NLRITB[4].flipX2Y();
	this->NLRITB[5].flipX2Y();
	return false;
}

int CFiducial02Prcs::flipX2Z()
{
	this->NLRITB[0].flipX2Z();
	this->NLRITB[1].flipX2Z();
	this->NLRITB[2].flipX2Z();
	this->NLRITB[3].flipX2Z();
	this->NLRITB[4].flipX2Z();
	this->NLRITB[5].flipX2Z();
	return true;
}

int CFiducial02Prcs::flipY2Z()
{
	this->NLRITB[0].flipY2Z();
	this->NLRITB[1].flipY2Z();
	this->NLRITB[2].flipY2Z();
	this->NLRITB[3].flipY2Z();
	this->NLRITB[4].flipY2Z();
	this->NLRITB[5].flipY2Z();
	return true;
}

int CFiducial02Prcs::addXYZ2FidPts(double dX, double dY, double dZ)
{
	for(int i=0; i < 6; i++){
		this->NLRITB[i].shiftFidPtPosition(dX,dY,dZ);
	}

	return true;
}
