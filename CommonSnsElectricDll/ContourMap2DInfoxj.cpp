#include "stdafx.h"
#include "ContourMap2DInfoxj.h"


CContourMap2DInfoxj::CContourMap2DInfoxj(void)
{
}


CContourMap2DInfoxj::~CContourMap2DInfoxj(void)
{
}


int CContourMap2DInfoxj::serialize20151216(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << m_fMe3dCntMapXmin;
		ar << m_fMe3dCntMapXmax;
		ar << m_fMe3dCntMapYmin;
		ar << m_fMe3dCntMapYmax;
		ar << m_fMe3dCntMapZmin;
		ar << m_fMe3dCntMapZmax;

		//contour map;
		ar << m_f2dCntMapXmin;
		ar << m_f2dCntMapXmax;
		ar << m_f2dCntMapYmin;
		ar << m_f2dCntMapYmax;
		ar << m_f2dCntMapScale;

		ar << m_bSnsLocNml2Siz;
	} else{
		ar >> m_fMe3dCntMapXmin;
		ar >> m_fMe3dCntMapXmax;
		ar >> m_fMe3dCntMapYmin;
		ar >> m_fMe3dCntMapYmax;
		ar >> m_fMe3dCntMapZmin;
		ar >> m_fMe3dCntMapZmax;

		//contour map;
		ar >> m_f2dCntMapXmin;
		ar >> m_f2dCntMapXmax;
		ar >> m_f2dCntMapYmin;
		ar >> m_f2dCntMapYmax;
		ar >> m_f2dCntMapScale;

		ar >> m_bSnsLocNml2Siz;
	}

	return true;

}


int CContourMap2DInfoxj::serializexj(CArchive& ar)
{
	DWORD   version = 20151216;
	CString magcod = _T("CONTOURMAP2DPARAMETERS");
	if (ar.IsStoring()){
		ar << magcod;
		ar << version;
		if (this->serialize20151216(ar)){
			ar.Flush();
			return true;
		} else{
			return false;
		}
	} else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)){
			::AfxMessageBox(_T("The opened file is not contour map parameters or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version){
			case  20151216:
				if (!this->serialize20151216(ar)) return false;
				break;
			default:
				return false;
		}
	}

	return true;
}
