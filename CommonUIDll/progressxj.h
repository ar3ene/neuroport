//// Progressxj.h: interface for the CProgressxj class.
////
////////////////////////////////////////////////////////////////////////
//
//#if !defined(AFX_PROGRESSXJ_H__4ABC4A4C_BE4D_11D4_8620_444553540001__INCLUDED_)
//#define AFX_PROGRESSXJ_H__4ABC4A4C_BE4D_11D4_8620_444553540001__INCLUDED_
//
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
#pragma once

class AFX_EXT_CLASS CProgressxj  
{
public:
	CProgressxj();
	virtual ~CProgressxj();

public:
	int setPosition(int pos);
	int setRange(int lower, int high);
	int showProgress(CString sTitle = _T("Progress"));

protected:
	//CDlgProgressxj *m_pDlgProgressxj;
	CDialog *m_pDlgProgressxj;
public:
	int m_nCancel;
};
//
//#endif // !defined(AFX_PROGRESSXJ_H__4ABC4A4C_BE4D_11D4_8620_444553540001__INCLUDED_)
