#pragma once

#include "AcqDrawxj.h"
#include "Resource.h"

class CDlgAcqShowSetting : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgAcqShowSetting)

public:
	CDlgAcqShowSetting(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgAcqShowSetting();

// Dialog Data
	enum { IDD = IDD_ACQ_SHOW_PARAMETERS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	//CArrayMEDataSetxj* m_pAryMeDataSet;// CMEGDataxj* (*m_cbfGetMEGData)(CPtrArray** ppMA);//working document
	CMeAcqDataxj *m_pMegData;
	CAcqDrawxj *m_pMegDrawxj;

	float	m_fLatencyX;
	int		m_nSampleDisplayIndex;
	float m_fAmplitudeMEGSensorY;
	float m_fAmplitudeMEGRefY;
	float m_fAmplitudeEEGSensorY;
	float m_fAmplitudeEEGRefY;
	float m_fAmplitudeOtherY;
	float m_fTriggerScaleY;
	double m_fAmplitudeAccelerometerY;
	double m_fAmplitudeAnalogY;

	BOOL m_bDrawScaleBarX;
	BOOL m_bDrawScaleBarY;
	BOOL m_bShowScaleNote;
	BOOL m_bDrawBaseLine;
	int m_nColumnOffSetX;
	BOOL m_bShowChannelName;
	BOOL m_bShowColumnValue;

	BOOL m_bShowMarkLines;
	BOOL m_bShowTrialInfo;

	CComboBox m_cmbMarkLineType;
	BOOL m_bMarkLineSyncView;
	__int64 m_nSyncViewOffset2PtB;
	BOOL m_bMkLineInvertHighligh;

	BOOL m_bShowDataValuePeak;

	CWnd *m_pView;

public:
	int dlg2data();
	int data2dlg();
	int updateView(void);
	int updateMEGData(void);
public:
	virtual BOOL OnInitDialog();

public:
	afx_msg void OnWaveformPen();
	afx_msg void OnApply();
	afx_msg void OnDeltaposSpinScaleLatency(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChangeEditScaleLatency();
	afx_msg void OnChangeEditScaleAmplitude();
	afx_msg void OnChangeEditScaleTrigger();
	afx_msg void OnDeltaposSpinScaleAmplitude(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinScaleTrigger(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinShowSampleBeginIndex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChangeEditShowSampleBeginIndex();
	afx_msg void OnBnClickedCkTimeDmnScalebar();
	afx_msg void OnBnClickedCkTimeDmnBasebar();
	afx_msg void OnEnChangeEditScaleAmplitudeMegRef();
	afx_msg void OnEnChangeEditScaleAmplitudeEegSensor();
	afx_msg void OnEnChangeEditScaleAmplitudeEegRef();
	afx_msg void OnEnChangeEditScaleOtherChannels();
	afx_msg void OnDeltaposSpinScaleAmplitudeMegRef(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinScaleAmplitudeEegSensor(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinScaleAmplitudeEegRef(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinScaleOtherChannels(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnTextFont();
	afx_msg void OnBnClickedCkTimeDmnChanlName();
	afx_msg void OnBnClickedCkTimeDmnDataValue();
	afx_msg void OnBnClickedCkMarkLines();
	afx_msg void OnBnClickedCkTrialInfo();
	afx_msg void OnBnClickedCkShowScaleNote();
	afx_msg void OnBnClickedCkAmpyGridLines();
	afx_msg void OnCbnSelchangeComboMarkLineType();
	afx_msg void OnBnClickedCkMarkLineSyncView();
	afx_msg void OnEnChangeEditMarkLineSyncviewOffset();
	afx_msg void OnBnClickedWaveformPenSelect();

	afx_msg void OnEnChangeEditScaleAmplitudeAccelerometer();
	afx_msg void OnDeltaposSpinScaleAmplitudeAccelerometer(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeEditScaleAmplitudeAnalog();
	afx_msg void OnDeltaposSpinScaleAmplitudeAnalog(NMHDR *pNMHDR, LRESULT *pResult);
};
//float m_fAmplitudeVirtMEGY;
//float m_fAmplitudeVirtEEGY;
//float m_fAmplitudeVirtSrc;
//, m_fAmplitudeVirtMEGY(0)
//		, m_fAmplitudeVirtEEGY(0)
//		, m_fAmplitudeVirtSrc(0)
	//afx_msg void OnEnChangeEditScaleAmplitudeMegVirtchnl();
	//afx_msg void OnDeltaposSpinScaleAmplitudeMegVirtchnl(NMHDR *pNMHDR, LRESULT *pResult);
	//afx_msg void OnEnChangeEditScaleAmplitudeEegVirtchnl();
	//afx_msg void OnDeltaposSpinScaleAmplitudeEegVirtchnl(NMHDR *pNMHDR, LRESULT *pResult);
	//afx_msg void OnEnChangeEditScaleAmplitudeSrcVirtchnl();
	//afx_msg void OnDeltaposSpinScaleAmplitudeSrcVirtchnl(NMHDR *pNMHDR, LRESULT *pResult);
	//ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_MEG_VIRTCHNL, &CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeMegVirtchnl)
	//ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_MEG_VIRTCHNL, &CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeMegVirtchnl)
	//ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_EEG_VIRTCHNL, &CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeEegVirtchnl)
	//ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_EEG_VIRTCHNL, &CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeEegVirtchnl)
	//ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_SRC_VIRTCHNL, &CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeSrcVirtchnl)
	//ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_SRC_VIRTCHNL, &CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeSrcVirtchnl)
//
//void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeMegVirtchnl()
//{
//	this->dlg2data();
//	this->updateView();
//}
//
//void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeMegVirtchnl(NMHDR *pNMHDR, LRESULT *pResult)
//{
//	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
//	//NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
//
//	if (-1 == pNMUpDown->iDelta) {//decrease;
//		this->m_fAmplitudeVirtMEGY *= 2.0;
//	} else if (1 == pNMUpDown->iDelta) {//increase;
//		this->m_fAmplitudeVirtMEGY /= 2.0;
//	}
//	this->UpdateData(false);
//	this->dlg2data();
//	this->updateView();
//
//	*pResult = 0;
//
//}
//
//void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeEegVirtchnl()
//{
//	this->dlg2data();
//	this->updateView();
//
//}
//
//void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeEegVirtchnl(NMHDR *pNMHDR, LRESULT *pResult)
//{
//	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
//	//NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
//
//	if (-1 == pNMUpDown->iDelta) {//decrease;
//		this->m_fAmplitudeVirtEEGY *= 2.0;
//	} else if (1 == pNMUpDown->iDelta) {//increase;
//		this->m_fAmplitudeVirtEEGY /= 2.0;
//	}
//	this->UpdateData(false);
//	this->dlg2data();
//	this->updateView();
//
//	*pResult = 0;
//}
//
//void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeSrcVirtchnl()
//{
//	this->dlg2data();
//	this->updateView();
//}
//
//void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeSrcVirtchnl(NMHDR *pNMHDR, LRESULT *pResult)
//{
//	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
//	//NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
//
//	if (-1 == pNMUpDown->iDelta) {//decrease;
//		this->m_fAmplitudeVirtSrc *= 2.0;
//	} else if (1 == pNMUpDown->iDelta) {//increase;
//		this->m_fAmplitudeVirtSrc /= 2.0;
//	}
//	this->UpdateData(false);
//	this->dlg2data();
//	this->updateView();
//
//	*pResult = 0;
//}

