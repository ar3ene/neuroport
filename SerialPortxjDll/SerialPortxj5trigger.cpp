// SerialPortxj5trigger.cpp: implementation of the CSerialPortxj5trigger class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj5trigger.h"
//#include "Port32.h" //by jing

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj5trigger::CSerialPortxj5trigger()
{
	this->m_sErrorLast  = "init CSerialPortxj5trigger \n";
	::ZeroMemory(&this->m_OLWrite, sizeof(m_OLWrite));
	this->m_dwTrigSendTime = 10;
	this->m_wSPortAddress = 0x03F8;
	this->m_uTrigger = 1;
}

CSerialPortxj5trigger::~CSerialPortxj5trigger()
{

}

int CSerialPortxj5trigger::openTrigSerialPortStd()
{
	//check condition;
	//try open default;
	if(this->openComDefORW()){
		return true;
	}

	//try open one by one;
	CString s = "COM1";
	if(this->openComORW(s)){
		this->m_wSPortAddress = (BYTE)0x03F8;
		this->m_stCurrentPortName  =s;
		return true;
	}
	s = "COM2";
	if(this->openComORW(s)){
		this->m_wSPortAddress = (BYTE)0x03E8;
		this->m_stCurrentPortName  =s;
		return true;
	}
	s = "COM3";
	if(this->openComORW(s)){
		this->m_wSPortAddress = (BYTE)0x03F8;
		this->m_stCurrentPortName  =s;
		return true;
	}
	s = "COM4";
	if(this->openComORW(s)){
		this->m_wSPortAddress = (BYTE)0x03E8;
		this->m_stCurrentPortName  =s;
		return true;
	}

	this->m_sErrorLast = "Failed try to open all default serail port";
	::AfxMessageBox(this->m_sErrorLast);

	return false;
}



int CSerialPortxj5trigger::initTrigEvt()
{
		//init OLWrite;
	this->m_OLWrite.hEvent = NULL;
	this->m_OLWrite.Internal = 0;
	this->m_OLWrite.InternalHigh = 0;
	this->m_OLWrite.Offset = 0;
	this->m_OLWrite.OffsetHigh = 0;

	this->m_OLWrite.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
	if(this->m_OLWrite.hEvent == NULL){
		this->m_sErrorLast.Format(_T("Create write ol evt err:%d \n"), ::GetLastError());
		::AfxMessageBox(m_sErrorLast);
		return false;
	}

	return true;
}

CString CSerialPortxj5trigger::getLastDDXJInfo() const
{
	return this->m_sErrorLast;
}

int CSerialPortxj5trigger::waitTrig2SendEnd()
{
	//else write is pending
	DWORD dwWFSO = ::WaitForSingleObject(this->m_OLWrite.hEvent, this->m_dwTrigSendTime);//at least 10 ms for write;
	DWORD dwWritten=0;
	DWORD dwE;
	switch(dwWFSO){
	case WAIT_OBJECT_0:
		if(!::GetOverlappedResult(this->m_hCom, &m_OLWrite, &dwWritten, FALSE)){
			dwE = ::GetLastError();
			if(dwE == ERROR_IO_INCOMPLETE){
				this->m_sErrorLast = "Writing is still pending";
				return false;
			}
			else{
				this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), dwE);
				return false;
			}
		}else{
			this->m_sErrorLast = "waitTrig2SendEnd ok \n";
			//will process write bits in future;
			return true;
		}//need else;
	default:
		dwE = ::GetLastError();
		this->m_sErrorLast.Format(_T("waitTrig2SendEnd failed: written size:%d error:%d \n"),dwWritten, dwE);
		TRACE(this->m_sErrorLast);
	}
	return false;;
}

int CSerialPortxj5trigger::setTrigSendTime(DWORD dwTST)
{
	if(dwTST <= 0){
		::AfxMessageBox(_T("Sending trigger to other system may need more than 10 ms"));
		dwTST = 10;//test;
	}

	this->m_dwTrigSendTime = dwTST;
		return true;

}

