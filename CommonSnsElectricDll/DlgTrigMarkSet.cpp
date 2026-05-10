// DlgTrigMarkSet.cpp : implementation file
//

#include "stdafx.h"
#include "DlgTrigMarkSet.h"
#include "afxdialogex.h"


// CDlgTrigMarkSet dialog

IMPLEMENT_DYNAMIC(CDlgTrigMarkSet, CDialogEx)

CDlgTrigMarkSet::CDlgTrigMarkSet(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgTrigMarkSet::IDD, pParent)
	, m_sTrigName(_T("Trigger"))
	, m_uPattern(1)
	, m_uMask(1)
	, m_uOffset(0)
	, m_bSynchAcq(FALSE)
	, m_bAverageAcq(FALSE)
	, m_sAverageName(_T("TrigAverage"))
	, m_nTrigSrcType(TRIG_SOURCE_PORT_PARAL1)
//	, m_pStimTrig(NULL)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_ACQ_TRIG);

}

CDlgTrigMarkSet::~CDlgTrigMarkSet()
{
}

void CDlgTrigMarkSet::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_TRIGM_NAME, m_sTrigName);
	DDX_Control(pDX, IDC_CMB_TRIG_SRC_TYPE, m_cmbTrigSrcType);
	DDX_Text(pDX, IDC_EDIT_TRIGM_PATTERN, m_uPattern);
	DDX_Text(pDX, IDC_EDIT_TRIGM_MASK, m_uMask);
	DDX_Text(pDX, IDC_EDIT_TRIGM_OFFSET, m_uOffset);
	DDX_Check(pDX, IDC_CHECK_SYCHNIZE_ACQ, m_bSynchAcq);
	DDX_Check(pDX, IDC_CHECK_AVERAGE_ACQ, m_bAverageAcq);
	DDX_Text(pDX, IDC_EDIT_TRIGM_OFFSET2, m_sAverageName);
	DDX_Control(pDX, IDC_LIST_TRIG_MARK, m_listTrig);
}


BEGIN_MESSAGE_MAP(CDlgTrigMarkSet, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_ADD, &CDlgTrigMarkSet::OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_DELETE, &CDlgTrigMarkSet::OnBnClickedBtnDelete)
	ON_BN_CLICKED(IDC_BTN_APPLY, &CDlgTrigMarkSet::OnBnClickedBtnApply)
	ON_BN_CLICKED(IDOK, &CDlgTrigMarkSet::OnBnClickedOk)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_TRIG_MARK, &CDlgTrigMarkSet::OnLvnItemchangedListTrigMark)
	ON_EN_CHANGE(IDC_EDIT_TRIGM_NAME, &CDlgTrigMarkSet::OnEnChangeEditTrigmName)
END_MESSAGE_MAP()


// CDlgTrigMarkSet message handlers


BOOL CDlgTrigMarkSet::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

 	m_cmbTrigSrcType.ResetContent();
	m_cmbTrigSrcType.AddString(_T("Parallel Port 1"));
	m_cmbTrigSrcType.AddString(_T("Parallel Port 2"));
	m_cmbTrigSrcType.AddString(_T("Parallel Port 3"));
	m_cmbTrigSrcType.AddString(_T("Parallel Port 4"));
	m_cmbTrigSrcType.AddString(_T("Parallel Port 5"));
	m_cmbTrigSrcType.AddString(_T("Parallel Port 6"));
	m_cmbTrigSrcType.AddString(_T("Serial Port 1"));
	m_cmbTrigSrcType.AddString(_T("Serial Port 2"));
	m_cmbTrigSrcType.AddString(_T("Serial Port 3"));
	m_cmbTrigSrcType.AddString(_T("Serial Port 4"));
	m_cmbTrigSrcType.AddString(_T("Serial Port 5"));
	m_cmbTrigSrcType.AddString(_T("Serial Port 6"));
	m_cmbTrigSrcType.SetCurSel(m_nTrigSrcType);

 	//column;
	m_listTrig.initListTrigIcon();
	m_listTrig.initListColumn();
	m_listTrig.SetExtendedStyle(m_listTrig.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EDITLABELS);

	m_listTrig.updateListTrig();
	_data2dlg();

	return TRUE;
}


