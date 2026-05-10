#include "stdafx.h"
#include "digtrkcommandhandl1ndi01.h"

CDigTrkCommandHandl1NDI01::CDigTrkCommandHandl1NDI01(void)
{
}

CDigTrkCommandHandl1NDI01::~CDigTrkCommandHandl1NDI01(void)
{
}

int CDigTrkCommandHandl1NDI01::resetNDIsystem(void)
{
	//int
	//	nRet = 0;

	///*
	// * read the reset variable from the ini file, this tells us
	// * if you want to reset the system.
	// */
	///* 
	// * This feature is useful for debugging only, m_bResetHardware is set to 
	// * TRUE to disable it. 
	// */
	//
	//m_bResetHardware = TRUE;

	////ReadINIParm( "Communication"), "COM Port"), "0"), sizeof(m_nCOMPort), &m_nCOMPort );

	//this->closeComPorts();//closeComPorts();
	//if (!this->openComPort(this->m_nPortCurrent ))
	//{
	//	MessageBox( NULL,"COM Port could not be opened.  "
	//	"Check your COM Port settings and\n"
	//	"make sure you system is turned on."),
	//	"COM ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	return FALSE;
	//} /* if */ 


	//if ( m_bResetHardware )
	//{
	//	if( !this->hardWareReset() )
	//		return FALSE;		

	//	if ( !this->setSystemComParms( 0, 0, 0, 0, 0))
	//		return FALSE;
	//} /* if */

	///*
	// * set the new mode
	// */
	////m_szSystemMode = "Setup Mode";
	////SetMode( MODE_PRE_INIT );
	// MessageBox(NULL,"System reset successful"), "Reset"), MB_ICONINFORMATION|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	////UpdateData(false);
	return false;

}

