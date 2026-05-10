// Fiducialxj.cpp: implementation of the CFiducialxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Fiducialxj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CFiducialxj::CFiducialxj()
{
}

CFiducialxj::~CFiducialxj()
{

}
int CFiducialxj::average2Fiducial(CFiducialxj* pFdcA, CFiducialxj* pFdcB)
{
	if(!pFdcA) return false;
	if(!pFdcB) return false;
	NLRITB[1].average2FiducialPts(&pFdcA->NLRITB[1],&pFdcB->NLRITB[1]);
	NLRITB[2].average2FiducialPts(&pFdcA->NLRITB[2],&pFdcB->NLRITB[2]);
	NLRITB[0].average2FiducialPts(&pFdcA->NLRITB[0],&pFdcB->NLRITB[0]);
	NLRITB[3].average2FiducialPts(&pFdcA->NLRITB[3],&pFdcB->NLRITB[3]);
	NLRITB[5].average2FiducialPts(&pFdcA->NLRITB[5],&pFdcB->NLRITB[5]);
	NLRITB[4].average2FiducialPts(&pFdcA->NLRITB[4],&pFdcB->NLRITB[4]);

	return true;
}

double const CFiducialxj::compare3FiducialPts(CFiducialxj *pFD, double threshod)
{
	if(!pFD) return false;

	//
	if((this->m_nSetFdpTotal < 3) || (pFD->m_nSetFdpTotal < 3)){
		::AfxMessageBox(_T("At least 3 fiduciary points have to be set!"));
		return false;
	}
	//
	double f1 = this->NLRITB[1].m_posXYZW[0] - pFD->NLRITB[1].m_posXYZW[0];
	double f2 = this->NLRITB[1].m_posXYZW[1] - pFD->NLRITB[1].m_posXYZW[1];
	double f3 = this->NLRITB[1].m_posXYZW[2] - pFD->NLRITB[1].m_posXYZW[2];
	//
	double f4 = this->NLRITB[2].m_posXYZW[0] - pFD->NLRITB[2].m_posXYZW[0];
	double f5 = this->NLRITB[2].m_posXYZW[1] - pFD->NLRITB[2].m_posXYZW[1];
	double f6 = this->NLRITB[2].m_posXYZW[2] - pFD->NLRITB[2].m_posXYZW[2];
	//
	double f7 = this->NLRITB[0].m_posXYZW[0] - pFD->NLRITB[0].m_posXYZW[0];
	double f8 = this->NLRITB[0].m_posXYZW[1] - pFD->NLRITB[0].m_posXYZW[1];
	double f9 = this->NLRITB[0].m_posXYZW[2] - pFD->NLRITB[0].m_posXYZW[2];

	//
	double df = (f1 + f2 + f3 + f4 + f5 + f6 + f7 + f8 + f9)/9;
	if(df > threshod){
		CString s;
		s.Format(_T("Fiduciary difference is %0.4f (%0.4f)"),df,threshod);
		::AfxMessageBox(s);
	}
	
	return df;
}


 
void CFiducialxj::traceFiduciaryPts()
{
	TRACE("Total fiduciary points:%d \n", this->m_nSetFdpTotal);
	TRACE("Left ear:%0.6f, %0.6f %0.6f \n", NLRITB[1].m_posXYZW[0],NLRITB[1].m_posXYZW[1],NLRITB[1].m_posXYZW[2]);
	TRACE("Right ear:%0.6f, %0.6f %0.6f \n",NLRITB[2].m_posXYZW[0],NLRITB[2].m_posXYZW[1],NLRITB[2].m_posXYZW[2]);
	TRACE("Nasion ear:%0.6f, %0.6f %0.6f \n", NLRITB[0].m_posXYZW[0],NLRITB[0].m_posXYZW[1],NLRITB[0].m_posXYZW[2]);

}

CFiducialxj& CFiducialxj::operator =(const CFiducialxj &fdc)
{
	this->m_bShowFiducialPoints = fdc.m_bShowFiducialPoints;
	this->m_fFiducialSize3D = fdc.m_fFiducialSize3D;
	this->m_nFiducialSize2D = fdc.m_nFiducialSize2D;
	this->m_bFiducial2DOverlap = fdc.m_bFiducial2DOverlap;
	this->m_fRadian = fdc.m_fRadian;
	this->m_nSetFdpTotal = fdc.m_nSetFdpTotal;
	this->m_bMeasured = fdc.m_bMeasured;
	for(int i=0; i < 6; i++){

		NLRITB[i] = fdc.NLRITB[i];
	}

	return *this;
}


int CFiducialxj::traceFiduciaryOrn(void)
{
	TRACE("Total fiduciary points:%d orientation (dir)\n", this->m_nSetFdpTotal);
	TRACE("Nasion :%0.6f, %0.6f %0.6f \n", NLRITB[0].m_vctXYRD[0],NLRITB[0].m_vctXYRD[1],NLRITB[0].m_vctXYRD[2]);
	TRACE("Left ear:%0.6f, %0.6f %0.6f \n", NLRITB[1].m_vctXYRD[0],NLRITB[1].m_vctXYRD[1],NLRITB[1].m_vctXYRD[2]);
	TRACE("Right ear:%0.6f, %0.6f %0.6f \n",NLRITB[2].m_vctXYRD[0],NLRITB[2].m_vctXYRD[1],NLRITB[2].m_vctXYRD[2]);
	
	return false;
}


int CFiducialxj::setUpFiducialPoint(int id)
{
	if (id < MIX_FIDUCIAL_PT_NASION) return false;
	if (id > MIX_FIDUCIAL_PT_BOTTOM) return false;

	return NLRITB[id].showDlgSetup();

//	return 0;
}
