// DlgAcqShowSetting.cpp : implementation file
//

#include "stdafx.h"
#include "DlgAcqShowSetting.h"
#include "afxdialogex.h"
#include "..\CommonUIDll\PenSetupxj.h"


// CDlgAcqShowSetting dialog

IMPLEMENT_DYNAMIC(CDlgAcqShowSetting, CDialogEx)

CDlgAcqShowSetting::CDlgAcqShowSetting(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgAcqShowSetting::IDD, pParent)
	, m_bDrawScaleBarX(FALSE)
		, m_bDrawScaleBarY(FALSE)
		, m_bDrawBaseLine(FALSE)
		, m_fAmplitudeMEGRefY(1)
		, m_fAmplitudeEEGSensorY(1)
		, m_fAmplitudeEEGRefY(1)
		, m_fAmplitudeOtherY(1)
		, m_nColumnOffSetX(0)
		, m_bShowChannelName(FALSE)
		, m_bShowColumnValue(FALSE)
		, m_bShowMarkLines(FALSE)
		, m_bShowTrialInfo(FALSE)
		, m_bShowScaleNote(FALSE)
		, m_bMarkLineSyncView(FALSE)
		, m_nSyncViewOffset2PtB(10)
		, m_bShowDataValuePeak(TRUE)
		, m_bMkLineInvertHighligh(FALSE)
		, m_fAmplitudeAccelerometerY(1.0)
		, m_fAmplitudeAnalogY(1.0)
{
		m_fAmplitudeMEGSensorY = 1.0f;
		m_fLatencyX = 1.0f;
		m_fTriggerScaleY = 1.0f;
		m_nSampleDisplayIndex = 0;

		this->m_pMegDrawxj = NULL;
		this->m_pView = NULL;

		this->m_pMegData = NULL;
 
}

CDlgAcqShowSetting::~CDlgAcqShowSetting()
{
}

void CDlgAcqShowSetting::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_MEG_SENSOR, m_fAmplitudeMEGSensorY);
	DDX_Text(pDX, IDC_EDIT_SCALE_LATENCY, m_fLatencyX);
	DDX_Text(pDX, IDC_EDIT_SCALE_TRIGGER, m_fTriggerScaleY);
	DDX_Text(pDX, IDC_EDIT_SHOW_SAMPLE_BEGIN_INDEX, m_nSampleDisplayIndex);
	DDX_Check(pDX, IDC_CK_TIMEX_GRID_LINES, m_bDrawScaleBarX);
	DDX_Check(pDX, IDC_CK_AMPY_GRID_LINES, m_bDrawScaleBarY);
	DDX_Check(pDX, IDC_CK_TIME_DMN_BASEBAR, m_bDrawBaseLine);
	DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_MEG_REF, m_fAmplitudeMEGRefY);
	DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_EEG_SENSOR, m_fAmplitudeEEGSensorY);
	DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_EEG_REF, m_fAmplitudeEEGRefY);
	DDX_Text(pDX, IDC_EDIT_SCALE_OTHER_CHANNELS, m_fAmplitudeOtherY);
	DDX_Text(pDX, IDC_EDIT_OFFSET_X, m_nColumnOffSetX);
	//DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_MEG_VIRTCHNL, m_fAmplitudeVirtMEGY);
	//DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_EEG_VIRTCHNL, m_fAmplitudeVirtEEGY);
	//DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_SRC_VIRTCHNL, m_fAmplitudeVirtSrc);
	DDX_Check(pDX, IDC_CK_TIME_DMN_CHANL_NAME, m_bShowChannelName);
	DDX_Check(pDX, IDC_CK_TIME_DMN_DATA_VALUE, m_bShowColumnValue);
	DDX_Check(pDX, IDC_CK_MARK_LINES, m_bShowMarkLines);
	DDX_Check(pDX, IDC_CK_TRIAL_INFO, m_bShowTrialInfo);
	DDX_Check(pDX, IDC_CK_SHOW_SCALE_NOTE, m_bShowScaleNote);
	DDX_Control(pDX, IDC_COMBO_MARK_LINE_TYPE, m_cmbMarkLineType);
	DDX_Check(pDX, IDC_CK_MARK_LINE_SYNC_VIEW, m_bMarkLineSyncView);
	DDX_Text(pDX, IDC_EDIT_MARK_LINE_SYNCVIEW_OFFSET, m_nSyncViewOffset2PtB);
	DDX_Check(pDX, IDC_CK_TIME_DMN_DATA_VALUE_PEAK, m_bShowDataValuePeak);
	DDX_Check(pDX, IDC_CK_MARK_LINE_INVERSE_HIGHLIGH, m_bMkLineInvertHighligh);

	DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_ACCELEROMETER, m_fAmplitudeAccelerometerY);
	DDX_Text(pDX, IDC_EDIT_SCALE_AMPLITUDE_ANALOG, m_fAmplitudeAnalogY);
}


