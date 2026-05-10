#include "stdafx.h"
#include "HardWareInfoxj.h"
#include "DlgAcqChnlManager.h"

CHardWareInfoxj::CHardWareInfoxj()
:m_pDlgAcqChnlManager(NULL)

{
}


CHardWareInfoxj::~CHardWareInfoxj()
{
	if (m_pDlgAcqChnlManager) {
		delete m_pDlgAcqChnlManager;
		m_pDlgAcqChnlManager = NULL;
	}
}


int CHardWareInfoxj::setup(CWnd* pView, CDialog* pDlgParent)
{
	CDlgHdwrChnlGeomManager dlgAcm;// *pDlgAcm;
	//if (!m_pDlgAcqChnlManager) {
	//	pDlgAcm = new CDlgHdwrChnlGeomManager(); ASSERT(pDlgAcm);
	//	m_pDlgAcqChnlManager = pDlgAcm;
	//} else {
	//	pDlgAcm = (CDlgHdwrChnlGeomManager*)m_pDlgAcqChnlManager;
	//	ASSERT(pDlgAcm);
	//}

	dlgAcm.m_listMedSensors.m_pHdwrInfo = this;// pDlgAcm->m_listMedSensors.m_pHdwrInfo = this;// pHardwareChnGeom;
	if (pView) {
		dlgAcm.m_pViewer = pView;// pDlgAcm->m_pViewer = pView;
	}
	if (IDOK == dlgAcm.DoModal()){//pDlgAcm->DoModal()) {
		return true;
	} else {
		return false;
	}
}

int CHardWareInfoxj::showDlgSnsManager(CWnd* pView, CDialog* pDlgParent)
{
	CDlgHdwrChnlGeomManager* pDlgAcm;
	if (!m_pDlgAcqChnlManager) {
		pDlgAcm = new CDlgHdwrChnlGeomManager(); ASSERT(pDlgAcm);
		pDlgAcm->m_listMedSensors.m_pHdwrInfo = this;// pHardwareChnGeom;
		pDlgAcm->Create(IDD_ACQ_CHNL_GEOM_MANAGER);
		m_pDlgAcqChnlManager = pDlgAcm;
	} else {
		pDlgAcm = (CDlgHdwrChnlGeomManager*)m_pDlgAcqChnlManager;
		ASSERT(pDlgAcm);
	}

	pDlgAcm->m_listMedSensors.m_pHdwrInfo = this;// pHardwareChnGeom;
	if (pView) {
		pDlgAcm->m_pViewer = pView;
	}
	pDlgAcm->ShowWindow(SW_SHOWNORMAL);
	pDlgAcm->data2dlg();

	return true;
}

int CHardWareInfoxj::setDigitizer(void* pDigitTrackFace)
{
	CListHdwrChnlGeomxj::m_pDigitTrackFace = pDigitTrackFace;
 
	return true;
}
