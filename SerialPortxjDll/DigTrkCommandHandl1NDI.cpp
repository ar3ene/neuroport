#include "stdafx.h"
#include "digtrkcommandhandl1ndi.h"
#include "DlgSPTimeoutSelector.h"

CDigTrkCommandHandl1NDI::CDigTrkCommandHandl1NDI(void)
{
}

CDigTrkCommandHandl1NDI::~CDigTrkCommandHandl1NDI(void)
{
}

int CDigTrkCommandHandl1NDI::closeComPorts(void)
{
	/*
	 * if the COM Port is already closed no need to check to see if 
	 * we should close it
	 */
	for ( int i = 0; i < NUM_COM_PORTS; i++ )
	{
		if ( (bComPortOpen[i]) && (m_pSerialPortxjx != NULL) )
		{
			m_pSerialPortxjx->closeComDefORW();//SerialClose();
			bComPortOpen[i] = false;
			return 1;
		}/* if */
	}/* for */
	return 0;
}

int CDigTrkCommandHandl1NDI::openComPort(int nPort)
{
	/*
	 * If the COM Port is open there is no sense in re-opening it.
	 * You can still change the PARAMETERS with no problem.  This
	 * reduces the time it takes to re-initialize the System
	 */
	this->m_nPortCurrent = nPort;//keep it
	if ( bComPortOpen[nPort] ){
		return 1;
	} else{
		if ( m_pSerialPortxjx != NULL )
		{
			/* set the parameters to the defaults */
			if ( m_pSerialPortxjx->openSerialPort4NDI( nPort, 9600, COMM_8N1, FALSE, 256 ) )
			{
				bComPortOpen[nPort] = TRUE;
				return 1;
			} /* if */ 
		} /* if */
	} /* else */

	return 0;
}

int CDigTrkCommandHandl1NDI::hardWareReset(void)
{
	//int
	//	nResponse = 0,
	//	nInitTO = 3; 

	///* Check COM port */
	//if( m_pSerialPortxjx == NULL )
	//{
	//	return 0;
	//}/* if */

	///* send serial break */
	//m_pSerialPortxjx->serialBreak(); 

	//Sleep(500); /* Give the break sometime to set */
	///* get timeout parameters for reading from the com port */
	//ReadINIParm( "Communication"), "Timeout Time"), "3"), sizeof(m_nTimeout), &m_nTimeout );

	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//if (!getResponse( ))
	//{
	//	return 0;
	//}/* if */

	///* check for the RESET response */
	//nResponse = verifyResponse(m_szLastReply, TRUE);
	//if ( !checkResponse( nResponse ) )
	//{
	//	return 0;
	//}/* if */

	///*
	// * In order to support NDI enhanced Tool Interface Unit and Tool Docking Station,
	// * a time delay is recommended so that the Tool Docking Station
	// * can be recognised by the eTIU.
	// */
	//ReadINIParm( "Program Options"), "Init Timeout"), "3"), sizeof(nInitTO), &nInitTO );
	//Sleep(nInitTO * 1000);

	//if ( nResponse & REPLY_RESET )
	//{
	//	if (!systemCheckCRC( m_szLastReply ) )
	//		return REPLY_BADCRC;
	//	else
	//		return nResponse;
	//} /* if */
	//else
	//{
	//	return nResponse;
	//}/* else */

	return false;
}

int CDigTrkCommandHandl1NDI::setSystemComParms(int nBaudRate, int nDataBits, int nParity, int nStopBits, int nHardware)
{
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "COMM %d%d%d%d%d"), nBaudRate, 
	//										nDataBits, 
	//										nParity, 
	//										nStopBits, 
	//										nHardware );
	//if (sendMessage( m_szCommand, TRUE ))
	//	if (getResponse( ))
	//		return checkResponse( verifyResponse(m_szLastReply, TRUE) );

	return 0;
}

int CDigTrkCommandHandl1NDI::setCompCommParms(int nBaud, int nDataBits, int nParity, int nStop, int nFlowControl)
{
	unsigned uFormat;

	/* Check COM port */
	if( this->m_pSerialPortxjx == NULL )
	{
		return 0;
	}/* if */

	switch( nBaud )
	{
		case 0:
			nBaud = 9600;
			break;
		case 1:
			nBaud = 14400;
			break;
		case 2:
			nBaud = 19200;
			break;
		case 3:
			nBaud = 38400;
			break;
		case 4:
			nBaud = 57600;
			break;
		case 5:
			nBaud = 115200;
			break;
	} /* switch */
	
	uFormat = (nDataBits * 6) + (nParity * 2) + (nStop);
	if(this->m_pSerialPortxjx->setPort4NDI(nBaud, uFormat, nFlowControl, 256)){
		return true;

	}
	return 0;

}

int CDigTrkCommandHandl1NDI::beepSystem(int nBeeps)
{
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "BEEP %d"), nBeeps );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if ( getResponse( ) )
	//		return checkResponse( verifyResponse(m_szLastReply, TRUE) );
	//} /* if */

	return 0;
}

int CDigTrkCommandHandl1NDI::initializeSystem(void)
{
	//FILE
	//	*pfOut = NULL;

	///* get the log file option settings */
	//ReadINIParm( "Logging Options"), "Log File Name"), ""), MAX_PATH, m_szLogFile );
	//ReadINIParm( "Logging Options"), "Clear File"), ""), 2, &m_bClearLogFile );

	//if ( m_bLogToFile && m_bClearLogFile )
	//{
	//	if( m_szLogFile[0] != 0 )
	//	{
	//		pfOut = fopen(m_szLogFile,"w+t");
	//		if(pfOut == NULL)
	//		{
	//			m_bLogToFile = FALSE;
	//			//WriteINIParm( "Logging Options"), "Log To File"), m_bLogToFile );
	//			MessageBox( NULL, "Failed to open log file."), "Log File Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//			return 0;
	//		}/* if */
	//		fclose(pfOut);
	//	}
	//	else
	//	{
	//		m_bLogToFile = FALSE;
	//		//WriteINIParm( "Logging Options"), "Log To File"), m_bLogToFile );	
	//		m_bClearLogFile = FALSE;
	//		//WriteINIParm( "Logging Options"), "Clear File"), m_bClearLogFile );

	//	}/* else */
	//}/* if */

	///* clear the handle information */
	//for ( int i = 0; i < NO_HANDLES; i++ )
	//{
	//	/* EC-03-0071
	//	 sprintf( m_dtHandleInformation[i].szPhysicalPort, "" );
	//	 */
	//	memset(m_dtHandleInformation[i].szPhysicalPort, 0, 5);
	//	m_dtHandleInformation[i].HandleInfo.bInitialized = FALSE;
	//	m_dtHandleInformation[i].HandleInfo.bEnabled = FALSE;
	//} /* for */

	///* send the message */
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "INIT " );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if ( getResponse( ) )
	//		return checkResponse( verifyResponse(m_szLastReply, TRUE) );
	//} /* if */

	return 0;
}

int CDigTrkCommandHandl1NDI::setFiringRate(void)
{
	//int
	//	nFiringRate = 0;

	//ReadINIParm( "POLARIS Options"), "Activation Rate"), "0"), sizeof( nFiringRate ), &nFiringRate );

	///*  
	// * Polaris Accedo only support default rate of 20Hz (nFiringRate = 0).  
	// */
	//if ( (m_dtSystemInformation.nTypeofSystem == ACCEDO_SYSTEM) && 
	//	 (nFiringRate != 0) )
	//{
	//	nFiringRate = 0;
	//	//WriteINIParm( "POLARIS Options"), "Activation Rate"), nFiringRate );
	//}/* if */

	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "IRATE %d"), nFiringRate );			

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if ( getResponse( ) )
	//		return checkResponse( verifyResponse(m_szLastReply, TRUE) );
	//} /* if */

	return 0;
}