BEGIN_MESSAGE_MAP(CDlgAcqShowSetting, CDialogEx)
	ON_BN_CLICKED(IDC_WAVEFORM_PEN, OnWaveformPen)
	ON_BN_CLICKED(IDC_APPLY, OnApply)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_LATENCY, OnDeltaposSpinScaleLatency)
	ON_EN_CHANGE(IDC_EDIT_SCALE_LATENCY, OnChangeEditScaleLatency)
	ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_MEG_SENSOR, OnChangeEditScaleAmplitude)
	ON_EN_CHANGE(IDC_EDIT_SCALE_TRIGGER, OnChangeEditScaleTrigger)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_MEG_SENSOR, OnDeltaposSpinScaleAmplitude)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_TRIGGER, OnDeltaposSpinScaleTrigger)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SHOW_SAMPLE_BEGIN_INDEX, OnDeltaposSpinShowSampleBeginIndex)
	ON_EN_CHANGE(IDC_EDIT_SHOW_SAMPLE_BEGIN_INDEX, OnChangeEditShowSampleBeginIndex)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CK_TIMEX_GRID_LINES, OnBnClickedCkTimeDmnScalebar)
	ON_BN_CLICKED(IDC_CK_TIME_DMN_BASEBAR, OnBnClickedCkTimeDmnBasebar)
	ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_MEG_REF, OnEnChangeEditScaleAmplitudeMegRef)
	ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_EEG_SENSOR, OnEnChangeEditScaleAmplitudeEegSensor)
	ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_EEG_REF, OnEnChangeEditScaleAmplitudeEegRef)
	ON_EN_CHANGE(IDC_EDIT_SCALE_OTHER_CHANNELS, OnEnChangeEditScaleOtherChannels)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_MEG_REF, OnDeltaposSpinScaleAmplitudeMegRef)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_EEG_SENSOR, OnDeltaposSpinScaleAmplitudeEegSensor)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_EEG_REF, OnDeltaposSpinScaleAmplitudeEegRef)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_OTHER_CHANNELS, OnDeltaposSpinScaleOtherChannels)
	ON_BN_CLICKED(IDC_BTN_TEXT_FONT, OnBnClickedBtnTextFont)
	ON_BN_CLICKED(IDC_CK_TIME_DMN_CHANL_NAME, &CDlgAcqShowSetting::OnBnClickedCkTimeDmnChanlName)
	ON_BN_CLICKED(IDC_CK_TIME_DMN_DATA_VALUE, &CDlgAcqShowSetting::OnBnClickedCkTimeDmnDataValue)
	ON_BN_CLICKED(IDC_CK_MARK_LINES, &CDlgAcqShowSetting::OnBnClickedCkMarkLines)
	ON_BN_CLICKED(IDC_CK_TRIAL_INFO, &CDlgAcqShowSetting::OnBnClickedCkTrialInfo)
	ON_BN_CLICKED(IDC_CK_SHOW_SCALE_NOTE, &CDlgAcqShowSetting::OnBnClickedCkShowScaleNote)
	ON_BN_CLICKED(IDC_CK_AMPY_GRID_LINES, &CDlgAcqShowSetting::OnBnClickedCkAmpyGridLines)
	ON_CBN_SELCHANGE(IDC_COMBO_MARK_LINE_TYPE, &CDlgAcqShowSetting::OnCbnSelchangeComboMarkLineType)
	ON_BN_CLICKED(IDC_CK_MARK_LINE_SYNC_VIEW, &CDlgAcqShowSetting::OnBnClickedCkMarkLineSyncView)
	ON_EN_CHANGE(IDC_EDIT_MARK_LINE_SYNCVIEW_OFFSET, &CDlgAcqShowSetting::OnEnChangeEditMarkLineSyncviewOffset)
	ON_BN_CLICKED(IDC_WAVEFORM_PEN_SELECT, &CDlgAcqShowSetting::OnBnClickedWaveformPenSelect)

	ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_ACCELEROMETER, &CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeAccelerometer)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_ACCELEROMETER, &CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeAccelerometer)
	ON_EN_CHANGE(IDC_EDIT_SCALE_AMPLITUDE_ANALOG, &CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeAnalog)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SCALE_AMPLITUDE_ANALOG, &CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeAnalog)
