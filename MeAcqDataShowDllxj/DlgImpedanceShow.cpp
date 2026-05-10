// DlgImpedanceShow.cpp : implementation file
//

#include "stdafx.h"
#include "DlgImpedanceShow.h"
#include "afxdialogex.h"


// CDlgImpedanceShow dialog

IMPLEMENT_DYNAMIC(CDlgImpedanceShow, CDialogEx)

CDlgImpedanceShow::CDlgImpedanceShow(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgImpedanceShow::IDD, pParent)
	, m_bRadiology(FALSE)
	, m_sDlgContMapWndTitle(_T("EEG Topographic Waveforms"))
	, m_ptMouseDown(0)
	, m_dZoomXtime(0)
	, m_dZoomYamplitude(0)
	, m_nSelectB(0)
	, m_nSelectE(20)
	, m_nSelectSize(20)
	, m_dSelectLatencyB(0)
	, m_dSelectLatencyE(0)
	, m_dSelectLatencySz(0)
	, m_bFirstShow(true)
{
	m_bShowLabel = FALSE;
	//m_bShowSensor = FALSE;
	m_nSizeSensor = 3;
	m_bAutofit = FALSE;

}

CDlgImpedanceShow::~CDlgImpedanceShow()
{
}

void CDlgImpedanceShow::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_EEG_IMPEDANCE, m_listboxEegChnl);
	DDX_Control(pDX, IDC_STATIC_CONTOURMAP2D, m_staticImpedanceMap);
	DDX_Check(pDX, IDC_CK_SHOW_LABEL, m_bShowLabel);
	//DDX_Check(pDX, IDC_CK_SHOW_SENSOR, m_bShowSensor);
	DDX_Text(pDX, IDC_EDIT_SENSOR_RADIAL, m_nSizeSensor);
	DDX_Check(pDX, IDC_CK_SHOW_AUTOFIT, m_bAutofit);
	DDX_Check(pDX, IDC_CK_LEFT_RIGHT_FLIP, m_bRadiology);
	DDX_Text(pDX, IDC_EDIT_CONTMAP_WAVE_ZOOM_TIME, m_dZoomXtime);
	DDX_Text(pDX, IDC_EDIT_CONTMAP_WAVETIMELENGTH2, m_dZoomYamplitude);
	DDX_Text(pDX, IDC_EDIT_SELECT_START_POINT, m_nSelectB);
	DDX_Text(pDX, IDC_EDIT_SELECT_END_POINT, m_nSelectE);
	DDX_Text(pDX, IDC_EDIT_SELECT_ACT_SAMPLES, m_nSelectSize);
	DDX_Text(pDX, IDC_EDIT_SELECT_LATENCY_ACT_A, m_dSelectLatencyB);
	DDX_Text(pDX, IDC_EDIT_SELECT_LATENCY_ACT_B, m_dSelectLatencyE);
	DDX_Text(pDX, IDC_EDIT_SELECT_ACT_TIMESIZ, m_dSelectLatencySz);

}


BEGIN_MESSAGE_MAP(CDlgImpedanceShow, CDialogEx)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SENSOR_SIZE, &CDlgImpedanceShow::OnDeltaposSpinSensorSize)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ZOOM_TIME, &CDlgImpedanceShow::OnDeltaposSpinZoomTime)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ZOOM_AMPLITUDE, &CDlgImpedanceShow::OnDeltaposSpinZoomAmplitude)
	ON_BN_CLICKED(IDC_BTN_CNTMAP_GET_SELECTION, &CDlgImpedanceShow::OnBnClickedBtnCntmapGetSelection)
	ON_BN_CLICKED(IDC_BTN_CNTMAP_RESET, &CDlgImpedanceShow::OnBnClickedBtnCntmapReset)
	ON_BN_CLICKED(IDC_BTN_APPLY, &CDlgImpedanceShow::OnBnClickedBtnApply)
	ON_BN_CLICKED(IDC_CK_SHOW_LABEL, &CDlgImpedanceShow::OnBnClickedCkShowLabel)
	ON_BN_CLICKED(IDC_CK_LEFT_RIGHT_FLIP, &CDlgImpedanceShow::OnBnClickedCkLeftRightFlip)
	ON_BN_CLICKED(IDC_CK_SHOW_AUTOFIT, &CDlgImpedanceShow::OnBnClickedCkShowAutofit)
	ON_EN_CHANGE(IDC_EDIT_SENSOR_RADIAL, &CDlgImpedanceShow::OnEnChangeEditSensorRadial)
	ON_EN_CHANGE(IDC_EDIT_SELECT_START_POINT, &CDlgImpedanceShow::OnEnChangeEditSelectStartPoint)
	ON_EN_CHANGE(IDC_EDIT_SELECT_END_POINT, &CDlgImpedanceShow::OnEnChangeEditSelectEndPoint)
	ON_WM_SIZE()
	ON_WM_CONTEXTMENU()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()

	ON_BN_CLICKED(IDC_BTN_CHECK_SELECT_CHNL_IMPEDANCE, &CDlgImpedanceShow::OnBnClickedBtnCheckSelectChnlImpedance)
