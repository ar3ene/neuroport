#if !defined(AFX_DLGDIGITCOORDINATE_H__4F553DED_85D1_4E3C_B541_9519A230EF99__INCLUDED_)
#define AFX_DLGDIGITCOORDINATE_H__4F553DED_85D1_4E3C_B541_9519A230EF99__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgDigitCoordinate.h : header file
//
#include "DigitData9File.h"	// Added by ClassView
#include "afxwin.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitCoordinate dialog

class CDlgDigitCoordinate : public CDialog
{
// Construction
public:
	CDlgDigitCoordinate(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgDigitCoordinate)
	enum { IDD = IDD_DIGITDATA_COORDINATE };
	double	m_dDIDLocatX;
	double	m_dDIDLocatY;
	double	m_dDIDLocatZ;
	double	m_alignCenterRawX;
	double	m_alignCenterRawY;
	double	m_alignCenterRawZ;
	double	m_dDidAlignRatio;
	double	m_dDIDRotateX;
	double	m_dDIDRotateY;
	double	m_dDIDRotateZ;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgDigitCoordinate)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgDigitCoordinate)
	afx_msg void OnDiddcApply();
	afx_msg void OnBtnFitviewrange2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	int data2dlg();
	int dlg2data(void);
	int _updateDataViewers(void);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnHeadCenter();
	afx_msg void OnBnClickedBtnHeadCenterReset();
	afx_msg void OnSetFocus(CWnd* pOldWnd);

public:
	CStatic* m_pStatic3D;
	CDigitData9File *m_pDigitData9File;
	int (* m_updtViewersCbk)(bool bErase);

	afx_msg void OnBnClickedDiddcUpdate();
	BOOL m_bAlignCenterRaw;
	afx_msg void OnBnClickedBtnDigitAlignCenterRaw();
	afx_msg void OnBnClickedBtnDigitRotateReset();
	afx_msg void OnBnClickedCkAlignCenterRaw();
	BOOL m_bAlignCenterReslts;
	BOOL m_bRotateResults;
	afx_msg void OnBnClickedCkAlignCenter();
	afx_msg void OnBnClickedCkRotate();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDIGITCOORDINATE_H__4F553DED_85D1_4E3C_B541_9519A230EF99__INCLUDED_)