int CDigTrkCommandHandl1NDI01::readNDI2Rx(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{
	////sDataset.Empty();
	////dwReaded = 0;
	////CString szCBHandle,szPortNo;
	////int nRow = -1;
	//if (!m_bIsTracking){
	//	return 0;
	//}

	////UpdateData(true);

	///* 
	// * if tracking mode is 0, we are asking for TX data, else we are
	// * asking for BX data.
	// */
	//if ( m_nTrackingMode == 0 ){
	//	if ( !this->getTXTransforms( m_bTrackOOV ) ){
	//		return 0;
	//	}
	//}else if ( m_nTrackingMode == 1 ){ /* if */
	//	if ( !this->getBXTransforms( m_bTrackOOV ) ){
	//		return 0;
	//	}
	//} /* else if */

	///* check for system flags */
	////m_bInterference = this->m_dtSystemInformation.bTooMuchInterference;
	////m_bPortOccupied = this->m_dtSystemInformation.bPortOccupied;
	////m_bPortUnoccupied = this->m_dtSystemInformation.bPortUnoccupied;

	////UpdateData(false);

	///* 
	// * if a new port has become occupied we do the following:
	// * 1) Stop tracking
	// * 2) Activate Ports
	// * 3) Start Tracking
	// */
	//if ( this->m_dtSystemInformation.bPortOccupied ){
	//	if ( this->stopTracking() && this->activateAllPorts() &&  this->startTracking() ){
	//		return 1;
	//	}/* if */
	//	/*
	//	 * We don't want the tracking thread to track if 
	//	 * activating the ports failed!
	//	 */
	//	m_bStopTracking = true;
	//	m_bIsTracking = FALSE;
	//	return 0;
	//} /* if */

	////CString sData[2];
	//int nS = 0;
	//for ( int i = 0; i < NO_HANDLES; i ++ ){
	////for ( int i = 0; i < 2; i ++ )
	//	if ( this->m_dtHandleInformation[i].HandleInfo.bInitialized > 0 &&
	//		 this->m_dtHandleInformation[i].szToolType[1] != '8' ){
	//		//	TRACE(_T("Read NDI handle: %d  \n"), i );
	//		//m_ctlTrackingList.SetItemText( nRow, 0, pszTemp );
	//		if ( this->m_dtHandleInformation[i].Xfrms.ulFlags == TRANSFORM_VALID ){
	//			if (( this->m_dtHandleInformation[i].HandleInfo.bPartiallyOutOfVolume ) || (
	//				this->m_dtHandleInformation[i].HandleInfo.bOutOfVolume )){
	//					TRACE(_T("Out of volume \n");
	//					return false;
	//				}else{//should be ok;
	//					//TRACE(_T("Read Data:%d \n"), nS);
	//					//sData[i].Format(_T("%d %f %f %f %f %f %f \n %d %f %f %f %f %f %f"),i,
	//					//TRACE(_T("%d %f %f %f %f %f %f \n %d %f %f %f %f %f %f"),i,
	//					switch(nS){
	//						case 0://fix;
	//							rxxFloatSet.m_Rfixed.m_nRxID = i,
	//								rxxFloatSet.m_Rfixed.m_fLX = this->m_dtHandleInformation[i].Xfrms.translation.x;
	//							rxxFloatSet.m_Rfixed.m_fLY = this->m_dtHandleInformation[i].Xfrms.translation.y;
	//							rxxFloatSet.m_Rfixed.m_fLZ = this->m_dtHandleInformation[i].Xfrms.translation.z;
	//							//this->m_dtHandleInformation[i].Xfrms.rotation.q0 );
	//							rxxFloatSet.m_Rfixed.m_fA = this->m_dtHandleInformation[i].Xfrms.rotation.qx;
	//							rxxFloatSet.m_Rfixed.m_fE = this->m_dtHandleInformation[i].Xfrms.rotation.qy;
	//							rxxFloatSet.m_Rfixed.m_fR = this->m_dtHandleInformation[i].Xfrms.rotation.qz;
	//							break;
	//						case 1:
	//							rxxFloatSet.m_Rstylus.m_nRxID = i,
	//								rxxFloatSet.m_Rstylus.m_fLX = this->m_dtHandleInformation[i].Xfrms.translation.x;
	//							rxxFloatSet.m_Rstylus.m_fLY = this->m_dtHandleInformation[i].Xfrms.translation.y;
	//							rxxFloatSet.m_Rstylus.m_fLZ = this->m_dtHandleInformation[i].Xfrms.translation.z;
	//							//this->m_dtHandleInformation[i].Xfrms.rotation.q0 );
	//							rxxFloatSet.m_Rstylus.m_fA = this->m_dtHandleInformation[i].Xfrms.rotation.qx;
	//							rxxFloatSet.m_Rstylus.m_fE = this->m_dtHandleInformation[i].Xfrms.rotation.qy;
	//							rxxFloatSet.m_Rstylus.m_fR = this->m_dtHandleInformation[i].Xfrms.rotation.qz;
	//							break;
	//						default:
	//							TRACE(_T("discarded \n");
	//					}
	//					nS++;
	//					//this->m_dtHandleInformation[i].Xfrms.fError );
	//					//sDataset += sData[i];
	//					//dwReaded += 48;
	//				}
	//		}else {/* if */
	//			//first time may be;
	//			return true;
	//		}/* else */					
	//	}/* if */
	//}/* for */

	////read all the position and oreintation;
	//fData.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
	//fData.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
	//fData.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;
	//fData.m_nMark = true;
	////TRACE(_T("new data:%f %f %f \n"), fData.m_fLX,fData.m_fLY,fData.m_fLZ);
	
	return 1;
}

int CDigTrkCommandHandl1NDI01::initializeNDISystem(void)
{
	////reset
	//m_bSystemInitialized = false;
	////
	//int
	//	nBaudRate = 0,
	//	nStopBits = 0,
	//	nParity   = 0,
	//	nDataBits = 0,
	//	nHardware = 0;

	///*
	// * read the COM port parameters from the ini file
	// */
	//ReadINIParm( "Communication"), "Baud Rate"), "0"), sizeof(nBaudRate), &nBaudRate );
	//ReadINIParm( "Communication"), "Stop Bits"), "0"), sizeof(nStopBits), &nStopBits );
	//ReadINIParm( "Communication"), "Parity"), "0"), sizeof(nParity), &nParity );
	//ReadINIParm( "Communication"), "Data Bits"), "0"), sizeof(nDataBits), &nDataBits );
	//ReadINIParm( "Communication"), "Hardware"), "0"), sizeof(nHardware), &nHardware );
	//ReadINIParm( "Communication"), "COM Port"), "0"), sizeof(m_nPortCurrent), &m_nPortCurrent );

	///* 
	// * This feature is useful for debugging only, m_bResetHardware is set to 
	// * TRUE to disable it. 
	// */
	//ReadINIParm( "Communication"), "Reset Hardware"), "0"), 2, &m_bResetHardware );
	//m_bResetHardware = TRUE;

	///*
	// * close, then open the port
	// */
	//this->closeComPorts();
	//if (!this->openComPort(this->m_nPortCurrent)){
	//	MessageBox(NULL, "COM Port could not be opened.  "
	//	"Check your COM Port settings and\n"
	//	"make sure you system is turned on."),
	//	"COM ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	return false;
	//} /* if */

	///*
	// * if we are supposed to reset, call the reset now
	// */
	//if ( m_bResetHardware )
	//{
	//	if (!this->hardWareReset())
	//		return false;
	//}/* if */

	///*
	// * set the System COM Port parameters, then the computers COM Port parameters.
	// * if that is successful, initialize the system
	// */
	//if(this->setSystemComParms( nBaudRate, nDataBits, nParity, nStopBits, nHardware ))
	//{
	//	if(this->setCompCommParms( nBaudRate, nDataBits, nParity, nStopBits, nHardware ))
	//	{
	//		if(this->initializeSystem())
	//		{
	//			/*
	//			 * get the system information
	//			 */
	//			if (!this->getSystemInfo())
	//			{
	//				/*
	//				 * Check system type: Polaris, Polaris Accedo, and Aurora
	//				 */
	//				MessageBox(NULL, "Could not determine type of system\n"
	//				"(POLARIS, POLARIS ACCEDO or AURORA)\n"
	//				"Please contact Northern Digital Inc. for assistance"),
	//				"INIT ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//				return false;
	//			} /* if */

	//			/* 
	//			 * Set firing rate if system type is Polaris or Polaris Accedo.
	//			 */
	//			if ( (this->m_dtSystemInformation.nTypeofSystem == POLARIS_SYSTEM ) ||
	//				 (this->m_dtSystemInformation.nTypeofSystem == ACCEDO_SYSTEM))
	//			{
	//				this->setFiringRate(); 
	//			}/* if */
	//			//m_szSystemMode = "System Initialized";
	//			//SetMode( MODE_INIT );
	//			//UpdateData(false);
	//			m_bSystemInitialized = TRUE;
	//			MessageBox(NULL, "System successfully intialized"), "Initialization"), MB_ICONINFORMATION|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//			return true;
	//		}else{ /* if */
	//			MessageBox(NULL, "System could not be initialized. "
	//			"Check your COM Port settings, make sure your\n"
	//			"system is turned on and the system components are compatible."),
	//			"INIT ERROR"), MB_ICONERROR|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//		}/* else */
	//	}/* if */
	//}/* if */

	return true;
}

int CDigTrkCommandHandl1NDI01::activeNDIPorts(void)
{

	///*
	// * if we can active the ports, we then fill the port information
	// * on the main dialog
	// */
	//if (this->activateAllPorts())
	//{
	//	m_bPortsActivated = TRUE;

	//	for ( int i = NO_HANDLES; i > 0; i-- ){
	//		/* if ( this->m_dtHandleInformation[i].HandleInfo.bInitialized == 1 ) 
	//		{
	//		} if */
	//	} /* for */

	//	if (!m_bIsTracking){
	//		MessageBox(NULL, "Ports successfully activated"), "Port Activation"), MB_ICONINFORMATION|MB_SYSTEMMODAL|MB_SETFOREGROUND );
	//	}
	//	return 1;
	//} /* if */

	//m_bPortsActivated = FALSE;
	return 0;
}