int CDigTrkCommandHandl1NDI::getSystemInfo(void)
{
	//int
	//	nHexResponse = 0,
	//	i = 0;

	///* version Information */
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "VER 4" );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if ( !getResponse( ) )
	//	{
	//		return 0;
	//	}/* if */

	//	if ( !checkResponse(verifyResponse(m_szLastReply, TRUE)))
	//	{
	//		return 0;
	//	}/* if */
	//	
	//	if ( !strncmp( m_szLastReply, "POLARIS"), 7 )||
	//		 !strncmp( m_szLastReply, "polaris"), 7 )||
	//		 !strncmp( m_szLastReply, "Polaris"), 7 ) )
	//	{
	//		if ( strstr( m_szLastReply, "ACCEDO" ) )
	//		{
	//			m_dtSystemInformation.nTypeofSystem = ACCEDO_SYSTEM;
	//		}
	//		else
	//		{
	//			m_dtSystemInformation.nTypeofSystem = POLARIS_SYSTEM;
	//		}/* else */
	//	}
	//	else if ( !strncmp( m_szLastReply, "AURORA"), 6 )||
	//		 !strncmp( m_szLastReply, "aurora"), 6 )||
	//		 !strncmp( m_szLastReply, "Aurora"), 6 ) )
	//	{
	//		m_dtSystemInformation.nTypeofSystem = AURORA_SYSTEM;
	//	}
	//	else
	//	{
	//		return 0;
	//	}/* else */

	//	sprintf( m_dtSystemInformation.szVersionInfo, m_szLastReply );
	//	/* EC-03-0071 */
	//	m_dtSystemInformation.szVersionInfo[strlen(m_dtSystemInformation.szVersionInfo) - 5] = 0;
	//} /* if */

	//if ( (m_dtSystemInformation.nTypeofSystem == POLARIS_SYSTEM) ||
	//	 (m_dtSystemInformation.nTypeofSystem == ACCEDO_SYSTEM) )
	//{
	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "SFLIST 00" );
	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE)))
	//			return 0;
	//		/* supported features summary list */
	//		nHexResponse = uASCIIToHex( m_szLastReply, 8 );
	//		m_dtSystemInformation.bActivePortsAvail = (0x01 & nHexResponse ? 1 : 0);
	//		m_dtSystemInformation.bPassivePortsAvail = (0x02 & nHexResponse ? 1 : 0);
	//		m_dtSystemInformation.bMultiVolumeParms = (0x04 & nHexResponse ? 1 : 0);
	//		m_dtSystemInformation.bTIPSensing = (0x08 & nHexResponse ? 1 : 0);
	//		m_dtSystemInformation.bActiveWirelessAvail = (0x10 & nHexResponse ? 1 : 0);
	//		m_dtSystemInformation.bMagneticPortsAvail = (0x8000 & nHexResponse ? 1 : 0);
	//		m_dtSystemInformation.bFieldGeneratorAvail = (0x40000 & nHexResponse ? 1 : 0);
	//	} /* if */

	//	sprintf( m_szCommand, "SFLIST 01" );
	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		/* number of active ports */
	//		m_dtSystemInformation.nNoActivePorts = uASCIIToHex( &m_szLastReply[0], 1 );
	//	} /* if */

	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "SFLIST 02" );
	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		/* number of passive ports */
	//		m_dtSystemInformation.nNoPassivePorts = uASCIIToHex( &m_szLastReply[0], 1 );
	//	} /* if */

	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "SFLIST 04" );
	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		/* number of active tool ports supporting TIP detection */
	//		m_dtSystemInformation.nNoActTIPPorts = uASCIIToHex( &m_szLastReply[0], 1 );
	//	} /* if */

	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "SFLIST 05" );
	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		/* number of active wireless ports */
	//		m_dtSystemInformation.nNoActWirelessPorts = uASCIIToHex( &m_szLastReply[0], 1 );
	//	} /* if */

	//} /* if */
	//else
	//{
	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "SFLIST 10" );
	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		/* number of magnetic ports */
	//		m_dtSystemInformation.nNoMagneticPorts = uASCIIToHex( &m_szLastReply[0], 2 );
	//	} /* if */

	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "SFLIST 12" );
	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		/* number of FGs */
	//		m_dtSystemInformation.nNoFGCards = uASCIIToHex( &m_szLastReply[0], 1 );
	//		m_dtSystemInformation.nNoFGs = uASCIIToHex( &m_szLastReply[1], 1 );
	//	} /* if */

	//	/* EC-03-0071 
	//	 * - Add VER 7 and VER 8 commands
	//	 */
	//	/* Field Generator Version Information */
	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "VER 7" );

	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//		{
	//			return 0;
	//		}/* if */

	//		if ( !checkResponse(verifyResponse(m_szLastReply, TRUE)))
	//		{
	//			return 0;
	//		}/* if */
	//		
	//		strcat( m_dtSystemInformation.szVersionInfo, "\n" );
	//		strcat( m_dtSystemInformation.szVersionInfo, m_szLastReply );
	//		m_dtSystemInformation.szVersionInfo[strlen(m_dtSystemInformation.szVersionInfo) - 5] = 0;
	//	} /* if */

	//	/* SIU Version Information */
	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "VER 8" );

	//	if(sendMessage( m_szCommand, TRUE ))
	//	{
	//		if ( !getResponse( ) )
	//		{
	//			return 0;
	//		}/* if */

	//		if ( !checkResponse(verifyResponse(m_szLastReply, TRUE)))
	//		{
	//			return 0;
	//		}/* if */
	//		
	//		strcat( m_dtSystemInformation.szVersionInfo, "\n" );
	//		strcat( m_dtSystemInformation.szVersionInfo, m_szLastReply );
	//		m_dtSystemInformation.szVersionInfo[strlen(m_dtSystemInformation.szVersionInfo) - 5] = 0;
	//	} /* if */
	//} /* else */

	return 1;
}

int CDigTrkCommandHandl1NDI::initializeAllPorts(void)
{
	//int
	//	i = 0,
	//	nRet = 0,
	//	nPhysicalPorts = 0,
	//	nNoHandles = 0,
	//	nHandle = 0,
	//	n = 0;
	//char
	//	pszINISection[25],
	//	pszPortID[8],
	//	pszROMFileName[MAX_PATH],
	//	szHandleList[MAX_REPLY_MSG],
	//	szErrorMessage[50];

	//// passive
	//for ( i = 0; i < m_dtSystemInformation.nNoPassivePorts; i++ )
	//{
	//	/* load the ROM if one is specified */
	//	sprintf( pszPortID, "Port %c"), (i + 65) );
	//	ReadINIParm( "POLARIS SROM Image Files"), pszPortID, ""), MAX_PATH, pszROMFileName );
	//	if ( *pszROMFileName )
	//	{
	//		sprintf( pszPortID, "%02c"), (i + 65 ) );
	//		loadVirtualSROM( pszROMFileName, pszPortID, TRUE );
	//	} /* if */
	//} /* for */

	//do
	//{
	//	n = 0;
	//	/* get the handles that need to be initialized */
	//	memset(m_szCommand, 0, sizeof(m_szCommand));
	//	sprintf( m_szCommand, "PHSR 02" );

	//	if (!sendMessage( m_szCommand, TRUE ))
	//		return 0;

	//	if (!getResponse( ))
	//		return 0;

	//	if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//		return 0;

	//	sprintf( szHandleList, m_szLastReply );
	//	nNoHandles = uASCIIToHex( &m_szLastReply[n], 2 );
	//	n+=2;

	//	if ( nNoHandles > 0 )
	//	{
	//		// active
	//		nPhysicalPorts = (m_dtSystemInformation.nNoActivePorts > 0 ?
	//						  m_dtSystemInformation.nNoActivePorts :
	//						  m_dtSystemInformation.nNoMagneticPorts > 0 ?
	//						  m_dtSystemInformation.nNoMagneticPorts : 0);

	//		if ( m_dtSystemInformation.nNoActivePorts == 4 )
	//			nPhysicalPorts = 12;

	//		sprintf( pszINISection, m_dtSystemInformation.nNoActivePorts > 0 ?
	//								"POLARIS SROM Image Files\0" :
	//								m_dtSystemInformation.nNoMagneticPorts > 0 ?
	//								"AURORA SROM Image Files\0" : "" );

	//		for ( i = 0; i < nPhysicalPorts; i++ )
	//		{
	//			/* if the tool has a ROM defined load it, if TTCFG is defined, load that */
	//			sprintf( pszPortID, "Port %d"), i+1 );
	//			ReadINIParm( pszINISection, pszPortID, ""), MAX_PATH, pszROMFileName );
	//			if ( *pszROMFileName )
	//			{
	//				sprintf( pszPortID, "%02d"), i+1 );
	//				if (!strncmp(pszROMFileName, "TTCFG"), 5 ))
	//					loadTTCFG( pszPortID );
	//				else
	//					loadVirtualSROM( pszROMFileName, pszPortID, FALSE );
	//				nHandle = getHandleForPort( pszPortID );
	//				if ( nHandle != 0 )
	//				{
	//					if (!initializeHandle( nHandle ))
	//					{
	//						/* Inform user which port fails on PINIT */
	//						sprintf(szErrorMessage, "Port %s could not be initialized.\n"
	//						"Check your SROM image file settings."), pszPortID );
	//						MessageBox( NULL,  szErrorMessage,
	//						"PINIT ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//						return 0;
	//					}/* if */
	//				} /* if */
	//			} /* if */
	//		} /* for */

	//		for ( int i = 0; i < nNoHandles; i++ )
	//		{
	//			nHandle = uASCIIToHex( &szHandleList[n], 2 );
	//			if ( !getPortInformation( nHandle ) )
	//				return 0;

	//			if ( !m_dtHandleInformation[nHandle].HandleInfo.bInitialized )
	//			{
	//				if (!initializeHandle( nHandle ))
	//				{
	//					/* Inform user which port fails on PINIT */
	//					sprintf(szErrorMessage, "Port %s could not be initialized.\n"
	//					"Check your SROM image file settings."), m_dtHandleInformation[nHandle].szPhysicalPort );
	//					MessageBox( NULL,  szErrorMessage,
	//					"PINIT ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//					return 0;
	//				}/* if */
	//				n+=5;
	//			} /* if */
	//		} /* for */
	//	} /* if */
	//	/* do this until there are no new handles */
	//}while( nNoHandles > 0 );

	return 1;

}