END_MESSAGE_MAP()



void CDlgAcqShowSetting::OnWaveformPen()
{
	if (!this->m_pMegDrawxj) {
		::AfxMessageBox(_T("No meg data"));
		return;
	}
	CPen* pPen = NULL;
	if (this->m_pMegDrawxj) {
		pPen = &m_pMegDrawxj->m_penWvFmGood;
	}

	CPenSetupxj pen;
	if (pen.setupPen(pPen, m_pView)) {
		if (updateMEGData()) {
			m_pMegData->m_bDataModify4Redraw = true;
		}
	}
	//CDlgPenSetup ddl;
	//ddl.m_pMegDrawxj = this->m_pMegDrawxj;
	//ddl.m_pView = this->m_pView;

	//if (updateMEGData()){
	//	ddl.m_pMegData = m_pMegData;
	//}

	//if(ddl.DoModal() == IDOK){
	//	//this->m_pMegDrawxj->m_penOverlay.DeleteObject();
	//	//this->m_pMegDrawxj->m_penOverlay.CreatePen(ddl.m_nPenStyle,ddl.m_nPenWidth,ddl.m_color);
	//}

}

int CDlgAcqShowSetting::data2dlg()
{
	if (this->m_pMegDrawxj) {
		this->m_bDrawScaleBarX = this->m_pMegDrawxj->m_bDrawTimeDmnScaleBarX;
		this->m_bDrawScaleBarY = this->m_pMegDrawxj->m_bDrawTimeDmnScaleBarY;

		this->m_bDrawBaseLine = this->m_pMegDrawxj->m_bDrawBaseLine;
		this->m_bShowChannelName = this->m_pMegDrawxj->m_bShowColumnChnlName;

		this->m_bShowColumnValue = this->m_pMegDrawxj->m_bShowColumnValue;
		this->m_bShowDataValuePeak = this->m_pMegDrawxj->m_bShowSelectTimeWndPeaks;

		this->m_bShowMarkLines = this->m_pMegDrawxj->m_bShowMarkLine;
		this->m_bShowTrialInfo = this->m_pMegDrawxj->m_bShowTrialInfo;

		this->m_fLatencyX = this->m_pMegDrawxj->m_fTimeScaleX;
		this->m_nColumnOffSetX = this->m_pMegDrawxj->m_nColumnOffSetX;
		this->m_nSampleDisplayIndex = this->m_pMegDrawxj->getDrawBeginSampleIDX();

		this->m_bShowScaleNote = this->m_pMegDrawxj->m_bShowScaleNote;
	}
	if (this->updateMEGData()) {
		//CMDTrialxj *pMDTrial = this->m_pMegData->getTrialxj();
		if (m_pMegData) {
			this->m_fAmplitudeMEGSensorY = m_pMegData->getShowZoomMEGSensor();
			this->m_fAmplitudeMEGRefY = m_pMegData->getShowZoomMEGRef();
			this->m_fAmplitudeEEGSensorY = m_pMegData->getShowZoomEEGSensor();
			this->m_fAmplitudeEEGRefY = m_pMegData->getShowZoomEEGRef();
			this->m_fAmplitudeOtherY = m_pMegData->getShowZoomOthers();
			this->m_fTriggerScaleY = m_pMegData->getShowZoomTrig();
			m_fAmplitudeAccelerometerY= m_pMegData->m_fShowZoomAcclm ;
			m_fAmplitudeAnalogY= m_pMegData->m_fShowZoomAnalog ;

			//mark showing;
			this->m_cmbMarkLineType.SetCurSel(m_pMegData->m_nShowMarkLineType);
			this->m_bMarkLineSyncView = m_pMegData->m_nSyncMarkLineView;
			this->m_nSyncViewOffset2PtB = m_pMegData->m_nSyncViewOffset2PtB;
			this->m_bMkLineInvertHighligh = m_pMegData->m_bMkLineInvertHighligh;
		}
	}
	this->UpdateData(false);
	return true;

	//CVirtChnlCmpxj* pv = pMDTrial->getVirtualChannelxj(true);
	//if(pv){
	//	this->m_fAmplitudeVirtMEGY = m_pMegData->getShowZoomType(CHNL_TYPE_VIRTUAL_MEG_SNSR);
	//	this->m_fAmplitudeVirtEEGY = pv->getShowZoomType(CHNL_TYPE_VIRTUAL_EEG_CHNL);
	//	this->m_fAmplitudeVirtSrc = pv->getShowZoomType(CHNL_TYPE_VIRTUAL_SRC_SNSR);
	//}
}

