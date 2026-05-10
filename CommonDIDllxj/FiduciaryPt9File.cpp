#include "stdafx.h"
#include "FiduciaryPt9File.h"

CFiduciaryPt9File::CFiduciaryPt9File(void)
{
}

CFiduciaryPt9File::~CFiduciaryPt9File(void)
{
}

int CFiduciaryPt9File::serialize(CArchive &ar)
{
	//DWORD version = 20100626; 
	//DWORD version = 20110218; 
	DWORD version = 20160218; 
 	CString MW = _T("FIDPT3D");

	if (ar.IsStoring()){
		ar << MW;
		ar << version;
		if (!this->serialize20160218(ar)) return false;;
		//if(!this->serialize20110218(ar)) return false;;
		//if(!this->serialize20100626(ar)) return false;;
		ar.Flush();
		return true;
	}else{
		CString s;
		ar >> s;
		if(0 != s.Compare(MW)){
			::AfxMessageBox(_T("Fiducial point 3D File format error"));
			return false;
		}
		DWORD ver;
		ar >> ver;
		switch(ver){
			case 20160218:
				return this->serialize20160218(ar);
				break;
			case 20110218:
				return this->serialize20110218(ar);
			case 20100626:
				return this->serialize20100626(ar);
				break;
 			default:
				::AfxMessageBox(_T("Unsupported Fiducial file"));
				return false;
		}
	}
	return true;
}

int CFiduciaryPt9File::serialize20100626(CArchive &ar)
{
	if (ar.IsStoring()){
		ar << m_vctXYRD[0];
		ar << m_vctXYRD[1];
		ar << m_vctXYRD[2];
		ar << m_vctXYRD[3];

		ar << this->m_posXYZW[0];
		ar << this->m_posXYZW[1];
		ar << this->m_posXYZW[2];
		ar << this->m_posXYZW[3];

		ar << this->m_clrRGBA[0];
		ar << this->m_clrRGBA[1];
		ar << this->m_clrRGBA[2];
		ar << this->m_clrRGBA[3];

		ar << this->m_bSet;
		ar << this->m_uDrawShape;
		ar << this->m_bDrawFiducial2DOverlap;
		ar << this->m_fFiducialSize3D;
		ar << this->m_nFiducialSize2D;

	}else{
		ar >> m_vctXYRD[0];
		ar >> m_vctXYRD[1];
		ar >> m_vctXYRD[2];
		ar >> m_vctXYRD[3];

		ar >> this->m_posXYZW[0];
		ar >> this->m_posXYZW[1];
		ar >> this->m_posXYZW[2];
		ar >> this->m_posXYZW[3];

		ar >> this->m_clrRGBA[0];
		ar >> this->m_clrRGBA[1];
		ar >> this->m_clrRGBA[2];
		ar >> this->m_clrRGBA[3];

		ar >> this->m_bSet;
		ar >> this->m_uDrawShape;
		ar >> this->m_bDrawFiducial2DOverlap;
		ar >> this->m_fFiducialSize3D;
		ar >> this->m_nFiducialSize2D;
	}

	return true;
}

int CFiduciaryPt9File::serialize20110218(CArchive& ar)
{
	if(ar.IsStoring()){
		for(int i=0; i < 4; i++){
			ar << this->m_posXYZW[i];
			ar << this->m_dirXYZW[i];
			ar << this->m_vctXYRD[i];
			ar << this->m_clrRGBA[i];
		}
		ar << this->m_bSet;
		ar << this->m_uDrawShape;
		ar << this->m_bDrawFiducial2DOverlap;
		ar << this->m_fFiducialSize3D;
		ar << this->m_nFiducialSize2D;

	}else{

		for(int i=0; i < 4; i++){
			ar >> this->m_posXYZW[i];
			ar >> this->m_dirXYZW[i];
			ar >> this->m_vctXYRD[i];
			ar >> this->m_clrRGBA[i];
		}
		ar >> this->m_bSet;
		ar >> this->m_uDrawShape;
		ar >> this->m_bDrawFiducial2DOverlap;
		ar >> this->m_fFiducialSize3D;
		ar >> this->m_nFiducialSize2D;
	}

	return true;
}


int CFiduciaryPt9File::serialize20160218(CArchive& ar)
{
	if (ar.IsStoring()){
		for (int i = 0; i < 4; i++){
			ar << this->m_posXYZW[i];
			ar << this->m_dirXYZW[i];
			ar << this->m_vctXYRD[i];
			ar << this->m_clrRGBA[i];
		}
		ar << this->m_bSet;
		ar << this->m_uDrawShape;
		ar << this->m_bDrawFiducial2DOverlap;
		ar << this->m_fFiducialSize3D;
		ar << this->m_nFiducialSize2D;

		ar << this->m_sName;
	} else{

		for (int i = 0; i < 4; i++){
			ar >> this->m_posXYZW[i];
			ar >> this->m_dirXYZW[i];
			ar >> this->m_vctXYRD[i];
			ar >> this->m_clrRGBA[i];
		}
		ar >> this->m_bSet;
		ar >> this->m_uDrawShape;
		ar >> this->m_bDrawFiducial2DOverlap;
		ar >> this->m_fFiducialSize3D;
		ar >> this->m_nFiducialSize2D;

		ar >> this->m_sName;
	}

	return true;
}
