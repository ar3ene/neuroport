// DlgSetupQuSpinMagsns.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSetupQuSpinMagsns.h"
#include "afxdialogex.h"


// CDlgSetupQuSpinMagsns dialog

IMPLEMENT_DYNAMIC(CDlgSetupQuSpinMagsns, CDialogEx)

CDlgSetupQuSpinMagsns::CDlgSetupQuSpinMagsns(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSetupQuSpinMagsns::IDD, pParent)
	, m_pQuSpinDriver(NULL)
	, m_nAnalogOutputGainType(0)
	, m_sActChnl(_T(""))
	, m_nMonitUpdateTime(MONITOR_QUSPIN_DEVICE)
	, m_uMonitorTimeID(0)
	, m_bRecordCommandResponse(false)
	, m_nFlash(0)
	, m_pBtnLastDraw(NULL)
{
	this->m_fontText.CreatePointFont(80, _T("Arial"));

}

CDlgSetupQuSpinMagsns::~CDlgSetupQuSpinMagsns()
{
}

void CDlgSetupQuSpinMagsns::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_QUSPIN_MAGSNS, m_listMagsns);
	DDX_Control(pDX, IDC_CMB_ADC_GAIN, m_cmbAnalogOutputGain);
	DDX_Text(pDX, IDC_EDIT_ACT_CHANNEL, m_sActChnl);
	DDX_Control(pDX, IDC_BTN_MONIT_SNS, m_btnMonitorSns);
	DDX_Control(pDX, IDC_BTN_AUTO_START, m_btnAutoStart);
	DDX_Control(pDX, IDC_BTN_FIELD_ZERO, m_btnFieldZeroing);
	DDX_Control(pDX, IDC_BTN_CALIBRATE, m_btnCalibrate);
	DDX_Control(pDX, IDC_BTN_FIELD_ZERO_OFF, m_btnFieldZeroOff);
	DDX_Control(pDX, IDC_BTN_STREAM_START, m_btnSteamStart);
	DDX_Control(pDX, IDC_BTN_STREAM_STOP, m_btnStreamStop);
	DDX_Control(pDX, IDC_BTN_RESCAN, m_btnRescanHdwr);
}


