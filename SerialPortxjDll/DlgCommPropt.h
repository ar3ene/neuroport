#if !defined(AFX_DLGCOMMPROPT_H__F7177422_2EFD_11D4_8620_AA6442DAE238__INCLUDED_)
#define AFX_DLGCOMMPROPT_H__F7177422_2EFD_11D4_8620_AA6442DAE238__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgCommPropt.h : header file
//
#include "../SerialPortxjDll/Resource.h" //by jing

/////////////////////////////////////////////////////////////////////////////
// CDlgCommPropt dialog

class CDlgCommPropt : public CDialog
{
// Construction
public:
	COMMPROP m_commProp;
	CDlgCommPropt(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgCommPropt)
	enum { IDD = IDD_SP_COMMPROP };
	CString	m_srCommPropt;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgCommPropt)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int commProp2RichEditor();

	// Generated message map functions
	//{{AFX_MSG(CDlgCommPropt)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCOMMPROPT_H__F7177422_2EFD_11D4_8620_AA6442DAE238__INCLUDED_)