int CDigTrkCommandHandl1NDI::initializeHandle( int nHandle )
{
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "PINIT %02X"), nHandle );
	//if ( !sendMessage( m_szCommand, TRUE ))
	//	return 0;
	//if ( !getResponse() )
	//	return 0;

	//if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//{
	//	return 0;
	//} /* if */
	//m_dtHandleInformation[nHandle].HandleInfo.bInitialized = TRUE;

	return 1;
}

int CDigTrkCommandHandl1NDI::enableAllPorts(void)
{
	//int
	//	nNoHandles = 0,
	//	nPortHandle = 0,
	//	n = 0;
	//char
	//	szHandleList[MAX_REPLY_MSG];

	//m_nPortsEnabled = 0;
	///* get all the ports that need to be enabled */
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "PHSR 03" );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if (!getResponse( ))
	//		return 0;

	//	if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//		return 0;

	//	sprintf( szHandleList, m_szLastReply );
	//	nNoHandles = uASCIIToHex( &szHandleList[n], 2 );
	//	n+=2;

	//	for ( int i = 0; i < nNoHandles; i++ )
	//	{
	//		nPortHandle = uASCIIToHex( &szHandleList[n], 2 );
	//		memset(m_szCommand, 0, sizeof(m_szCommand));
	//		sprintf( m_szCommand, "PENA %02X%c"), nPortHandle, 'D' );
	//		n+=5;
	//		if (!sendMessage( m_szCommand, TRUE ))
	//			return 0;
	//		if ( !getResponse() )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		getPortInformation( nPortHandle );
	//		m_nPortsEnabled++;
	//	} /* for */
	//	return 1;
	//} /* if */
	return 0;

}

int CDigTrkCommandHandl1NDI::nEnableOnePorts(int nPortHandle)
{
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "PENA %02X%c"), nPortHandle, 'D' );
	//if (!sendMessage( m_szCommand, TRUE ))
	//	return 0;
	//if ( !getResponse() )
	//	return 0;
	//if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//	return 0;
	//getPortInformation( nPortHandle );
	return 1;
}

int CDigTrkCommandHandl1NDI::disablePort(int nPortHandle)
{
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "PDIS %02X"), nPortHandle );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if ( !getResponse( ) )
	//		return 0;
	//	if (checkResponse( verifyResponse(m_szLastReply, TRUE) ))
	//	{
	//		getPortInformation(nPortHandle);
	//		return 1;
	//	} /* if */
	//} /* if */

	return 0;
}

int CDigTrkCommandHandl1NDI::activateAllPorts(void)
{
	if (!freePortHandles())
		return 0;

	if (!initializeAllPorts())
		return 0;

	if (!enableAllPorts())
		return 0;

	return 1;
}

int CDigTrkCommandHandl1NDI::loadVirtualSROM(char* pszFileName, char* pszPhysicalPortID, bool bPassive)
{
//	FILE
//	    *pFileHandle = NULL;
//	int
//		nRet = 0,
//		nHandle = 0,
//		nBytes = 0,
//		nCnt = 0,
//		i = 0,
//		n = 0;
//	static TCHAR
//        gruchBuff[ 1024 ];
//	char
//		cMessage[256];
//
//
//	if ( !*pszFileName )
//		return 0;
//
//	if ( bPassive )
//	{
//		for ( i = 0; i < NO_HANDLES; i++ )
//		{
//			if ( !strncmp( m_dtHandleInformation[i].szPhysicalPort, pszPhysicalPortID, 2 ) )
//				return 0;
//		}
//		/* if passive we need a port handle */
//		memset(m_szCommand, 0, sizeof(m_szCommand));
//		sprintf( m_szCommand, "PHRQ ********01%s**"), pszPhysicalPortID ); 
//		if (!sendMessage( m_szCommand, TRUE ))
//			return 0;
//
//		if (!getResponse( ))
//			return 0;
//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE)))
//			return 0;
//		nHandle = uASCIIToHex(&m_szLastReply[n], 2);
//		if ( m_dtHandleInformation[nHandle].HandleInfo.bInitialized == 1 )
//			return 0;
//	}/* if */
//	else
//	{
//		/* if active a handle has already been assigned */
//		nHandle = getHandleForPort( pszPhysicalPortID );
//		if ( nHandle == 0 || m_dtHandleInformation[nHandle].HandleInfo.bInitialized == 1 )
//			return 0;
//	}/* else */
//
//    if( !(pFileHandle = fopen( pszFileName, "rb" )) )
//    {
//		return 0;
//    } /* if */
//
//    if( (nBytes = fread( gruchBuff, 1, sizeof(gruchBuff), pFileHandle )) < 1 )
//    {
//		sprintf(cMessage, "Unable to read ROM image file %s."), pszFileName );
//			MessageBox( NULL, cMessage, "SROM Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND);
//        goto cleanup;
//    } /* if */
//
//    for( nCnt = 0; nCnt < nBytes; )
//    {
//		/*
//		 * write the data to the tool description section of 
//		 * the virtual SROM on a per port basis
//		 */
//		memset(m_szCommand, 0, sizeof(m_szCommand));
//        sprintf( m_szCommand, "PVWR:%02X%04X"), nHandle, nCnt );
//
//        for( i = 0; i < 64; i++, nCnt++ )
//        {
//			/* (plus eleven for the PVWR:XX0000 ) */
//            sprintf( m_szCommand + 11 + 2 * i, "%02X"), gruchBuff[nCnt] ); 
//        } /* for */
//		int n = strlen( m_szCommand );
//        if (!sendMessage( m_szCommand, TRUE ))
//			goto cleanup;
//
//		if (!getResponse( ))
//        {
//			sprintf(cMessage, "Failed writing to virtual port %s."), pszPhysicalPortID );
//				MessageBox( NULL, cMessage, "SROM Image Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND);
//            goto cleanup;
//		} /* if */
//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE)))
//        {
//            goto cleanup;
//		} /* if */
//    } /* for */
//
//cleanup:
//    if( !(fclose( pFileHandle ) ) )
//		return 0;
//
	return 1;

}

int CDigTrkCommandHandl1NDI::loadTTCFG(char* pszPortID)
{
//	int
//		nPortHandle = 0;
//
//	/* get the handle for the port */
//	nPortHandle = getHandleForPort( pszPortID );
//	if ( nPortHandle == 0 )
//		return 0;
//
//	memset(m_szCommand, 0, sizeof(m_szCommand));
//	sprintf( m_szCommand, "TTCFG %02X"), nPortHandle );
//	if ( sendMessage( m_szCommand, TRUE ) )
//	{
//		if ( getResponse() )
//			return( checkResponse( verifyResponse(m_szLastReply, TRUE)));
//	} /* if */
//	return 0;	
//}
//
//int CDigTrkCommandHandl1NDI::getHandleForPort(char* pszPortID)
//{
//	int
//		nPortHandle = 0,
//		nNoHandles = 0,
//		n = 0;
//	char
//		szHandleList[MAX_REPLY_MSG];
//
//	memset(m_szCommand, 0, sizeof(m_szCommand));
//	sprintf( m_szCommand, "PHSR 00" );
//
//	if ( sendMessage( m_szCommand, TRUE ) )
//	{
//		if ( getResponse() )
//			if (!checkResponse( verifyResponse(m_szLastReply, TRUE )))
//				return 0;
//	} /* if */
//
//	sprintf(szHandleList, m_szLastReply);
//	nNoHandles = uASCIIToHex( &szHandleList[n], 2 );
//	n+=2;
//
//	for ( int i = 0; i < nNoHandles; i++ )
//	{
//		/* for all the handles, get their physical location with PHINF */
//		nPortHandle = uASCIIToHex(&szHandleList[n], 2);
//		n+=5;
//		getPortInformation(nPortHandle);
//		/* if the physical location match pszPortID, return the handle */
//		if ( !strncmp(m_dtHandleInformation[nPortHandle].szPhysicalPort, pszPortID, 2) )
//			return nPortHandle;
//	} /* for */
//
	return 0;
}

