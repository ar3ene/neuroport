#pragma once

//#include "MEGDrawxj.h"
#include "ButtonColor.h"
#include "resourceCommonUIDll.h"
 
class AFX_EXT_CLASS CDlgPenSetup : public CDialog
{
// Construction
public:
	CDlgPenSetup(CWnd* pParent = NULL);   // standard constructor
	enum { IDD = IDD_PEN_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

protected:
	DECLARE_MESSAGE_MAP()
public:
	CWnd *m_pView;
	int m_nPenWidth;
	int m_nPenStyle;
	COLORREF m_color;
	CButtonColor m_btnSetColor;
	CComboBox	m_cbPenWidth;
	CComboBox	m_cbPenStyle;

	//CMEGDataxj *m_pMegData;
	//CMEGDrawxj *m_pMegDrawxj;
	CPen* m_pPenSet;

public:
	int getNewPen();


private:
	int updatePenWidth();
	int updatePenStyle();
	int initPenStyle();
	int initPenWidth();
public:
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnBtnColor();
	afx_msg void OnBtnUpdate();
	afx_msg void OnSelchangeCbPsDrawline();
	afx_msg void OnSelchangeCbPwDrawline();
};

