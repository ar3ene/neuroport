#pragma once
#include <afxdialogex.h>
#include "MeAcqDataxj.h"
#include "ListAcqMagsensorxj.h"
#include "resource.h"

class CDlgAcqMEGManager : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgAcqMEGManager)

public:
	CDlgAcqMEGManager(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgAcqMEGManager();

// Dialog Data
	enum { IDD = IDD_MEG_SENSOR_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CMeAcqDataxj *m_pMegData;

	CListAcqMagsensorxj	m_listMedSensors;
	double	m_fFilter;
	double	m_fGain;
	double	m_fImpedance;
	CString	m_sName;
	double	m_fPosX;
	double	m_fPosY;
	double	m_fPosZ;
	BOOL	m_bGoodChannel;
	BOOL	m_bShow;
	BOOL	m_bShowMeasuredSensors;
	BOOL m_bShowMEGSnsor;
	CWnd* m_pView;
	//int(*m_cbfSensorSetting)(int nCrntChannel, int nTotalChannel);


public:
	int dlg2data();
	int data2dlg();
	virtual BOOL OnInitDialog();
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnItemchangedListMedSensors(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnStateGood();
	afx_msg void OnStateShow();
	afx_msg void OnStateMeasurechannelOnly();
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	afx_msg void OnEditMeSensorGood();
	afx_msg void OnEditMeSensorShow();
	afx_msg void OnBnClickedStateShowMegSensorOnly();
	afx_msg void OnBnClickedBtnSensorPmtApply();

};
