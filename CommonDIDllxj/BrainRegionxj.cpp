#include "stdafx.h"
#include "BrainRegionxj.h"
#include "DlgSetupBrainPointLabel.h"

CBrainRegionxj::CBrainRegionxj()
{
	m_pDlgBrainPointLabel = NULL;
}


CBrainRegionxj::~CBrainRegionxj()
{
	if (m_pDlgBrainPointLabel) {
		delete m_pDlgBrainPointLabel;
		m_pDlgBrainPointLabel = NULL;
	}

}


int CBrainRegionxj::showDlgBrainAreaPointManager(CWnd* pView, double* pMsiX, double* pMsiY, double* pMsiZ)
{
	m_dMsiSlt[0] = pMsiX;
	m_dMsiSlt[1] = pMsiY;
	m_dMsiSlt[2] = pMsiZ;


	CDlgSetupBrainPointLabel *pDlgManag = NULL;
	if (NULL == this->m_pDlgBrainPointLabel) {
		pDlgManag = new CDlgSetupBrainPointLabel();
		pDlgManag->Create(IDD_SETUP_BRAIN_REGION_AREA_POINT_LABEL);
		this->m_pDlgBrainPointLabel = pDlgManag;
	} else {
		pDlgManag = (CDlgSetupBrainPointLabel *)this->m_pDlgBrainPointLabel;
	}
	ASSERT(pDlgManag);
	pDlgManag->m_pBrainRegion09File = this;
	pDlgManag->m_listBal.m_pBrainRegionFile = this;
	pDlgManag->m_listBal.m_pView = pView;
	 
	//show manager;
 	pDlgManag->ShowWindow(SW_SHOWNORMAL);
	pDlgManag->data2dlg();

  
	pDlgManag->SetForegroundWindow();//SetFocus();

	return true;
}