int CDigTrkCommandHandl1NDI::freePortHandles(void)
{
	//int
	//	nNoHandles = 0,
	//	nHandle = 0,
	//	n = 0;
	//char
	//	szHandleList[MAX_REPLY_MSG];

	///* get all the handles that need freeing */
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "PHSR 01" );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if (!getResponse( ))
	//		return 0;
	//	if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//		return 0;

	//	sprintf(szHandleList, m_szLastReply);
	//	nNoHandles = uASCIIToHex(&szHandleList[n], 2);
	//	n+=2;
	//	for ( int i = 0; i < nNoHandles; i++ )
	//	{
	//		nHandle = uASCIIToHex( &szHandleList[n], 2 );
	//		memset(m_szCommand, 0, sizeof(m_szCommand));
	//		sprintf( m_szCommand, "PHF %02X"), nHandle);
	//		n+=5;
	//		if (!sendMessage( m_szCommand, TRUE ))
	//			return 0;
	//		if ( !getResponse() )
	//			return 0;
	//		if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
	//			return 0;
	//		m_dtHandleInformation[nHandle].HandleInfo.bInitialized = FALSE;
	//		m_dtHandleInformation[nHandle].HandleInfo.bEnabled = FALSE;
	//		/* EC-03-0071 */
	//		memset(m_dtHandleInformation[nHandle].szPhysicalPort, 0, 5);
	//	} /* for */
	//	return 1;
	//} /* if */

	return 0;
}

int CDigTrkCommandHandl1NDI::getPortInformation(int nPortHandle)
{
	//unsigned int
	//	uASCIIConv = 0; 
	//char
	//	*pszPortInformation = NULL;

	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "PHINF %02X0021"), nPortHandle );

	//if ( sendMessage( m_szCommand, TRUE ) )
	//{
	//	if ( getResponse() )
	//	{
	//		if ( !checkResponse( verifyResponse(m_szLastReply, TRUE )))
	//			return 0;

	//		pszPortInformation = m_szLastReply;

	//		strncpy( m_dtHandleInformation[nPortHandle].szToolType, pszPortInformation, 8 );
	//		m_dtHandleInformation[nPortHandle].szToolType[8] = '\0';
	//		pszPortInformation+=8;
	//		strncpy( m_dtHandleInformation[nPortHandle].szManufact, pszPortInformation, 12 );
	//		m_dtHandleInformation[nPortHandle].szManufact[12] = '\0';
	//		pszPortInformation+=12;
	//		strncpy( m_dtHandleInformation[nPortHandle].szRev, pszPortInformation, 3 );
	//		m_dtHandleInformation[nPortHandle].szRev[3] = '\0';
	//		pszPortInformation+=3;
	//		strncpy( m_dtHandleInformation[nPortHandle].szSerialNo, pszPortInformation, 8 );
	//		m_dtHandleInformation[nPortHandle].szSerialNo[8] = '\0';
	//		pszPortInformation+=8;
	//		uASCIIConv = uASCIIToHex( pszPortInformation, 2 );
	//		pszPortInformation+=2;
	//		m_dtHandleInformation[nPortHandle].HandleInfo.bToolInPort = ( uASCIIConv & 0x01 ? 1 : 0 );
	//		m_dtHandleInformation[nPortHandle].HandleInfo.bGPIO1 = ( uASCIIConv & 0x02 ? 1 : 0 );
	//		m_dtHandleInformation[nPortHandle].HandleInfo.bGPIO2 = ( uASCIIConv & 0x04 ? 1 : 0 );
	//		m_dtHandleInformation[nPortHandle].HandleInfo.bGPIO3 = ( uASCIIConv & 0x08 ? 1 : 0 );
	//		m_dtHandleInformation[nPortHandle].HandleInfo.bInitialized = ( uASCIIConv & 0x10 ? 1 : 0 );
	//		m_dtHandleInformation[nPortHandle].HandleInfo.bEnabled = ( uASCIIConv & 0x20 ? 1 : 0 );
	//		m_dtHandleInformation[nPortHandle].HandleInfo.bTIPCurrentSensing = ( uASCIIConv & 0x80 ? 1 : 0 );

	//		pszPortInformation+=10;
	//		strncpy( m_dtHandleInformation[nPortHandle].szPhysicalPort, pszPortInformation, 2 );
	//		/* EC-03-0071
	//		m_dtHandleInformation[nPortHandle].szPhysicalPort[2] = '\0';
	//		 */
	//		pszPortInformation+=2;
	//		strncpy( m_dtHandleInformation[nPortHandle].szChannel, pszPortInformation, 2 );
	//		m_dtHandleInformation[nPortHandle].szChannel[2] = '\0';
	//		if ( !strncmp( m_dtHandleInformation[nPortHandle].szChannel, "01"), 2 ) )
	//		{
	//			/* EC-03-0071
	//			strncat(m_dtHandleInformation[nPortHandle].szPhysicalPort, "-b"), 2 );
	//			 */
	//			strncpy(&m_dtHandleInformation[nPortHandle].szPhysicalPort[2], "-b"), 2 );
	//			for ( int i = 0; i < NO_HANDLES; i++ )
	//			{
	//				if ( strncmp( m_dtHandleInformation[i].szPhysicalPort, m_dtHandleInformation[nPortHandle].szPhysicalPort, 4 ) &&
	//					 !strncmp( m_dtHandleInformation[i].szPhysicalPort, m_dtHandleInformation[nPortHandle].szPhysicalPort, 2 ) )
	//					/* EC-03-0071
	//					strncat(m_dtHandleInformation[i].szPhysicalPort, "-a"), 2 );
	//					 */
	//					strncpy(&m_dtHandleInformation[i].szPhysicalPort[2], "-a"), 2 );
	//			} /* for */
	//		} /* if */
	//	} /* if */
	//	else
	//		return 0;
	//} /* if */

	return 1;
}

int CDigTrkCommandHandl1NDI::startTracking(void)
{
	//ReadINIParm( "Reporting Options"), "Report While Tracking"), "1"), 2, &m_bDisplayErrorsWhileTracking );

	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "TSTART " );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	getResponse( );
	//	return checkResponse( verifyResponse(m_szLastReply, TRUE) );
	//} /* if */

	return 0;
}

