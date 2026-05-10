#if !defined(AFX_DLGDIGITDATATRANSFORM_H__EB1A8BA0_117C_11D5_AD79_0050DA811E3E__INCLUDED_)
#define AFX_DLGDIGITDATATRANSFORM_H__EB1A8BA0_117C_11D5_AD79_0050DA811E3E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgDigitDataTransform.h : header file
//
#include "DigitData9File.h"	// Added by ClassView
#include "resourcePhDigitalDataDll.h"
//#include "StatCanvasIGS3D.h"
/////////////////////////////////////////////////////////////////////////////
// CDlgDigitDataTransform dialog

class CDlgDigitDataTransform : public CDialog
{
// Construction
public:
	CDlgDigitDataTransform(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgDigitDataTransform)
	enum { IDD = IDD_DIGITDATA_TRANSFORM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgDigitDataTransform)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgDigitDataTransform)
	afx_msg void OnBtnReversex();
	afx_msg void OnBtnReversey();
	afx_msg void OnBtnReversez();
	afx_msg void OnBtnFlipx2y();
	afx_msg void OnBtnFlipx2z();
	afx_msg void OnBtnFlipy2z();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedTransformApply();
	afx_msg void OnBnClickedTransformOk();
	afx_msg void OnBnClickedEstimateFiducialPts();
	int data2dlg(void);
	int dlg2data(void);
	CDigitData9File *m_pDigitData9File;
//	CStatCanvasIGS3D* m_pStatCanvasIGS3D;
	BOOL m_bX2Y;
	BOOL m_bX2Z;
	BOOL m_bY2Z;
	BOOL m_bReverseX;
	BOOL m_bReverseY;
	BOOL m_bReverseZ;
	int (* m_updtViewersCbk)(bool bErase);
	int _updateViewers(void);

	afx_msg void OnBnClickedCkReversex();
	afx_msg void OnBnClickedCkReversey();
	afx_msg void OnBnClickedCkReversez();
	afx_msg void OnBnClickedCkX2y();
	afx_msg void OnBnClickedCkX2z();
	afx_msg void OnBnClickedCkY2z();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDIGITDATATRANSFORM_H__EB1A8BA0_117C_11D5_AD79_0050DA811E3E__INCLUDED_)