DWORD CSerialPortxj5trigger::getTrigSendTime() const
{
	return this->m_dwTrigSendTime;
}

int CSerialPortxj5trigger::initTriggeringDBC()
{
	//check condition;
	if(!this->getDCB()){
		return false;
	}
	
	//set non-flow control;
	this->m_dcb.fDsrSensitivity = false;

	this->m_dcb.fOutxDsrFlow = false;
	this->m_dcb.fDtrControl = DTR_CONTROL_DISABLE;

	this->m_dcb.fOutxCtsFlow = false;
	this->m_dcb.fRtsControl = RTS_CONTROL_DISABLE;

	return true;
}


int CSerialPortxj5trigger::sendString2SP(CString trig)
{
	BOOL r=true;
	try{
		//prepare for send trigger;
		this->m_OLWrite.Internal = 0;
		this->m_OLWrite.InternalHigh = 0;
		this->m_OLWrite.Offset = 0;
		this->m_OLWrite.OffsetHigh = 0;
		//this->m_OLWrite.hEvent = NULL;
		this->m_OLWrite.hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);
		if(this->m_OLWrite.hEvent == NULL){
			this->m_sErrorLast.Format(_T("Create write ol evt err:%d \n"), ::GetLastError());
			::AfxMessageBox(m_sErrorLast);
			return false;
		}
		
		
		DWORD dwTL = (DWORD)trig.GetLength();
		DWORD dwWritten=0;
		//TCHAR *pTrig = (LPSTR)trig;
		
		//issue write;
		if(!WriteFile(this->m_hCom,trig,dwTL, &dwWritten, &this->m_OLWrite)){
			DWORD dwWriteErr = ::GetLastError();
			if(ERROR_IO_PENDING != dwWriteErr){
				this->m_sErrorLast.Format(_T("Send trigger to serial port failed without wait: %d \n"),dwWriteErr);
				TRACE(this->m_sErrorLast);
				r = false;
			}else {
				this->m_dwTrigSendTime = TRIG_TIME*2;
				if(!this->waitTrig2SendEnd()){
					if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
						TRACE(_T("closeComDefORW err:%d\n"), ::GetLastError());
					}
					r = false;
				}else{
					TRACE(_T("Wait trigger to send end ok \n"));
					r = true;
				}
			}
		}else{
			r = true;
			TRACE(_T("Write trigger ok \n"));
		}
		
		//purge signal or clear error;
		if(r){
			if(!::FlushFileBuffers(this->m_hCom)){
				this->m_sErrorLast = "flush serial port error \n";
				TRACE(this->m_sErrorLast);
				r = false;
			}
		}else{
			if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
				TRACE(_T("closeComDefORW err:%d\n"), ::GetLastError());
				r = false;
			}
			BOOL pc = ::PurgeComm(m_hCom,PURGE_TXABORT|PURGE_TXCLEAR);
			if(!pc){
				//CString temp;
				TRACE(_T("Purge serial port read err:%d \n"), ::GetLastError());
				r = false;
				//::AfxMessageBox(temp);
			//	return false;
			}
		}
		//close handle;
		if(!::CloseHandle(this->m_OLWrite.hEvent)){
			this->m_sErrorLast = "Close send trigger handle error \n";
			TRACE(this->m_sErrorLast);
			this->m_OLWrite.hEvent = NULL;
			r = false;
		}
		
		if(r){
			this->m_sErrorLast = "Send trigger ok";
		}else{
			this->m_sErrorLast = "Send trigger error";
		}
		//	TRACE(_T("end:writeCommand \n"));
		
	}catch(...){
		TRACE(_T("Send trigger error \n"));
	}
	
	return r;
	
}

int CSerialPortxj5trigger::testTrig2Pin()
{

		return true;

}

