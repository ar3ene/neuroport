
#include "stdafx.h"
#include "AcqDriver02Prcs.h"
 
#include "..\CommonUIDll\DlgRichInfoxj.h"



CAcqDriver02Prcs::CAcqDriver02Prcs()
{
}


CAcqDriver02Prcs::~CAcqDriver02Prcs()
{
}


int CAcqDriver02Prcs::addInfoErr(CString sError)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvErr.addResult(sError, true);

	//return 0;
}


int CAcqDriver02Prcs::setInfoErr(CString sError)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	m_reDrvErr.setInfoTitle(sError, _T("Error Message"),true);
	m_reDrvErr.setReColor(RGB(255, 200, 200), RGB(255, 0, 0));
	return true;
}


int CAcqDriver02Prcs::addInfoStatus(CString sInfo)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvStat.addResult(sInfo, true);
}


int CAcqDriver02Prcs::setInfoStatus(CString sInfo)
{

	if (m_nSearchHdwrInbkgrnd) return false;
	 m_reDrvStat.setInfoTitle(sInfo, _T("Sensor Status"),true);
	 m_reDrvStat.setReColor(RGB(200, 255, 200), RGB(0, 255, 0));
	return true;
}


int CAcqDriver02Prcs::addSnsData(CString sData)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvData.addResult(sData, true);
}


int CAcqDriver02Prcs::setSnsData(CString sData)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	 m_reDrvData.setInfoTitle(sData, _T("Online Data"),true);
	 m_reDrvData.setReColor(RGB(200, 200,255), RGB(0, 0, 255));
	return true;
}


int CAcqDriver02Prcs::showError()
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvErr.showRichInfo03();
}


int CAcqDriver02Prcs::showStatus()
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvStat.showRichInfo03();
}


int CAcqDriver02Prcs::showData()
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvData.showRichInfo03();
}


int CAcqDriver02Prcs::postStatus(CString sStatus)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvStat.postMsg2addInfo(WMU_RICHINFOR_ADD_DATA, (WPARAM)&sStatus, NULL);
}

int CAcqDriver02Prcs::postSnsData(CString sData)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvData.postMsg2addInfo(WMU_RICHINFOR_ADD_DATA, (WPARAM)&sData, NULL);
}

int CAcqDriver02Prcs::postError(CString sError)
{
	if (m_nSearchHdwrInbkgrnd) return false;
	return m_reDrvErr.postMsg2addInfo(WMU_RICHINFOR_ADD_DATA,(WPARAM) &sError, NULL);
}


int CAcqDriver02Prcs::setSearchHdwr2Bkgrnd(int bSearchHdwrBkgrnd)
{
	return m_nSearchHdwrInbkgrnd = bSearchHdwrBkgrnd;
}


int CAcqDriver02Prcs::isSearchHdwrBkgrnd()
{
	return m_nSearchHdwrInbkgrnd;
}