END_MESSAGE_MAP()



int CDlgImpedanceShow::data2dlg()
{
	//this->m_bShowSensor = this->m_staticImpedanceMap.m_bShowSensor;
	this->m_bRadiology = this->m_staticImpedanceMap.m_bRadiology;
	this->m_bShowLabel = this->m_staticImpedanceMap.m_bShowLabel;
	this->m_bAutofit = this->m_staticImpedanceMap.m_bAutoFit;
	this->m_nSizeSensor = this->m_staticImpedanceMap.m_nSizeSensor;

	this->m_dZoomXtime = this->m_staticImpedanceMap.m_dZoomXtime;
	this->m_dZoomYamplitude = this->m_staticImpedanceMap.m_dZoomYamplitude;
	this->m_nSelectB = this->m_staticImpedanceMap.m_nSelectB;
	this->m_nSelectE = this->m_staticImpedanceMap.m_nSelectE;

	if (!this->m_staticImpedanceMap.updateMEGdata()) {

		if (this->m_nSelectB < 0) {
			this->m_nSelectB = 0;
		}
		int nSample = m_staticImpedanceMap.m_pMegDataxj->getTotalSample();
		if (this->m_nSelectB >= nSample) {
			this->m_nSelectB = nSample - 1;
		}
		if (this->m_nSelectE >= nSample) {
			this->m_nSelectE = nSample - 1;
		}

		this->m_nSelectSize = this->m_nSelectE - this->m_nSelectB + 1;

		double m_dRawSamplingRate = m_staticImpedanceMap.m_pMegDataxj->getSampleRate();	   ASSERT(m_dRawSamplingRate > 0);
		this->m_dSelectLatencyB = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectB) * 1000;//ms
		this->m_dSelectLatencyE = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectE) * 1000;//ms
		this->m_dSelectLatencySz = this->m_dSelectLatencyE - this->m_dSelectLatencyB + 1000.0*(1.0 / m_dRawSamplingRate);
	}


	if (this->m_staticImpedanceMap.updateMEGdata()) {
		__int64 nSize = this->m_staticImpedanceMap.m_pMDTrial->getTotalSample();
		__int64 nSelectB = 0, nSelectE = 20;
		this->m_staticImpedanceMap.m_pMegDataxj->getSelect(nSelectB, nSelectE);

		this->m_sDlgContMapWndTitle.Format(_T("Wave Size:(%I64d~%I64d) Main Select:(%I64d~%I64d)"), 0, nSize, nSelectB, nSelectE);
	} else {
		this->m_sDlgContMapWndTitle = "Find no MEG wave";
	}

	this->SetWindowTextW(this->m_sDlgContMapWndTitle);

	this->UpdateData(false);

	return true;
}

