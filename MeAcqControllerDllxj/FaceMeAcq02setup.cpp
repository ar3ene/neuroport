#include "stdafx.h"
#include "FaceMeAcq02setup.h"


CFaceMeAcq02setup::CFaceMeAcq02setup()
{
}


CFaceMeAcq02setup::~CFaceMeAcq02setup()
{
}


int CFaceMeAcq02setup::setupChnl(CWnd* pView, CDialog* pDlgParent)
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				m_pVirtMeSystem->setupAcg(pView, pDlgParent);
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				m_pBciOpenCom->setupAcg(pView, pDlgParent);
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				m_pBciOpenWifi->setupAcg(pView, pDlgParent);
			}
			break;	
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				m_pQuSpinDriver->setupAcg(pView, pDlgParent);
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				m_pNIcDaqDriver->setupAcg(pView, pDlgParent);
			}
			break; 
		default:
			break;
	}
	return true;

}