BEGIN_MESSAGE_MAP(CDlgSetupQuSpinMagsns, CDialogEx)
	ON_CBN_SELCHANGE(IDC_CMB_ADC_GAIN, &CDlgSetupQuSpinMagsns::OnCbnSelchangeCmbAdcGain)
	ON_WM_SIZE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_QUSPIN_MAGSNS, &CDlgSetupQuSpinMagsns::OnLvnItemchangedListSrPortItem)
	ON_BN_CLICKED(IDC_BTN_AUTO_START, &CDlgSetupQuSpinMagsns::OnBnClickedBtnAutoStart)
	ON_BN_CLICKED(IDC_BTN_FIELD_ZERO, &CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldZero)
	ON_BN_CLICKED(IDC_BTN_CALIBRATE, &CDlgSetupQuSpinMagsns::OnBnClickedBtnCalibrate)
	ON_BN_CLICKED(IDC_BTN_QUICK_CALIBRATE, &CDlgSetupQuSpinMagsns::OnBnClickedBtnQuickCalibrate)
	ON_BN_CLICKED(IDC_BTN_FIELD_XYZ, &CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldXyz)
	ON_BN_CLICKED(IDC_BTN_FIELD_YZ, &CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldYz)
	ON_BN_CLICKED(IDC_BTN_FIELD_RESET, &CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldReset)
	ON_BN_CLICKED(IDC_BTN_DUAL_AXIS, &CDlgSetupQuSpinMagsns::OnBnClickedBtnDualAxis)
	ON_BN_CLICKED(IDC_BTN_Z_AXIS, &CDlgSetupQuSpinMagsns::OnBnClickedBtnZAxis)
	ON_BN_CLICKED(IDC_BTN_Y_AXIS, &CDlgSetupQuSpinMagsns::OnBnClickedBtnYAxis)
	ON_BN_CLICKED(IDC_BTN_SEND_COMMAND2ALL_CHNL, &CDlgSetupQuSpinMagsns::OnBnClickedBtnSendCommand2allChnl)
	ON_BN_CLICKED(IDC_BTN_SEND_COMMAND2SELECT_CHNL, &CDlgSetupQuSpinMagsns::OnBnClickedBtnSendCommand2selectChnl)
	ON_EN_CHANGE(IDC_EDIT_ACT_CHANNEL, &CDlgSetupQuSpinMagsns::OnEnChangeEditActChannel)
	ON_EN_CHANGE(IDC_EDIT_SEND_COMMAND2ALL_CHNL, &CDlgSetupQuSpinMagsns::OnEnChangeEditSendCommand2allChnl)
	ON_EN_CHANGE(IDC_EDIT_SEND_COMMAND2SELECT_CHNL, &CDlgSetupQuSpinMagsns::OnEnChangeEditSendCommand2selectChnl)
	ON_BN_CLICKED(IDC_BTN_REBOOT, &CDlgSetupQuSpinMagsns::OnBnClickedBtnReboot)
	ON_BN_CLICKED(IDC_BTN_RESCAN, &CDlgSetupQuSpinMagsns::OnBnClickedBtnRescan)
	ON_BN_CLICKED(IDC_BTN_UPDATE, &CDlgSetupQuSpinMagsns::OnBnClickedBtnUpdate)
	ON_BN_CLICKED(IDOK, &CDlgSetupQuSpinMagsns::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_MONIT_SNS, &CDlgSetupQuSpinMagsns::OnBnClickedBtnMonitSns)
	ON_WM_TIMER()
	ON_COMMAND(ID_COMMANDS_QUERYSERIALNUMBER, &CDlgSetupQuSpinMagsns::OnCommandsQueryserialnumber)
	ON_COMMAND(ID_COMMANDS_CONFIGUREASMASTER, &CDlgSetupQuSpinMagsns::OnCommandsConfigureasmaster)
	ON_COMMAND(ID_COMMANDS_CONFIGUREASSLAVE, &CDlgSetupQuSpinMagsns::OnCommandsConfigureasslave)
	ON_COMMAND(ID_OPTIONS_RECORDCOMMANDRESPONSES, &CDlgSetupQuSpinMagsns::OnOptionsRecordcommandresponses)
	ON_BN_CLICKED(IDC_BTN_FIELD_ZERO_OFF, &CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldZeroOff)
	ON_BN_CLICKED(IDC_BTN_STREAM_START, &CDlgSetupQuSpinMagsns::OnBnClickedBtnStreamStart)
	ON_BN_CLICKED(IDC_BTN_STREAM_STOP, &CDlgSetupQuSpinMagsns::OnBnClickedBtnStreamStop)
	ON_COMMAND(ID_COMMANDS_FIRMWAREINFORMATION, &CDlgSetupQuSpinMagsns::OnCommandsFirmwareinformation)
	ON_WM_INITMENU()
	ON_BN_CLICKED(IDC_BTN_CLOSE_PORTS, &CDlgSetupQuSpinMagsns::OnBnClickedBtnClosePorts)
END_MESSAGE_MAP()


// CDlgSetupQuSpinMagsns message handlers


int CDlgSetupQuSpinMagsns::data2dlg()
{
	if (m_pQuSpinDriver) {
		QZFM4DTParamV1* pSns = m_pQuSpinDriver->getMagsnsParam(-1);
		if (pSns) {
			m_sActChnl.Format(_T("ZFM%d"), m_pQuSpinDriver->m_nCom2SnsCrnt);
		} else {
			m_sActChnl = "No Select";
		}
	}
	UpdateData(false);

	return false;
}


int CDlgSetupQuSpinMagsns::dlg2data()
{
	return 0;
}


BOOL CDlgSetupQuSpinMagsns::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_SERIAL), true);

	//define report style;
	long  lStyle, lStyleOld;
	lStyle = LVS_REPORT | LVS_ALIGNLEFT;
	lStyleOld = GetWindowLong(m_listMagsns.m_hWnd, GWL_STYLE);
	lStyleOld &= ~(LVS_TYPEMASK);  // turn off all the style (view mode) bits
	lStyleOld |= lStyle;           // Set the new style for the control
	SetWindowLong(m_listMagsns.m_hWnd, GWL_STYLE, lStyleOld);
	//initialization icon;
	m_listMagsns.initSrPortListCtlIcon();
	m_listMagsns.fillColumnSrPortItem();
	DWORD exStyle = m_listMagsns.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_INFOTIP | LVS_EX_DOUBLEBUFFER;
	m_listMagsns.SetExtendedStyle(exStyle);
	//m_listMagsns.SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE,  LVS_EX_DOUBLEBUFFER, LVS_EX_DOUBLEBUFFER);

	//initialization gain;
	m_cmbAnalogOutputGain.ResetContent();
	m_cmbAnalogOutputGain.AddString(_T("0.33x"));
	m_cmbAnalogOutputGain.AddString(_T("1.00x"));
	m_cmbAnalogOutputGain.AddString(_T("3.00x"));
	m_cmbAnalogOutputGain.SetCurSel(m_nAnalogOutputGainType);

	//initialize channels;

	m_uMonitorTimeID = SetTimer(MONITOR_QUSPIN_DEVICE, m_nMonitUpdateTime, NULL);

	this->UpdateData(false);

	return TRUE;

}


