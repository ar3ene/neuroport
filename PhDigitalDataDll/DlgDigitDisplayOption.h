#if !defined(AFX_DLGDIGITDISPLAYOPTION_H__1F1141E0_0F2C_11D5_AD79_0050DA811E3E__INCLUDED_)
#define AFX_DLGDIGITDISPLAYOPTION_H__1F1141E0_0F2C_11D5_AD79_0050DA811E3E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgDigitDisplayOption.h : header file
//
#include "DigitData7Display3D.h"	// Added by ClassView
#include "resourcePhDigitalDataDll.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitDisplayOption dialog

class AFX_EXT_CLASS CDlgDigitDisplayOption : public CDialog
{
// Construction
public:
	CDlgDigitDisplayOption(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgDigitDisplayOption)
	enum { IDD = IDD_DIGITDATA_DRAW_OPTION };
	//int		m_nDigitDataDisplayOptions;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgDigitDisplayOption)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgDigitDisplayOption)
	virtual BOOL OnInitDialog();
	afx_msg void OnDigitDisplayPt();
	afx_msg void OnDigitDisplayCube();
	afx_msg void OnDigitDisplaySphere();
	afx_msg void OnBtnDddoShowupdate();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	int data2dlg();
	int dlg2data(void);
	int (* m_updtViewersCbk)(bool bErase);

	CDigitData7Display3D *m_pDigitDataGL;
	int m_nDigitDataDisplayOptions;
	double m_dFiducialSize;
	double m_dSensorSize;
	double m_dShapeSize;
	int m_nTrackerShape;
	int m_nArrowOption;
	double m_dTrackSize;
	double m_dTrackLineSize;
	double m_d2PtsArrowSize;
	double m_d2PtsArrowLength;
	int _updateViewers(void);
	afx_msg void OnBnClickedBtnDddoApply();
	afx_msg void OnBnClickedRadioTrackShapeDot();
	afx_msg void OnBnClickedRadioTrackShapeCross();
	afx_msg void OnBnClickedRadioTrackShapePointer();
	afx_msg void OnBnClickedRadioTrack2pointsArrow();
	afx_msg void OnBnClickedRadioTrack1pointsArrow();
	afx_msg void OnBnClickedExit();
	afx_msg void OnBnClickedTrackerColor();
	afx_msg void OnBnClickedRadioArrowTo();
	afx_msg void OnBnClickedRadioArrowFrom();
	afx_msg void OnBnClickedRadioArrowBoth();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDIGITDISPLAYOPTION_H__1F1141E0_0F2C_11D5_AD79_0050DA811E3E__INCLUDED_)
