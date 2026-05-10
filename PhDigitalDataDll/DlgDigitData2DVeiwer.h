#if !defined(AFX_DLGDIGITDATA2DVEIWER_H__399AE3A0_1147_11D5_AD79_0050DA811E3E__INCLUDED_)
#define AFX_DLGDIGITDATA2DVEIWER_H__399AE3A0_1147_11D5_AD79_0050DA811E3E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgDigitData2DVeiwer.h : header file
//
#include "DigitData9File.h"	// Added by ClassView
#include "resourcePhDigitalDataDll.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitData2DVeiwer dialog

class   CDlgDigitData2DVeiwer : public CDialog
{
// Construction
public:
	CDlgDigitData2DVeiwer(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgDigitData2DVeiwer)
	enum { IDD = IDD_DIGITDATA_2DVIEW };
	CButton	m_ckConstrainProportion;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgDigitData2DVeiwer)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgDigitData2DVeiwer)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnCkConstrainProportion();
	afx_msg void OnMdd2dOptionConstprop();
	afx_msg void OnUpdateMdd2dOptionConstprop(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	int draw3Rect(CDC *pDC);
	CDigitData9File *m_pDigit9File;

protected:
	int m_nDigitStage;
	BOOL m_bContrainProportion;
	int m_nButtonH;
	CRect Rxy, Rxz,Ryz;

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDIGITDATA2DVEIWER_H__399AE3A0_1147_11D5_AD79_0050DA811E3E__INCLUDED_)