int CDigTrkCommandHandl1NDI::getTXTransforms(bool bReturnOOV)
{
//	int
//		nReplyMode = 0x0001,
//		nNoHandles = 0,
//		nHandle = 0,
//		nRet = 0;
//	unsigned int
//		unHandleStatus = 0,
//		unSystemStatus = 0;
//	bool
//		bDisabled = FALSE;
//	char
//		*pszTransformInfo = NULL;
//
//	/* report in volume only or out of volume as well */
//	nReplyMode = bReturnOOV ? 0x0801 : 0x0001;
//
//	memset(m_szCommand, 0, sizeof(m_szCommand));
//	sprintf( m_szCommand, "TX %04X"), nReplyMode );
//
//	if(sendMessage( m_szCommand, TRUE ))
//	{
//		if (!getResponse( ))
//		{
//			return 0;
//		}/* if */
//
//		if ( m_bDisplayErrorsWhileTracking )
//		{
//			if (!checkResponse(verifyResponse(m_szLastReply, TRUE )))
//				return 0;
//		}
//		else
//		{
//			if (!verifyResponse( m_szLastReply, FALSE ))
//				return 0;
//		}/* else */
//
//		/* TX Parsing Routines */
//		pszTransformInfo = m_szLastReply;
//
//		nNoHandles = uASCIIToHex( pszTransformInfo, 2 );
//		pszTransformInfo+=2;
//
//		for ( int i = 0; i < nNoHandles; i++ )
//		{
//			nHandle = uASCIIToHex( pszTransformInfo, 2 );
//			pszTransformInfo+=2;
//
//			bDisabled = FALSE;
//
//			if ( strlen( pszTransformInfo ) < 18 )
//				return 0;
//
//			if( !strncmp( pszTransformInfo, "MISSING"), 7 ) ||
//				!strncmp( pszTransformInfo, "DISABLED"), 8 ) || 
//				!strncmp( pszTransformInfo, "UNOCCUPIED"), 10 ))
//			{
//				if ( !strncmp( pszTransformInfo, "UNOCCUPIED"), 10 ))
//				{
//					
//					m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_UNOCCUPIED;
//					pszTransformInfo+=10;					
//					bDisabled = TRUE;
//				} /* if */
//				else if ( !strncmp( pszTransformInfo, "DISABLED"), 8 ))
//				{
//					m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_DISABLED;
//					pszTransformInfo+=8;
//					bDisabled = TRUE;
//				} /* else if */
//				else
//				{
//					m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_MISSING;
//					pszTransformInfo+=7;
//				} /* else */
//				m_dtHandleInformation[nHandle].Xfrms.rotation.q0 =
//				m_dtHandleInformation[nHandle].Xfrms.rotation.qx =
//				m_dtHandleInformation[nHandle].Xfrms.rotation.qy =
//				m_dtHandleInformation[nHandle].Xfrms.rotation.qz =
//				m_dtHandleInformation[nHandle].Xfrms.translation.x =
//				m_dtHandleInformation[nHandle].Xfrms.translation.y =
//				m_dtHandleInformation[nHandle].Xfrms.translation.z =
//				m_dtHandleInformation[nHandle].Xfrms.fError = BAD_FLOAT;
//			} /* if */
//			else
//			{
//
//				m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_VALID;
//				if (!bExtractValue( pszTransformInfo, 6, 10000., 
//									&m_dtHandleInformation[nHandle].Xfrms.rotation.q0 ) ||
//					!bExtractValue( pszTransformInfo + 6, 6, 10000., 
//									&m_dtHandleInformation[nHandle].Xfrms.rotation.qx ) ||
//					!bExtractValue( pszTransformInfo + 12, 6, 10000., 
//									&m_dtHandleInformation[nHandle].Xfrms.rotation.qy ) ||
//					!bExtractValue( pszTransformInfo + 18, 6, 10000., 
//									&m_dtHandleInformation[nHandle].Xfrms.rotation.qz ) ||
//					!bExtractValue( pszTransformInfo + 24, 7, 100., 
//									&m_dtHandleInformation[nHandle].Xfrms.translation.x ) ||
//					!bExtractValue( pszTransformInfo + 31, 7, 100., 
//									&m_dtHandleInformation[nHandle].Xfrms.translation.y ) ||
//					!bExtractValue( pszTransformInfo + 38, 7, 100., 
//									&m_dtHandleInformation[nHandle].Xfrms.translation.z ) ||
//					!bExtractValue( pszTransformInfo + 45, 6, 10000., 
//									&m_dtHandleInformation[nHandle].Xfrms.fError ) )
//				{
//					m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_MISSING;
//					return 0;
//				} /* if */
//				else
//				{
//					pszTransformInfo+=51;
//					/*TRACE(_T("h:%d,%f %f %f \n"),nHandle,m_dtHandleInformation[nHandle].Xfrms.translation.x,
//m_dtHandleInformation[nHandle].Xfrms.translation.y, m_dtHandleInformation[nHandle].Xfrms.translation.z);*/
//			} /* else */
//			} /* else */		
//			/*get handle status...*/
//			if ( !bDisabled )
//			{
//				unHandleStatus = uASCIIToHex( pszTransformInfo, 8 );
//				pszTransformInfo+=8;
//				m_dtHandleInformation[nHandle].HandleInfo.bToolInPort = ( unHandleStatus & 0x01 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bGPIO1 = ( unHandleStatus & 0x02 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bGPIO2 = ( unHandleStatus & 0x04 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bGPIO3 = ( unHandleStatus & 0x08 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bInitialized = ( unHandleStatus & 0x10 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bEnabled = ( unHandleStatus & 0x20 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bOutOfVolume = ( unHandleStatus & 0x40 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bPartiallyOutOfVolume = ( unHandleStatus & 0x80 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bDisturbanceDet = ( unHandleStatus & 0x200 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bSignalTooSmall = ( unHandleStatus & 0x400 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bSignalTooBig = ( unHandleStatus & 0x800 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bProcessingException = ( unHandleStatus & 0x1000 ? 1 : 0 );
//				m_dtHandleInformation[nHandle].HandleInfo.bHardwareFailure = ( unHandleStatus & 0x2000 ? 1 : 0 );
//
//				/*get frame number...*/
//				m_dtHandleInformation[nHandle].Xfrms.ulFrameNumber = 
//					uASCIIToHex( pszTransformInfo, 8 );
//				pszTransformInfo+=8;
//			} /* if */
//			pszTransformInfo++; /*for the carriage return*/
//		} /* for */
//
//		unSystemStatus = uASCIIToHex( pszTransformInfo, 4 );
//		m_dtSystemInformation.bCommunicationSyncError = ( unSystemStatus & 0x01 ? 1 : 0 );
//		m_dtSystemInformation.bTooMuchInterference = ( unSystemStatus & 0x02 ? 1 : 0 );
//		m_dtSystemInformation.bSystemCRCError = ( unSystemStatus & 0x04 ? 1 : 0 );
//		m_dtSystemInformation.bRecoverableException = ( unSystemStatus & 0x08 ? 1 : 0 );
//		m_dtSystemInformation.bHardwareFailure = ( unSystemStatus & 0x10 ? 1 : 0 );
//		m_dtSystemInformation.bHardwareChange = ( unSystemStatus & 0x20 ? 1 : 0 );
//		m_dtSystemInformation.bPortOccupied = ( unSystemStatus & 0x40 ? 1 : 0 );
//		m_dtSystemInformation.bPortUnoccupied = ( unSystemStatus & 0x80 ? 1 : 0 );
//
//	} /* if */
	return 1;
}

