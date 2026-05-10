#pragma once
#include "resourceScreenShotxjDll.h"
#include "MeScreenCapturexj.h"

class CDlgMeScreenCapture : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgMeScreenCapture)

public:
	CDlgMeScreenCapture(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgMeScreenCapture();

// Dialog Data
	enum { IDD = IDD_SCREEN_SHOT_CIMAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CMeScreenCapturexj* m_pMeScreenCapturexj;

public:

	afx_msg void OnBnClickedBtnCaptureEntireScreen();
	afx_msg void OnBnClickedBtnTopWindow();
	afx_msg void OnBnClickedScreenshotSelectArea();
	afx_msg void OnBnClickedOk();
	int checkInitScreenCapture();
	int updateAllViews();
};
