// SoftwareCheckxj.cpp: implementation of the CSoftwareCheckxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SoftwareCheckxj.h"

#include "DlgSoftwareActive.h"

CSoftwareCheckxj::CSoftwareCheckxj()
{

}

CSoftwareCheckxj::~CSoftwareCheckxj()
{

}

int CSoftwareCheckxj::showDlg2ActiveProduct(CString& sCode)
{

	CDlgSoftwareActive dlgsa;

	dlgsa.m_pSoftwareCheck06Mail = this;
	dlgsa.m_sCpuProductID = sCode;

	if (IDOK != dlgsa.DoModal()){
		//sCode.Empty();
		return false;
	}
	else{
		sCode = dlgsa.m_sActCpuKey;
		return dlgsa.m_bActiveProduct;
	}

	return true;
}