int CDigTrkCommandHandl1NDI::getBXTransforms(bool bReturnOOV)
{
	//int
	//	nReplyMode = 0x0001,
	//	nReplySize = 0,
	//	nSpot = 0,
	//	nNoHandles = 0,
	//	nHandle = 0,
	//	nRet  = 0;
	//unsigned int
	//	unSystemStatus = 0,
	//	uTransStatus = 0,
	//	unHandleStatus = 0,
	//	uHeaderCRC = 0,
	//	uBodyCRC = 0,
	//	uCalcCRC = 0;
	//char
	//	*pszTransformInfo = NULL;

	///* set reply mode depending on bReturnOOV */
	//nReplyMode = bReturnOOV ? 0x0801 : 0x0001;
	//
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "BX %04X"), nReplyMode );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	if (!getBinaryResponse( ))
	//	{
	//		return 0;
	//	}/* if */

	//	if ( m_bDisplayErrorsWhileTracking )
	//	{
	//		if (!checkResponse(verifyResponse( m_szLastReply, TRUE )))
	//			return 0;
	//	}
	//	else
	//	{
	//		if (!verifyResponse( m_szLastReply, FALSE ))
	//			return 0;
	//	}/* else */

	//	pszTransformInfo = m_szLastReply;
	//	uCalcCRC = systemGetCRC(m_szLastReply, 4 );

	//	/* check for preamble ( A5C4 ) */
 //       while(((pszTransformInfo[0]&0xff)!=0xc4))
	//	{
 //           pszTransformInfo++;
	//	}/* while */

	//	if ( (pszTransformInfo[0]&0xff)!=0xc4 || (pszTransformInfo[1]&0xff)!=0xa5 )
	//	{
	//		return REPLY_INVALID;
	//	}/* if */

	//	/* parse the header */
 //       nSpot+=2;
	//	nReplySize = nGetHex2(&pszTransformInfo[nSpot]);
 //       nSpot+=2;
	//	uHeaderCRC = nGetHex2(&pszTransformInfo[nSpot]); 
 //       nSpot+=2;

	//	if ( uCalcCRC != uHeaderCRC )
	//	{
	//		if ( m_bDisplayErrorsWhileTracking )
	//			checkResponse( REPLY_BADCRC ); /* display the Bad CRC error message */
	//		return REPLY_BADCRC;
	//	} /* if */

	//	nNoHandles = nGetHex1(&pszTransformInfo[nSpot]);
	//	nSpot++;

	//	for ( int i = 0; i < nNoHandles; i++ )
	//	{
	//		nHandle = nGetHex1(&pszTransformInfo[nSpot]);
	//		nSpot++;

	//		uTransStatus = nGetHex1(&pszTransformInfo[nSpot]);
	//		nSpot++;

	//		if ( uTransStatus == 1 ) /* one means that the transformation was returned */
	//		{
	//			/* parse out the individual components by converting binary to floats */
	//			m_dtHandleInformation[nHandle].Xfrms.rotation.q0 = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.rotation.qx = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.rotation.qy = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.rotation.qz = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.translation.x = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.translation.y = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.translation.z = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.fError = fGetFloat(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			unHandleStatus = nGetHex4(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.ulFrameNumber = nGetHex4(&pszTransformInfo[nSpot]);
	//			nSpot+=4;
	//			m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_VALID;
	//		} /* if */

	//		if ( uTransStatus == 2 || uTransStatus == 4 ) /* 2 means the tool is missing and */
	//													  /* 4 means DISABLED */
	//		{
	//			/*
	//			 * no transformation information is returned but the port status and time
	//			 * are return
	//			 */
	//			if ( uTransStatus == 2 )
	//			{
	//				unHandleStatus = nGetHex4(&pszTransformInfo[nSpot]);
	//				nSpot+=4;
	//				m_dtHandleInformation[nHandle].Xfrms.ulFrameNumber = nGetHex4(&pszTransformInfo[nSpot]);
	//				nSpot+=4;
	//				m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_MISSING;
	//			} /* if */
	//			else
	//				m_dtHandleInformation[nHandle].Xfrms.ulFlags = TRANSFORM_DISABLED;

	//			m_dtHandleInformation[nHandle].Xfrms.rotation.q0 =
	//			m_dtHandleInformation[nHandle].Xfrms.rotation.qx =
	//			m_dtHandleInformation[nHandle].Xfrms.rotation.qy =
	//			m_dtHandleInformation[nHandle].Xfrms.rotation.qz =
	//			m_dtHandleInformation[nHandle].Xfrms.translation.x =
	//			m_dtHandleInformation[nHandle].Xfrms.translation.y =
	//			m_dtHandleInformation[nHandle].Xfrms.translation.z =
	//			m_dtHandleInformation[nHandle].Xfrms.fError = BAD_FLOAT;
	//		}/* if */

	//		if ( uTransStatus == 1 || uTransStatus == 2 )
	//		{
	//			m_dtHandleInformation[nHandle].HandleInfo.bToolInPort = ( unHandleStatus & 0x01 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bGPIO1 = ( unHandleStatus & 0x02 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bGPIO2 = ( unHandleStatus & 0x04 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bGPIO3 = ( unHandleStatus & 0x08 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bInitialized = ( unHandleStatus & 0x10 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bEnabled = ( unHandleStatus & 0x20 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bOutOfVolume = ( unHandleStatus & 0x40 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bPartiallyOutOfVolume = ( unHandleStatus & 0x80 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bDisturbanceDet = ( unHandleStatus & 0x200 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bSignalTooSmall = ( unHandleStatus & 0x400 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bSignalTooBig = ( unHandleStatus & 0x800 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bProcessingException = ( unHandleStatus & 0x1000 ? 1 : 0 );
	//			m_dtHandleInformation[nHandle].HandleInfo.bHardwareFailure = ( unHandleStatus & 0x2000 ? 1 : 0 );
	//		}/* if */
	//	} /* for */

	//	unSystemStatus = nGetHex2( &pszTransformInfo[nSpot] );
	//	nSpot+=2;
	//	uBodyCRC = nGetHex2(&pszTransformInfo[nSpot]); 
	//	m_dtSystemInformation.bCommunicationSyncError = ( unSystemStatus & 0x01 ? 1 : 0 );
	//	m_dtSystemInformation.bTooMuchInterference = ( unSystemStatus & 0x02 ? 1 : 0 );
	//	m_dtSystemInformation.bSystemCRCError = ( unSystemStatus & 0x04 ? 1 : 0 );
	//	m_dtSystemInformation.bRecoverableException = ( unSystemStatus & 0x08 ? 1 : 0 );
	//	m_dtSystemInformation.bHardwareFailure = ( unSystemStatus & 0x10 ? 1 : 0 );
	//	m_dtSystemInformation.bHardwareChange = ( unSystemStatus & 0x20 ? 1 : 0 );
	//	m_dtSystemInformation.bPortOccupied = ( unSystemStatus & 0x40 ? 1 : 0 );
	//	m_dtSystemInformation.bPortUnoccupied = ( unSystemStatus & 0x80 ? 1 : 0 );

	//	uCalcCRC = systemGetCRC(pszTransformInfo+=6, nSpot-6 );
	//	if ( uCalcCRC != uBodyCRC )
	//	{
	//		checkResponse( REPLY_BADCRC ); /* display the Bad CRC error message */
	//		return REPLY_BADCRC;
	//	} /* if */


	//} /* if */

	return 1;
}

int CDigTrkCommandHandl1NDI::stopTracking(void)
{
	////stop further call
	//m_bIsTracking = FALSE;
	//m_bStopTracking = TRUE;
	////stop 
	//memset(m_szCommand, 0, sizeof(m_szCommand));
	//sprintf( m_szCommand, "TSTOP " );

	//if(sendMessage( m_szCommand, TRUE ))
	//{
	//	getResponse( );
	//	return checkResponse( verifyResponse(m_szLastReply, TRUE) );
	//	
	//} /* if */

	return 0;
}

int CDigTrkCommandHandl1NDI::sendMessage(char* m_szCommand, bool bAddCRC)
{
	//unsigned int 
	//	i;
	//bool 
	//	bComplete = FALSE;

	///* Check COM port */
	//if( this->m_pSerialPortxjx == NULL )
	//{
	//	return bComplete;
	//}/* if */

	//ReadINIParm( "Communication"), "Timeout Time"), "3"), sizeof(m_nTimeout), &m_nTimeout );

	///* build the command, by adding a carraige return to it and crc if specified */
	//if (!buildCommand( m_szCommand, bAddCRC ))
	//	return bComplete;

	//if(strlen(m_szCommand) >= (MAX_COMMAND_MSG))
	//{
	//	return bComplete;
	//} /* if */

	//for( i = 0; i < strlen(m_szCommand); i++ )
	//{
	//	if (this->m_pSerialPortxjx->putChar( m_szCommand[i] ) == 0 )
	//	{
	//		bComplete = FALSE;
	//		break;
	//	} /* if */
	//	else if( m_szCommand[i] == CARRIAGE_RETURN )
	//	{
	//		bComplete = TRUE;
	//		break;
	//	}/* if */
	//} /* for */

	///*flush the COM Port...this sends out any info still sitting in the buffer*/
	//this->m_pSerialPortxjx->serialFlush();
	//logToFile( 0, m_szCommand );

	return false;// bComplete;

}

int CDigTrkCommandHandl1NDI::getResponse(void)
{
	//char
	//	chChar;
	//time_t 
	//	currenttime,
	//	starttime;
	//BOOL 
	//	bDone = FALSE;
	//int 
	//	nCount = 0,
	//	nRet = 0,
	//	nRetry = 0;

	//CDlgSPTimeoutSelector
	//	*ComPortTimeout = NULL;

 //   memset(m_szLastReply, 0, sizeof( m_szLastReply ) );

	///* 
	// * Get the start time that the call was initialized. 
	// */
	//time( &starttime );

	//do
	//{
	//	/* Check COM port */
	//	if( this->m_pSerialPortxjx == NULL )
	//	{
	//		return FALSE;
	//	}/* if */

	//	while ( (this->m_pSerialPortxjx->charsAvailable() > 0) && (!bDone) )
	//	{
 //       	chChar = this->m_pSerialPortxjx->getChar();
	//		/* if carriage return, we are done */
	//		if ( chChar == '\r' )
 //  			{
	//			m_szLastReply[nCount] = CARRIAGE_RETURN;
	//			m_szLastReply[nCount+1] = '\0';
	//		   	bDone = TRUE;
	//		} /* if */
	//		else
	//		{
	//			m_szLastReply[nCount] = chChar;
	//			nCount++;
	//		} /* else */
	//	} /* while */

	//	if ( !bDone )
	//	{
	//		/*
	//		 * Get the current time and compare with start time
	//		 * if longer "timeout" assume no response and timeout
	//		 */
	//		time( &currenttime );

	//		if ( difftime( currenttime, starttime ) >= m_nTimeout ) 
	//		{
	//			/*
	//			 * If a COM port timeout is noted, we will try to
	//			 * send the command again, up to 3 times.
	//			 */
	//			nCount = 0;
	//			if( nRetry < 3 )
	//			{
	//				nRetry++;
	//				memset( m_szLastReply, 0, sizeof(m_szLastReply) );

	//				/* 
	//				 * Do not clear the m_szCommand at this point, since
	//				 * we are re-sending the same command.
	//				 */
	//				sendMessage( m_szCommand, FALSE ); /* Command already has CRC */
	//				
	//				 /* Reset the start time. */
	//				time( &starttime );
	//			}
	//			else
	//			{
	//				/*
	//				 * If a COM port timeout is noted again, the communication 
	//				 * error seems not recoverable and we will stop sending 
	//				 * the command and spawns a dialog. The dialog allows 
	//				 * the user to retry the current command, restart the application
	//				 * or close the application. You could eliminate this dialog and 
	//				 * return false from this area and handle the false return 
	//				 * directly.
	//				 */
	//				ComPortTimeout = new CDlgSPTimeoutSelector;
	//				memset( m_szLastReply, 0, sizeof(m_szLastReply) );
	//				ComPortTimeout->DoModal();
	//				nRet = ComPortTimeout->m_nReturnValue;
	//				delete( ComPortTimeout );

	//				/* 
	//				 * if the user chooses to retry sending the command
	//				 * handle that here.
	//				 */
	//				if ( nRet == ERROR_TIMEOUT_CONT )
	//				{
	//					if ( strlen(m_szCommand) > 0 )
	//					{
	//						nRetry = 1;
	//						memset( m_szLastReply, 0, sizeof(m_szLastReply) );

	//						/* 
	//						 * Do not clear the m_szCommand at this point, since
	//						 * we are re-sending the same command.
	//						 */
	//						sendMessage( m_szCommand, FALSE ); /* Command already has CRC */

	//						 /* Reset the start time. */
	//						time( &starttime );
	//					}
	//					else
	//					{
	//						m_pSerialPortxjx->serialBreak();
	//					} /* else */
	//				} 
	//				else
	//				{
	//					return FALSE;
	//				}/* else */
	//			}/* else */
	//		}/* if */
	//	} /* if */
	//} while ( !bDone );

	//logToFile( 1, m_szLastReply );

	return 1;
}

