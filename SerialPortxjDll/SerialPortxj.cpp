// SerialPortxj.cpp: implementation of the CSerialPortxjxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define SP_SET _T("SERIAL_PORT_SET")
#define SP_ETY _T("PORT_PARAM")

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


//HANDLE CSerialPortxj::m_hCom = INVALID_HANDLE_VALUE;

CSerialPortxj::CSerialPortxj()
: m_bRtsCts(false)
, m_bStopWriting(FALSE)
, m_uDigitrackSystem(POLHEM_FASTRAK1999)
{
	this->m_uCommEvtWaitTime = 100;
	this->initSerialPort();
	CString s = ::AfxGetApp()->GetProfileString(SP_SET,SP_ETY,_T("COM1"));
	if((s.GetLength() >= 4) && (s.GetLength() <= 5)){
		m_stCurrentPortName = s;
	}
}

CSerialPortxj::~CSerialPortxj()
{
	this->closeComDefORW();
	::AfxGetApp()->WriteProfileString(SP_SET,SP_ETY,this->m_stCurrentPortName);
}

int CSerialPortxj::isSerialPortOpening()
{
	if(this->m_hCom != INVALID_HANDLE_VALUE){
		return true;
	}

//	TRACE(_T("m_hCom == INVALID_HANDLE_VALUE or m_bIsSPOpening false\n"));
	return false;
}

int CSerialPortxj::initSerialPort()
{
	////this function call be construct for initialization;
	////or call by reset the default value;
	this->m_hCom = INVALID_HANDLE_VALUE;
	for(int i=0; i < NUM_PORTNAME; i++){
		this->m_staPortName[i].Format(_T("COM%d"),1+i);
	}
	this->m_stCurrentPortName = this->m_staPortName[0];
////
	//init DCB;
	ZeroMemory(&this->m_dcb,sizeof(this->m_dcb));
	this->m_dcb.DCBlength = sizeof(DCB) ;

	this->m_dcb.BaudRate = CBR_9600;
	this->m_dcb.ByteSize = 8;
	this->m_dcb.Parity = NOPARITY;
	this->m_dcb.StopBits = ONESTOPBIT;
	this->m_dcb.fBinary = true; //false does not work in win32;
	this->m_dcb.fDtrControl = DTR_CONTROL_ENABLE;
	this->m_dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;

	//com timeout;
	m_comTimeOuts.ReadIntervalTimeout = CBR_9600*3;//0xFFFFFFFF ;//jing setting;
	m_comTimeOuts.ReadTotalTimeoutMultiplier = 0 ;
	m_comTimeOuts.ReadTotalTimeoutConstant = 0 ;
	m_comTimeOuts.WriteTotalTimeoutMultiplier = CBR_9600;///BAUDRATE( npTTYInfo ) ;
	m_comTimeOuts.WriteTotalTimeoutConstant = 0 ;

	this->m_dwComErr = 0;
	this->m_dwEvtMask = EV_BREAK | EV_CTS | EV_DSR | EV_ERR | EV_RING | EV_RLSD|EV_RXCHAR | EV_RXFLAG|EV_TXEMPTY;
	this->m_dwEvtWait = 0;
	this->m_dwModemStat = 0;

	this->m_dwReadBuff = 2048;
	this->m_dwWriteBuff = 2048;
	this->m_dwEvtWaitLast = EV_EVENT2;
	return true;
}


int CSerialPortxj::openSelectCom(int nID)
{
	if(nID < 0) nID = 0;
	if(nID >= NUM_PORTNAME) nID = NUM_PORTNAME-1;
	return this->openComORW(this->m_staPortName[nID]);
	//return 0;
}

int CSerialPortxj::openComDefORW()
{
	return this->openComORW(this->m_stCurrentPortName);

	/*
	//check condition, if opened close it;
	if(!this->closeComDefORW()){
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}
	

	m_hCom = CreateFile(this->m_stCurrentPortName,
				  GENERIC_WRITE|GENERIC_READ,
                  0,             // exclusive access
                  0,            // no security attrs//NULL,
                  OPEN_EXISTING,  // must exist for com;
                  FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OVERLAPPED, // non-overlapped I/O or synchronized I/O;/* Required for asynchronous write operations */
                 // NULL);/* hTemplate must be NULL for comm devices */
/*
	if(INVALID_HANDLE_VALUE == m_hCom){
		CString temp;
		temp.Format(_T("Open %s err: code:%d \n"), m_stCurrentPortName, ::GetLastError());
		::AfxMessageBox(temp);
		this->m_hCom = INVALID_HANDLE_VALUE;
		return false;
	 }

//	TRACE(_T("openComWriteOL ok\n"));
	return true;
	*/
}

