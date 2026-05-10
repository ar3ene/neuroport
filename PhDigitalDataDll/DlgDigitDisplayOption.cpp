// DlgDigitDisplayOption.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgDigitDisplayOption.h"
//#include "../PhDigitalDataDll/Resource.h" //jing

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitDisplayOption dialog


CDlgDigitDisplayOption::CDlgDigitDisplayOption(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitDisplayOption::IDD, pParent)
	, m_nDigitDataDisplayOptions(0)
	, m_dFiducialSize(4)
	, m_dSensorSize(3)
	, m_dShapeSize(1)
	, m_dTrackSize(8)
	, m_dTrackLineSize(4)
	, m_nTrackerShape(0)
	, m_d2PtsArrowSize(0)
	, m_d2PtsArrowLength(0)
	, m_nArrowOption(0)
{
	//{{AFX_DATA_INIT(CDlgDigitDisplayOption)
	//}}AFX_DATA_INIT
	this->m_pDigitDataGL = NULL;
}


void CDlgDigitDisplayOption::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	//{{AFX_DATA_MAP(CDlgDigitDisplayOption)
	//}}AFX_DATA_MAP
	DDX_Radio(pDX, IDC_DIGIT_DISPLAY_PT, m_nDigitDataDisplayOptions);
	DDX_Text(pDX, IDC_EDIT_DIDUCIAL_SIZE, m_dFiducialSize);
	DDX_Text(pDX, IDC_EDIT_SENSOR_SIZE, m_dSensorSize);
	DDX_Text(pDX, IDC_EDIT_SHAPE_POINT_SIZE, m_dShapeSize);
	DDX_Radio(pDX, IDC_RADIO_TRACK_1POINTS_ARROW, m_nTrackerShape);
	DDX_Text(pDX, IDC_EDIT_TRACKER_LINE_LENGTH, m_dTrackSize);
	DDX_Text(pDX, IDC_EDIT_TRACKER_2PTARROW_SIZE, m_d2PtsArrowSize);
	DDX_Text(pDX, IDC_EDIT_TRACKER_HANDLE_SIZE, m_dTrackLineSize);
	DDX_Text(pDX, IDC_EDIT_TRACKER_2PTARROW_LENGTH, m_d2PtsArrowLength);
	DDX_Radio(pDX, IDC_RADIO_ARROW_TO, m_nArrowOption);
}


BEGIN_MESSAGE_MAP(CDlgDigitDisplayOption, CDialog)
	//{{AFX_MSG_MAP(CDlgDigitDisplayOption)
	ON_BN_CLICKED(IDC_DIGIT_DISPLAY_PT, OnDigitDisplayPt)
	ON_BN_CLICKED(IDC_DIGIT_DISPLAY_CUBE, OnDigitDisplayCube)
	ON_BN_CLICKED(IDC_DIGIT_DISPLAY_SPHERE, OnDigitDisplaySphere)
	ON_BN_CLICKED(IDC_BTN_DDDO_SHOWUPDATE, OnBtnDddoShowupdate)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_DDDO_APPLY, OnBnClickedBtnDddoApply)
	ON_BN_CLICKED(IDC_RADIO_TRACK_SHAPE_DOT, OnBnClickedRadioTrackShapeDot)
	ON_BN_CLICKED(IDC_RADIO_TRACK_SHAPE_CROSS, OnBnClickedRadioTrackShapeCross)
	ON_BN_CLICKED(IDC_RADIO_TRACK_SHAPE_POINTER, OnBnClickedRadioTrackShapePointer)
	ON_BN_CLICKED(IDC_RADIO_TRACK_2POINTS_ARROW, OnBnClickedRadioTrack2pointsArrow)
	ON_BN_CLICKED(IDC_RADIO_TRACK_1POINTS_ARROW, OnBnClickedRadioTrack1pointsArrow)
	ON_BN_CLICKED(IDC_EXIT, OnBnClickedExit)
	ON_BN_CLICKED(IDC_TRACKER_COLOR, OnBnClickedTrackerColor)
	ON_BN_CLICKED(IDC_RADIO_ARROW_TO, OnBnClickedRadioArrowTo)
	ON_BN_CLICKED(IDC_RADIO_ARROW_FROM, OnBnClickedRadioArrowFrom)
	ON_BN_CLICKED(IDC_RADIO_ARROW_BOTH, OnBnClickedRadioArrowBoth)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitDisplayOption message handlers