int CDigTrkCommandHandl1NDI::getBinaryResponse(void)
{
	//char
	//	chChar;
	//time_t 
	//	currenttime,
	//	starttime;
	//BOOL 
	//	bDone = FALSE;
	//int 
	//	nTotalBinaryLength = -1, //initialize it to a number smaller than nCount
	//	nCount = 0,
	//	nRet = 0,
	//	nRetry = 0;

	//CDlgSPTimeoutSelector
	//	*ComPortTimeout = NULL;

 //   memset(m_szLastReply, 0, sizeof( m_szLastReply ) );


	///* 
	// * Get the start time that the call was initialized. 
	// */
	//time( &starttime );

	//do
	//{
	//	/* Check COM port */
	//	if( m_pSerialPortxjx == NULL )
	//	{
	//		return FALSE;
	//	}/* if */

	//	while ( (m_pSerialPortxjx->charsAvailable() > 0) && (!bDone) )
	//	{
	//		chChar = m_pSerialPortxjx->getChar();

	//		m_szLastReply[nCount] = chChar;

	//		/*
	//		 * Get the total length of the buffer
	//		 */
	//		if ( nCount == 3 )  
	//		{
	//			/* + 7 to account for header information */					
	//			nTotalBinaryLength = nGetHex2(&m_szLastReply[2]) + 7 + 1; 
	//		}/* if */

	//		nCount++;

	//		if ( nCount == nTotalBinaryLength )
	//		{
	//		   	bDone = TRUE;			
	//		}/* if */
	//	} /* while */

	//	if ( !bDone )
	//	{
	//		/*
	//		 * Get the current time and compare with start time
	//		 * if longer "timeout" assume no response and timeout
	//		 */
	//		time( &currenttime );

	//		if ( difftime( currenttime, starttime ) >= m_nTimeout ) 
	//		{
	//			/*
	//			 * If a COM port timeout is noted, we will try to
	//			 * send the command again, up to 3 times.
	//			 */
	//			nCount = 0;
	//			if( nRetry < 3 )
	//			{
	//				nRetry++;
	//				memset( m_szLastReply, 0, sizeof(m_szLastReply) );

	//				/* 
	//				 * Do not clear the m_szCommand at this point, since
	//				 * we are re-sending the same command.
	//				 */
	//				sendMessage( m_szCommand, FALSE ); /* Command already has CRC */

	//				 /* Reset the start time. */
	//				time( &starttime );
	//			}
	//			else
	//			{
	//				/*
	//				 * If a COM port timeout is noted again, the communication 
	//				 * error seems not recoverable and we will stop sending 
	//				 * the command and spawns a dialog. The dialog allows 
	//				 * the user to retry the current command, restart the application
	//				 * or close the application. You could eliminate this dialog and 
	//				 * return false from this area and handle the false return 
	//				 * directly.
	//				 */
	//				ComPortTimeout = new CDlgSPTimeoutSelector;
	//				memset( m_szLastReply, 0, sizeof(m_szLastReply) );
	//				ComPortTimeout->DoModal();
	//				nRet = ComPortTimeout->m_nReturnValue;
	//				delete( ComPortTimeout );

	//				/* 
	//				 * if the user chooses to retry sending the command
	//				 * handle that here.
	//				 */
	//				if ( nRet == ERROR_TIMEOUT_CONT )
	//				{
	//					if ( strlen(m_szCommand) > 0 )
	//					{
	//						nRetry = 1;
	//						memset( m_szLastReply, 0, sizeof(m_szLastReply) );

	//						/* 
	//						 * Do not clear the m_szCommand at this point, since
	//						 * we are re-sending the same command.
	//						 */
	//						sendMessage( m_szCommand, FALSE ); /* Command already has CRC */

	//						 /* Reset the start time. */
	//						time( &starttime );
	//					}
	//					else
	//					{
	//						m_pSerialPortxjx->serialBreak();
	//					} /* else */
	//				} 
	//				else
	//				{
	//					return FALSE;
	//				}/* else */
	//			}/* else */
	//		}/* if */
	//	} /* if */
	//} while ( !bDone );

	//logToFile( 1, m_szLastReply );
	//return bDone;
				  return false;
}

int CDigTrkCommandHandl1NDI::checkResponse(int nReturnedValue)
{
	//bool
	//	bBeepOnError = FALSE,
	//	bBeepOnWarning = FALSE;
	//int
	//	nNoErrorBeeps = 0,
	//	nNoWarningBeeps = 0;

	//if ( nReturnedValue == REPLY_ERROR )
	//{
	//	ReadINIParm( "Beeping Options"), "Beep On Error"), "0"), 2, &bBeepOnError );
	//	ReadINIParm( "Beeping Options"), "No Error Beeps"), "1"), sizeof(nNoErrorBeeps), &nNoErrorBeeps );

	//	errorMessage();

	//	if (bBeepOnError )
	//		beepSystem( nNoErrorBeeps );
	//	return 0;
	//} /* if */

	//if ( nReturnedValue == REPLY_BADCRC )
	//{
	//	MessageBox( NULL, "Bad CRC recieved with reply."), "CRC Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	return 0;
	//} /* if */

	//if ( nReturnedValue == REPLY_WARNING )
	//{
	//	ReadINIParm( "Beeping Options"), "Beep On Warning"), "0"), 2, &bBeepOnWarning );
	//	ReadINIParm( "Beeping Options"), "No Warning Beeps"), "1"), sizeof(nNoWarningBeeps), &nNoWarningBeeps );

	//	if (bBeepOnWarning)
	//		beepSystem( nNoWarningBeeps );

	//	MessageBox( NULL, "WARNING: While initializing port handle a warning response was recieved from the system.\n"
	//					  "Please consult the Combined API Manual for clarification of this warning (PINIT Section)"), 
	//				"WARNING"), MB_ICONWARNING|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	return 1;
	//} /* if */

	//if ( nReturnedValue == REPLY_INVALID )
	//{
	//	MessageBox( NULL, "Invalid response recieved from the system"), 
	//				"Invalid Response"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );

	//	return 0;
	//} /* if */

	return 1;
}

int CDigTrkCommandHandl1NDI::verifyResponse(char* pszReply, bool bCheckCRC)
{
	//int
	//	nResponse = 0;

	///* verify the response by comparing it with the possible responses */
	//if (!strnicmp(pszReply, "RESET"),5))
	//	nResponse = REPLY_RESET;
	//else if (!strnicmp(pszReply, "OKAY"),4))
	//	nResponse = REPLY_OKAY;
	//else if (!strnicmp(pszReply, "ERROR"),5))
	//	nResponse = REPLY_ERROR;
	//else if (!strnicmp(pszReply, "WARNING"),7))
	//	nResponse = REPLY_WARNING;
	//else if ( strlen( pszReply ) > 0 )
	//	nResponse = REPLY_OTHER;
	//else
	//	return REPLY_OTHER;

	//if ( nResponse & REPLY_OKAY  || nResponse & REPLY_OTHER && bCheckCRC )
	//{
	//	if (!systemCheckCRC( pszReply ) )
	//		return REPLY_BADCRC;
	//	else
	//		return nResponse;
	//} /* if */
	//else
	//	return nResponse;
	return false;
}

int CDigTrkCommandHandl1NDI::errorMessage(void)
{
	
	//char
	//	pchErrorMessage[256],
	//	pchErrorNumber[8];

	///* get the error response and display it */
	////GetErrorResponse( m_szLastReply, pchErrorMessage );
	//strncpy( pchErrorNumber, m_szLastReply, 7 );
	//pchErrorNumber[7] = '\0';

	//return MessageBox( NULL, pchErrorMessage, pchErrorNumber, MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
    return false;
}