int CSerialPortxj::closeComDefORW()
{
	BOOL r= true;
	//check condition, close port and set opening to false;
	if(INVALID_HANDLE_VALUE != m_hCom){
		/*
		if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
			TRACE(_T("closeComDefORW err:%d\n"), ::GetLastError());
		}
		if(!this->purgeComDefORW()){
			r= false;
		}*/

		if(!::CloseHandle(m_hCom)){
			DWORD err =::GetLastError();
			CString s;
			s.Format(_T("CSerialPortxj::closeComDefORW: error:%d"),err);
			::AfxMessageBox(s);
			r = false;
		}
		m_hCom = INVALID_HANDLE_VALUE;//prevent further use;
	}

	return r;
}

int CSerialPortxj::purgeComDefORW()
{
	if(m_hCom == INVALID_HANDLE_VALUE) return false;
	
	BOOL pc = ::PurgeComm(m_hCom, PURGE_RXABORT |PURGE_RXCLEAR|PURGE_TXABORT|PURGE_TXCLEAR);
	if(!pc){
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	//TRACE(_T("Purge serial port ok \n"));

	return true;
}

int CSerialPortxj::purgeComRead()
{
	if(m_hCom == INVALID_HANDLE_VALUE) return false;
	
	BOOL pc = ::PurgeComm(m_hCom, PURGE_RXABORT |PURGE_RXCLEAR|PURGE_TXABORT|PURGE_TXCLEAR);

	if(!pc){
		CString temp;
		temp.Format(_T("Purge serial port read err:%d \n"), ::GetLastError());
		TRACE(temp);
		//::AfxMessageBox(temp);
		return false;
	}
	TRACE(_T("Purge serial port ok \n"));
	//this->m_bIsReading = false;

	return true;
}

int CSerialPortxj::closeComRead()
{
	if(m_hCom != INVALID_HANDLE_VALUE){
		this->purgeComRead();
		if(::CloseHandle(m_hCom)){
			m_hCom = INVALID_HANDLE_VALUE;
			TRACE(_T("closeComRead ok\n"));
			return true;
		}else{
			CString temp;
			temp.Format(_T("Close com err:%d\n"), ::GetLastError());
			::AfxMessageBox(temp);
			return false;
		}
	}
	return true;
}

CString CSerialPortxj::getLastError() const
{
	return this->m_sErrorLast;
}

int CSerialPortxj::openComORW(CString portName)
{
	//check condition, if opened close it;
	if(!this->closeComDefORW()){
		::AfxMessageBox(_T("Can't close opening port"));
		return false;
	}
	

	m_hCom = CreateFile(portName,
				  GENERIC_WRITE|GENERIC_READ,
                  0,                    // exclusive access
                  0,//NULL,                 // no security attrs
                  OPEN_EXISTING,        // must exist for com;
                  FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OVERLAPPED, // non-overlapped I/O or synchronized I/O;
                  NULL);

	if(INVALID_HANDLE_VALUE == m_hCom){
		CString temp;
		temp.Format(_T("Open %s err: code:%d \n"), portName, ::GetLastError());
		::AfxMessageBox(temp);

		this->m_hCom = INVALID_HANDLE_VALUE;
 
		return false;
	}else{
		this->m_stCurrentPortName = portName;
	}

//	TRACE(_T("openComWriteOL ok\n"));
	return true;
}

int CSerialPortxj::serialFlush()
{
	if(m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL pc = ::FlushFileBuffers(m_hCom);
	if(!pc){
		CString temp;
		temp.Format(_T("Flush port buffers error:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}
	//TRACE(_T("Purge serial port ok \n"));

	return true;

}


int CSerialPortxj::serialBreak(void)
{
	if(m_hCom == INVALID_HANDLE_VALUE ){
		return COMM_NOT_INITIALIZED;
	}

	if (!SetCommBreak( m_hCom )){
		return COMM_ERROR_SETBREAK;
	}

	Sleep( m_ulSerBreakDelay );

	if (!ClearCommBreak(m_hCom)){
		return COMM_ERROR_CLEARBREAK;
	}

	return COMM_OK;
}

int CSerialPortxj::clearReadErr()
{

    if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
		TRACE(_T("clearReadErr err:%d\n"), ::GetLastError());
		return false;
	}

	return true;

}

int CSerialPortxj::getReadInQueSize()
{

	
    if(!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)){
		TRACE(_T("getReadInQueSize err:%d\n"), ::GetLastError());
		return false;
	}
/*	
   // only try to read number of bytes in queue
   this->m_dwReadSizeTotal = this->m_comStat.cbInQue;
   //TRACE(_T("Read in queue:%d\n"), m_dwReadSizeTotal);
   */
	return this->m_comStat.cbInQue;

}
int CSerialPortxj::setSerialPortHandle(const HANDLE hCom)
{
	if(!this->closeComDefORW()){
		return false;
	}

	this->m_hCom = hCom;
	if(m_hCom == INVALID_HANDLE_VALUE){
		TRACE(_T("m_hCom is INVALID_HANDLE_VALUE \n"));
		return false;
	}

	return true;
}
