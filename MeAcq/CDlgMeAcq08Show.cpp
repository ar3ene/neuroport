// CDlgMeAcq08Show.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq08Show.h"
#include "afxdialogex.h"


// CDlgMeAcq08Show dialog

IMPLEMENT_DYNAMIC(CDlgMeAcq08Show, CDlgMeAcq07Data)

CDlgMeAcq08Show::CDlgMeAcq08Show(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq07Data(pParent)
{

}

CDlgMeAcq08Show::~CDlgMeAcq08Show()
{
}

void CDlgMeAcq08Show::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq07Data::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeAcq08Show, CDlgMeAcq07Data)
	ON_BN_CLICKED(IDC_BTN_SETUP_VIEW, &CDlgMeAcq08Show::OnClickedBtnSetupView)
	ON_CBN_SELCHANGE(IDC_CMB_MEG_SHOW_TYPE, &CDlgMeAcq08Show::OnCbnSelchangeCmbMegShowType)
	ON_CBN_SELCHANGE(IDC_CMB_MEG_SHOW_SUBTYPE, &CDlgMeAcq08Show::OnCbnSelchangeCmbMegShowSubtype)
	ON_CBN_SELCHANGE(IDC_CMB_SHOW_CHNL_TYPE, &CDlgMeAcq08Show::OnCbnSelchangeCmbShowChnlType)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_AMPSCALEY_MEG, &CDlgMeAcq08Show::OnDeltaposSpinAmpscaleyMeg)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_AMPSCALEY_EEG, &CDlgMeAcq08Show::OnDeltaposSpinAmpscaleyEeg)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TIMESCALEX, &CDlgMeAcq08Show::OnDeltaposSpinTimescalex)
	ON_EN_CHANGE(IDC_EDIT_AMPSCALEY_MEG, &CDlgMeAcq08Show::OnEnChangeEditAmpscaleyMeg)
	ON_EN_CHANGE(IDC_EDIT_AMPSCALEY_EEG, &CDlgMeAcq08Show::OnEnChangeEditAmpscaleyEeg)
	ON_EN_CHANGE(IDC_EDIT_TIMESCALEX, &CDlgMeAcq08Show::OnEnChangeEditTimescalex)
	ON_BN_CLICKED(IDC_BTN_WAVE_REFRESH, &CDlgMeAcq08Show::OnClickedBtnWaveRefresh)
	ON_COMMAND(ID_VIEW_SETUPWAVEFORMSHOW, &CDlgMeAcq08Show::OnViewSetupwaveformshow)
	ON_COMMAND(ID_VIEW_CHECKEEGIMPEDENCE, &CDlgMeAcq08Show::OnViewCheckeegimpedence)
END_MESSAGE_MAP()




void CDlgMeAcq08Show::OnClickedBtnSetupView()
{
	if ((m_staticAcqView.m_pMegData) && (m_staticAcqView.m_pAcqDraw)) {
		m_staticAcqView.m_faceAcqShow.showDlgAcqShowSetting(m_staticAcqView.m_pMegData, m_staticAcqView.m_pAcqDraw, &m_staticAcqView);
	} else {
		AfxMessageBox(_T("Acq Data or Drawer is not intialized?!"));
	}

}


