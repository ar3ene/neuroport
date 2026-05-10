#include "stdafx.h"
#include "MegSerialPort02Set.h"


CMegSerialPort02Set::CMegSerialPort02Set()
{
}


CMegSerialPort02Set::~CMegSerialPort02Set()
{
}

int CMegSerialPort02Set::setComParmDefault()
{
	//set up the serial port according to current default set;
	if (!this->isOpen()) {
		return false;
	}

	//
	if (!this->setSPBuff()) {
		return false;
	}
	//
	if (!this->setSPComTimeOuts()) {
		return false;
	}
	//
	if (!this->setSPEvtMask()) {
		return false;
	}

	if (!this->setDCB(&this->m_dcb)) {
		return false;
	}

	return true;

}

int CMegSerialPort02Set::setBaudSpeed(DWORD nBaud)
{
	//set up the serial port according to current default set;
	if (!this->isOpen()) {
		return false;
	}

	DCB dcb;
	memset(&dcb, 0, sizeof(DCB));
	dcb.DCBlength = sizeof(DCB);//DCB  device-control block;
	if (!::GetCommState(m_hCom, &dcb)) {
		CString temp;
		temp.Format(_T("Get com state err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		this->m_sErrorLast = temp;
		return false;
	}

	dcb.BaudRate = nBaud;

	if (!::SetCommState(m_hCom, &dcb)) {
		this->m_sErrorLast.Format(_T("set com state default err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	} else {
		m_dcb = dcb;
	}

	return true;

}

int CMegSerialPort02Set::setParity(BYTE nParity)
{
	//set up the serial port according to current default set;
	if (!this->isOpen()) {
		return false;
	}

	DCB dcb;
	memset(&dcb, 0, sizeof(DCB));
	dcb.DCBlength = sizeof(DCB);//DCB  device-control block;
	if (!::GetCommState(m_hCom, &dcb)) {
		CString temp;
		temp.Format(_T("Get com state err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		this->m_sErrorLast = temp;
		return false;
	}

	dcb.Parity = nParity;

	if (!::SetCommState(m_hCom, &dcb)) {
		this->m_sErrorLast.Format(_T("set com state default err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	} else {
		m_dcb = dcb;
	}

	return true;

}

int CMegSerialPort02Set::setStopBits(BYTE nStopBits)
{
	//set up the serial port according to current default set;
	if (!this->isOpen()) {
		return false;
	}

	DCB dcb;
	memset(&dcb, 0, sizeof(DCB));
	dcb.DCBlength = sizeof(DCB);//DCB  device-control block;
	if (!::GetCommState(m_hCom, &dcb)) {
		CString temp;
		temp.Format(_T("Get com state err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		this->m_sErrorLast = temp;
		return false;
	}

	dcb.StopBits = nStopBits;

	if (!::SetCommState(m_hCom, &dcb)) {
		this->m_sErrorLast.Format(_T("set com state default err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	} else {
		m_dcb = dcb;
	}

	return true;

}

int CMegSerialPort02Set::setByteSize(BYTE nByteSize)
{
	//set up the serial port according to current default set;
	if (!this->isOpen()) {
		return false;
	}

	DCB dcb;
	memset(&dcb, 0, sizeof(DCB));
	dcb.DCBlength = sizeof(DCB);//DCB  device-control block;
	if (!::GetCommState(m_hCom, &dcb)) {
		CString temp;
		temp.Format(_T("Get com state err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		this->m_sErrorLast = temp;
		return false;
	}

	dcb.ByteSize = nByteSize;

	if (!::SetCommState(m_hCom, &dcb)) {
		this->m_sErrorLast.Format(_T("set com state default err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	} else {
		m_dcb = dcb;
	}

	return true;

}

int CMegSerialPort02Set::isComBaudReteSetable(BOOL bShowInfo)
{
	//set up the serial port according to current default set;
	if (!this->isOpen()) {
		return false;
	}
 
	CString s, sCommPropt;
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	m_commProp.wPacketLength = sizeof(this->m_commProp);
	if (!GetCommProperties(this->m_hCom, &this->m_commProp)) {
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}
	 
	if ((m_commProp.dwSettableBaud) && (m_commProp.dwSettableParams &SP_BAUD) && (m_commProp.dwMaxBaud > 0)){
		return true;
 	}
 
	return false;
 
}


DCB * CMegSerialPort02Set::getDCB(DCB *pDCB)
{
	//check condition;
	if (pDCB) {
		ZeroMemory(pDCB, sizeof(DCB));
		pDCB->DCBlength = sizeof(DCB);
	}

	//;
	if (INVALID_HANDLE_VALUE == m_hCom) {
		this->m_sErrorLast.Format(_T("the serial port handle: m_hCom == INVALID_HANDLE_VALUE\n"));
		TRACE(this->m_sErrorLast);
		return NULL;
	}
	//

	ZeroMemory(&this->m_dcb, sizeof(DCB));
	this->m_dcb.DCBlength = sizeof(DCB);//DCB  device-control block;

	if (!::GetCommState(m_hCom, &m_dcb)) {
		CString temp;
		temp.Format(_T("Get com state err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		this->m_sErrorLast = temp;
		return NULL;
	}

	//TRACE(_T("Get com state ok\n"));
	if (pDCB) {
		*pDCB = this->m_dcb;
		return pDCB;
	} else {
		return &m_dcb;
	}
 
}

int CMegSerialPort02Set::setDCB(DCB *pDcb)
{
	if (!this->isOpen()) {
		return false;
	}

	if ((pDcb) && (&m_dcb != pDcb)) {
		if (!::SetCommState(m_hCom, pDcb)) {//else, passed DBC is used;
			getErrorMsg(_T("SetCommState failed with error"), false);

			//SecureZeroMemory(&m_dcb, sizeof(DCB));// memset(&m_dcb, 0, sizeof(DCB));
			pDcb->DCBlength = sizeof(DCB);
			BOOL bGet = ::GetCommState(m_hCom, &m_dcb); //verify settings;
			if (!bGet) {
				getErrorMsg(_T("GetCommState failed with error"), false);
			}
			return false;
			//this->m_sErrorLast.Format(_T("set comm state passed DCB err:%d \n"), ::GetLastError());
			//TRACE(this->m_sErrorLast);
		}
		this->m_dcb = *pDcb;//update;
	} else {//no passed DBC, then set the default vale;
		if (!::SetCommState(m_hCom, &m_dcb)) {
			getErrorMsg(_T("SetCommState failed with error"), false);

			//SecureZeroMemory(&m_dcb, sizeof(DCB));// memset(&m_dcb, 0, sizeof(DCB));
			m_dcb.DCBlength = sizeof(DCB);
			BOOL bGet = ::GetCommState(m_hCom, &m_dcb); //verify settings;
			if (!bGet) {
				getErrorMsg(_T("GetCommState failed with error"), false);
			}
			return false;
		}
	}
	//TRACE(_T("set com state default ok \n"));
	return true;

}

int CMegSerialPort02Set::setSPBuff(DWORD dwInQueue, DWORD dwOutQueue)
{
	if (m_hCom == INVALID_HANDLE_VALUE) {
		return false;
	}

	//update default if not pass a value or small then 0;
	if (dwInQueue <= 0) {
		dwInQueue = this->m_dwReadBuff;
	}
	if (dwOutQueue <= 0) {
		dwOutQueue = this->m_dwWriteBuff;
	}

	if (!::SetupComm(m_hCom, dwInQueue, dwOutQueue)) {
		this->m_sErrorLast.Format(_T("Setup serial port buffer err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	//TRACE(_T("Setup serial port buffer ok\n"));

	//update the com in and out buffer size;
	this->m_dwReadBuff = dwInQueue;
	this->m_dwWriteBuff = dwOutQueue;

	return true;

}

int CMegSerialPort02Set::setSPComTimeOuts(COMMTIMEOUTS *pTimeOut)
{
	if (!this->isOpen()) {
		return false;
	}

	//this is default implemetation currently setting;
	if (pTimeOut) {
		//user set time outs with the passed value;
		if (!SetCommTimeouts(m_hCom, pTimeOut)) {
			this->m_sErrorLast.Format(_T("set com time out err:%d \n"), ::GetLastError());
			TRACE(this->m_sErrorLast);
			return false;
		}
		//TRACE(_T("set com time out ok \n"));
		this->m_comTimeOuts = *pTimeOut;
	} else {
		if (!SetCommTimeouts(this->m_hCom, &m_comTimeOuts)) {
			this->m_sErrorLast.Format(_T("set com time out err:%d \n"), ::GetLastError());
			TRACE(this->m_sErrorLast);
			return false;
		}
	}

	//TRACE(_T("set com time out default ok\n"));
	return true;

}

int CMegSerialPort02Set::setTimeOuts()
{
	if (!this->isOpen()) {
		return false;
	}

	if (!SetCommTimeouts(this->m_hCom, &m_comTimeOuts)) {
		this->m_sErrorLast.Format(_T("set com time out err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}
 	//TRACE(_T("set com time out default ok\n"));
	return true;

}

int CMegSerialPort02Set::setTimeOuts2MiniDelay()
{
	if (!this->isOpen()) {
		return false;
	}

	//
	if (!GetCommTimeouts(m_hCom, &m_comTimeOuts)) {
		printf("Cannot get comm timeouts\n");
		return false;
	}
	COMMTIMEOUTS newTimeouts = { MAXDWORD, 0, 0, 0, 0 };
 	if (!SetCommTimeouts(this->m_hCom, &newTimeouts)) {
		this->m_sErrorLast.Format(_T("set com time out err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	} else {
		m_comTimeOuts = newTimeouts;
	}

 	//TRACE(_T("set com time out default ok\n"));
	return true;

	/*
	if (!ComSetParams(port, targetSpeed)) {
		SetCommTimeouts(port, &originalTimeouts);
		CloseHandle(port);
		TRACE("Failed to set COM parameters\n");
		return false;
	}
	printf("Successfully set COM parameters\n");
	return true;

*/


}
int CMegSerialPort02Set::setSPEvtMask(DWORD dwEvt)
{
	if (!this->isOpen()) {
		return false;
	}

	//no pass then use the default;

	if (!::SetCommMask(m_hCom, dwEvt)) {
		this->m_sErrorLast.Format(_T("set serial port communication event mask err:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	//
	this->m_dwEvtMask = dwEvt; //update the default value;
	//TRACE(_T("set serial port communication event mask ok \n"));

	return true;

}

int CMegSerialPort02Set::setHardwareHandshaking(bool bRtsCts)
{

	if (bRtsCts) {
		this->m_dcb.fOutxCtsFlow = 1;
		this->m_dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
	} else {
		this->m_dcb.fOutxCtsFlow = 0;
		this->m_dcb.fRtsControl = RTS_CONTROL_DISABLE;
	}
	this->m_bRtsCts = bRtsCts;
	return true;
}

int CMegSerialPort02Set::setEvtMaskDefault(void)
{
	return this->setSPEvtMask(this->m_dwEvtMask);

	//return 0;
}


int CMegSerialPort02Set::dataTerminalReadClear()
{
	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, CLRDTR);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr: Error Clearing DTR %d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
}


int CMegSerialPort02Set::dataTerminalReadSet()
{
	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, SETDTR);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr: Error Setting DTR%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
}

int CMegSerialPort02Set::setFlowControl(int nType)
{

	if (!this->isOpen()) {
		return false;
	}
	////for getting the state of CTS and DTR:
	//if (!GetCommModemStatus(serial.commHandle, &test)) {
	//	//AfxMessageBox("Your Function is not running correctly ");
	//} else {
	//	pin.Format("%d", test);
	//	outputstatebox.SetWindowTextA(pin);
	//}
	// test is of type DWORD ;
	// this code always gives zero .

	//// Following is code for flow control:
	//int flow;
	//flow = flowcomborev.GetCurSel();
	//CString flowcontrol;
	//flowcomborev.GetLBText(flow, flowcontrol);

	//if (flowcontrol == "Hardware") {
	//	dcb.fOutX = false;
	//	dcb.fInX = false;
	//	dcb.fOutxCtsFlow = true;
	//	dcb.fOutxDsrFlow = true;
	//	dcb.fDsrSensitivity = true;
	//	dcb.fRtsControl = RTS_CONTROL_ENABLE;
	//	dcb.fDtrControl = DTR_CONTROL_ENABLE;
	//}
	//if (flowcontrol == "Xon/Xoff") {
	//	dcb.fOutX = true;
	//	dcb.fInX = true;
	//	dcb.fOutxCtsFlow = false;
	//	dcb.fOutxDsrFlow = false;
	//	dcb.fDsrSensitivity = false;
	//	dcb.fRtsControl = RTS_CONTROL_DISABLE;
	//	dcb.fDtrControl = DTR_CONTROL_DISABLE;
	//} else if (flowcontrol == "none ") {

	//	AfxMessageBox("Warning : FLOW CONTROL DISABLED POSSIBLE LOSS OF DATA  ");
	//}
	//if (flowControl == "hardware") {
	//	dcb.fOutX = false;
	//	dcb.fInX = false;
	//	dcb.fOutxCtsFlow = true;
	//	dcb.fOutxDsrFlow = true;
	//	dcb.fDsrSensitivity = true;
	//	dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
	//	dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;
	//} else if (flowControl == "xon/xoff") {
	//char* flowControl = "xon/xoff";
	//	dcb.fOutX = true;
	//	dcb.fInX = true;
	//	dcb.fOutxCtsFlow = false;
	//	dcb.fOutxDsrFlow = false;
	//	dcb.fDsrSensitivity = false;
	//	dcb.fRtsControl = RTS_CONTROL_DISABLE;
	//	dcb.fDtrControl = DTR_CONTROL_DISABLE;
	//}

	////set the port configuration
	//if (!SetCommState(hCommPort, &dcb)) {
	//	cout << "Error - could not set comm port dcb configuration" << endl;
	//	return false;
	//}


	return true;
}



int CMegSerialPort02Set::requestToSendClear()
{

	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, CLRRTS);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr:Error Clearing CTS %d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
}


int CMegSerialPort02Set::requestToSendSet()
{
	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, SETRTS);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr:Error Setting CTS %d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
}


int CMegSerialPort02Set::setXOFFreceived()
{
	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, SETXOFF);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
}


int CMegSerialPort02Set::setXONreceived()
{
	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, SETXON);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
}


int CMegSerialPort02Set::setBreak2suspendTransms()
{
	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, SETBREAK);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
	/*
	Suspends character transmission and places the transmission line in 
	a break state until ClearCommBreak is called (or EscapeCommFunction 
	is called with the CLRBREAK extended function code). The SETBREAK 
	extended function code is identical to SetCommBreak. 
	Note that this extended function does not flush data that is not yet transmitted.
	
	*/
}
int CMegSerialPort02Set::clearBreak2RestoreTransms()
{

	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, CLRBREAK);
	if (!bEf) {
		DWORD nErr = ::GetLastError();
		//switch (nErr) {
		//	case E_CONTEXT:
		//	Attempt to change flow control line when flow control enabled.
		//	E_DISCONNECTED
		//	COMM channel is closed
		//	E_PARAM
		//	Invalid parameter
		//}
		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr:%d \n"), nErr);


		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
	/*
	Restores character transmission and places the transmission line in 
	a nonbreak state. The CLRBREAK extended function code is identical to 
	the ClearCommBreak function.
	
	*/
}



int CMegSerialPort02Set::resetDevice()
{

	if (!this->isOpen()) {
		return false;
	}

	BOOL bEf = ::EscapeCommFunction(this->m_hCom, RESETDEV);
	if (!bEf) {

		this->m_sErrorLast.Format(_T("EscapeCommFunctionerr:%d \n"), ::GetLastError());
		TRACE(this->m_sErrorLast);
		return false;
	}

	return true;
}


int CMegSerialPort02Set::configure(DWORD nBaudRate, WORD nParity, WORD nByteSz, WORD nStopSz)
{
	if (!isOpen()) return  false;

	//set up the serial port according to current default set;
	BOOL bGet=0, bSet = 0;
	if (isOpen()) {
		SecureZeroMemory(&m_dcb, sizeof(DCB));// memset(&m_dcb, 0, sizeof(DCB));
		m_dcb.DCBlength = sizeof(DCB);//DCB  device-control block;
		bGet = ::GetCommState(m_hCom, &m_dcb);
		if (!bGet) {//  Handle the error.
			getErrorMsg(_T("GetCommState failed with error"), false); 
 			//TRACE("GetCommState failed with error %d.\n", GetLastError());
 		}
  	} 

	m_dcb.DCBlength = sizeof(DCB);//in case it changed;
	m_dcb.BaudRate = nBaudRate;
	m_dcb.ByteSize = nByteSz;
	m_dcb.Parity = nParity;
	m_dcb.StopBits = nStopSz;

	if (m_hCom) {
		bSet = SetCommState(m_hCom, &m_dcb);
		if (!bSet) {//tested, even it has error, it still works;
			getErrorMsg(_T("SetCommState failed with error"), false);

			//SecureZeroMemory(&m_dcb, sizeof(DCB));// memset(&m_dcb, 0, sizeof(DCB));
			m_dcb.DCBlength = sizeof(DCB); 
			bGet = ::GetCommState(m_hCom, &m_dcb); //verify settings;

 		}
	}
 
	return (bGet+bSet);
 			//TRACE("SetCommState failed with error %d.\n", GetLastError());
}
