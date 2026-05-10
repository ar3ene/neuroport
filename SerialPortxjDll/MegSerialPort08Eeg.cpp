#include "stdafx.h"
#include "MegSerialPort08Eeg.h"


CMegSerialPort08Eeg::CMegSerialPort08Eeg()
{
}


CMegSerialPort08Eeg::~CMegSerialPort08Eeg()
{
}


int CMegSerialPort08Eeg::setupCom4Eeg(const DWORD nBaudrate)
{
	if (!isOpen()) return false;

	if (m_hCom == INVALID_HANDLE_VALUE) goto failed;
	m_dcb = { 0 };
	m_dcb.DCBlength = sizeof(m_dcb);

	if (!GetCommState(m_hCom, &m_dcb)){      // get current DCB settings
		TRACE("GetCommState"); goto failed;
	}

	// update DCB rate, byte size, parity, and stop bits size
	m_dcb.DCBlength = sizeof(m_dcb);
	m_dcb.BaudRate = nBaudrate;
	m_dcb.ByteSize = 8;
	m_dcb.Parity = NOPARITY;
	m_dcb.StopBits = ONESTOPBIT;
	m_dcb.EvtChar = '\0';
	// update flow control settings
	m_dcb.fDtrControl = DTR_CONTROL_ENABLE;
	m_dcb.fRtsControl = RTS_CONTROL_ENABLE;
	m_dcb.fOutxCtsFlow = FALSE;
	m_dcb.fOutxDsrFlow = FALSE;
	m_dcb.fDsrSensitivity = FALSE;;
	m_dcb.fOutX = FALSE;
	m_dcb.fInX = FALSE;
	m_dcb.fTXContinueOnXoff = FALSE;
	m_dcb.XonChar = 0;
	m_dcb.XoffChar = 0;
	m_dcb.XonLim = 0;
	m_dcb.XoffLim = 0;
	m_dcb.fParity = FALSE; //TRUE;
	if (!SetCommState(m_hCom, &m_dcb)){     // set new state
 		TRACE("SetCommState failed"); goto failed;
	}
	if (!SetupComm(m_hCom, COM_BUFSZ_WRIT_DEFAULT, COM_BUFSZ_READ_DEFAULT)) { // set comm buffer sizes: 1024 1024
 		TRACE("SetupComm failed"); goto failed;
	}
	if (!EscapeCommFunction(m_hCom, SETDTR)){        // raise DTR
 		TRACE("EscapeCommFunction failed"); goto failed;
	}
	m_dwSetCommMask = EV_RXCHAR | EV_CTS | EV_DSR | EV_RLSD | EV_RING;
	SetCommMask(m_hCom, m_dwSetCommMask);

	return(TRUE);

failed:
	{
		char sztemp[100];
		sprintf(sztemp, "The Port %is not available. Please select another Com-Port.", m_stCurrentPortName);
		//write_logfile("COMPORT %d open failed.", port);
		TRACE(sztemp);
		//comport = sav_port;
		m_hCom = INVALID_HANDLE_VALUE;
		//connected = FALSE;
		return FALSE;
	}
}


int CMegSerialPort08Eeg::setupCom4OpenBci()
{
	if (!isOpen()) return false;
 
	SecureZeroMemory(&m_dcb, sizeof(DCB));// memset(&m_dcb, 0, sizeof(DCB));
	m_dcb.DCBlength = sizeof(DCB);//DCB  device-control block;

	if (!GetCommState(m_hCom, &m_dcb)) {      // get current DCB settings
		TRACE("GetCommState error:%d", GetLastError());
		return false;
	}

	// update DCB rate, byte size, parity, and stop bits size
	//m_dcb.DCBlength = sizeof(m_dcb);
	m_dcb.BaudRate = CBR_115200;//=115200, CBR_57600 != BAUD_115200;
	m_dcb.ByteSize = DATABITS_8;
	m_dcb.Parity = NOPARITY; // NOPARITY != PARITY_NONE
	m_dcb.StopBits = ONESTOPBIT; // ONESTOPBIT != STOPBITS_10; 

	m_dcb.fParity = FALSE; //TRUE;
	if (!SetCommState(m_hCom, &m_dcb)) {     // set new state
		TRACE("SetCommState error:%d", GetLastError()); 
		return false;
	}

	return true;
}