int CSerialPortxj5trigger::sendPulse2SP(int i)
{
	//check condition;
	if(!isSerialPortOpening()){
		return false;
	}

	switch(i){
	case 0://induce pulse 5->3;
		this->sendString2SP(_T("0"));
		break;
	case 1://induce pauls 7->4;
		if(::EscapeCommFunction(this->m_hCom,CLRDTR)){
			::EscapeCommFunction(this->m_hCom,SETDTR);
			::EscapeCommFunction(this->m_hCom,CLRDTR);
		}
		break;
	case 2://induce pulse in 4->7;
		if(::EscapeCommFunction(this->m_hCom,CLRRTS)){
			::EscapeCommFunction(this->m_hCom,SETRTS);
			::EscapeCommFunction(this->m_hCom,CLRRTS);
		}
		break;
	default:
		CString s;
		s.Format(_T("%d"),i);
		this->sendString2SP(s);
		TRACE(_T("Send sendTrig2Pin with general port command \n"));
	}
	
	return true;

}

int CSerialPortxj5trigger::sendByte2SPPin(int i)
{

	//OSVERSIONINFOEX osvi;
	//BOOL bOsVersionInfoEx;
	//
	//// Try calling GetVersionEx using the OSVERSIONINFOEX structure,
	//// which is supported on Windows NT versions 5.0 and later.
	//// If that fails, try using the OSVERSIONINFO structure,
	//// which is supported on earlier versions of Windows and Windows NT
	//
	//ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	//osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
	//
	//if (! (bOsVersionInfoEx = GetVersionEx ( (OSVERSIONINFO *) &osvi) ) ) {
	//	
	//	// If OSVERSIONINFOEX doesn't work, try OSVERSIONINFO.
	//	
	//	osvi.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);
	//	if (! GetVersionEx ( (OSVERSIONINFO *) &osvi) ) 
	//		return 0;
	//}
	//
	//int version = 1; //1, windows 95, 2, windows 98, 3, Windows Me, 4,Windows200 or later
	//switch (osvi.dwPlatformId) {
	//case VER_PLATFORM_WIN32_NT:
	//	TRACE (_T("Microsoft Windows NT \n"));
	//	return false;
	//	//break;
	//case VER_PLATFORM_WIN32_WINDOWS:
	//	
	//	if ((osvi.dwMajorVersion > 4) || ((osvi.dwMajorVersion == 4) && (osvi.dwMinorVersion > 0))){
	//		TRACE(_T("Microsoft Windows 98 \n "));
	//		return 2;
	//	}else {
	//		TRACE(_T("Microsoft Windows 95 "));
	//		return 1;
	//	}
	//	break;
	//	
	//case VER_PLATFORM_WIN32s:
	//	TRACE(_T("Microsoft Win32s "));
	//	//return 1;
	//	break;
	//}

	//TRACE(_T("Send trigger through serial port error \n"));
	return false;
	//send trigger
	/*
	//the following codes work for parallel port
	if(i == -1){
		if(::SetPortByte((WORD)this->m_wSPortAddress,(BYTE)this->m_uTrigger)){
			if(::SetPortByte((WORD)this->m_wSPortAddress,0x00)){
				return true;
			}
		}
	}else{
		if(::SetPortByte((WORD)this->m_wSPortAddress,(BYTE)i)){
			if(::SetPortByte((WORD)this->m_wSPortAddress,0x00)){
				return true;
			}
		}
	}
	*/

}

