#include "stdafx.h"
#include "MeNicDaq9171Driver02FindHdwr.h"
#include "NI\NIDAQmx.h"
 
CMeNicDaq9171Driver02FindHdwr::CMeNicDaq9171Driver02FindHdwr()
{
}


CMeNicDaq9171Driver02FindHdwr::~CMeNicDaq9171Driver02FindHdwr()
{
}


int CMeNicDaq9171Driver02FindHdwr::creatTask4PinChnlTimeClock(int nDeviceType)
{
	if (-1 == nDeviceType) {
		nDeviceType = m_nDeviceType;
	}
	int nRes = 0;
	switch (nDeviceType) {
		case HDWR_NI9205cDAQ9171_SINGL2COM32MEG:
		case HDWR_NI9205cDAQ9171_SINGL2COM32EEG:
			{
				//if ((m_pTaskhdl) &&
				//	(0 == m_sTaskNameMe.Compare(taskName[TASK_NIAI_1PIN_CHNL1])) &&
				//	(32 == m_nTotalChl4CardPin)) {
				//	TRACE("Has already set?!\n");
				//	return true;
				//} else {
				//	stopCheckCleanTask();

				//}
				stopCheckCleanTask();
				//nRes = DAQmxCreateTask("NiAiSingle2Com32", &m_pTaskhdl);
				nRes = DAQmxCreateTask("", &m_pTaskhdl);//taskName[TASK_NIAI_1PIN_CHNL1] cause name conflict;
				if (!daqMxErrChk(nRes)) {
					return false;
				}
				//nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:ai31", "", DAQmx_Val_RSE, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
				nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:31", "", DAQmx_Val_RSE, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
				if (!daqMxErrChk(nRes)) return false;

				char taskName[1024] = { '\0' };
				DAQmxGetTaskName(m_pTaskhdl, taskName, 1024);
				m_sTaskNameNi = CString(taskName);
				m_sTaskNameMe = taskName[TASK_NIAI_1PIN_CHNL1];
				m_nTotalChl4CardPin = 32;
			}
			break;
		case HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG:
		case HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG:
			{
				//if ((m_pTaskhdl) &&
				//	(0 == m_sTaskNameMe.Compare(taskName[TASK_NIAI_2PIN_CHNL1])) &&
				//	(16 == m_nTotalChl4CardPin)) {
				//	TRACE("Has already set?!\n");
				//	return true;
				//} else {
				//	stopCheckCleanTask();
				//}
				stopCheckCleanTask();
				//nRes = DAQmxCreateTask("NiAiPair4Diff16", &m_pTaskhdl);
				nRes = DAQmxCreateTask("", &m_pTaskhdl); //taskName[TASK_NIAI_2PIN_CHNL1]
				if (!daqMxErrChk(nRes)) return false;

				nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:7", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
				if (!daqMxErrChk(nRes)) return false;
				nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai16:23", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
				if (!daqMxErrChk(nRes)) return false;

				char taskName[1024] = { '\0' };
				DAQmxGetTaskName(m_pTaskhdl, taskName, 1024);
				m_sTaskNameNi = CString(taskName);
				m_sTaskNameMe = taskName[TASK_NIAI_2PIN_CHNL1];
				m_nTotalChl4CardPin = 16;
				//nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:ai7", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
				//if (!daqMxErrChk(nRes)) return false;
				//nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai16:ai23", "", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
				//if (!daqMxErrChk(nRes)) return false;

			}
			break;
		default:
			m_nTotalChl4CardPin = 0;
			ASSERT(false);
			return false;
	}

	//To configure the timing parameters
	configTimeClock();

	return true;
	//if (m_nSamplePerChnl < 1) m_nSamplePerChnl = 1;
	//nRes = DAQmxCfgSampClkTiming(m_pTaskhdl, "", m_dSampleRate, DAQmx_Val_Rising, DAQmx_Val_ContSamps, m_nSamplePerChnl);	//DAQmx_Val_FiniteSamps
	//daqMxErrChk(nRes);


}