BOOL CDlgDigitDisplayOption::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	if(this->m_pDigitDataGL){
		this->m_nDigitDataDisplayOptions = m_pDigitDataGL->m_nDisplayMode;
	}
	this->UpdateData(false);

	return TRUE;  
}

int CDlgDigitDisplayOption::data2dlg()
{
	if(this->m_pDigitDataGL){
		this->m_nDigitDataDisplayOptions = m_pDigitDataGL->m_nDisplayMode;
		this->m_dFiducialSize = m_pDigitDataGL->m_dFiducialSize;
		this->m_dSensorSize = m_pDigitDataGL->m_dSensorSize;
		this->m_dShapeSize = m_pDigitDataGL->m_dShapeSize;
		this->m_nTrackerShape = this->m_pDigitDataGL->m_nTrackShape;//the shape is double-checked;
		this->m_nArrowOption = this->m_pDigitDataGL->m_nProbeOption;
		this->m_dTrackSize = m_pDigitDataGL->m_dTrackSize;
		this->m_dTrackLineSize = m_pDigitDataGL->m_dTrackLineSize;
		this->m_d2PtsArrowLength = m_pDigitDataGL->m_dTrackArrowLength;
		this->m_d2PtsArrowSize = m_pDigitDataGL->m_dTrackArrowSize;
	}
	this->UpdateData(false);
	return true;
}

int CDlgDigitDisplayOption::dlg2data(void)
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nDisplayMode=this->m_nDigitDataDisplayOptions;
		m_pDigitDataGL->m_dFiducialSize=this->m_dFiducialSize;
		m_pDigitDataGL->m_dSensorSize=this->m_dSensorSize;
		m_pDigitDataGL->m_dShapeSize=this->m_dShapeSize;
		m_pDigitDataGL->m_nTrackShape=this->m_nTrackerShape;
		this->m_pDigitDataGL->m_nProbeOption = this->m_nArrowOption;
		m_pDigitDataGL->m_dTrackSize=this->m_dTrackSize;
		m_pDigitDataGL->m_dTrackLineSize=this->m_dTrackLineSize;
		m_pDigitDataGL->m_dTrackArrowLength=this->m_d2PtsArrowLength;
		m_pDigitDataGL->m_dTrackArrowSize=this->m_d2PtsArrowSize;

	}
	return true;
}

int CDlgDigitDisplayOption::_updateViewers(void)
{
	if(this->m_updtViewersCbk){
		return this->m_updtViewersCbk(false);
	}
	return 0;
}

void CDlgDigitDisplayOption::OnDigitDisplayPt() 
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nDisplayMode = this->m_nDigitDataDisplayOptions;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnDigitDisplayCube() 
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		this->m_pDigitDataGL->m_nDisplayMode = this->m_nDigitDataDisplayOptions ;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnDigitDisplaySphere() 
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nDisplayMode = this->m_nDigitDataDisplayOptions ;
		_updateViewers();
	}
}
void CDlgDigitDisplayOption::OnBtnDddoShowupdate() 
{
	if(this->m_pDigitDataGL){
		this->data2dlg();
		_updateViewers();
	}	
}

void CDlgDigitDisplayOption::OnBnClickedBtnDddoApply()
{
	this->dlg2data();
	this->_updateViewers();
	// TODO: Add your control notification handler code here
}

void CDlgDigitDisplayOption::OnBnClickedRadioTrackShapeDot()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nTrackShape =  DIGIT_GUID_TRACK_POINT;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedRadioTrackShapeCross()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nTrackShape =  DIGIT_GUID_TRACK_PNTCS;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedRadioTrackShapePointer()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nTrackShape =  DIGIT_GUID_TRACK_PNTLN;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedRadioTrack2pointsArrow()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nTrackShape =  DIGIT_GUID_TRACK_2PARROW;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedRadioTrack1pointsArrow()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nTrackShape =  DIGIT_GUID_TRACK_1PARROW;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedExit()
{
	CDialog::OnCancel();
}

void CDlgDigitDisplayOption::OnBnClickedTrackerColor()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		//m_pDigitDataGL->setupTrackerMaterial(NULL);
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedRadioArrowTo()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nProbeOption = DIGIT_GUID_PROBE_TO;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedRadioArrowFrom()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nProbeOption = DIGIT_GUID_PROBE_FRM;
		_updateViewers();
	}
}

void CDlgDigitDisplayOption::OnBnClickedRadioArrowBoth()
{
	if(this->m_pDigitDataGL){
		this->UpdateData();
		m_pDigitDataGL->m_nProbeOption = DIGIT_GUID_PROBE_BTH;
		_updateViewers();
	}
}