int CSerialPortxj5trigger::writeTriggerNumber(int i)
{
	try{
		TRACE(_T("In write trigger number!\n"));
		if(m_bWaitSendTrigNumber) return false;
		BOOL r=true;
		if(!this->initTrigEvt()){
			this->m_sErrorLast = "Initialize trigger event error\n";
			TRACE(this->m_sErrorLast);
			r = false;
			return r;
		}
		
		DWORD dwWritten = 0;

		TCHAR a[]={i};
		//issue write;
		if(!WriteFile(this->m_hCom,a,1, &dwWritten, &this->m_OLWrite)){
			DWORD dwWriteErr = ::GetLastError();
			if(ERROR_IO_PENDING != dwWriteErr){
				this->m_sErrorLast.Format(_T("Send trigger to serial port failed without wait: %d \n"),dwWriteErr);
				TRACE(this->m_sErrorLast);
				r = false;
			}else {
				m_bWaitSendTrigNumber = true;
				m_dwTrigSendTime = 10;
				if(!this->waitTrig2SendEnd()){
					TRACE(_T("Wait trigger to send end error \n"));
					r = false;
				}else{
					TRACE(_T("Wait trigger to send end ok \n"));
					r = true;
				}
			}
		}else{
			r = true;
			TRACE(_T("Write trigger:%d ok \n"),i);//
		}
		
		//purge signal or clear error;
		if(r){
			if(!::FlushFileBuffers(this->m_hCom)){
				this->m_sErrorLast = "flush serial port error \n";
				TRACE(this->m_sErrorLast);
				r = false;
			}
		}else{
			if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
				TRACE(_T("closeComDefORW err:%d\n"), ::GetLastError());
				r = false;
			}
			BOOL pc = ::PurgeComm(m_hCom,PURGE_TXABORT|PURGE_TXCLEAR);
			if(!pc){
				//CString temp;
				TRACE(_T("Purge serial port read err:%d \n"), ::GetLastError());
				r = false;
				//::AfxMessageBox(temp);
			//	return false;
			}
			
		}
		//close handle;
		if(!::CloseHandle(this->m_OLWrite.hEvent)){
			this->m_sErrorLast = "Close send trigger handle error \n";
			TRACE(this->m_sErrorLast);
			this->m_OLWrite.hEvent = NULL;
			r = false;
		}
		m_bWaitSendTrigNumber = false;
		TRACE(_T("End Write trigger:%d ok \n"),i);//
		return r;
	}catch(...){
		TRACE(_T("Send trigger error \n"));
	}
	
	return false;
}