int CDlgAcqShowSetting::dlg2data()
{
	this->UpdateData();
	if (this->m_pMegDrawxj) {
		this->m_pMegDrawxj->m_bDrawTimeDmnScaleBarX = this->m_bDrawScaleBarX;
		this->m_pMegDrawxj->m_bDrawTimeDmnScaleBarY = this->m_bDrawScaleBarY;
		this->m_pMegDrawxj->m_bDrawBaseLine = this->m_bDrawBaseLine;
		this->m_pMegDrawxj->m_bShowColumnChnlName = this->m_bShowChannelName;

		this->m_pMegDrawxj->m_bShowColumnValue = this->m_bShowColumnValue;
		this->m_pMegDrawxj->m_bShowSelectTimeWndPeaks = this->m_bShowDataValuePeak;

		this->m_pMegDrawxj->m_bShowMarkLine = this->m_bShowMarkLines;
		this->m_pMegDrawxj->m_bShowTrialInfo = this->m_bShowTrialInfo;

		this->m_pMegDrawxj->m_fTimeScaleX = this->m_fLatencyX;
		this->m_pMegDrawxj->m_nColumnOffSetX = this->m_nColumnOffSetX;
		this->m_nSampleDisplayIndex = this->m_pMegDrawxj->setDrawBeginSampleIDX(this->m_nSampleDisplayIndex);

		this->m_pMegDrawxj->m_bShowScaleNote = this->m_bShowScaleNote;

	}
	if (this->m_pMegData) {
		//CMDTrialxj *pMDTrial = this->m_pMegData->getTrialxj();
		if (m_pMegData) {
			m_pMegData->setShowZoomMEGSensor(this->m_fAmplitudeMEGSensorY);
			m_pMegData->setShowZoomMEGRef(this->m_fAmplitudeMEGRefY);
			m_pMegData->setShowZoomEEGSensor(this->m_fAmplitudeEEGSensorY);
			m_pMegData->setShowZoomEEGRef(this->m_fAmplitudeEEGRefY);
			m_pMegData->setShowZoomOthers(this->m_fAmplitudeOtherY);
			m_pMegData->setShowZoomTrig(this->m_fTriggerScaleY);
			m_pMegData->m_fShowZoomAcclm = m_fAmplitudeAccelerometerY;
			m_pMegData->m_fShowZoomAnalog = m_fAmplitudeAnalogY;

			//mark;
			m_pMegData->m_nSyncMarkLineView = this->m_bMarkLineSyncView;
			m_pMegData->m_nSyncViewOffset2PtB = this->m_nSyncViewOffset2PtB;
			m_pMegData->m_bMkLineInvertHighligh = m_bMkLineInvertHighligh;

		}
	}
	return true;
	//CVirtChnlCmpxj* pv = pMDTrial->getVirtualChannelxj(true);
	//if(pv){
	//	pv->setShowZoomType(CHNL_TYPE_VIRTUAL_MEG_SNSR,this->m_fAmplitudeVirtMEGY);
	//	pv->setShowZoomType(CHNL_TYPE_VIRTUAL_EEG_CHNL,this->m_fAmplitudeVirtEEGY);
	//	pv->setShowZoomType(CHNL_TYPE_VIRTUAL_SRC_SNSR,this->m_fAmplitudeVirtSrc);
	//}
	//this->UpdateData(false);

}

