// DlgDigitDataManager.cpp : implementation file
//

#include "stdafx.h"
//#include "PhDigitalDataDll.h"
#include "DlgDigitDataManager.h"
#include "DlgDigitPointEditor.h"

// CDlgDigitDataManager dialog

IMPLEMENT_DYNAMIC(CDlgDigitDataManager, CDialog)
CDlgDigitDataManager::CDlgDigitDataManager(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitDataManager::IDD, pParent)
	, m_sWindowText(_T("Digital Data Manager"))
	, m_pDlgDigitPointEditor(NULL)
{
	::AfxInitRichEdit();
	AfxInitRichEdit2();
	AfxInitRichEdit5();
}

CDlgDigitDataManager::~CDlgDigitDataManager()
{
	if(this->m_pDlgDigitPointEditor){
		delete this->m_pDlgDigitPointEditor;
		this->m_pDlgDigitPointEditor = NULL;
	}
}

void CDlgDigitDataManager::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_DIGITAL_DATA, m_listDigitDataxj);
}


BEGIN_MESSAGE_MAP(CDlgDigitDataManager, CDialog)
	ON_WM_SIZE()
	ON_COMMAND(ID_EDIT_EDIT, OnEditEdit)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_DIGITAL_DATA, &CDlgDigitDataManager::OnLvnItemchangedListDigitalData)
END_MESSAGE_MAP()


// CDlgDigitDataManager message handlers

void CDlgDigitDataManager::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	if(this->m_listDigitDataxj.m_hWnd){
		WINDOWPLACEMENT wp;
		this->m_listDigitDataxj.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listDigitDataxj.SetWindowPlacement(&wp);
		this->m_listDigitDataxj.Invalidate(false);
	}
}

BOOL CDlgDigitDataManager::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->SetWindowText(this->m_sWindowText);
	this->UpdateData(false);

	return TRUE;  
}

void CDlgDigitDataManager::OnEditEdit()
{
	if(!this->m_pDlgDigitPointEditor){
		this->m_pDlgDigitPointEditor = new CDlgDigitPointEditor();
		this->m_pDlgDigitPointEditor->Create(IDD_DIGIT_POINT_EDITOR);
		this->m_listDigitDataxj.m_pDlgDigitPointEditor = this->m_pDlgDigitPointEditor;
	}
	this->m_pDlgDigitPointEditor->m_pListDigitDataxj = &this->m_listDigitDataxj;
	this->m_pDlgDigitPointEditor->m_pDigitPtxj = this->m_listDigitDataxj.m_pDigitPtxj;
	this->m_pDlgDigitPointEditor->m_pnCurrentPt = &this->m_listDigitDataxj.m_nSelectPt;
	this->m_pDlgDigitPointEditor->ShowWindow(SW_SHOW);
	this->m_pDlgDigitPointEditor->_data2dlg();
	this->m_pDlgDigitPointEditor->SetActiveWindow();
}


void CDlgDigitDataManager::OnLvnItemchangedListDigitalData(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	*pResult = 0;
}