int CDlgImpedanceShow::dlg2data()
{
	this->UpdateData();
	//this->m_staticImpedanceMap.m_bShowSensor = this->m_bShowSensor;
	this->m_staticImpedanceMap.m_bRadiology = this->m_bRadiology;
	this->m_staticImpedanceMap.m_bShowLabel = this->m_bShowLabel;
	this->m_staticImpedanceMap.m_bAutoFit = this->m_bAutofit;

	this->m_staticImpedanceMap.m_nSizeSensor = this->m_nSizeSensor;

	this->m_staticImpedanceMap.m_dZoomXtime = this->m_dZoomXtime;
	this->m_staticImpedanceMap.m_dZoomYamplitude = this->m_dZoomYamplitude;
	this->m_staticImpedanceMap.m_nSelectB = this->m_nSelectB;
	this->m_staticImpedanceMap.m_nSelectE = this->m_nSelectE;

	return true;
}


void CDlgImpedanceShow::OnDeltaposSpinSensorSize(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (pNMUpDown) {
		this->UpdateData();

		if (pNMUpDown->iDelta  > 0) {
			this->m_nSizeSensor -= 1;
		} else {
			this->m_nSizeSensor += 1;
		}
		TRACE(_T("Delta:%d \n"), pNMUpDown->iDelta);
		if (this->m_nSizeSensor < 1) {
			this->m_nSizeSensor = 1;
		}
		this->m_staticImpedanceMap.setSensorSize(m_nSizeSensor);
		this->m_staticImpedanceMap.Invalidate(false);
		this->UpdateData(false);
	}

	*pResult = 0;
}


void CDlgImpedanceShow::OnDeltaposSpinZoomTime(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	if (pNMUpDown) {
		this->UpdateData();
		if (pNMUpDown->iDelta  > 0) {
			this->m_dZoomXtime /= 2;
		} else {
			this->m_dZoomXtime *= 2;
		}
		TRACE(_T("Delta:%d \n"), pNMUpDown->iDelta);

		this->m_staticImpedanceMap.m_dZoomXtime = this->m_dZoomXtime;
		this->m_staticImpedanceMap.Invalidate(false);
		this->UpdateData(false);
	}
	*pResult = 0;
}


void CDlgImpedanceShow::OnDeltaposSpinZoomAmplitude(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	if (pNMUpDown) {
		this->UpdateData();
		if (pNMUpDown->iDelta  > 0) {
			this->m_dZoomYamplitude /= 2;
		} else {
			this->m_dZoomYamplitude *= 2;
		}
		TRACE(_T("Delta:%d \n"), pNMUpDown->iDelta);

		this->m_staticImpedanceMap.m_dZoomYamplitude = this->m_dZoomYamplitude;
		this->m_staticImpedanceMap.Invalidate(false);
		this->UpdateData(false);
	}
	*pResult = 0;
}


void CDlgImpedanceShow::OnBnClickedBtnCntmapGetSelection()
{
	this->UpdateData();

	if (this->m_staticImpedanceMap.m_pMegDataxj) {
		this->m_staticImpedanceMap.m_pMegDataxj->getSelect(this->m_nSelectB, this->m_nSelectE);
		this->m_staticImpedanceMap.m_nSelectB = this->m_nSelectB;
		this->m_staticImpedanceMap.m_nSelectE = this->m_nSelectE;
		this->m_dSelectLatencyB = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectB) * 1000;//ms
		this->m_dSelectLatencyE = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectE) * 1000;//ms
		double m_dRawSamplingRate = m_staticImpedanceMap.m_pMegDataxj->getSampleRate();	   ASSERT(m_dRawSamplingRate > 0);
		this->m_dSelectLatencySz = this->m_dSelectLatencyE - this->m_dSelectLatencyB + 1000.0*(1.0 / m_dRawSamplingRate);
		this->m_staticImpedanceMap.Invalidate(true);
	}

	this->UpdateData(false);

	// TODO: Add your control notification handler code here
}


void CDlgImpedanceShow::OnBnClickedBtnCntmapReset()
{
	if (m_staticImpedanceMap.m_pMDTrial) {
		m_listboxEegChnl.updateTrialChnl(m_staticImpedanceMap.m_pMDTrial);
	}

	this->m_staticImpedanceMap.checkProjectSns2DPlane(-1, true);
	this->m_staticImpedanceMap.cleanGridData();
	this->m_staticImpedanceMap.initMapShow();
	this->m_staticImpedanceMap.Invalidate();

	//this->m_staticImpedanceMap._cleanCntmpFieldDrawing();


}