void CDlgAcqShowSetting::OnApply()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnDeltaposSpinScaleLatency(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fLatencyX *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fLatencyX /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();
	*pResult = 0;
}

void CDlgAcqShowSetting::OnChangeEditScaleLatency()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnChangeEditScaleAmplitude()
{
	this->dlg2data();
	this->updateView();

}

void CDlgAcqShowSetting::OnChangeEditScaleTrigger()
{
	this->dlg2data();
	this->updateView();
}


void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitude(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fAmplitudeMEGSensorY *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fAmplitudeMEGSensorY /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();

	*pResult = 0;
}

void CDlgAcqShowSetting::OnDeltaposSpinScaleTrigger(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fTriggerScaleY *= 2;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fTriggerScaleY /= 2;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();

	*pResult = 0;
}

void CDlgAcqShowSetting::OnDeltaposSpinShowSampleBeginIndex(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_nSampleDisplayIndex -= 10;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_nSampleDisplayIndex += 10;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();

	*pResult = 0;
}

void CDlgAcqShowSetting::OnChangeEditShowSampleBeginIndex()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnBnClickedCkTimeDmnScalebar()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnBnClickedCkAmpyGridLines()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnBnClickedCkTimeDmnBasebar()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeMegRef()
{
	this->dlg2data();
	this->updateView();

}

void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeEegSensor()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeEegRef()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnEnChangeEditScaleOtherChannels()
{
	this->dlg2data();
	this->updateView();

}

void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeMegRef(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fAmplitudeMEGRefY *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fAmplitudeMEGRefY /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();
	*pResult = 0;
}

void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeEegSensor(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fAmplitudeEEGSensorY *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fAmplitudeEEGSensorY /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();

	*pResult = 0;
}

void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeEegRef(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fAmplitudeEEGRefY *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fAmplitudeEEGRefY /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();

	*pResult = 0;
}

void CDlgAcqShowSetting::OnDeltaposSpinScaleOtherChannels(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fAmplitudeOtherY *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fAmplitudeOtherY /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();
	*pResult = 0;
}

void CDlgAcqShowSetting::OnBnClickedBtnTextFont()
{
	if (this->m_pMegDrawxj) {
		if (this->m_pMegDrawxj->setupFont()) {
			this->updateView();
		}
	}
	// TODO: Add your control notification handler code here
}

int CDlgAcqShowSetting::updateView(void)
{
	if (this->updateMEGData()) {
		this->m_pMegData->m_bDataModify4Redraw = true;
	}
	if (this->m_pView) {
		this->m_pView->Invalidate(false);
		return true;
	}
	return false;
}

void CDlgAcqShowSetting::OnBnClickedCkTimeDmnChanlName()
{
	this->dlg2data();
	this->updateView();
}

void CDlgAcqShowSetting::OnBnClickedCkTimeDmnDataValue()
{
	this->dlg2data();
	this->updateView();
}


int CDlgAcqShowSetting::updateMEGData(void)
{
	//if (this->m_pAryMeDataSet) {
	//	this->m_pMegData = this->m_pAryMeDataSet->getSessionData(-1);// (NULL);
	//}
	if (this->m_pMegData) return true;

	return false;
}