int CSerialPortxj5trigger::initTrigSerialStdSend()
{
	if(this->m_hCom == INVALID_HANDLE_VALUE){
		TRACE(_T("m_hCom == INVALID_HANDLE_VALUE \n"));
		ASSERT(m_hCom);
		return -1;
	}

	//Serial port settings;
	/*
    DWORD DCBlength;           // sizeof(DCB) 
    DWORD BaudRate;            // current baud rate 
    DWORD fBinary: 1;          // binary mode, no EOF check 
    DWORD fParity: 1;          // enable parity checking 
    DWORD fOutxCtsFlow:1;      // CTS output flow control 
    DWORD fOutxDsrFlow:1;      // DSR output flow control 
    DWORD fDtrControl:2;       // DTR flow control type 
    DWORD fDsrSensitivity:1;   // DSR sensitivity 
    DWORD fTXContinueOnXoff:1; // XOFF continues Tx 
    DWORD fOutX: 1;            // XON/XOFF out flow control 
    DWORD fInX: 1;             // XON/XOFF in flow control 
    DWORD fErrorChar: 1;       // enable error replacement 
    DWORD fNull: 1;            // enable null stripping 
    DWORD fRtsControl:2;       // RTS flow control 
    DWORD fAbortOnError:1;     // abort reads/writes on error 
    DWORD fDummy2:17;          // reserved 
    WORD wReserved;            // not currently used 
    WORD XonLim;               // transmit XON threshold 
    WORD XoffLim;              // transmit XOFF threshold 
    BYTE ByteSize;             // number of bits/byte, 4-8 
    BYTE Parity;               // 0-4=no,odd,even,mark,space 
    BYTE StopBits;             // 0,1,2 = 1, 1.5, 2 
    TCHAR XonChar;              // Tx and Rx XON character 
    TCHAR XoffChar;             // Tx and Rx XOFF character 
    TCHAR ErrorChar;            // error replacement character 
    TCHAR EofChar;              // end of input character 
    TCHAR EvtChar;              // received event character 
    WORD wReserved1;           // reserved; do not use 
	*/
	ZeroMemory(&this->m_dcb,sizeof(this->m_dcb));
	this->m_dcb.DCBlength = sizeof(DCB) ;
	if(!GetCommState(m_hCom,&m_dcb)){
		::AfxMessageBox(_T("Get current serial setting error!"));
		return false;
	};
	this->m_dcb.BaudRate = CBR_9600;
	this->m_dcb.ByteSize = 8;
	this->m_dcb.Parity = NOPARITY;
	this->m_dcb.StopBits = ONESTOPBIT;
	this->m_dcb.fBinary = true; //false does not work in win32;
	this->m_dcb.fTXContinueOnXoff = true;
	this->m_dcb.fAbortOnError=TRUE;
	m_dcb.fOutX=false;
	m_dcb.fInX=false;
	m_dcb.fNull=false;
	m_dcb.fOutxCtsFlow=FALSE;
	m_dcb.fOutxDsrFlow=false;
	m_dcb.fDtrControl=DTR_CONTROL_DISABLE;
	m_dcb.fDsrSensitivity=false;
	m_dcb.fRtsControl=RTS_CONTROL_DISABLE;
	m_dcb.fOutxCtsFlow=false;
	m_dcb.fOutxCtsFlow=false;
	if(!::SetCommState(m_hCom,&m_dcb)){
		::AfxMessageBox(_T("Set Serial port error!"));
		return false;
	}



	//com timeout;
	if(!::GetCommTimeouts(m_hCom, &m_comTimeOuts)){
		::AfxMessageBox(_T("Get communication time error!"));
		return false;
	}
	m_comTimeOuts.ReadIntervalTimeout = TRIG_TIME;//0xFFFFFFFF ;//jing setting;
	m_comTimeOuts.ReadTotalTimeoutMultiplier = 0;
	m_comTimeOuts.ReadTotalTimeoutConstant = 0 ;
	m_comTimeOuts.WriteTotalTimeoutMultiplier = TRIG_TIME;///BAUDRATE( npTTYInfo ) ;
	m_comTimeOuts.WriteTotalTimeoutConstant = 0 ;
	if(!::SetCommTimeouts(m_hCom,&m_comTimeOuts)){
		::AfxMessageBox(_T("Set communication time error!"));
		return false;
	}

	if(!::GetCommMask(m_hCom,&m_dwEvtMask)){
		::AfxMessageBox(_T("Get CommMask error!"));
		return false;
	}
	this->m_dwEvtMask = EV_TXEMPTY|EV_RXCHAR;
	if(!::SetCommMask(m_hCom,m_dwEvtMask)){
		::AfxMessageBox(_T("Set CommMask error!"));
		return false;
	}
	
	this->m_dwComErr = 0;
	this->m_dwEvtWait = 0;
	this->m_dwModemStat = 0;

	this->m_dwReadBuff = 2048;
	this->m_dwWriteBuff = 2048;
	this->m_dwEvtWaitLast = EV_EVENT2;

	return true;
}

