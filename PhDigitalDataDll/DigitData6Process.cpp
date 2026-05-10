// DigitData6Process.cpp: implementation of the CDigitData0Process class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData6Process.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDigitData0Process::CDigitData0Process()
{
	this->m_dAlignRatio = 10;
	this->m_alignCenter.m_fLX = 0;
	this->m_alignCenter.m_fLY = 0;
	this->m_alignCenter.m_fLZ = 0;
	this->m_rotateURdn.m_fLX = 0;
	this->m_rotateURdn.m_fLY = 0;
	this->m_rotateURdn.m_fLZ = 0;
}

CDigitData0Process::~CDigitData0Process()
{

}


int CDigitData0Process::flipX2Yall()
{
	this->m_bX2Y = !this->m_bX2Y;
	return true;
}

int CDigitData0Process::flipX2Zall()
{
	this->m_bX2Z = !this->m_bX2Z;
	return true;
}

int CDigitData0Process::flipY2Zall()
{
	this->m_bY2Z = !this->m_bY2Z;
	return true;
}

int CDigitData0Process::reverseXall()
{
	this->m_bReverseX = !this->m_bReverseX;
	return true;
}

int CDigitData0Process::reverseYall()
{
	this->m_bReverseY = !this->m_bReverseY;
	return true;
}

int CDigitData0Process::reverseZall()
{
	this->m_bReverseZ = !this->m_bReverseZ;
	return true;
}

int CDigitData0Process::setRotateX(float angle)
{
	while(angle> 360){
		angle-= 360;
	}
	//degree to radian;
	//dr = 0.017453293 (3.14159265358979/180.0)
	//double xar = xa*0.017453293;

	this->m_rotateURdn.m_fLX  = angle*0.017453293;
	//this->processAllRawData2FiducialCnt();

	return true;
}

int CDigitData0Process::setRotateY(float angle)
{
	while(angle> 360){
		angle-= 360;
	}
	this->m_rotateURdn.m_fLY  = angle*0.017453293;
	//this->processAllRawData2FiducialCnt();
	return true;
}

int CDigitData0Process::setRotateZ(float angle)
{
	while(angle> 360){
		angle-= 360;
	}
	this->m_rotateURdn.m_fLZ  = angle*0.017453293;
	//this->processAllRawData2FiducialCnt();
	return true;

}

int CDigitData0Process::setRotate(double dRotateX, double dRotateY, double dRotateZ)
{
	while(dRotateX> 360){
		dRotateX-= 360;
	}
	while(dRotateY> 360){
		dRotateY-= 360;
	}
	while(dRotateZ> 360){
		dRotateZ-= 360;
	}

	this->m_rotateURdn.m_fLX = dRotateX;
	this->m_rotateURdn.m_fLY = dRotateY;
	this->m_rotateURdn.m_fLZ = dRotateZ;

	return true;
}

int CDigitData0Process::getRotate(double& dRotateX, double& dRotateY, double& dRotateZ)
{
	dRotateX = this->m_rotateURdn.m_fLX;
	dRotateY = this->m_rotateURdn.m_fLY;
	dRotateZ = this->m_rotateURdn.m_fLZ;

	return true;
}
