#pragma once
#include "FiduciaryPt9File.h" //jing


class AFX_EXT_CLASS CFiduciaryPtxj  : public CFiduciaryPt9File
{
public:
	CFiduciaryPtxj();
	virtual ~CFiduciaryPtxj();
public:
	int setFiducialColor(CWnd *pView);
	int average2FiducialPts(CFiduciaryPtxj* pFpA, CFiduciaryPtxj* pFpB);
	CFiduciaryPtxj& operator =(const CFiduciaryPtxj &xyzf);


public:
	int showDlgSetup();
};
//// FiduciaryPtxj.h: interface for the CFiduciaryPtxj class.
////
////////////////////////////////////////////////////////////////////////
//
//#if !defined(AFX_FIDUCIARYPTXJ_H__798FAFCD_7A2B_4393_9468_27957E5AAEA5__INCLUDED_)
//#define AFX_FIDUCIARYPTXJ_H__798FAFCD_7A2B_4393_9468_27957E5AAEA5__INCLUDED_
//
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
//#endif // !defined(AFX_FIDUCIARYPTXJ_H__798FAFCD_7A2B_4393_9468_27957E5AAEA5__INCLUDED_)
	//this->m_posXYZW[0] = xyzf.m_posXYZW[0];
	//this->m_posXYZW[1] = xyzf.m_posXYZW[1];
	//this->m_posXYZW[2] = xyzf.m_posXYZW[2];
	//this->m_posXYZW[3] = xyzf.m_posXYZW[3];
	//this->m_vctXYRD[0] = xyzf.m_vctXYRD[0];
	//this->m_vctXYRD[1] = xyzf.m_vctXYRD[1];
	//this->m_vctXYRD[2] = xyzf.m_vctXYRD[2];
	//this->m_vctXYRD[3] = xyzf.m_vctXYRD[3];
	//this->m_clrRGBA[3] = xyzf.m_clrRGBA[3];
	//this->m_clrRGBA[2] = xyzf.m_clrRGBA[2];
	//this->m_clrRGBA[1] = xyzf.m_clrRGBA[1];
	//this->m_clrRGBA[0] = xyzf.m_clrRGBA[0];