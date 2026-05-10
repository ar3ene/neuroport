
#pragma once
#include "SoftwareCheck06Mail.h"

class AFX_EXT_CLASS CSoftwareCheckxj : public CSoftwareCheck06Mail
{
public:
	CSoftwareCheckxj();
	virtual ~CSoftwareCheckxj();
public:
	int showDlg2ActiveProduct(CString& sCode);
};
//	int activeCode(CString sCode);
//
//int CSoftwareCheckxj::activeCode(CString sCode)
//{
//	int nSz = sCode.GetLength();
//	//if (nSz < CD_KEY_LEN) return false;
//
//	TCHAR* pC = sCode.GetBuffer();
//
//	return 0;
//}
// 