int CMeNicDaq9171Driver02FindHdwr::detectDevice()
{
	//reset;
	m_sFoundDeviceList.RemoveAll();
	m_sFoundDvcTypList.RemoveAll();
	m_bFindNiDac9171 = false;
	m_bFindNiLinkDsub9205 = false;

	int32 size = DAQmxGetSystemInfoAttribute(DAQmx_Sys_DevNames, NULL, 0);   // Get the buffer size
	char** ppDvcList = NULL;
	int n = 0;
	if (size > 0) {
		char *buffer = new char[size];
		if (buffer) { // Get the list of devices
			int nR = DAQmxGetSystemInfoAttribute(DAQmx_Sys_DevNames, buffer, size);
			daqMxErrChk(nR);
			// pass to the following instruction to get the list of devices in the system.
			//After this is done, with DAQmxGetDeviceAttribute you can retrieve all desired attributes of a device : 
			//here for example how to retrieve device type :
			n = stringSplitx(buffer, ",", &ppDvcList);
			for (int i = 0; i < n; i++) {
				char msg[1024] = { '\0' };
				nR = DAQmxGetDeviceAttribute(ppDvcList[i], DAQmx_Dev_ProductType, msg, 1024);
				if (0 == nR) {
					CString device(msg);
					m_sFoundDeviceList.Add(device);

					if (0 == device.Compare(HDWRACQ_NI_CDAQ9171)) {
						m_bFindNiDac9171 = true;
					}
					if (0 == device.Compare(HDWRLINK_NI_DSUB9205)) {
						m_bFindNiLinkDsub9205 = true;
					}
					TRACE(_T("Found device %s \n"), device);
				} else {
					daqMxErrChk(nR);
				}
			}
		}
	}

	//To get the names of all devices in the system in case the previous call failed;
	if (m_sFoundDeviceList.GetSize() <= 0) {
		char device[1024] = { '\0' };
		int nRes = DAQmxGetSysDevNames(device, 1024);	//cDAQ1, cDAQ1Mod1, SimDev1
		if (0 != nRes) daqMxErrChk(nRes); //TRACE("device name:%s \n", device);
		ppDvcList = NULL;
		n = stringSplitx(device, ",", &ppDvcList);
		for (int i = 0; i < n; i++) {
			char msg[1024] = { '\0' };
			int nR = DAQmxGetDeviceAttribute(ppDvcList[i], DAQmx_Dev_ProductType, msg, 1024);
			if (0 == nR) {
				CString device(msg);
				m_sFoundDeviceList.Add(device);

				if (0 == device.Compare(HDWRACQ_NI_CDAQ9171)) {
					m_bFindNiDac9171 = true;
				}
				if (0 == device.Compare(HDWRLINK_NI_DSUB9205)) {
					m_bFindNiLinkDsub9205 = true;
				}
				TRACE("Found device %s \n", device);
			} else {
				daqMxErrChk(nR);
			}
		}
 	}
	//still cann't find device?
	if (m_sFoundDeviceList.GetSize() <= 0) {
		/* get number of characters */
		int32 stringLength = DAQmxGetSysDevNames(NULL, 0);

		if (stringLength < 0) {
			TRACE("DAQmxGetSysDevNames 0 \n");
			AfxMessageBox(_T("Please check if NI Card is connected!"));
 		} else {
			char *deviceNames = (char *)calloc(stringLength, sizeof(char));
			if (!deviceNames) {
				/* handle allocation failure */
				TRACE("Is memory enough? \n");
				return false;
			}

			int32 nRes = DAQmxGetSysDevNames(deviceNames, stringLength);
			if (0 == nRes) {
				ppDvcList = NULL;
				int n = stringSplitx(deviceNames, ",", &ppDvcList);
				for (int i = 0; i < n; i++) {
					char msg[1024] = { '\0' };
					int nR = DAQmxGetDeviceAttribute(ppDvcList[i], DAQmx_Dev_ProductType, msg, 1024);
					if (0 == nR) {
						CString device(msg);
						m_sFoundDeviceList.Add(device);

						if (0 == device.Compare(HDWRACQ_NI_CDAQ9171)) {
							m_bFindNiDac9171 = true;
						}
						if (0 == device.Compare(HDWRLINK_NI_DSUB9205)) {
							m_bFindNiLinkDsub9205 = true;
						}
						TRACE("Found device %s \n", device);
					} else {
						daqMxErrChk(nR);
					}
				}
			} else { //error or warning
 				daqMxErrChk(nRes); //TRACE("device name:%s \n", device);
				AfxMessageBox(_T("Please check if NI Card is connected correctly!"));
 			}
 
		free(deviceNames);
			
		}
	}

	//did everything, try here to find more;
	if (ppDvcList) {
		for (int i = 0; i < n; i++) {
			uInt32 ProductNum = 0;
			int32 ProductCat = 0;
			uInt32 nSerialNum = 0;
 			char productType[1024] = { '\0' };

			int nRes = DAQmxGetDevProductNum(ppDvcList[i], &ProductNum);
			if(0 != nRes) daqMxErrChk(nRes);
			nRes = DAQmxGetDevProductCategory(ppDvcList[i], &ProductCat);
			if(0 != nRes) daqMxErrChk(nRes);
			nRes = DAQmxGetDevSerialNum(ppDvcList[i], &nSerialNum);
			if(0 != nRes) daqMxErrChk(nRes);

			nRes = DAQmxGetDevProductType(ppDvcList[i], productType, 1024);
  			if(0 != nRes) daqMxErrChk(nRes);

			CString pType(productType);
			m_sFoundDvcTypList.Add(pType);
			if (0 == pType.Compare(HDWRACQ_NI_CDAQ9171)) {
				m_bFindNiDac9171 = true;
			}
			if (0 == pType.Compare(HDWRLINK_NI_DSUB9205)) {
				m_bFindNiLinkDsub9205 = true;
			}
			TRACE(_T("device num:%d cat: %d serial:%d type:%s \n"), ProductNum, ProductCat, nSerialNum, pType);
		}

	}
		//clean up;
	if (ppDvcList) {
 	//	for (int i = 0; i < n; i++) {
		//	if (ppDvcList[i]) free(ppDvcList[i]);
		//}
		free(ppDvcList);
	}


	//check if we found this;
	if ((m_sFoundDeviceList.GetSize() >= 2) &&
		(m_bFindNiDac9171) && (m_bFindNiLinkDsub9205)) {
		return true;
	} else {
		if (IDYES == AfxMessageBox(_T("Could not find NI cDAC9171 and DSUB9205! Continue?"), MB_YESNO)) {
			return true;
		}
	}
	return false;
}


