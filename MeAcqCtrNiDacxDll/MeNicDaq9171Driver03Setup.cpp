#include "stdafx.h"
#include "MeNicDaq9171Driver03Setup.h"


CMeNicDaq9171Driver03Setup::CMeNicDaq9171Driver03Setup()
{
}


CMeNicDaq9171Driver03Setup::~CMeNicDaq9171Driver03Setup()
{
}


int CMeNicDaq9171Driver03Setup::setupSampRate(CComboBox& com)
{
	com.ResetContent();
	switch (m_nDeviceType) {
		case  HDWR_NI9205cDAQ9171_SINGL2COM32MEG:
		case HDWR_NI9205cDAQ9171_SINGL2COM32EEG:

			{

				CString s;
				for (int i = 0; i < NI_C32UNIPOL_SR_NUM; i++) {
					s.Format(_T("%d"), NI9205CDOG9171C32SR[i]);
					com.AddString(s);
				}


				if (m_nSampRateID < 0) m_nSampRateID = 0;
				if (m_nSampRateID >= NI_C32UNIPOL_SR_NUM) m_nSampRateID = NI_C32UNIPOL_SR_NUM - 1;
				com.SetCurSel(m_nSampRateID);
				m_dSampleRate = NI9205CDOG9171C32SR[m_nSampRateID];
				m_dTimeOut = 1.0 / m_dSampleRate;

			}
			break;
		case  HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG:
		case HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG:
			{
				CString s;
				for (int i = 0; i < NI_C16UNIPOL_SR_NUM; i++) {
					s.Format(_T("%d"), NI9205CDOG9171C16SR[i]);
					com.AddString(s);
				}
				if (m_nSampRateID < 0) m_nSampRateID = 0;
				if (m_nSampRateID >= NI_C16UNIPOL_SR_NUM) m_nSampRateID = NI_C16UNIPOL_SR_NUM - 1;
				com.SetCurSel(m_nSampRateID);
				m_dSampleRate = NI9205CDOG9171C16SR[m_nSampRateID];
				m_dTimeOut = 1.0 / m_dSampleRate;

			}
			break;
		default:
			ASSERT(false);
	}

	return true;
}


double CMeNicDaq9171Driver03Setup::getSampRate(CComboBox& com)
{
	if( (NI9205DAQACQ_STAGE_MONITORING == m_nAcqStage) ||
	   (NI9205DAQACQ_STAGE_RECORDING == m_nAcqStage)){
		AfxMessageBox(_T("Monitoring/Recording in progress..., No change!"));
		return false;
	}
 	switch (m_nDeviceType) {
		case  HDWR_NI9205cDAQ9171_SINGL2COM32MEG:
		case HDWR_NI9205cDAQ9171_SINGL2COM32EEG:
			{
				int nSrId = com.GetCurSel();
				if ((nSrId >= 0) && (nSrId < NI_C32UNIPOL_SR_NUM)) {
 					m_nSampRateID = nSrId;
					m_dSampleRate = NI9205CDOG9171C32SR[m_nSampRateID];
					m_dTimeOut = 1.0 / m_dSampleRate;
				}

			}
			break;
		case  HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG:
		case HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG:
			{
				int nSrId = com.GetCurSel();
				if ((nSrId >= 0) && (nSrId < NI_C16UNIPOL_SR_NUM)) {
					m_nSampRateID = nSrId;
					m_dSampleRate = NI9205CDOG9171C16SR[m_nSampRateID];
					m_dTimeOut = 1.0 / m_dSampleRate;
				}
			}
			break;
		default:
			ASSERT(false);
	}


	return m_dSampleRate;
}


int CMeNicDaq9171Driver03Setup::updateDeviceLIst(CComboBox& cmbDeviceList)
{
	cmbDeviceList.ResetContent();
	int n = m_sFoundDeviceList.GetSize();
	if (n > 0) {
		for (int i = 0; i < n; i++) {
			cmbDeviceList.AddString(m_sFoundDeviceList[i]);
		}
		cmbDeviceList.SetCurSel(0);
		return true;
	} else {
		cmbDeviceList.AddString(_T("No device?!"));
		cmbDeviceList.SetCurSel(0);
 	}

	return 0;
}


int CMeNicDaq9171Driver03Setup::updatePin2ChnlList(CComboBox& cmbPin2ChnlList)
{
	cmbPin2ChnlList.ResetContent();
	int n = m_sFoundDaqPin2Chnl.GetSize();
	if (n > 0) {
		for (int i = 0; i < n; i++) {
			cmbPin2ChnlList.AddString(m_sFoundDaqPin2Chnl[i]);
		}
		cmbPin2ChnlList.SetCurSel(0);
		return true;
	} else {
		cmbPin2ChnlList.AddString(_T("No pin to channel?!"));
		cmbPin2ChnlList.SetCurSel(0);
	}

	return 0;
}