int CSerialPortxj5trigger::initTrigSerialStdReceive()
{
	if(this->m_hCom == INVALID_HANDLE_VALUE){
		TRACE(_T("m_hCom == INVALID_HANDLE_VALUE \n"));
		ASSERT(m_hCom);
		return -1;
	}

	//Serial port settings;
	/*
    DWORD DCBlength;           // sizeof(DCB) 
    DWORD BaudRate;            // current baud rate 
    DWORD fBinary: 1;          // binary mode, no EOF check 
    DWORD fParity: 1;          // enable parity checking 
    DWORD fOutxCtsFlow:1;      // CTS output flow control 
    DWORD fOutxDsrFlow:1;      // DSR output flow control 
    DWORD fDtrControl:2;       // DTR flow control type 
    DWORD fDsrSensitivity:1;   // DSR sensitivity 
    DWORD fTXContinueOnXoff:1; // XOFF continues Tx 
    DWORD fOutX: 1;            // XON/XOFF out flow control 
    DWORD fInX: 1;             // XON/XOFF in flow control 
    DWORD fErrorChar: 1;       // enable error replacement 
    DWORD fNull: 1;            // enable null stripping 
    DWORD fRtsControl:2;       // RTS flow control 
    DWORD fAbortOnError:1;     // abort reads/writes on error 
    DWORD fDummy2:17;          // reserved 
    WORD wReserved;            // not currently used 
    WORD XonLim;               // transmit XON threshold 
    WORD XoffLim;              // transmit XOFF threshold 
    BYTE ByteSize;             // number of bits/byte, 4-8 
    BYTE Parity;               // 0-4=no,odd,even,mark,space 
    BYTE StopBits;             // 0,1,2 = 1, 1.5, 2 
    TCHAR XonChar;              // Tx and Rx XON character 
    TCHAR XoffChar;             // Tx and Rx XOFF character 
    TCHAR ErrorChar;            // error replacement character 
    TCHAR EofChar;              // end of input character 
    TCHAR EvtChar;              // received event character 
    WORD wReserved1;           // reserved; do not use 
	*/
	ZeroMemory(&this->m_dcb,sizeof(this->m_dcb));
	this->m_dcb.DCBlength = sizeof(DCB) ;
	if(!GetCommState(m_hCom,&m_dcb)){
		::AfxMessageBox(_T("Get current serial setting error!"));
		return false;
	};
	this->m_dcb.BaudRate = CBR_9600;
	this->m_dcb.ByteSize = 8;
	this->m_dcb.Parity = NOPARITY;
	this->m_dcb.StopBits = ONESTOPBIT;
	this->m_dcb.fBinary = true; //false does not work in win32;
	this->m_dcb.fTXContinueOnXoff = true;
	this->m_dcb.fAbortOnError=TRUE;
	m_dcb.fOutX=false;
	m_dcb.fInX=false;
	m_dcb.fNull=false;
	m_dcb.fOutxCtsFlow=FALSE;
	m_dcb.fOutxDsrFlow=false;
	m_dcb.fDtrControl=DTR_CONTROL_DISABLE;
	m_dcb.fDsrSensitivity=false;
	m_dcb.fRtsControl=RTS_CONTROL_DISABLE;
	m_dcb.fOutxCtsFlow=false;
	m_dcb.fOutxCtsFlow=false;
	if(!::SetCommState(m_hCom,&m_dcb)){
		::AfxMessageBox(_T("Set Serial port error!"));
		return false;
	}



	//com timeout;
	if(!::GetCommTimeouts(m_hCom, &m_comTimeOuts)){
		::AfxMessageBox(_T("Get communication time error!"));
		return false;
	}
	m_comTimeOuts.ReadIntervalTimeout = TRIG_TIME;//0xFFFFFFFF ;//jing setting;
	m_comTimeOuts.ReadTotalTimeoutMultiplier = 0;
	m_comTimeOuts.ReadTotalTimeoutConstant = 0 ;
	m_comTimeOuts.WriteTotalTimeoutMultiplier = TRIG_TIME;///BAUDRATE( npTTYInfo ) ;
	m_comTimeOuts.WriteTotalTimeoutConstant = 0 ;
	if(!::SetCommTimeouts(m_hCom,&m_comTimeOuts)){
		::AfxMessageBox(_T("Set communication time error!"));
		return false;
	}

	if(!::GetCommMask(m_hCom,&m_dwEvtMask)){
		::AfxMessageBox(_T("Get CommMask error!"));
		return false;
	}
	this->m_dwEvtMask = EV_TXEMPTY|EV_RXCHAR;
	if(!::SetCommMask(m_hCom,m_dwEvtMask)){
		::AfxMessageBox(_T("Set CommMask error!"));
		return false;
	}
	
	this->m_dwComErr = 0;
	this->m_dwEvtWait = 0;
	this->m_dwModemStat = 0;

	this->m_dwReadBuff = 2048;
	this->m_dwWriteBuff = 2048;
	this->m_dwEvtWaitLast = EV_EVENT2;

	return true;
}
