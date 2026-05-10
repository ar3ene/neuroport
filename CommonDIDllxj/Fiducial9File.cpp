#include "stdafx.h"
#include "Fiducial9File.h"

CFiducial9File::CFiducial9File(void)
{
}

CFiducial9File::~CFiducial9File(void)
{
}


int CFiducial9File::serialize(CArchive &ar)
{
	CString MW = _T("FIDS3D");
	DWORD version = 20100626; 
	if (ar.IsStoring()){
		//keep version for update;
		ar << MW;
		ar << version;
		if(!serialize20100626(ar)) return false; 
		ar.Flush();
		return true;
	}else{
		CString s;
		ar >> s;
		if(0 != s.Compare(MW)){
			::AfxMessageBox(_T("Fiducial points  File format error"));
			return false;
		}
		ar >> version;
		switch(version){
			case 20100626:
				return this->serialize20100626(ar);
				break;
			default:
				::AfxMessageBox(_T("Unsupported fiducial points file"));
				return false;
		}
	}
	return false;
}


int CFiducial9File::serialize20100626(CArchive &ar)
{
	if (ar.IsStoring()){
		ar << this->m_bShowFiducialPoints;
		ar << this->m_fFiducialSize3D;
		ar << this->m_nFiducialSize2D;
		ar << this->m_bFiducial2DOverlap;
		ar << this->m_fRadian;
		ar << this->m_nSetFdpTotal;
		ar << this->m_bMeasured;

	}else{
		ar >> this->m_bShowFiducialPoints;
		ar >> this->m_fFiducialSize3D;
		ar >> this->m_nFiducialSize2D;
		ar >> this->m_bFiducial2DOverlap;
		ar >> this->m_fRadian;
		ar >> this->m_nSetFdpTotal;
		ar >> this->m_bMeasured;
	}
	//COMMON;
	for(int i=0; i < 6; i++){
		if(!this->NLRITB[i].serialize(ar)) return false;
	}
	return true;
}
 