void CDlgImpedanceShow::OnBnClickedBtnApply()
{
	CWaitCursor wc;
	this->UpdateData();
	this->dlg2data();
	if (this->m_staticImpedanceMap.updateMEGdata()) {
		this->m_staticImpedanceMap._cleanMemoDraw();
		//this->m_staticImpedanceMap._cleanCntmpFieldDrawing();
		this->m_staticImpedanceMap.cleanGridData();
	}
	this->m_staticImpedanceMap.initMapShow();
	this->m_staticImpedanceMap.Invalidate(false);

	this->UpdateData(false);
}




void CDlgImpedanceShow::OnBnClickedCkShowLabel()
{
	this->dlg2data();

	this->m_staticImpedanceMap.Invalidate();
}


void CDlgImpedanceShow::OnBnClickedCkLeftRightFlip()
{
	this->dlg2data();

	this->m_staticImpedanceMap.Invalidate();
}


void CDlgImpedanceShow::OnBnClickedCkShowAutofit()
{
	this->OnBnClickedBtnApply();
}


void CDlgImpedanceShow::OnEnChangeEditSensorRadial()
{
	int old = m_nSizeSensor;
	this->UpdateData();

	if (old != m_nSizeSensor) {
		this->dlg2data();
		this->m_staticImpedanceMap.Invalidate(false);
	}
}
 
BOOL CDlgImpedanceShow::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	this->SetIcon(::AfxGetApp()->LoadIconW(IDI_ICON_WAVECONTOURMAP), true);

	if (m_staticImpedanceMap.m_pMDTrial) {
		m_listboxEegChnl.updateTrialChnl(m_staticImpedanceMap.m_pMDTrial);
	}

	return TRUE;

}


void CDlgImpedanceShow::OnEnChangeEditSelectStartPoint()
{
	this->UpdateData();
	if (!this->m_staticImpedanceMap.updateMEGdata()) return;

	if (this->m_nSelectB < 0) {
		this->m_nSelectB = 0;
	}
	int nSample = m_staticImpedanceMap.m_pMegDataxj->getTotalSample();
	if (this->m_nSelectB >= nSample) {
		this->m_nSelectB = nSample - 1;
	}
	if (this->m_nSelectE >= nSample) {
		this->m_nSelectE = nSample - 1;
	}


	this->m_nSelectSize = this->m_nSelectE - this->m_nSelectB + 1;

	double m_dRawSamplingRate = m_staticImpedanceMap.m_pMegDataxj->getSampleRate();	   ASSERT(m_dRawSamplingRate > 0);
	this->m_dSelectLatencyB = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectB) * 1000;//ms
	this->m_dSelectLatencyE = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectE) * 1000;//ms
	this->m_dSelectLatencySz = this->m_dSelectLatencyE - this->m_dSelectLatencyB + 1000.0*(1.0 / m_dRawSamplingRate); //add time for one point;

	this->UpdateData(false);

	this->dlg2data();
	this->m_staticImpedanceMap.Invalidate(false);
 
}


void CDlgImpedanceShow::OnEnChangeEditSelectEndPoint()
{
	this->UpdateData();
	if (!this->m_staticImpedanceMap.updateMEGdata()) return;

	if (this->m_nSelectB < 0) {
		this->m_nSelectB = 0;
	}
	int nSample = m_staticImpedanceMap.m_pMegDataxj->getTotalSample();
	if (this->m_nSelectB >= nSample) {
		this->m_nSelectB = nSample - 1;
	}
	if (this->m_nSelectE >= nSample) {
		this->m_nSelectE = nSample - 1;
	}


	this->m_nSelectSize = this->m_nSelectE - this->m_nSelectB + 1;

	double m_dRawSamplingRate = m_staticImpedanceMap.m_pMegDataxj->getSampleRate();	   ASSERT(m_dRawSamplingRate > 0);
	this->m_dSelectLatencyB = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectB) * 1000;//ms
	this->m_dSelectLatencyE = m_staticImpedanceMap.m_pMegDataxj->getLatency4ptSecond(m_nSelectE) * 1000;//ms
	this->m_dSelectLatencySz = this->m_dSelectLatencyE - this->m_dSelectLatencyB + 1000.0*(1.0 / m_dRawSamplingRate); //add time for one point;

	this->UpdateData(false);

	this->dlg2data();
	this->m_staticImpedanceMap.Invalidate(false);

}


