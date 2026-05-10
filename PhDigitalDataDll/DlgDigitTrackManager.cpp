// DlgDigitTrackManager.cpp : implementation file
//

#include "stdafx.h"
#include "DlgDigitTrackManager.h"

// CDlgDigitTrackManager dialog

IMPLEMENT_DYNAMIC(CDlgDigitTrackManager, CDialog)
CDlgDigitTrackManager::CDlgDigitTrackManager(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitTrackManager::IDD, pParent)
	, m_pDigitTrackFace9File(NULL)
	//, m_pDlgDigitDataAcquirePohemus(NULL)
	, m_bDynamicShowSelected(FALSE)
{
	this->m_cbfUpdateViewers = NULL;
	this->m_listDigitTrackxj.m_pbShowSelectRecord = &this->m_bDynamicShowSelected;
}

CDlgDigitTrackManager::~CDlgDigitTrackManager()
{
}

void CDlgDigitTrackManager::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_DIGITTRACK_DATASETS, m_listDigitTrackxj);
	DDX_Check(pDX, IDC_CK_UPDATE_VIEWERS, m_bDynamicShowSelected);
}


BEGIN_MESSAGE_MAP(CDlgDigitTrackManager, CDialog)
	ON_WM_SIZE()
	ON_COMMAND(ID_FILE_EXIT, OnFileExit)
	ON_BN_CLICKED(IDRM_DIGITALDATA_SHOW_ALL, OnBnClickedDigitaldataShowAll)
	ON_BN_CLICKED(IDRM_DIGITALDATA_HIDE_ALL, OnBnClickedDigitaldataHideAll)
	ON_BN_CLICKED(IDC_CK_UPDATE_VIEWERS, OnBnClickedCkUpdateViewers)
END_MESSAGE_MAP()


// CDlgDigitTrackManager message handlers
int CDlgDigitTrackManager::data2dlg(void)
{
	return 0;
}

int CDlgDigitTrackManager::dlg2data(void)
{
	return 0;
}

void CDlgDigitTrackManager::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	if(this->m_listDigitTrackxj.m_hWnd){
		WINDOWPLACEMENT wp;
		this->m_listDigitTrackxj.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listDigitTrackxj.SetWindowPlacement(&wp);
		this->m_listDigitTrackxj.Invalidate(false);
	}
}

void CDlgDigitTrackManager::OnFileExit()
{
	CDialog::OnOK();
}

void CDlgDigitTrackManager::OnBnClickedDigitaldataShowAll()
{
	if(this->m_pDigitTrackFace9File){
		this->m_pDigitTrackFace9File->setShowAllDigitTrackRecord(true);
	}
	this->updateViewers();
}

void CDlgDigitTrackManager::OnBnClickedDigitaldataHideAll()
{
	if(this->m_pDigitTrackFace9File){
		this->m_pDigitTrackFace9File->setShowAllDigitTrackRecord(false);
	}
	this->updateViewers();
}

void CDlgDigitTrackManager::OnBnClickedCkUpdateViewers()
{
	this->UpdateData();
	this->updateViewers();
}

int CDlgDigitTrackManager::updateViewers(void)
{
	this->m_listDigitTrackxj.updateAllDigitTracks();
	if(this->m_cbfUpdateViewers){
		this->m_cbfUpdateViewers(false);
		return true;
	}
	return false;
}

BOOL CDlgDigitTrackManager::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->m_listDigitTrackxj.m_pbShowSelectRecord = &this->m_bDynamicShowSelected;

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