void CDlgMeAcq08Show::OnCbnSelchangeCmbMegShowType()
{
	int nIndex = m_cmbShowType.GetCurSel();
	int nTotal = m_cmbShowType.GetCount();
	if (nIndex == CB_ERR) return;

	m_cmbShowTypeSub.ResetContent();
	switch (nIndex) {
	case 0:
	{
		m_staticAcqView.m_pAcqDraw->m_uDisplayMode = SHOW_MODE_OVERLAY;
		m_cmbShowTypeSub.InsertString(0, _T("All"));
		m_cmbShowTypeSub.InsertString(1, _T("Two Sides"));
		m_cmbShowTypeSub.InsertString(2, _T("Four Regions"));
		int n = m_staticAcqView.m_pAcqDraw->getOverlayType();
		if (n < SM_OVERLAY_ALLCHNLS) n = SM_OVERLAY_ALLCHNLS;
		if (n > SM_OVERLAY_LFTRITFRNTBCK) n = SM_OVERLAY_LFTRITFRNTBCK;
		m_cmbShowTypeSub.SetCurSel(n);
	}
	break;
	default:
	{
		m_staticAcqView.m_pAcqDraw->m_uDisplayMode = SHOW_MODE_COLUMN;
		for (int i = 0; i < SM_COLUMN_NUM_MAX; i++) {
			CString s;
			if (i == 0) {
				s.Format(_T("%d Column"), i + 1);
			} else {
				s.Format(_T("%d Columns"), i + 1);
			}
			m_cmbShowTypeSub.AddString(s);//(i,s);
		}
		int n = m_staticAcqView.m_pAcqDraw->getDisplayColumn();
		m_cmbShowTypeSub.SetCurSel(n - 1);//the comb is 0-based index;
	}
	}

	if (m_staticAcqView.m_pAcqDraw) {
		m_staticAcqView.m_pAcqDraw->m_bFirstDrawAll = true;

		CRect r;
		this->m_staticAcqView.GetClientRect(r);
		m_staticAcqView.m_pAcqDraw->acqResetDrawPts(0, true, r);
	}
	m_staticAcqView._redraw4MainDataChange();

}


void CDlgMeAcq08Show::OnCbnSelchangeCmbMegShowSubtype()
{
	int nIndex = m_cmbShowTypeSub.GetCurSel();
	int nTotal = m_cmbShowTypeSub.GetCount();
	if (nIndex == CB_ERR) return;

	switch (m_staticAcqView.m_pAcqDraw->m_uDisplayMode) {
	case SHOW_MODE_OVERLAY:
		m_staticAcqView.m_pAcqDraw->setOverlayType(nIndex);
		break;
	default:
		m_staticAcqView.m_pAcqDraw->setDisplayColumn(nIndex + 1);
	}
	if (m_staticAcqView.m_pAcqDraw) {
		m_staticAcqView.m_pAcqDraw->m_bFirstDrawAll = true;

		CRect r;
		this->m_staticAcqView.GetClientRect(r);
		m_staticAcqView.m_pAcqDraw->acqResetDrawPts(0, true, r);
	}
	m_staticAcqView._redraw4MainDataChange();

}


void CDlgMeAcq08Show::OnCbnSelchangeCmbShowChnlType()
{
	int nIndex = m_cmbShowChnlType.GetCurSel();
	int nTotal = m_cmbShowChnlType.GetCount();
	if (nIndex == CB_ERR) return;
	int bShowRef = false;
	if ((nIndex >= SHOW_CHNL_TYPE_MEG) && (nIndex <= SHOW_CHNL_TYPE_EEG)) {
		if (IDYES == AfxMessageBox(_T("Show reference channel?"), MB_YESNO)) {
			bShowRef = true;
		}
	}
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->setShowChannelType(nIndex, bShowRef);
		if (m_staticAcqView.m_pAcqDraw) {
			m_staticAcqView.m_pAcqDraw->m_bFirstDrawAll = true;

			CRect r;
			this->m_staticAcqView.GetClientRect(r);
			m_staticAcqView.m_pAcqDraw->acqResetDrawPts(0, true, r);
		}
		m_staticAcqView._redraw4MainDataChange();
	}


}


void CDlgMeAcq08Show::OnDeltaposSpinAmpscaleyMeg(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	UpdateData();

	if ((pNMUpDown != nullptr) && (m_staticAcqView.m_pMegData)) {
		if (pNMUpDown->iDelta > 0) {
			// Down - Do stuff;
			m_staticAcqView.m_pMegData->m_fShowZoomMegSnsr = m_dAmpScaleYmeg = m_dAmpScaleYmeg / 2.0;
		} else if (pNMUpDown->iDelta < 0) {
			// Up - Do stuff;
			m_staticAcqView.m_pMegData->m_fShowZoomMegSnsr = m_dAmpScaleYmeg = m_dAmpScaleYmeg * 2.0;
		}
		m_staticAcqView._redraw4MainDataChange();
	}

	UpdateData(false);

	*pResult = 0;
}


