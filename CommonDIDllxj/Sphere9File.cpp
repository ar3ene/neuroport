#include "stdafx.h"
#include "Sphere9File.h"

CSphere9File::CSphere9File(void)
{
}

CSphere9File::~CSphere9File(void)
{
}

int CSphere9File::serialize(CArchive &ar)
{
   	CString MW = _T("SPHERE");
	DWORD version = 20100803; 
   	if (ar.IsStoring()){
		ar << MW;
		ar << version;
		if(!this->serialize20100803(ar)) return false;;
		ar.Flush();
		return true;
	}else{
		CString s;
		ar >> s;
		if(0 != s.Compare(MW)){
			::AfxMessageBox(_T("Sphere File format error"));
			return false;
		}
		DWORD ver;
		ar >> ver;
		switch(ver){
			case 20100803:
				return this->serialize20100803(ar);
				break;
 			default:
				::AfxMessageBox(_T("Unsupported Sphere file"));
				return false;
		}
	}
	return false;
}
int CSphere9File::serialize20100803(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << m_XYZR[0];
		ar << m_XYZR[1];
		ar << m_XYZR[2];
		ar << m_XYZR[3];
		ar << m_bShow;
		ar << m_nID;
		ar << m_sName;
	}else{
		ar >> m_XYZR[0];
		ar >> m_XYZR[1];
		ar >> m_XYZR[2];
		ar >> m_XYZR[3];
		ar >> m_bShow;
		ar >> m_nID;
		ar >> m_sName;
	}
	return true;
}
