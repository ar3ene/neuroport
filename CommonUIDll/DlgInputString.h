 
#pragma once
//#include "..\CommonUIDll\resourceCommonUIDll.h"
 
class AFX_EXT_CLASS CDlgInputString : public CDialog
{
 public:
	CDlgInputString(CWnd* pParent = NULL);   // standard constructor


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
 	//enum { IDD = IDD_INPUT_STRING };
	DECLARE_MESSAGE_MAP()

public:
	CString	m_sInputName;
 
protected:
	virtual void OnOK();
	virtual BOOL OnInitDialog();
 };
 