void CDlgMeAcq08Show::OnDeltaposSpinAmpscaleyEeg(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	UpdateData();

	if ((pNMUpDown != nullptr) && (m_staticAcqView.m_pMegData)) {
		if (pNMUpDown->iDelta > 0) {
			// Down - Do stuff;
			m_staticAcqView.m_pMegData->m_fShowZoomEegSnsr = m_dAmpScaleYeeg = m_dAmpScaleYeeg / 2.0;
		} else if (pNMUpDown->iDelta < 0) {
			// Up - Do stuff;
			m_staticAcqView.m_pMegData->m_fShowZoomEegSnsr = m_dAmpScaleYeeg = m_dAmpScaleYeeg * 2.0;
		}
		m_staticAcqView._redraw4MainDataChange();
	}

	UpdateData(false);

	*pResult = 0;
}


void CDlgMeAcq08Show::OnDeltaposSpinTimescalex(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	UpdateData();

	if ((pNMUpDown != nullptr) && (NULL != m_staticAcqView.m_pAcqDraw)) {
		if (pNMUpDown->iDelta > 0) {
			// Down - Do stuff;
			m_staticAcqView.m_pAcqDraw->m_fTimeScaleX = m_dTimeScaleX = m_dTimeScaleX / 2.0;
		} else if (pNMUpDown->iDelta < 0) {
			// Up - Do stuff;
			m_staticAcqView.m_pAcqDraw->m_fTimeScaleX = m_dTimeScaleX = m_dTimeScaleX * 2.0;
		}
		m_staticAcqView._redraw4MainDataChange();
	}

	UpdateData(false);
	*pResult = 0;
}


void CDlgMeAcq08Show::OnEnChangeEditAmpscaleyMeg()
{
	UpdateData();
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->m_fShowZoomMegSnsr = m_dAmpScaleYmeg;
		m_staticAcqView._redraw4MainDataChange();
	}
}


void CDlgMeAcq08Show::OnEnChangeEditAmpscaleyEeg()
{
	UpdateData();
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->m_fShowZoomEegSnsr = m_dAmpScaleYeeg;
		m_staticAcqView._redraw4MainDataChange();

	}
}


void CDlgMeAcq08Show::OnEnChangeEditTimescalex()
{
	if (m_staticAcqView.m_pAcqDraw) {
		m_staticAcqView.m_pAcqDraw->m_fTimeScaleX = m_dTimeScaleX;
		m_staticAcqView._redraw4MainDataChange();
	}
}


void CDlgMeAcq08Show::OnClickedBtnWaveRefresh()
{
	CRect r;
	this->m_staticAcqView.GetClientRect(r);

	if (this->m_staticAcqView.m_pAcqDraw) {
		this->m_staticAcqView.m_pAcqDraw->autoFitView(r, m_staticAcqView.m_pMegData, false, true);//only base Y;
		//update
		OnCbnSelchangeCmbMegShowType();
		OnCbnSelchangeCmbMegShowSubtype();
	}

	this->m_staticAcqView.Invalidate(true);
}





void CDlgMeAcq08Show::OnViewSetupwaveformshow()
{
	m_staticAcqView.checkinitMegDataParam();
	m_staticAcqView.checkInitDraw();
	if ((m_staticAcqView.m_pMegData) && (m_staticAcqView.m_pAcqDraw)) {
		m_staticAcqView.m_faceAcqShow.showDlgAcqShowSetting(m_staticAcqView.m_pMegData, m_staticAcqView.m_pAcqDraw, &m_staticAcqView);

	}
}


void CDlgMeAcq08Show::OnViewCheckeegimpedence()
{

	m_staticAcqView.m_faceAcqShow.showDlgImpedanceTopograph(m_staticAcqView.m_pMegData, m_staticAcqView.m_pTrialAcq, NULL, &m_staticAcqView);

}