int CMeNicDaq9171Driver02FindHdwr::checkDaqLinkChnl()
{
	m_sFoundDaqPin2Chnl.RemoveAll();

 	//*** Set/Get functions for DAQmx_Task_NumChans ***
	uInt32 nChnl = 0;
	int32 nRes = DAQmxGetTaskNumChans(m_pTaskhdl, &nChnl);
	daqMxErrChk(nRes);

	if (nChnl > 0) {

		//*** Set/Get functions for DAQmx_Task_Devices ***
		uInt32 nSz = DAQmxGetTaskChannels(m_pTaskhdl, NULL, 0);

		int nBuf = nChnl * 256;
		if (nBuf <= nSz) nBuf = nSz + 1;
		char* pChnlName = new char[nBuf];
		if (!pChnlName) return false;
		nRes = DAQmxGetTaskChannels(m_pTaskhdl, pChnlName, nBuf);
		daqMxErrChk(nRes);

		char** ppDvcList = NULL;
		int n = stringSplitx(pChnlName, ",", &ppDvcList);
		for (int i = 0; i < n; i++) {
			CString pin2chnl(ppDvcList[i]);
			m_sFoundDaqPin2Chnl.Add(pin2chnl);
		}

		//cleanup 
		delete[] pChnlName;
		free(ppDvcList);

	}
 
	return nChnl;
}


