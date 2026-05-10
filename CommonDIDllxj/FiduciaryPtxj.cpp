// FiduciaryPtxj.cpp: implementation of the CFiduciaryPtxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "FiduciaryPtxj.h"
#include "DlgFiducialSetup.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CFiduciaryPtxj::CFiduciaryPtxj()
{
	this->reset();
}

CFiduciaryPtxj::~CFiduciaryPtxj()
{

}

CFiduciaryPtxj& CFiduciaryPtxj::operator =(const CFiduciaryPtxj &xyzf)
{

	for(int i=0; i < 4; i++){
		this->m_posXYZW[i] = xyzf.m_posXYZW[i];
		this->m_dirXYZW[i] = xyzf.m_dirXYZW[i];
		this->m_vctXYRD[i] = xyzf.m_vctXYRD[i];
		this->m_clrRGBA[i] = xyzf.m_clrRGBA[i];
	}
 	this->m_bSet = xyzf.m_bSet;;
	this->m_uDrawShape = xyzf.m_uDrawShape;
	this->m_bDrawFiducial2DOverlap = xyzf.m_bDrawFiducial2DOverlap;
	this->m_fFiducialSize3D = xyzf.m_fFiducialSize3D;
	this->m_nFiducialSize2D = xyzf.m_nFiducialSize2D;
	this->m_sName = xyzf.m_sName;
	return *this;
}


int CFiduciaryPtxj::setFiducialColor(CWnd *pView)
{
	CColorDialog cd;
	COLORREF color;
	if(cd.DoModal() == IDOK){
		//0x00bbggrr 
		color = cd.GetColor();
		this->m_clrRGBA[0] = (color & 0x000000FF)/255.0;
		this->m_clrRGBA[1] = (color & 0x0000FF00)/255.0;
		this->m_clrRGBA[2] = (color & 0x00FF0000)/255.0;
		//
		if(pView){
			pView->Invalidate(false);
		}
		return true;
	}
	return false;
}

int CFiduciaryPtxj::average2FiducialPts(CFiduciaryPtxj* pFpA, CFiduciaryPtxj* pFpB)
{
	if(!pFpA) return false;
	if(!pFpB) return false;

	this->m_posXYZW[0] = (pFpA->m_posXYZW[0] + pFpB->m_posXYZW[0])/2.0;
	this->m_posXYZW[1] = (pFpA->m_posXYZW[1] + pFpB->m_posXYZW[1])/2.0;
	this->m_posXYZW[2] = (pFpA->m_posXYZW[2] + pFpB->m_posXYZW[2])/2.0;
	this->m_vctXYRD[0] = (pFpA->m_vctXYRD[0] + pFpB->m_vctXYRD[0])/2.0;
	this->m_vctXYRD[1] = (pFpA->m_vctXYRD[1] + pFpB->m_vctXYRD[1])/2.0;
	this->m_vctXYRD[2] = (pFpA->m_vctXYRD[2] + pFpB->m_vctXYRD[2])/2.0;
	this->m_fFiducialSize3D = (pFpA->m_fFiducialSize3D + pFpB->m_fFiducialSize3D)/2.0;
	this->m_nFiducialSize2D = (pFpA->m_nFiducialSize2D + pFpB->m_nFiducialSize2D)/2.0;

	return true;
}



int CFiduciaryPtxj::showDlgSetup()
{
	CDlgFiducialSetup st;
	st.m_dPosx = m_posXYZW[0];
	st.m_dPosy = m_posXYZW[1];
	st.m_dPosz = m_posXYZW[2];
	st.m_sName = m_sName;

	if (IDOK == st.DoModal()){
		m_posXYZW[0] = st.m_dPosx;
		m_posXYZW[1] = st.m_dPosy;
		m_posXYZW[2] = st.m_dPosz;
		m_sName = st.m_sName;
		return true;
	}

	return false;
}