int CDigTrkCommandHandl1NDI::logToFile(int nDirection, char* psz)
{
	//int
	//	n;
	//FILE
	//	*pfOut = NULL;
	//time_t 
	//	ltime;
	//char 
	//	*pszTimeStamp = NULL,
	//	szMessage[256];

	//if (!m_bLogToFile)
	//	return false;

	//pfOut = fopen(m_szLogFile,"a+t");
	//if(pfOut == NULL)
	//{
	//	sprintf( szMessage, "The log file (%s) could not be opened.\n"
	//						"COM Port logging will be turned off.\n\n"
	//						"To reactivate this feature, please do so under\n"
	//						"the Options menu."), m_szLogFile );
	//	m_bLogToFile = FALSE;
	//	//WriteINIParm( "Logging Options"), "Log To File"), m_bLogToFile );
	//	MessageBox( NULL, szMessage, "Log File Error"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	return false;
	//}

	//if ( m_bDateTimeStampFile )
	//{
	//	time( &ltime );
	//	pszTimeStamp = ctime( &ltime );
	//	pszTimeStamp = _strtime(pszTimeStamp);
	//	do
	//	{
	//		putc( *pszTimeStamp, pfOut );
	//		pszTimeStamp++;
	//	} while (*pszTimeStamp);		
	//} /* if */

	//putc(nDirection?'<':'>',pfOut);
	//putc(' ',pfOut);

	//if ( !*psz )
	//{
	//	psz[0] = CARRIAGE_RETURN;
	//}/* if */

	///* BX reply */
	//if ( ((psz[0] & 0xff) == 0xc4) &&
	//	 ((psz[1] & 0xff) == 0xa5) ) 
	//{
	//	fprintf(pfOut, "BINARY REPLY");		
	//}/* if */
	//else
	//{
	//	for(n=0;
	//		 (n<MAX_REPLY_MSG) && (psz[n] != CARRIAGE_RETURN);
	//		 putc(psz[n++],pfOut));
	//}/* else */

	//putc(LINE_FEED,pfOut); 
	//putc(LINE_FEED,pfOut);

	//fclose (pfOut);
	return false;
}

int CDigTrkCommandHandl1NDI::systemCheckCRC(char* psz)
{
	//unsigned int
	//	uCrc = 0,
	//	uReplyCrc = 0,
	//	uReplySize = 0;

	//int
	//	m, n;
	///*
	// * calculate CRC
	// */
	//uCrc = 0;

	///*
	// * We need to check if the reply is for BX, in binary format.
	// * The start byte shall be 0xA5C4
	// */
	//if ( ((psz[0] & 0xff) == 0xc4) &&
	//	 ((psz[1] & 0xff) == 0xa5) ) 
	//{
	//	uReplyCrc = (psz[4] & 0xff) | ((psz[5] & 0xff) << 8); //get the header CRC

	//	if (calcCRCByLen(psz, 4) == uReplyCrc) //Check the header CRC
	//	{
	//		/*
	//		 *  Get the reply size. 
	//		 *  = reply size at [2] and [3] + 6 header bytes + 2 CRC bytes.
	//		 */
	//		uReplySize = ((psz[2] & 0xff) | ((psz[3] & 0xff) << 8)) + 8; 

	//		/* Get the body CRC */
	//		uReplyCrc = (psz[uReplySize-2] & 0xff) | ((psz[uReplySize-1] & 0xff) << 8); 

	//		if (calcCRCByLen(&psz[6], (uReplySize-8)) == uReplyCrc) // Check the CRC
	//		{
	//			return 1; /* CRC check OK */
	//		}
	//		else
	//		{
	//			return 0; /* Bad CRC */
	//		}/* else */
	//	}
	//	else
	//	{
	//		return 0; /* Bad CRC */
	//	}/* else */
	//}
	//else
	//{
	//	for( n = 0; (psz[n]!= CARRIAGE_RETURN) && (n< MAX_REPLY_MSG); n++)
	//	{
	//		; /* get total number of bytes n */
	//	}/* for */

	//	/*
	//	 * if rolled over the buffer size then something is wrong and
	//	 * we will say the CRC is bad
	//	 */
	//	if(n>=MAX_REPLY_MSG)
	//		return 0;

	//	/*
	//	 * NULL terminate the string to be tidy
	//	 */
	//	psz[n+1] = 0;

	//	/*
	//	 * determine 16 bit CRC
	//	 */
	//	for(m=0;m<(n-4);m++)
	//			uCrc = calcCrc16(uCrc,psz[m]);

	//	/*
	//	 * read CRC from message
	//	 */
	//	swscanf(&(psz[n-4]),"%04x"),&uReplyCrc);

	//	/*
	//	 * return the comparison of the calculated and received CRC values
	//	 */
	//	return (uCrc == uReplyCrc);

	//}/* else */
	return false;
}

unsigned int CDigTrkCommandHandl1NDI::systemGetCRC(char* psz, int nLength)
{
	unsigned int
		uCrc = 0;
	int
		m = 0;

	for(m=0; m<(nLength);m++)
	{
		uCrc = calcCrc16(uCrc, psz[m]);
	}

	return uCrc;
}

int CDigTrkCommandHandl1NDI::buildCommand(char* pszCommandString, bool bAddCRC)
{
//	int
//		nCnt = 0,
//		nNumCR = 0;
//
//	/*
//	 * If the command is re-sent, it should already have a CR added.
//	 */
//	for ( nCnt = 0; nCnt < MAX_COMMAND_MSG; nCnt++)
//	{
//		if( pszCommandString[nCnt++] == CARRIAGE_RETURN )
//		{
//			pszCommandString[nCnt++] = '\0';
//			return 1;
//		}/* if */
//	}/* if */
//
//	if ( bAddCRC )
//		if (!addCRCToCommand( pszCommandString ))
//			return 0;
//
//	if (!addCRToCommand( pszCommandString ))
//		return 0;
//
//	return 1;
//}
//
//int CDigTrkCommandHandl1NDI::addCRCToCommand(char* pszCommandString)
//{
//	int 
//		m,n;
//	unsigned int 
//		uCrc;
//
//	if(strlen(pszCommandString) >= (MAX_COMMAND_MSG-6))
//		return 0;
//
//	n=strlen(pszCommandString);
//	/*
//	 * determine 16 bit CRC
//	 */
//	uCrc = 0;
//	for(m=0;m<n;m++)
//	{
//		/*
//		 * replace space character with : if sending CRC
//		 */
//		if(pszCommandString[m]==' ')
//			pszCommandString[m]=':';
//		uCrc = calcCrc16(uCrc,pszCommandString[m]);
//	} /* for */
//	sprintf(&pszCommandString[n],"%04X"),uCrc);
//	n+=4;
//
//	/*
//	 *Add the carriage return to the end
	 //*/
	return 1;
}

int CDigTrkCommandHandl1NDI::addCRToCommand(char* pszCommandString)
{
	//int 
	//	n;

	//if(strlen(pszCommandString) >= (MAX_COMMAND_MSG-1))
	//	return 0;

	//n=strlen(pszCommandString);
	//pszCommandString[n++] = CARRIAGE_RETURN; 
	//pszCommandString[n++] = '\0';
	return 1;
}

int CDigTrkCommandHandl1NDI::calcCrc16(unsigned int crc, int data)
{
	//if(bFirst){ /* if this is the first time perform this */
	//	bFirst = 0;
	//	initCrcTable();
	//} /* if */
	//crc = CrcTable[ (crc ^ data) & 0xFF] ^ (crc >> 8);
	return (crc & 0xFFFF);
}

int CDigTrkCommandHandl1NDI::initCrcTable(void)
{
	int i,j;
	long lCrcTable;
	/*
	 * Create the CRC lookup table
	 */
	for( i=0; i<256; i++ )
	{
		lCrcTable = i;
		for( j=0; j<8; j++ )
			lCrcTable = ( lCrcTable >> 1 ) ^ (( lCrcTable & 1 ) ? 0xA001L : 0 );

		CrcTable[i] = (unsigned int) lCrcTable & 0xFFFF;
	} /* for */

	return true;
}

int CDigTrkCommandHandl1NDI::calcCRCByLen(char* pszString, int nLen)
{
static TCHAR
        oddparity[16] = { 0, 1, 1, 0, 1, 0, 0, 1,
                          1, 0, 0, 1, 0, 1, 1, 0 };
    unsigned
        data,
        uCrc = 0;
    TCHAR
        *puch = (TCHAR *)pszString;
    int
       	nCnt = 0;

    while ( nCnt < nLen )
    {
        data = (*puch ^ (uCrc & 0xff)) & 0xff;
        uCrc >>= 8;

        if ( oddparity[data & 0x0f] ^ oddparity[data >> 4] )
        {
            uCrc ^= 0xc001;
        } /* if */

        data <<= 6;
        uCrc ^= data;
        data <<= 1;
        uCrc ^= data;
        puch++;
        nCnt++;
    } /* while */

    return uCrc;
}
