#include "stdafx.h"
#include "MeNicDaq9171Driver.h"
#include "NI\NIDAQmx.h"
#define DAQmxErrChk(functionCall) if( DAQmxFailed(error=(functionCall)) ) goto Error; else

//#include <NIDAQmx.h>
//#pragma comment(linker, "/DEFAULTLIB:NIDAQmx.lib")


CMeNicDaq9171Driver::CMeNicDaq9171Driver()
	: m_pDlgParent(NULL)
	, m_nSampRateID(7)
	, m_dSampleRate(250)
	, m_dTimeOut(0.004)	 //= 1/250.0;
	, m_dAmpExpectMin(-10)
	, m_dAmpExpectMax(10)
	, m_bStopReadData(0)
	//, m_nLinkPinMode(NIAI_SING2COM32BIPOL)
	, m_nSamplePerChnl(1)
	, m_pDeviceNi(NULL)
	, m_nAcqStage(0)
	, m_nReadStreamMode(0)
	, m_nDeviceType(HDWR_NI9205cDAQ9171_SINGL2COM32EEG)
	, m_nWorkMode(0)
	, m_bStopReadStatus(0)
	, m_bFindNiDac9171(0)
	, m_bFindNiLinkDsub9205(0)
{
	m_pTaskhdl = NULL;
	m_sTaskNameMe = taskName[TASK_NIAI_NOT_SET];
	m_nTotalChl4CardPin = 0;

	m_pWiThreadReadSnsStat = NULL;
	m_pWnThOpenBciMonit = NULL;
	m_pWnThOpenBciRecord = NULL;

	m_pMegData = NULL;
	m_pMDTrial = NULL;
	m_pStimTrigxj = NULL;

}


CMeNicDaq9171Driver::~CMeNicDaq9171Driver()
{
	cleanDevice();
}


int CMeNicDaq9171Driver::cleanDevice()
{
	if (m_pDeviceNi) {
		delete m_pDeviceNi;
		m_pDeviceNi = NULL;
	}

	return true;
}


int CMeNicDaq9171Driver::splitString(const CString& xstrInput, const CString& xstrDelimiter, CStringArray& xarrArrayStr)
{

	// Will return by reference an array of CStrings that are sub strings of 
	// xstrInput. The return of the function is the number of substrings 
	// found. 
	int nPos = 0;
	int nNewPos = -1;
	int nDelimLen = xstrDelimiter.GetLength();
	int nInputLen = xstrInput.GetLength();
	CString str;
	CArray<int, int> arrPositionList;
	xarrArrayStr.RemoveAll();
	nNewPos = xstrInput.Find(xstrDelimiter);
	if (nNewPos >= 0) {
		while (nNewPos > nPos) {
			arrPositionList.Add(nNewPos);
			nPos = nNewPos;
			nNewPos = xstrInput.Find(xstrDelimiter, nPos + nDelimLen);
		}
		int nPosListLen = arrPositionList.GetSize();
		for (int n = 0; n <= nPosListLen; n++) {
			if (n == 0) {
				str = xstrInput.Mid(n, arrPositionList[n]);
			} else {
				int nOffset = arrPositionList[n - 1] + nDelimLen;
				if (nOffset < nInputLen) {
					if (n == nPosListLen) {
						str = xstrInput.Mid(nOffset);
					} else if (n > 0) {
						str = xstrInput.Mid(arrPositionList[n - 1] + nDelimLen,
											arrPositionList[n] - arrPositionList[n - 1] - nDelimLen);
					}
				}
			}
			xarrArrayStr.Add(str);
		}
	}
	return xarrArrayStr.GetSize();;
}


int CMeNicDaq9171Driver::stringSplitx(char *str, const char *delim, char ***array) // int *length)
{

	ASSERT(array);
	int i = 0;
	char *token;
	char **res = (char **)malloc(0 * sizeof(char *));

	/* get the first token */
	token = strtok(str, delim);
	while (token != NULL) {
		res = (char **)realloc(res, (i + 1) * sizeof(char *));
		res[i] = token;
		i++;
		token = strtok(NULL, delim);
	}
	*array = res;
	//	*length = i;
	return i;
}


int CMeNicDaq9171Driver::daqMxErrChk(int nError)
{
	int nRes = true;
	char errBuff[4096] = { '\0' };
 	if (DAQmxFailed(nError)) {
		//stopCheckCleanTask();
		DAQmxGetExtendedErrorInfo(errBuff, 2048);
		TRACE("DAQmx Error: %s \n", errBuff);
		nRes= false;
	}
	if (0 != nError) {
		char error[1024] = { '\0' };
		DAQmxGetErrorString(nError, error, 1024);
		TRACE("DAQmx error2:%s \n", error);
		nRes= false;
	} else {
		//A value of 0 indicates success.
		//A positive value indicates a warning.
		//A negative value indicates an error.
		//TRACE("DAQmx error is 0 \n");
 	}

	return nRes;
}


