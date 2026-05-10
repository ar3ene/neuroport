#if !defined(AFX_DLGSCREENSHOTXJ_H__0CCC1F40_5878_4194_93F9_51F1C7E55A6E__INCLUDED_)
#define AFX_DLGSCREENSHOTXJ_H__0CCC1F40_5878_4194_93F9_51F1C7E55A6E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgScreenShotxj.h : header file
//

#include "ScreenCaptureWin.h" //jing
#include "StaticScreenShotCanvas.h" //jing
#include "../ScreenShotxjDll/resourceScreenShotxjDll.h" //jing
#include "afxwin.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgScreenShotxj dialog

class CDlgScreenShotxj : public CDialog
{
// Construction
public:
	CDlgScreenShotxj(CWnd* pParent = NULL);   // standard constructor
	enum { IDD = IDD_SCREEN_SHOTXJ };

	virtual BOOL DestroyWindow();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CStaticScreenShotCanvas	m_staticScreenShotCanvas;
	CScreenCaptureWin * m_pScreenCaptureWin;

	bool m_bDestroyWnd;
	CBitmap m_bmpSaveCaptured;
	CBitmap m_bmpCaptCpy;
	CBitmap m_bmpCaptSav;
	CButton m_btnSaveCaptured;
	CButton	m_btnCaptSave;
	CButton	m_btnCaptureCpy;
public:

	int initCaptureCpy();
	int cleanCaptureWin();
public:

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnSaveImage();
	afx_msg void OnBtnCaptureCopy();
	afx_msg void OnPaint();
	virtual void OnOK();
	afx_msg void OnScreenshotSave();
	afx_msg void OnBnClickedOk();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSCREENSHOTXJ_H__0CCC1F40_5878_4194_93F9_51F1C7E55A6E__INCLUDED_)