void CDlgImpedanceShow::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (this->m_staticImpedanceMap.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_staticImpedanceMap.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_staticImpedanceMap.SetWindowPlacement(&wp);
		this->m_staticImpedanceMap._cleanMemoDraw();
		this->m_staticImpedanceMap.Invalidate(false);
	}

}
 
void CDlgImpedanceShow::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CWnd *plWnd = this->ChildWindowFromPoint(this->m_ptMouseDown, CWP_ALL);
	//TRACE(_T("right context Menu called \n"));
	if (plWnd == &this->m_staticImpedanceMap) {
		CPoint pc = m_ptMouseDown;
		this->MapWindowPoints(plWnd, &pc, 1);
		//this->m_staticImpedanceMap._showMenu(point, pc);
		//TRACE(_T("Coronal static \n"));
	}
}


void CDlgImpedanceShow::OnLButtonDown(UINT nFlags, CPoint point)
{
	this->m_ptMouseDown = point;


	CPoint pt; pt = point;
	this->MapWindowPoints(&this->m_staticImpedanceMap, &pt, 1);

	BOOL bSwitchSnsSelect = false, bSwitchSnsShow = false;
	if (MK_SHIFT & nFlags) {
		bSwitchSnsSelect = true;
	}
	switch (m_staticImpedanceMap.m_nWorkMode) {
		case CNTMAP_WORKMODE_SWITCH_SNS_SELECT:
			bSwitchSnsSelect = true;
			break;
		case CNTMAP_WORKMODE_SWITCH_SNS_SHOW:
			bSwitchSnsShow = true;
			break;
	}


	this->m_staticImpedanceMap.checkSensorName(pt, m_bRadiology, bSwitchSnsSelect, bSwitchSnsShow);


	CDialogEx::OnLButtonDown(nFlags, point);
}


void CDlgImpedanceShow::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	CDialogEx::OnLButtonUp(nFlags, point);
}


void CDlgImpedanceShow::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	CDialogEx::OnMouseMove(nFlags, point);
}

 

BOOL CDlgImpedanceShow::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{

	switch (this->m_staticImpedanceMap.m_nWorkMode) {
		case CNTMAP_WORKMODE_SWITCH_SNS_SELECT:
			::SetCursor(::AfxGetApp()->LoadCursor(IDC_CURSOR_SELECTCHANNEL));
			return true;
		case CNTMAP_WORKMODE_SWITCH_SNS_SHOW:
			::SetCursor(::AfxGetApp()->LoadCursor(IDC_CURSOR_SWITCH_SHOW));
			return true;
		case CNTMAP_WORKMODE_VIEW:
			break;
	}

	return CDialogEx::OnSetCursor(pWnd, nHitTest, message);
}

BOOL CDlgImpedanceShow::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	switch (message) {
		case WMU_IMPEDANCE_MEA_EXAM:
			{
				m_staticImpedanceMap.Invalidate(false);
			}
			break;
		default:
			;
	}

	return CDialogEx::OnWndMsg(message, wParam, lParam, pResult);
}


void CDlgImpedanceShow::OnBnClickedBtnCheckSelectChnlImpedance()
{
	if ((m_staticImpedanceMap.m_pDlgDevice) && (m_staticImpedanceMap.m_pMDTrial)){
		int n = m_staticImpedanceMap.m_pMDTrial->m_nCurntChannel;
		m_staticImpedanceMap.m_pDlgDevice->PostMessageW(WMU_IMPEDANCE_CHECK_CHNL, n, NULL);
	}
}
