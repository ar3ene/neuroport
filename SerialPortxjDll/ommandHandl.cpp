// ommandHandl.cpp : implementation file
//

#include "stdafx.h"
//#include "SerialPortxjDll.h"
#include "ommandHandl.h"

// CDigTrkCommandHandl

CDigTrkCommandHandl::CDigTrkCommandHandl()
: m_bResetHardware(false)
, m_nTrackingMode(0)
, m_bIsTracking(0)
, m_bTrackOOV(FALSE)
, m_bStopTracking(FALSE)
, m_bSystemInitialized(FALSE)
, m_bPortsActivated(FALSE)
{
	/*
	for(int i=0; i < NUM_PORTNAME; i++){
	this->m_pSerialPortxjx[i] = NULL;
	}
	*/
	/* set up com port class, start from new. */
	m_pSerialPortxjx = NULL;//new Comm32Port;/**/
	// reinitialize the com ports 
	for ( int i = 0; i < NUM_COM_PORTS; i++ ){
		bComPortOpen[i] = 0;
	}

	/* set variables */
	m_bLogToFile = m_bDateTimeStampFile = FALSE;

	ReadINIParm( "Logging Options", "Log File Name", "", MAX_PATH, m_szLogFile );
	ReadINIParm( "Logging Options", "Log To File", "", 2, &m_bLogToFile );
	ReadINIParm( "Logging Options", "Date Time Stamp", "", 2, &m_bDateTimeStampFile );

	/* variable intialization */
 	m_bClearLogFile = FALSE;
	m_bDisplayErrorsWhileTracking = FALSE;
	m_nTimeout = 3;
	this->m_nPortCurrent = -1;
	this->m_nPortsEnabled = 0;
	this->m_bClearLogFile = false;
	this->m_bDisplayErrorsWhileTracking = false;

}

CDigTrkCommandHandl::~CDigTrkCommandHandl()
{
	/*
	for(int i=0; i < NUM_PORTNAME; i++){
		if(this->m_pSerialPortxjx[i]){
			delete this->m_pSerialPortxjx[i];
			this->m_pSerialPortxjx[i] = NULL;
		}
	}
	*/
}