void CDlgSetupQuSpinMagsns::OnCbnSelchangeCmbAdcGain()
{
	int c = m_cmbAnalogOutputGain.GetCurSel();
	int t = m_cmbAnalogOutputGain.GetCount();
	if ((c != CB_ERR) && (t > 1)) {
		m_nAnalogOutputGainType = c;
		if (m_pQuSpinDriver) {
			switch (c) {
				case 0:
					m_pQuSpinDriver->m_dGain = 0.33;
					break;
				case 1:
					m_pQuSpinDriver->m_dGain = 1.0;
					break;
				case 2:
					m_pQuSpinDriver->m_dGain = 3.0;
					break;
				defualt:
					m_pQuSpinDriver->m_dGain = 0.33;
					c = 0;

			}
			m_pQuSpinDriver->setAnalogOutGain(c, -1, true, m_bRecordCommandResponse);
		}

	}
}


void CDlgSetupQuSpinMagsns::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (this->m_listMagsns.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_listMagsns.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listMagsns.SetWindowPlacement(&wp);
	}
}

void CDlgSetupQuSpinMagsns::OnLvnItemchangedListSrPortItem(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	m_sActChnl = "No Select";

	if (m_listMagsns.m_pQspnDriver) {
		int i = m_listMagsns.findSrPortItem(pNMLV->iItem);
		m_sActChnl.Format(_T("M#%d"), i);

		QZFM4DTParamV1* pCom = m_listMagsns.m_pQspnDriver->m_aCom2sns[i];
		if (pCom) {
			if (pCom->pAcqChnl) {
				CAcqChnlGeomxj* pAc = (CAcqChnlGeomxj*)pCom->pAcqChnl;
				if (pAc) {
					if (GEOM_MEG_SNSR == pAc->nGeoType) {
						if (pAc->geom.pMsns) {
							m_sActChnl = pAc->geom.pMsns->m_sNameShow;
						}
					}
				}
			}
		}
	}

	UpdateData(false);

	*pResult = 0;
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnUpdate()
{
	m_listMagsns.updateListSrPortItem();
}


void CDlgSetupQuSpinMagsns::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnMonitSns()
{
	CWaitCursor wc;

	UpdateData();

	if (m_pQuSpinDriver) {
		if (QSPN_DRVWORK_READSNSSTAT == m_pQuSpinDriver->m_nWorkMode) {
			m_pQuSpinDriver->m_bStopRead = true;
		} else {
			m_pQuSpinDriver->readQzfmStat();
		}
	}

	UpdateData(false);

	//if (0 == m_uMonitorTimeID) {
	//	if (m_pQuSpinDriver) {
	//		m_pQuSpinDriver->readQzfmStat();
	//	}
	//	m_uMonitorTimeID = SetTimer(MONITOR_QUSPIN_DEVICE, m_nMonitUpdateTime, NULL);
	//} else {
	//	m_pQuSpinDriver->m_bStopRead = true;
	//	Sleep(500);
	//	KillTimer(m_uMonitorTimeID);
	//	m_uMonitorTimeID = 0;
	//}

}


void CDlgSetupQuSpinMagsns::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent) {
		case  MONITOR_QUSPIN_DEVICE:
			if ((IsWindowVisible()) && (m_pQuSpinDriver)) {
				if (QSPN_DRVWORK_READSNSSTAT == m_pQuSpinDriver->m_nWorkMode) {
					m_listMagsns.SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_DOUBLEBUFFER, LVS_EX_DOUBLEBUFFER);
					m_listMagsns.updateListData();

					m_btnMonitorSns.SetWindowText(_T("Stop"));
				} else {
					m_btnMonitorSns.SetWindowText(_T("Monitor"));
				}

				if (m_pQuSpinDriver->m_aCom2sns.Size() <= 0) {
					m_pQuSpinDriver->m_nAcqStage = QSPN_ACQ_STATE_HDWR00;
				} else	if (!m_pQuSpinDriver->isQzfmAutoStartComplete()) {
					m_pQuSpinDriver->m_nAcqStage = QSPN_ACQ_STATE_HDWR_FOUND;
				} else if (!m_pQuSpinDriver->isQzfmFieldZeroComplete()) {
					m_pQuSpinDriver->m_nAcqStage = QSPN_ACQ_STATE_FIELDZEROING;
 				} else if (!m_pQuSpinDriver->isQzfmCalibrateComplete()) {
					m_pQuSpinDriver->m_nAcqStage = QSPN_ACQ_STATE_CALIBRATEO00;
 				}

				this->hightWorkingButton();
			}
			return;
			break;
		default:
			;
	}

	CDialogEx::OnTimer(nIDEvent);

	//m_listMagsns.updateListSrPortItem();
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnAutoStart()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->autoStart(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldZero()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->FieldZeroON(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}

void CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldZeroOff()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->FieldZeroOff(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}

void CDlgSetupQuSpinMagsns::OnBnClickedBtnCalibrate()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->calibrate(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnQuickCalibrate()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->calibrate(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldXyz()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->fieldZeroXYZaxes(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldYz()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->fieldZeroYZaxes(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnFieldReset()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->fieldReset(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnDualAxis()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->sensitiveAxisYZ(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnZAxis()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->sensitiveAxisZ(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnYAxis()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->sensitiveAxisY(-1, true, m_bRecordCommandResponse);
 		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnSendCommand2allChnl()
{
	// TODO: Add your control notification handler code here
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnSendCommand2selectChnl()
{
	// TODO: Add your control notification handler code here
}


void CDlgSetupQuSpinMagsns::OnEnChangeEditActChannel()
{
	//UpdateData();
}


void CDlgSetupQuSpinMagsns::OnEnChangeEditSendCommand2allChnl()
{
	UpdateData();

}


void CDlgSetupQuSpinMagsns::OnEnChangeEditSendCommand2selectChnl()
{
	UpdateData();

}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnReboot()
{
	CWaitCursor wc;
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->reboot(-1, true, m_bRecordCommandResponse);
		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnRescan()
{
	CWaitCursor wc;
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;
		m_pQuSpinDriver->detectDevices();	//this is rescan?
		m_pQuSpinDriver->m_nPauseReading = 0;

	}
}

void CDlgSetupQuSpinMagsns::OnCommandsQueryserialnumber()
{
	if (m_pQuSpinDriver) {
		//m_pQuSpinDriver->querySerialNumber(true, true);
		AfxMessageBox(_T("Could not find! Ask QuSpin?"));
	}
}


void CDlgSetupQuSpinMagsns::OnCommandsConfigureasmaster()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;

		m_pQuSpinDriver->configMasterSlave(true, -1, false, m_bRecordCommandResponse);
		m_pQuSpinDriver->m_nPauseReading = 0;

	}
}


void CDlgSetupQuSpinMagsns::OnCommandsConfigureasslave()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;

		m_pQuSpinDriver->configMasterSlave(false, -1, false, m_bRecordCommandResponse);
		m_pQuSpinDriver->m_nPauseReading = 0;

	}
}


void CDlgSetupQuSpinMagsns::OnOptionsRecordcommandresponses()
{
	UpdateData();
	m_bRecordCommandResponse = !m_bRecordCommandResponse;
	UpdateData(false);

}




void CDlgSetupQuSpinMagsns::OnBnClickedBtnStreamStart()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;

		m_pQuSpinDriver->streamStart(-1, true, m_bRecordCommandResponse);
		m_pQuSpinDriver->m_nPauseReading = 0;

	}
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnStreamStop()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;

		m_pQuSpinDriver->streamStop(-1, true, m_bRecordCommandResponse);
		m_pQuSpinDriver->m_nPauseReading = 0;

	}
}


void CDlgSetupQuSpinMagsns::OnCommandsFirmwareinformation()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_nPauseReading = DETECT_TIME_QUSPINV1;

		m_pQuSpinDriver->getFirwareVersion(-1, true, m_bRecordCommandResponse);
		m_pQuSpinDriver->m_nPauseReading = 0;
	}
}


