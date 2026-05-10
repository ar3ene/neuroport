

#include "stdafx.h"
#include "DlgRichInfoxj.h"
#include "..\CommonUIDll\resourceCommonUIDll.h"


CDlgRichInfoxj::CDlgRichInfoxj(CWnd* pParent /*=NULL*/)
	//: CDialog(CDlgRichInfoxj::IDD_RICH_INFO_DIAL, pParent)
	: CDialog(IDD_RICH_INFO_DIAL, pParent)
{
	m_sRichInfo = _T("");
	AfxInitRichEdit2();
	this->m_sRichInfo = "No information available";
	this->m_wndTitle = "Information";
}


void CDlgRichInfoxj::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_CU_RICHTEXT_EDIT, m_ctlRichInfo);
	DDX_Text(pDX, IDC_CU_RICHTEXT_EDIT, m_sRichInfo);

}


BEGIN_MESSAGE_MAP(CDlgRichInfoxj, CDialog)

	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_RESET, OnBtnReset)
	ON_BN_CLICKED(IDC_BTN_SAVE, OnBtnSave)

	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_REDIT_CUT, &CDlgRichInfoxj::OnReditCut)
	ON_COMMAND(ID_REDIT_COPY, &CDlgRichInfoxj::OnReditCopy)
	ON_COMMAND(IDC_BTN_UPDATE, &CDlgRichInfoxj::OnBtnUpdate)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgRichInfoxj message handlers

BOOL CDlgRichInfoxj::OnInitDialog() 
{
	CDialog::OnInitDialog();
	this->SetIcon(::AfxGetApp()->LoadIconW(IDI_ICON_COMMON_INFO),true);
	this->SetWindowText(this->m_wndTitle);
	this->UpdateData(false);
	
	return TRUE;  

}

void CDlgRichInfoxj::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	if(this->m_ctlRichInfo.m_hWnd){
		WINDOWPLACEMENT wp;
		this->m_ctlRichInfo.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy -10;
		this->m_ctlRichInfo.SetWindowPlacement(&wp);
		this->m_ctlRichInfo.Invalidate(false);
	}
	
}

void CDlgRichInfoxj::OnBtnReset() 
{
	m_sRichInfo.Empty();
	this->m_ctlRichInfo.UpdateData(false);
	//this->m_ctlRichInfo.Copy();
	this->UpdateData(false);

}

void CDlgRichInfoxj::OnBtnSave() 
{
	TCHAR szFilter[] = _T("Text file (*.doc)|*.doc|All Files(*.*)|*.*||");
	CFileDialog fileDlg(FALSE, NULL, NULL, OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, szFilter );
	if( fileDlg.DoModal() != IDOK ) return;

	CString pathName = fileDlg.GetPathName();
	if(-1 == pathName.Find(_T(".doc"))){
		if(-1 == pathName.Find(_T(".txt"))){
			pathName += _T(".doc");
		}
	}

	CFile file;
	try{
		file.Open((LPCTSTR)pathName,CFile::modeCreate|CFile::modeWrite);
		//file.Write((LPVOID)(LPCTSTR)this->m_sRichInfo,this->m_sRichInfo.GetLength());
  
		__int64 iChars = 1 + m_sRichInfo.GetLength ();
		file.Write (&iChars, sizeof (iChars));
		file.Write ((LPVOID)(LPCTSTR) m_sRichInfo, iChars * sizeof (TCHAR));

		file.Flush();
		file.Close();
	}catch(...){
		file.Abort();
	}
}

void CDlgRichInfoxj::OnOK() 
{
	
	CDialog::OnOK();
}


int CDlgRichInfoxj::addResults(CString sResults)
{
	this->m_sRichInfo += sResults;
	this->SetWindowText(this->m_wndTitle);

	this->UpdateData(false);

	return true;
}


int CDlgRichInfoxj::setInfo(CString sInfo)
{
	this->m_sRichInfo = sInfo;
	this->SetWindowText(this->m_wndTitle);

	this->UpdateData(false);

	return true;
}


int CDlgRichInfoxj::update(void)
{
	if (IsWindowVisible()) {
		this->SetWindowText(this->m_wndTitle);

		this->UpdateData(false);

	}

	return true;
}


void CDlgRichInfoxj::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CMenu menu;
	menu.LoadMenu(IDR_REDIT_POPUP_MENU);
	CMenu * popup = menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);
	popup->DestroyMenu();
}


void CDlgRichInfoxj::OnReditCut()
{
	this->m_ctlRichInfo.Cut();
}


void CDlgRichInfoxj::OnReditCopy()
{
	this->m_ctlRichInfo.Copy();
}


void CDlgRichInfoxj::OnBtnUpdate()
{
	UpdateData(false);
}


BOOL CDlgRichInfoxj::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
 

	switch (message) {
		case WMU_RICHINFOR_ADD_DATA:
			{
				CString* pInfo = (CString*)wParam;
				if (pInfo) {
					m_sRichInfo += (*pInfo);
				}
				//if (IsWindowVisible()) {
 			//		UpdateData(false);
 			//	}
				return true;
			}
			break;
		case  WMU_RICHINFOR_SET_DATA_TITLE:
			{
 				CString* pInfo = (CString*)wParam;
				if (pInfo) {
					m_sRichInfo = (*pInfo);
				}
				CString* pTitle = (CString*)lParam;
				if (pTitle) {
					if (!pTitle->IsEmpty()) {
						m_wndTitle = (*pTitle);
					}
				}
				//if (IsWindowVisible()) {
				//	UpdateData(false);
				//}
				return true;
			}
			break;
		default:
			;
	}

	return CDialog::OnWndMsg(message, wParam, lParam, pResult);
}
