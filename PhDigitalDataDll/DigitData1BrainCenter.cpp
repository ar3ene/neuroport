// DigitData1BrainCenter.cpp: implementation of the CDigitData1BrainCenter class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData1BrainCenter.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CDigitData1BrainCenter::CDigitData1BrainCenter()
{
	/*
	this->m_hDigitDataBusy = CreateEvent(NULL, FALSE,TRUE,NULL);
	if(NULL == this->m_hDigitDataBusy){
		::AfxMessageBox(_T("Create digital data busy signal error"));
	}*/
}

CDigitData1BrainCenter::~CDigitData1BrainCenter()
{

/*	
	if(this->m_hDigitDataBusy){
		::CloseHandle(this->m_hDigitDataBusy);
	}
	*/
}


int CDigitData1BrainCenter::addAlignCenter(double aac[])
{
	double nx = this->m_alignCenter.m_fLX + aac[0];
	double ny = this->m_alignCenter.m_fLY + aac[1];
	double nz = this->m_alignCenter.m_fLZ + aac[2];

	this->setAlignCenter(nx,ny,nz);

	return true;
}

int CDigitData1BrainCenter::setAlignRatio(double nr)
{
	this->m_dAlignRatio = nr;
	return true;
}

double CDigitData1BrainCenter::getAlignRatio(void)
{
	return this->m_dAlignRatio;
}

int CDigitData1BrainCenter::setAlignCenter(double x, double y, double z)
{
	this->m_alignCenter.m_fLX = x;
	this->m_alignCenter.m_fLY = y;
	this->m_alignCenter.m_fLZ = z;

	return true;
}


int CDigitData1BrainCenter::getAlignCenter(double& x, double& y, double& z)
{
	x = this->m_alignCenter.m_fLX;
	y = this->m_alignCenter.m_fLY;
	z = this->m_alignCenter.m_fLZ;

	return true;
}

int CDigitData1BrainCenter::headCenter(void)
{
	//fit in range;
	//calculate the location:1-left, 2-right, 3-nasion
	this->m_alignCenter.m_fLX = (this->m_fiducialPts[0].m_ptA.m_fLX + this->m_fiducialPts[1].m_ptA.m_fLX)/2.0;
	this->m_alignCenter.m_fLY = (this->m_fiducialPts[0].m_ptA.m_fLY + this->m_fiducialPts[1].m_ptA.m_fLY)/2.0;
	this->m_alignCenter.m_fLZ = (this->m_fiducialPts[0].m_ptA.m_fLZ + this->m_fiducialPts[1].m_ptA.m_fLZ)/2.0;
	
	for(int i=0; i <= this->m_nFiducialPt; i++){
		this->m_fiducialPts[i].m_ptA.m_fLX -= this->m_alignCenter.m_fLX;
		this->m_fiducialPts[i].m_ptA.m_fLY -= this->m_alignCenter.m_fLY;
		this->m_fiducialPts[i].m_ptA.m_fLZ -= this->m_alignCenter.m_fLZ;
	}

	return false;
}
