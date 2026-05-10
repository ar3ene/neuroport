#pragma once
#include "CDlgMeAcq07Data.h"

class CDlgMeAcq08Show : public CDlgMeAcq07Data
{
	DECLARE_DYNAMIC(CDlgMeAcq08Show)

public:
	CDlgMeAcq08Show(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq08Show();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClickedBtnSetupView();
	afx_msg void OnCbnSelchangeCmbMegShowType();
	afx_msg void OnCbnSelchangeCmbMegShowSubtype();
	afx_msg void OnCbnSelchangeCmbShowChnlType();
	afx_msg void OnDeltaposSpinAmpscaleyMeg(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinAmpscaleyEeg(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinTimescalex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEnChangeEditAmpscaleyMeg();
	afx_msg void OnEnChangeEditAmpscaleyEeg();
	afx_msg void OnEnChangeEditTimescalex();
	afx_msg void OnClickedBtnWaveRefresh();
	afx_msg void OnViewSetupwaveformshow();
	afx_msg void OnViewCheckeegimpedence();
};
