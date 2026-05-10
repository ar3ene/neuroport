#pragma once
#include "resourcePhDigitalDataDll.h"
#include "DigitPtxj.h"
#include "ListDigitalDataxj.h"
// CDlgDigitPointEditor dialog

class CDlgDigitPointEditor : public CDialog
{
	DECLARE_DYNAMIC(CDlgDigitPointEditor)

public:
	CDlgDigitPointEditor(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgDigitPointEditor();

// Dialog Data
	enum { IDD = IDD_DIGIT_POINT_EDITOR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	CDigitPtxj* m_pDigitPtxj;

	int m_nEditID;
	double m_dLocationX;
	double m_dLocationY;
	double m_dLocationZ;
	double m_dOrientationX;
	double m_dOrientationY;
	double m_dOrientationZ;
	BOOL m_bShow;
	CString m_sLabel;
	int _data2dlg(void);
	int _dlg2data(void);
	CListDigitalDataxj* m_pListDigitDataxj;
	int* m_pnCurrentPt;
	afx_msg void OnBnClickedBtnDigitPointEditorApply();
	afx_msg void OnBnClickedBtnDigitPointEditorUpdate();
	afx_msg void OnBnClickedOk();
};
