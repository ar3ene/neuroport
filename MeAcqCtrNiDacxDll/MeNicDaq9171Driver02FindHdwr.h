#pragma once
#include "MeNicDaq9171Driver.h"
class   AFX_EXT_CLASS CMeNicDaq9171Driver02FindHdwr : public CMeNicDaq9171Driver
{
public:
	CMeNicDaq9171Driver02FindHdwr();
	~CMeNicDaq9171Driver02FindHdwr();
private:

public:
 	int detectDevice();
	int creatTask4PinChnlTimeClock(int nDeviceType);
	int checkDaqLinkChnl();
	CStringA getTaskName();
	int configTimeClock();
	int configTrig();
};

// task name problem;
//int CMeNicDaq9171Driver02FindHdwr::creatTask4PinChnlTimeClock(int nDeviceType)
//{
//	int nRes = 0;
//	switch (nDeviceType) {
//		case  HDWR_NI9205cDAQ9171_SINGL2COM32MEG:
//		case HDWR_NI9205cDAQ9171_SINGL2COM32EEG:
//			{
//				if ((m_pTaskhdl) &&
//					(0 == m_sTaskName.Compare(taskName[TASK_NIAI_1PIN_CHNL1])) &&
//					(32 == m_nTotalChl4CardPin)) {
//					TRACE("Has already set?!\n");
//					return true;
//				} else {
//					stopCheckCleanTask();
//					int nR = DAQmxResetDevice(taskName[TASK_NIAI_1PIN_CHNL1]);
//					daqMxErrChk(nRes);
//				}
//				//nRes = DAQmxCreateTask("NiAiSingle2Com32", &m_pTaskhdl);
//				nRes = DAQmxCreateTask(taskName[TASK_NIAI_1PIN_CHNL1], &m_pTaskhdl);
//				if (!daqMxErrChk(nRes)) {
//					return false;
//				}
//				//nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:ai31", "", DAQmx_Val_RSE, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
//				nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:31", "", DAQmx_Val_RSE, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
//				if (!daqMxErrChk(nRes)) return false;
//
//				char taskName[1024] = { '\0' };
//				DAQmxGetTaskName(m_pTaskhdl, taskName, 1024);
//				m_sTaskName = CString(taskName);// taskName[TASK_NIAI_1PIN_CHNL1];
//				m_nTotalChl4CardPin = 32;
//			}
//			break;
//		case  HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG:
//		case HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG:
//			{
//				if ((m_pTaskhdl) &&
//					(0 == m_sTaskName.Compare(taskName[TASK_NIAI_2PIN_CHNL1])) &&
//					(16 == m_nTotalChl4CardPin)) {
//					TRACE("Has already set?!\n");
//					return true;
//				} else {
//					stopCheckCleanTask();
//				}
//				//nRes = DAQmxCreateTask("NiAiPair4Diff16", &m_pTaskhdl);
//				nRes = DAQmxCreateTask(taskName[TASK_NIAI_2PIN_CHNL1], &m_pTaskhdl);
//				if (!daqMxErrChk(nRes)) return false;
//
//				nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:7", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
//				if (!daqMxErrChk(nRes)) return false;
//				nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai16:23", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
//				if (!daqMxErrChk(nRes)) return false;
//
//				char taskName[1024] = { '\0' };
//				DAQmxGetTaskName(m_pTaskhdl, taskName, 1024);
//				m_sTaskName = CString(taskName);// m_sTaskName = taskName[TASK_NIAI_2PIN_CHNL1];
//				m_nTotalChl4CardPin = 16;
//				//nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:ai7", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
//				//if (!daqMxErrChk(nRes)) return false;
//				//nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai16:ai23", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
//				//if (!daqMxErrChk(nRes)) return false;
//
//			}
//			break;
//		default:
//			m_nTotalChl4CardPin = 0;
//			ASSERT(false);
//			return false;
//	}
//
//	//To configure the timing parameters
//	if (m_nSamplePerChnl < 1) m_nSamplePerChnl = 1;
//	nRes = DAQmxCfgSampClkTiming(m_pTaskhdl, "", m_dSampleRate, DAQmx_Val_Rising, DAQmx_Val_ContSamps, m_nSamplePerChnl);	//DAQmx_Val_FiniteSamps
//	daqMxErrChk(nRes);
//
//	return true;
//}

//
//	int findDevice();
//
//int CMeNicDaq9171Driver02FindHdwr::findDevice()
//{
//	/* NOTE: for sake of brevity, error handling has been elided in this example */
//	int32 status = 0, stringLength = 0;
//
//	/* get number of characters */
//	stringLength = DAQmxGetSysDevNames(NULL, 0);
//
//	if (stringLength <= 0) {
//		TRACE("DAQmxGetSysDevNames 0 \n");
//		AfxMessageBox(_T("Please check if NI Card is connected!"));
//		return false;
//		/* handle error */
//	} else {
//		char *deviceNames = (char *)calloc(stringLength, sizeof(char));
//		if (!deviceNames) { /* handle allocation failure */ }
//
//		status = DAQmxGetSysDevNames(deviceNames, stringLength);
//		if (status < 0) {
//			daqMxErrChk(status);
//			free(deviceNames);
//			return false;
//		} else {
//			TRACE("NI Devices: %s\n", deviceNames);
//			CStringA m_deviceName = CStringA(deviceNames);
//			free(deviceNames);
//			return true;
//		}
//	}
//	return false;
//}
//
//int findDeviceNamex();
//
//
//int CMeNicDaq9171Driver02FindHdwr::findDeviceNamex()
//{
//
//	/* get number of characters */
//	int32 stringLength = DAQmxGetSysDevNames(NULL, 0);
//
//	if (stringLength < 0) {
//		/* handle error */
//		TRACE("DAQmxGetSysDevNames error \n");
//	} else {
//		char *deviceNames = (char *)calloc(stringLength, sizeof(char));
//		if (!deviceNames) {
//			/* handle allocation failure */
//			TRACE("Is memory enough? \n");
//			return false;
//		}
//
//		int32 nRes = DAQmxGetSysDevNames(deviceNames, stringLength);
//		if (0 != nRes) daqMxErrChk(nRes); //TRACE("device name:%s \n", device);
//		char** ppDvcList = NULL;
//		int n = stringSplitx(deviceNames, ",", &ppDvcList);
//		for (int i = 0; i < n; i++) {
//			char msg[1024] = { '\0' };
//			int nR = DAQmxGetDeviceAttribute(ppDvcList[i], DAQmx_Dev_ProductType, msg, 1024);
//			if (0 == nR) {
//				CString device(msg);
//				m_sFoundDeviceList.Add(device);
//
//				if (0 == device.Compare(HDWRACQ_NI_CDAQ9171)) {
//					m_bFindNiDac9171 = true;
//				}
//				if (0 == device.Compare(HDWRLINK_NI_DSUB9205)) {
//					m_bFindNiLinkDsub9205 = true;
//				}
//				TRACE("Found device %s \n", device);
//			} else {
//				daqMxErrChk(nR);
//			}
//		}
//		free(deviceNames);
//
//	}
//
//	return true;
//	/*
//	cDAQ3, cDAQ3Mod1, cDAQ3Mod4, cDAQ3Mod6
//	*/
//
//	//if (nRes < 0) {
//	//	/* handle failure */ 
//	//	daqMxErrChk(nRes);
//	//}
//	//	TRACE("Devices: %s\n", deviceNames);
//	//m_deviceName = CStringA(deviceNames);
//}
//