int CMeNicDaq9171Driver::stopCheckCleanTask()
{

	if (NULL == m_pTaskhdl) {
		//if (IDNO == AfxMessageBox(_T("Task is NULL! Continue to clean up?"), MB_YESNO)) {
		//	return false;
		//}
		return false;
	}

	/*********************************************/
	// DAQmx Stop Code
	/*********************************************/
	int32 nR = DAQmxStopTask(m_pTaskhdl);
	daqMxErrChk(nR);



	//check if there is ongoing work;
	bool32  isTaskDone = false;
	nR = DAQmxIsTaskDone(m_pTaskhdl, &isTaskDone);
	if (0 != nR)daqMxErrChk(nR);
	if (!isTaskDone) {
		BOOL bWait = true;
		do {
			Sleep(1000);
			nR = DAQmxIsTaskDone(m_pTaskhdl, &isTaskDone);
			if (0 != nR)daqMxErrChk(nR);
			if (!isTaskDone) {
				if (IDNO == AfxMessageBox(_T("Wait for task to complete...?"), MB_YESNO)) {
					bWait = false;
				}
			}
		} while ((!isTaskDone) && (bWait));
	}



	/*********************************************/
	// DAQmx clearn Code
	/*********************************************/
	nR = DAQmxClearTask(&m_pTaskhdl);
	daqMxErrChk(nR);

	//kee the last for load the last task
	m_sTaskNameNiLast = m_sTaskNameNi;

	//clean up;
	m_pTaskhdl = NULL;
	m_sTaskNameMe = taskName[TASK_NIAI_NOT_SET];
	m_sTaskNameNi.Empty();
	m_nTotalChl4CardPin = 0;

	return true;
}


int CMeNicDaq9171Driver::read01()
{

	//1. Create task : 
	int nRes = DAQmxCreateTask("Meg", &m_pTaskhdl);

	////	2. Channel create a:
	//DAQmxCreateDIChan();
	//DAQmxCreateDOChan(digital input(s) / output(s));

	//nRes = DAQmxCreateAIVoltageChan(m_pTaskhdl, "cDAQ1Mod1/ai0:32", "", );
	//DAQmxCreateAOVoltageChan(analog input(s) / output(s));

	////	3. Set timing if you need hardware timimg : 
	//DAQmxCfgSamplClkTiming();
	//DAQmxSetAIConvRate();
	////	4. Start task : 
	//DAQmxStartTask();
	//	
	////5. Read or write data from / to channel :
	//	//a)read data from digital port : 
	//DAQmxReadDigitalU8(8 - bit port);
	//DAQmxReadDigitalU32(32 - bit port);

	//	//c)read data from analog input(s) : 
	//DAQmxReadAnalogF64,

	//	//6. Do job  End of program - stop and clear task : 
	//	DAQmxStopTask();
	//DAQmxClearTask();

	return 0;
}


int CMeNicDaq9171Driver::write01()
{
	//1. Create task : 
	DAQmxCreateTask("Meg", &m_pTaskhdl);

	////	2. Channel create a:
	//DAQmxCreateDIChan();
	//DAQmxCreateDOChan(digital input(s) / output(s));

	//DAQmxCreateAIVoltageChan();
	//DAQmxCreateAOVoltageChan(analog input(s) / output(s));

	////	3. Set timing if you need hardware timimg : 
	//DAQmxCfgSamplClkTiming();

	////	4. Start task : 
	//DAQmxStartTask();

	////5.  write data from / to channel :
	////a)write data to digital port : 
	//DAQmxWriteDigitalU8(8 - bit port);
	//DAQmxWriteDigitalU32(32 - bit port);

	////b)write data to analog output(s) :
	//DAQmxWriteAnalogF64();

	////6. Do job  End of program - stop and clear task : 
	//DAQmxStopTask();
	//DAQmxClearTask();

	return true;
}


int CMeNicDaq9171Driver::resetDeviceB(CStringA sDevice)
{

	int errorResult = DAQmxResetDevice(sDevice);
	daqMxErrChk(errorResult);

	errorResult = DAQmxSelfTestDevice(sDevice);
 	daqMxErrChk(errorResult);


	return true;
}


int CMeNicDaq9171Driver::resetDevice()
{
	/* get number of characters */
	int32 stringLength = DAQmxGetSysDevNames(NULL, 0);

	if (stringLength < 0) {
		TRACE("DAQmxGetSysDevNames 0 \n");
		AfxMessageBox(_T("Please check if NI Card is connected!"));
		return false;
	} else {
		char *deviceNames = (char *)calloc(stringLength, sizeof(char));
		if (!deviceNames) {
			/* handle allocation failure */
			TRACE("Is memory enough? \n");
			return false;
		}

		int32 nRes = DAQmxGetSysDevNames(deviceNames, stringLength);
		if (0 == nRes) {
			char** ppDvcList = NULL;
			int n = stringSplitx(deviceNames, ",", &ppDvcList);
			for (int i = 0; i < n; i++) {
				char sDevice[1024] = { '\0' };
				int nR = DAQmxGetDeviceAttribute(ppDvcList[i], DAQmx_Dev_ProductType, sDevice, 1024);
				if (0 == nR) {
					int nR = DAQmxResetDevice(sDevice);
					daqMxErrChk(nR);
				} else {
					daqMxErrChk(nR);
				}
			}
			free(deviceNames);
			return true;
		} else { //error or warning
			daqMxErrChk(nRes); //TRACE("device name:%s \n", device);
			AfxMessageBox(_T("Please check if NI Card is connected correctly!"));
			free(deviceNames);
			return false;
		}
	}



	return false;
}

int CMeNicDaq9171Driver::loadLastTask()
{
	if (m_sTaskNameNiLast.IsEmpty()) return false;
	if (m_pTaskhdl) {
		if (IDYES == AfxMessageBox(_T("Stop and clean the active task?"), MB_YESNO)) {
			stopCheckCleanTask();
		} else {
			return false;
		}
	}

	int nR = DAQmxLoadTask(m_sTaskNameNiLast, &m_pTaskhdl);
	if (nR < 0) {
		daqMxErrChk(nR);
		return false;
	}

	return true;
}