void CDlgAcqShowSetting::OnBnClickedCkMarkLines()
{
	this->dlg2data();
	this->updateView();
}


void CDlgAcqShowSetting::OnBnClickedCkTrialInfo()
{
	this->dlg2data();
	this->updateView();
}


void CDlgAcqShowSetting::OnBnClickedCkShowScaleNote()
{
	this->dlg2data();
	this->updateView();
}



void CDlgAcqShowSetting::OnCbnSelchangeComboMarkLineType()
{
	this->UpdateData();
	int nIndex = this->m_cmbMarkLineType.GetCurSel();
	if (nIndex == CB_ERR) return;
	if (this->updateMEGData()) {
		if (this->m_pMegData) {
			this->m_pMegData->m_nShowMarkLineType = nIndex;
		}
	}
}


void CDlgAcqShowSetting::OnBnClickedCkMarkLineSyncView()
{
	this->UpdateData();
	if (this->updateMEGData()) {
		if (this->m_pMegData) {
			this->m_pMegData->m_nSyncMarkLineView = this->m_bMarkLineSyncView;
		}
	}
}


void CDlgAcqShowSetting::OnEnChangeEditMarkLineSyncviewOffset()
{
	this->UpdateData();
	if (this->updateMEGData()) {
		if (this->m_pMegData) {
			this->m_pMegData->m_nSyncViewOffset2PtB = this->m_nSyncViewOffset2PtB;
		}
	}
}


BOOL CDlgAcqShowSetting::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->m_cmbMarkLineType.ResetContent();
	this->m_cmbMarkLineType.AddString(_T("Trigger"));
	this->m_cmbMarkLineType.AddString(_T("UserMark"));
	this->m_cmbMarkLineType.AddString(_T("Segments"));
	this->m_cmbMarkLineType.AddString(_T("Classifier"));
	this->m_cmbMarkLineType.AddString(_T("ThresholdMk"));
	this->m_cmbMarkLineType.AddString(_T("PatternTemplateMk"));
	this->m_cmbMarkLineType.AddString(_T("Select for Remove"));
	this->m_cmbMarkLineType.AddString(_T("AI Marks"));
	if (this->updateMEGData()) {
		if (this->m_pMegData) {
			this->m_cmbMarkLineType.SetCurSel(this->m_pMegData->m_nShowMarkLineType);
			return true;
		}
	}
	this->m_cmbMarkLineType.SetCurSel(MK_LINE_TYPE_USERMK);

	return TRUE;
}


void CDlgAcqShowSetting::OnBnClickedWaveformPenSelect()
{
	if (!this->m_pMegDrawxj) {
		::AfxMessageBox(_T("No meg data"));
		return;
	}
	CPen* pPen = NULL;
	if (this->m_pMegDrawxj) {
		pPen = &m_pMegDrawxj->m_penWvFmSlct;
	}

	CPenSetupxj pen;
	if (pen.setupPen(pPen, m_pView)) {
		if (updateMEGData()) {
			m_pMegData->m_bDataModify4Redraw = true;
		}
	}
}


void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeAccelerometer()
{
	this->dlg2data();
	this->updateView();
}


void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeAccelerometer(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fAmplitudeAccelerometerY *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fAmplitudeAccelerometerY /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();	
	
	*pResult = 0;
}


void CDlgAcqShowSetting::OnEnChangeEditScaleAmplitudeAnalog()
{
	this->dlg2data();
	this->updateView();
}


void CDlgAcqShowSetting::OnDeltaposSpinScaleAmplitudeAnalog(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (-1 == pNMUpDown->iDelta) {//decrease;
		this->m_fAmplitudeAnalogY *= 2.0;
	} else if (1 == pNMUpDown->iDelta) {//increase;
		this->m_fAmplitudeAnalogY /= 2.0;
	}
	this->UpdateData(false);
	this->dlg2data();
	this->updateView();
	
	*pResult = 0;
}