void CDlgTrigMarkSet::OnBnClickedBtnAdd()
{
	CWaitCursor wc;
	this->UpdateData();
	if (m_listTrig.m_pStimTrig) {
		ACQ_TRIG_MARK* pAcqTrig = new ACQ_TRIG_MARK();
		if (pAcqTrig) {

			pAcqTrig->sName = m_sTrigName;
			pAcqTrig->nSrcType = m_nTrigSrcType;
			pAcqTrig->uPattern = m_uPattern;
			pAcqTrig->uMask = m_uMask;
			pAcqTrig->uOffset = m_uOffset;
			pAcqTrig->bSynchronize = m_bSynchAcq;
			pAcqTrig->bAverage = m_bAverageAcq;
			pAcqTrig->sAvrgName = m_sAverageName;

			m_listTrig.m_pStimTrig->m_pAryAcqTrgMk.Add(pAcqTrig);
			m_listTrig.m_pStimTrig->m_nCurrent =  m_listTrig.m_pStimTrig->m_pAryAcqTrgMk.GetSize()-1;

			m_listTrig.updateListTrig();
		}
	}
}


void CDlgTrigMarkSet::OnBnClickedBtnDelete()
{
	CWaitCursor wc;
	this->UpdateData();
	if (m_listTrig.m_pStimTrig) {
		m_listTrig.m_pStimTrig->deleteTrig(-1);
		m_listTrig.updateListTrig();
	}
}


void CDlgTrigMarkSet::OnBnClickedBtnApply()
{
	CWaitCursor wc;
	this->UpdateData();
	if (m_listTrig.m_pStimTrig) {
		ACQ_TRIG_MARK* pAcqTrig = m_listTrig.m_pStimTrig->getAcqStim(-1);
		if (pAcqTrig) {

			 pAcqTrig->sName= m_sTrigName;
			 pAcqTrig->nSrcType= m_nTrigSrcType;
 			 pAcqTrig->uPattern= m_uPattern;
			 pAcqTrig->uMask= m_uMask;
			 pAcqTrig->uOffset= m_uOffset;
			 pAcqTrig->bSynchronize= m_bSynchAcq;
			 pAcqTrig->bAverage= m_bAverageAcq;
			 pAcqTrig->sAvrgName= m_sAverageName;

			m_listTrig.updateListTrig();
		}
	}
}


void CDlgTrigMarkSet::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CDlgTrigMarkSet::OnLvnItemchangedListTrigMark(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	UpdateData();
	int nCrnt = -1;
	if (m_listTrig.m_pStimTrig) {
		ACQ_TRIG_MARK* pAcqTrig = m_listTrig.m_pStimTrig->getSelectStim(pNMLV->iItem);
		if (pAcqTrig) {

			m_sTrigName = pAcqTrig->sName;
			m_nTrigSrcType = pAcqTrig->nSrcType;
			m_cmbTrigSrcType.SetCurSel(m_nTrigSrcType);
			m_uPattern = pAcqTrig->uPattern;
			m_uMask = pAcqTrig->uMask;
			m_uOffset = pAcqTrig->uOffset;
			m_bSynchAcq = pAcqTrig->bSynchronize;
			m_bAverageAcq = pAcqTrig->bAverage;
			m_sAverageName = pAcqTrig->sAvrgName;

			this->UpdateData(false);
		}
	}	*pResult = 0;
}


int CDlgTrigMarkSet::_data2dlg()
{
 	if (m_listTrig.m_pStimTrig) {
		ACQ_TRIG_MARK* pAcqTrig = m_listTrig.m_pStimTrig->getAcqStim(-1);  
		if (pAcqTrig) {
 			m_sTrigName = pAcqTrig->sName;
			m_nTrigSrcType = pAcqTrig->nSrcType;
			m_cmbTrigSrcType.SetCurSel(m_nTrigSrcType);
			m_uPattern = pAcqTrig->uPattern;
			m_uMask = pAcqTrig->uMask;
			m_uOffset = pAcqTrig->uOffset;
			m_bSynchAcq = pAcqTrig->bSynchronize;
			m_bAverageAcq = pAcqTrig->bAverage;
			m_sAverageName = pAcqTrig->sAvrgName;

			this->UpdateData(false);

			return true;
		}
	}

	return false;
}


void CDlgTrigMarkSet::OnEnChangeEditTrigmName()
{
	this->UpdateData();

	m_sAverageName = m_sTrigName;

	this->UpdateData(false);

}
