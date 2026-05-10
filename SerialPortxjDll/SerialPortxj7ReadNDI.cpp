#include "stdafx.h"
#include "serialportxj7readndi.h"

CSerialPortxj7ReadNDI::CSerialPortxj7ReadNDI(void)
{
	this->initNdiParamDefault();
}

CSerialPortxj7ReadNDI::~CSerialPortxj7ReadNDI(void)
{
}

int CSerialPortxj7ReadNDI::openSerialPort4NDI(int nPort, unsigned long ulBaudRate, unsigned int uFormat, bool bRtsCts, unsigned long ulSerBreakDelay)
{
	this->m_bRtsCts = bRtsCts;
	this->m_ulSerBreakDelay = ulSerBreakDelay;
	::ZeroMemory(&this->m_dcb, sizeof(m_dcb));// = {0};

	//set up the serial port according to current default set;
	if((nPort >= 0) && (nPort < NUM_PORTNAME)){
		this->m_stCurrentPortName.Format(_T("COM%d"), nPort+1);//port and name should be added 1;
	}
	if(!this->openComDefORW()){
		return false;
	}
	//setup com
	if(!this->setSPBuff(NDI_READ_BUFFER_SIZE,NDI_WRITE_BUFFER_SIZE)){
		return false;
	}
	 // Get the current configuration.
	if (!GetCommState(this->m_hCom, &m_dcb)){
		return false;
	}
	m_dcb.BaudRate = ulBaudRate;
	if(!this->setNdiFormat(uFormat)){
		return false;
	}
	if(!this->setHardwareHandshaking(bRtsCts)){
		return false;
	}
	if(!this->setDCB(NULL)){//default;
		return false;
	}

	if(!this->setSPComTimeOuts(NULL)){
		return false;
	}

	/* Discards all characters from the output or input buffer */
	PurgeComm(m_hCom, PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);

	return true;
}

int CSerialPortxj7ReadNDI::setNdiFormat(unsigned int uFormat)
{
	if( uFormat == (unsigned int)COMM_8N1 ){
	
		this->m_dcb.fParity = 0;
		this->m_dcb.Parity = NOPARITY;
		this->m_dcb.StopBits = ONESTOPBIT;
		this->m_dcb.ByteSize = 8;
	} /* if */

	else if( uFormat == (unsigned int)COMM_8N2 )
	{
		this->m_dcb.fParity = 0;
		this->m_dcb.Parity = NOPARITY;
		this->m_dcb.StopBits = TWOSTOPBITS;
		this->m_dcb.ByteSize = 8;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_8O1 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = ODDPARITY;
		this->m_dcb.StopBits = ONESTOPBIT;
		this->m_dcb.ByteSize = 8;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_8O2 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = ODDPARITY;
		this->m_dcb.StopBits = TWOSTOPBITS;
		this->m_dcb.ByteSize = 8;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_8E1 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = EVENPARITY;
		this->m_dcb.StopBits = ONESTOPBIT;
		this->m_dcb.ByteSize = 8;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_8E2 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = EVENPARITY;
		this->m_dcb.StopBits = TWOSTOPBITS;
		this->m_dcb.ByteSize = 8;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_7N1 )
	{
		this->m_dcb.fParity = 0;
		this->m_dcb.Parity = NOPARITY;
		this->m_dcb.StopBits = ONESTOPBIT;
		this->m_dcb.ByteSize = 7;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_7N2 )
	{
		this->m_dcb.fParity = 0;
		this->m_dcb.Parity = NOPARITY;
		this->m_dcb.StopBits = TWOSTOPBITS;
		this->m_dcb.ByteSize = 7;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_7O1 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = ODDPARITY;
		this->m_dcb.StopBits = ONESTOPBIT;
		this->m_dcb.ByteSize = 7;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_7O2 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = ODDPARITY;
		this->m_dcb.StopBits = TWOSTOPBITS;
		this->m_dcb.ByteSize = 7;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_7E1 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = EVENPARITY;
		this->m_dcb.StopBits = ONESTOPBIT;
		this->m_dcb.ByteSize = 7;
	} /* else if */

	else if( uFormat == (unsigned int)COMM_7E2 )
	{
		this->m_dcb.fParity = 1;
		this->m_dcb.Parity = EVENPARITY;
		this->m_dcb.StopBits = TWOSTOPBITS;
		this->m_dcb.ByteSize = 7;
	} /* else if */
	
	else
	{
		::MessageBox(NULL,_T("Invalid COM Port Settings. Please change your settings."),
					 _T("COM Port Settings Error"),MB_ICONERROR|MB_OK|MB_SETFOREGROUND);
		return false;
	} /* else if */

	return true;
}

int CSerialPortxj7ReadNDI::initNdiParamDefault(void)
{
	m_bRtsCts = TRUE;
	m_ulSerBreakDelay = 100;  /* 100 milliseconds */
	m_hCom = INVALID_HANDLE_VALUE;
	/*
	CommTimeouts: Set COMM timeouts to allow ReadFile return immediately with
				  number of bytes read and WriteFile return after the specified 
				  timeouts.
	*/
	m_comTimeOuts.ReadIntervalTimeout = MAXWORD;
	m_comTimeOuts.ReadTotalTimeoutConstant = 0;
	m_comTimeOuts.ReadTotalTimeoutMultiplier = 0;
	m_comTimeOuts.WriteTotalTimeoutConstant = 500;
	m_comTimeOuts.WriteTotalTimeoutMultiplier = 10;

	m_nNumBytes = 0;
	m_nIndexBuffer = 0;
	memset(m_gruchInputBuffer, '\0', sizeof(m_gruchInputBuffer));
	/**/

	return true;
}

int CSerialPortxj7ReadNDI::setPort4NDI(unsigned long ulBaudRate, unsigned int uFormat, bool bRtsCts, unsigned long ulSerBreakDelay)
{
	this->m_bRtsCts = bRtsCts;
	this->m_ulSerBreakDelay = ulSerBreakDelay;
	::ZeroMemory(&this->m_dcb, sizeof(m_dcb));// = {0};
	 // Get the current configuration.
	if (!GetCommState(this->m_hCom, &m_dcb)){
		return false;
	}
	m_dcb.BaudRate = ulBaudRate;
	if(!this->setNdiFormat(uFormat)){
		return false;
	}
	if(!this->setHardwareHandshaking(bRtsCts)){
		return false;
	}
	if(!this->setDCB(NULL)){//default;
		return false;
	}

	if(!this->setSPComTimeOuts(NULL)){
		return false;
	}

	return true;
}
