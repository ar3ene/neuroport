#pragma once
#include "StaticImpedanceMapxj.h"
#include "ListEegImpedance.h"
#include "resource.h"
#include "afxwin.h"

class CDlgImpedanceShow : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgImpedanceShow)

public:
	CDlgImpedanceShow(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgImpedanceShow();

// Dialog Data
	enum { IDD = IDD_EEG_IMPEDANCE_TOPOGRAPH };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CListEegImpedance m_listboxEegChnl;
	CStaticImpedanceMapxj m_staticImpedanceMap;
	BOOL	m_bShowLabel;
	BOOL	m_bAutofit;
	BOOL	m_bRadiology;
	int		m_nSizeSensor;

	CString m_sDlgContMapWndTitle;
	CPoint m_ptMouseDown;

	double m_dZoomXtime;
	double m_dZoomYamplitude;
	__int64 m_nSelectB;
	__int64 m_nSelectE;
	__int64 m_nSelectSize;
	double m_dSelectLatencyB;
	double m_dSelectLatencyE;
	double m_dSelectLatencySz;

	int m_bFirstShow;

public:
	int dlg2data();
	int data2dlg();
public:
	virtual BOOL OnInitDialog();
 	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	afx_msg void OnDeltaposSpinSensorSize(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinZoomTime(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinZoomAmplitude(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnCntmapGetSelection();
	afx_msg void OnBnClickedBtnCntmapReset();
	afx_msg void OnBnClickedBtnApply();
	afx_msg void OnBnClickedCkShowLabel();
	afx_msg void OnBnClickedCkLeftRightFlip();
	afx_msg void OnBnClickedCkShowAutofit();
	afx_msg void OnEnChangeEditSensorRadial();
	afx_msg void OnEnChangeEditSelectStartPoint();
	afx_msg void OnEnChangeEditSelectEndPoint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnBnClickedBtnCheckSelectChnlImpedance();
};

//	BOOL	m_bShowSensor;	 must show
