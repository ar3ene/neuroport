// CDlgMeAcq04Link.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq04Link.h"
#include "afxdialogex.h"


// CDlgMeAcq04Link dialog

IMPLEMENT_DYNAMIC(CDlgMeAcq04Link, CDlgMeAcq03Hardware)

CDlgMeAcq04Link::CDlgMeAcq04Link(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq03Hardware(pParent)// IDD_MEACQX, pParent)
{

}

CDlgMeAcq04Link::~CDlgMeAcq04Link()
{
}

void CDlgMeAcq04Link::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq03Hardware::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeAcq04Link, CDlgMeAcq03Hardware)
	ON_COMMAND(ID_CONNECT_SHOWWIFIMANAGER, &CDlgMeAcq04Link::OnConnectShowwifimanager)
	ON_COMMAND(ID_CONNECT_GETWIFIINFO, &CDlgMeAcq04Link::OnConnectGetwifiinfo)

END_MESSAGE_MAP()




void CDlgMeAcq04Link::OnConnectShowwifimanager()
{
	// TODO: Add your command handler code here
}


void CDlgMeAcq04Link::OnConnectGetwifiinfo()
{
	if (!m_staticAcqView.m_pWifiUti) {
		m_staticAcqView.m_pWifiUti = new CWifiUtility();
		if (!m_staticAcqView.m_pWifiUti) return;
	}
	m_staticAcqView.m_pWifiUti->checkWifi2();

}