CStringA CMeNicDaq9171Driver02FindHdwr::getTaskName()
{	
	if (!m_pTaskhdl) return "";

	char taskName[1024] = { '\0' };
	DAQmxGetTaskName(m_pTaskhdl, taskName, 1024);
	 CStringA sTaskName(taskName); 

	return sTaskName;
}


int CMeNicDaq9171Driver02FindHdwr::configTimeClock()
{
	//To configure the timing parameters
	if (!m_pTaskhdl) return false;
	if (m_nSamplePerChnl < 1) m_nSamplePerChnl = 1;
	int nRes = DAQmxCfgSampClkTiming(m_pTaskhdl, "", m_dSampleRate, DAQmx_Val_Rising, DAQmx_Val_ContSamps, m_nSamplePerChnl);	//DAQmx_Val_FiniteSamps
	
	if (nRes < 0) {
		daqMxErrChk(nRes);
		return false;
	}

	return true;
	/*
	Purpose
	Sets the source of the Sample Clock, the rate of the Sample Clock, and the number of samples to acquire or generate.

	Parameters
	Input
	Name	Type	Description
	taskHandle	TaskHandle	The task used in this function.
	source	const char []	The source terminal of the Sample Clock. To use the internal clock of the device, use NULL or use OnboardClock.
	rate	float64	The sampling rate in samples per second per channel. If you use an external source for the Sample Clock, set this value to the maximum expected rate of that clock.
	activeEdge	int32	Specifies on which edge of the clock to acquire or generate samples.
						Value		Description
						DAQmx_Val_Rising		Acquire or generate samples on the rising edges of the Sample Clock.
						DAQmx_Val_Falling		Acquire or generate samples on the falling edges of the Sample Clock.

	sampleMode	int32	Specifies whether the task acquires or generates samples continuously or if it acquires or generates a finite number of samples.
	Value		Description
	DAQmx_Val_FiniteSamps		Acquire or generate a finite number of samples.
	DAQmx_Val_ContSamps		Acquire or generate samples until you stop the task.
	DAQmx_Val_HWTimedSinglePoint		Acquire or generate samples continuously using hardware timing without a buffer. Hardware timed single point sample mode is supported only for the sample clock and change detection timing types.
	sampsPerChanToAcquire	uInt64	The number of samples to acquire or generate for each channel in the task if sampleMode is DAQmx_Val_FiniteSamps. If sampleMode is DAQmx_Val_ContSamps, NI-DAQmx uses this value to determine the buffer size.
	Return Value
	Name	Type	Description
	status	int32	The error code returned by the function in the event of an error or warning. A value of 0 indicates success. A positive value indicates a warning. A negative value indicates an error.
	
	
	*/
}


int CMeNicDaq9171Driver02FindHdwr::configTrig()
{
	//To configure the timing parameters
	if (!m_pTaskhdl) return false;

	int nRes = DAQmxCfgDigEdgeStartTrig(m_pTaskhdl, "PFI0", DAQmx_Val_Rising);	//DAQmx_Val_FiniteSamps

	if (nRes < 0) {
		daqMxErrChk(nRes);
		return false;
	}

	return true;
	/*
	PFI 0 is a 3.3 V LVTTL, bidirectional, general-purpose digital I/O signal. The most common use of PFI 0 is as a trigger input or a marker/event output. However, because the PFI 0 I/O buffer is connected directly to the FPGA, you can program the PFI 0 functionality for custom applications using LabVIEW FPGA.

DAQmxCfgDigEdgeStartTrig
int32 DAQmxCfgDigEdgeStartTrig (TaskHandle taskHandle, const char triggerSource[], int32 triggerEdge);

Purpose
Configures the task to start acquiring or generating samples on a rising or falling edge of a digital signal.

Parameters
Input
Name	Type	Description
taskHandle	TaskHandle	The task used in this function.
triggerSource	const char []	The name of a terminal where there is a digital signal to use as the source of the trigger.
triggerEdge	int32	Specifies on which edge of a digital signal to start acquiring or generating samples.
				Value		Description
				DAQmx_Val_Rising		Rising edge(s).
				DAQmx_Val_Falling		Falling edge(s).
	
	*/
}