void CDlgSetupQuSpinMagsns::OnInitMenu(CMenu* pMenu)
{
	CDialogEx::OnInitMenu(pMenu);
 	//view menu;
 	if (m_bRecordCommandResponse) {
		pMenu->CheckMenuItem(ID_OPTIONS_RECORDCOMMANDRESPONSES, MF_CHECKED | MF_ENABLED | MF_BYCOMMAND);
	} else {
		pMenu->CheckMenuItem(ID_OPTIONS_RECORDCOMMANDRESPONSES, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
	}
  
}


int CDlgSetupQuSpinMagsns::drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt)
{
	 
	//LOGFONT lf;
	//// get LOGFONT structure for the icon font
	//SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lf, 0);
	//CFont f; 
	//f.CreateFontIndirectW(&lf);
	//CFont* pOld = (CFont*) pDC->SelectObject(f);

	CDC *pDC = btn.GetDC();
	CRect r;
	btn.GetClientRect(&r);
	//r.InflateRect(1, 1);// r.DeflateRect(2, 2);
	CFont* def_font = pDC->SelectObject(&m_fontText);

 	COLORREF oc;
	if (m_nFlash == 2) {
		pDC->FillSolidRect(r, colorBk);
		oc = pDC->SetTextColor(colorTxt);
	} else {
		pDC->FillSolidRect(r, colorTxt);
		oc = pDC->SetTextColor(colorBk);
	}
	pDC->DrawText(txt, r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	pDC->SetTextColor(oc);
	pDC->SelectObject(def_font);
	btn.ReleaseDC(pDC);

	if (m_pBtnLastDraw != &btn) { //new one?
		if (m_pBtnLastDraw) {
			m_pBtnLastDraw->Invalidate();
		}
 	}
	m_pBtnLastDraw = &btn;

	return true;
}


int CDlgSetupQuSpinMagsns::hightWorkingButton()
{
	if (!m_pQuSpinDriver) return false;

	if (m_nFlash > 3) m_nFlash = 0;

	//if (QSPN_DRVWORK_READSNSSTAT == m_pQuSpinDriver->m_nWorkMode) {
	//	drawBtn(m_btnMonitorSns, RGB(0, 200, 100), RGB(0, 0, 0), _T("Stop"));
 //	}

	switch(m_pQuSpinDriver->m_nAcqStage){
		case QSPN_ACQ_STATE_HDWR00:
			drawBtn(m_btnRescanHdwr,   RGB(0, 255, 0), RGB(255, 0, 0), _T("Rescan"));
			break;
		case QSPN_ACQ_STATE_HDWR_FOUND:
		case QSPN_ACQ_STATE_AUTOSTART00:
			drawBtn(m_btnAutoStart, RGB(0, 255, 0), RGB(255, 0, 0), _T("AutoStart"));
			break;
		case QSPN_ACQ_STATE_AUTOSTARTED:
		case QSPN_ACQ_STATE_FIELDZEROING:
			drawBtn(m_btnFieldZeroing, RGB(0, 255, 0), RGB(255, 0, 0), _T("FieldZero On"));
			break;
		case   QSPN_ACQ_STATE_FIELDZERO00:
			drawBtn(m_btnFieldZeroOff, RGB(0, 255, 0), RGB(255, 0, 0), _T("FieldZero Off"));
			break;
		case QSPN_ACQ_STATE_FIELDZEROED:
		case   QSPN_ACQ_STATE_CALIBRATEO00:
			drawBtn(m_btnCalibrate, RGB(0, 255, 0), RGB(255, 0, 0), _T("Calibrate"));
 			break;
		case   QSPN_ACQ_STATE_SENSAXISING:
		case   QSPN_ACQ_STATE_SENSAXISED:
			drawBtn(m_btnFieldZeroing, RGB(0, 255, 0), RGB(255, 0, 0), _T("FieldZero On"));
			break;
		default:
			;
	}

	m_nFlash++;
	return true;
}


void CDlgSetupQuSpinMagsns::OnBnClickedBtnClosePorts()
{
	if (m_pQuSpinDriver) {
		m_pQuSpinDriver->m_bStopRead = true;//in case this ongoing reading;
		Sleep(500);
		 m_pQuSpinDriver->closeAllPorts();
	}
}
