// DlgCommPropt.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgCommPropt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgCommPropt dialog


CDlgCommPropt::CDlgCommPropt(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgCommPropt::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgCommPropt)
	m_srCommPropt = _T("");
	//}}AFX_DATA_INIT
}


void CDlgCommPropt::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgCommPropt)
	DDX_Text(pDX, IDC_RICHEDIT_COMPRT, m_srCommPropt);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgCommPropt, CDialog)
	//{{AFX_MSG_MAP(CDlgCommPropt)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgCommPropt message handlers

BOOL CDlgCommPropt::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->commProp2RichEditor();


	this->UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

int CDlgCommPropt::commProp2RichEditor()
{

	CString s;
	s.Format(_T("packet size (in bytes):%d \n"), this->m_commProp.wPacketLength);
	this->m_srCommPropt += s;
	
	s.Format(_T("Packet version:%d \n"), this->m_commProp.wPacketVersion);
	this->m_srCommPropt += s;

	s.Format(_T("Services implemented:%d \n"),this->m_commProp.dwServiceMask);
	this->m_srCommPropt += s;

	if(this->m_commProp.dwServiceMask & SP_SERIALCOMM){
		s.Format(_T("SP_SERIALCOMM is specified \n"));
		this->m_srCommPropt += s;
	}

	//Transfer buffer size;
	if(this->m_commProp.dwMaxTxQueue == 0){
		s.Format(_T("no maximum value is imposed by the serial provider \n"));
		this->m_srCommPropt += s;
	}else{
		s.Format(_T("Maximum Tx buffer size (in bytes):%d \n"), this->m_commProp.dwMaxTxQueue);
		this->m_srCommPropt += s;
	}

	//Receive buffer size;
	if(this->m_commProp.dwMaxRxQueue == 0){
		s.Format(_T("no maximum value is imposed by the serial provider \n"));
		this->m_srCommPropt += s;
	}else{
		s.Format(_T("Maximum Rx buffer size (in bytes):%d \n"), this->m_commProp.dwMaxRxQueue);
		this->m_srCommPropt += s;
	}

	//Port maximum baud;
	if(this->m_commProp.dwMaxBaud == BAUD_USER){
		s.Format(_T("Programmable baud rates available \n"));
		this->m_srCommPropt += s;
	}else{
		s.Format(_T("Maximum baud rate (bits per second, bps):%d \n"), this->m_commProp.dwMaxBaud);
		this->m_srCommPropt += s;
	}

	//Provider subtype;
	s.Format(_T("\n Specific provider type:%d \n"), this->m_commProp.dwProvSubType);
	this->m_srCommPropt += s;

	if(this->m_commProp.dwProvSubType & PST_FAX){
		s.Format(_T("specific communications provider type: FAX device \n"));
		this->m_srCommPropt += s;
	}

	if(this->m_commProp.dwProvSubType & PST_MODEM){
		s.Format(_T("specific communications provider type: Modem device \n"));
		this->m_srCommPropt += s;
	}
	if(this->m_commProp.dwProvSubType & PST_NETWORK_BRIDGE){
		s.Format(_T("specific communications provider type: Unspecified network bridge\n"));
		this->m_srCommPropt += s;
	}
	if(this->m_commProp.dwProvSubType & PST_PARALLELPORT){
		s.Format(_T("specific communications provider type:Parallel port\n"));
		this->m_srCommPropt += s;
	}
	if(this->m_commProp.dwProvSubType & PST_RS232){
		s.Format(_T("specific communications provider type:	RS-232 serial port\n"));
		this->m_srCommPropt += s;
	}
  
	if(this->m_commProp.dwProvSubType & PST_RS422){
		s.Format(_T("specific communications provider type:RS-422 port\n"));
		this->m_srCommPropt += s;
	}
	if(this->m_commProp.dwProvSubType & PST_RS423){
		s.Format(_T("specific communications provider type:RS-423 port\n"));
		this->m_srCommPropt += s;
	}
	if(this->m_commProp.dwProvSubType & PST_RS449){
		s.Format(_T("specific communications provider type:RS-449 port\n"));
		this->m_srCommPropt += s;
	}
	if(this->m_commProp.dwProvSubType & PST_SCANNER){
		s.Format(_T("specific communications provider type:Scanner device \n"));
		this->m_srCommPropt += s;
	}
	if(this->m_commProp.dwProvSubType & PST_TCPIP_TELNET){
		s.Format(_T("specific communications provider type:TCP/IP Telnet® protocol \n"));
		this->m_srCommPropt += s;
	}
  
	if(this->m_commProp.dwProvSubType & PST_UNSPECIFIED){
		s.Format(_T("specific communications provider type:Unspecified \n"));
		this->m_srCommPropt += s;
	}
  
	if(this->m_commProp.dwProvSubType & PST_X25){
		s.Format(_T("specific communications provider type:X.25 standards  \n"));
		this->m_srCommPropt += s;
	}
  
	//checking capability supported;
	s.Format(_T("\n Capabilities supported:%d \n"), this->m_commProp.dwProvCapabilities);
	this->m_srCommPropt += s;

		if(this->m_commProp.dwProvCapabilities & PCF_16BITMODE){
			s.Format(_T("Special 16-bit mode supported \n"));
			this->m_srCommPropt += s;
		}
	
 		if(this->m_commProp.dwProvCapabilities & PCF_DTRDSR){
			s.Format(_T("DTR (data-terminal-ready)/DSR (data-set-ready) supported \n"));
			this->m_srCommPropt += s;
		}

 		if(this->m_commProp.dwProvCapabilities & PCF_INTTIMEOUTS){
			s.Format(_T("Interval time-outs supported \n"));
			this->m_srCommPropt += s;
		}
  
 		if(this->m_commProp.dwProvCapabilities & PCF_PARITY_CHECK){
			s.Format(_T("Parity checking supported \n"));
			this->m_srCommPropt += s;
		}
  
 		if(this->m_commProp.dwProvCapabilities & PCF_RLSD ){
			s.Format(_T("RLSD(receive-line-signal-detect) supported \n"));
			this->m_srCommPropt += s;
		}
  
 		if(this->m_commProp.dwProvCapabilities & PCF_RTSCTS){
			s.Format(_T(" RTS(request-to-send)/CTS (clear-to-send) supported \n"));
			this->m_srCommPropt += s;
		}
  
 		if(this->m_commProp.dwProvCapabilities & PCF_SETXCHAR){
			s.Format(_T("Settable XON/XOFF supported  \n"));
			this->m_srCommPropt += s;
		}

 		if(this->m_commProp.dwProvCapabilities & PCF_SPECIALCHARS){
			s.Format(_T("Special character support provided \n"));
			this->m_srCommPropt += s;
		}
  
 		if(this->m_commProp.dwProvCapabilities & PCF_TOTALTIMEOUTS){
			s.Format(_T("Total (elapsed) time-outs supported \n"));
			this->m_srCommPropt += s;
		}
 
 		if(this->m_commProp.dwProvCapabilities & PCF_XONXOFF){
			s.Format(_T(" XON/XOFF flow control supported \n"));
			this->m_srCommPropt += s;
		}
  

	//communication parameters;
	s.Format(_T("Changeable communication parameters:%d \n"), this->m_commProp.dwSettableParams);
	this->m_srCommPropt += s;
 		if(this->m_commProp.dwSettableParams & SP_BAUD){
			s.Format(_T("Baud rate \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableParams & SP_DATABITS){
			s.Format(_T("Data bits \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableParams & SP_HANDSHAKING){
			s.Format(_T("Handshaking (flow control) \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableParams & SP_PARITY){
			s.Format(_T("Parity \n"));
			this->m_srCommPropt += s;
		}

 		if(this->m_commProp.dwSettableParams & SP_PARITY_CHECK){
			s.Format(_T("Parity checking \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableParams & SP_RLSD){
			s.Format(_T("RLSD (receive-line-signal-detect) \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableParams & SP_STOPBITS){
			s.Format(_T(" Stop bits \n"));
			this->m_srCommPropt += s;
		}
	
	
	//settable baud;
	s.Format(_T("\n Allowable baud rates:%d \n"), this->m_commProp.dwSettableBaud);
	this->m_srCommPropt += s;

 		if(this->m_commProp.dwSettableBaud & BAUD_075){
			s.Format(_T("75 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_110){
			s.Format(_T("110 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_134_5){
			s.Format(_T("134.5 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_150){
			s.Format(_T("150 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_300){
			s.Format(_T(" 300 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_600){
			s.Format(_T("600 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_1200){
			s.Format(_T("1200 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_1800){
			s.Format(_T("1800 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_2400){
			s.Format(_T(" 2400 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_4800){
			s.Format(_T("4800 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_7200){
			s.Format(_T(" 7200 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_9600){
			s.Format(_T("9600 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_14400){
			s.Format(_T("14400 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_19200){
			s.Format(_T("19200 bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_38400){
			s.Format(_T("38400 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_56K){
			s.Format(_T(" 56K bps \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_57600){
			s.Format(_T(" 57600 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_115200){
			s.Format(_T(" 115200 bps  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.dwSettableBaud & BAUD_128K){
			s.Format(_T(" 128K bps  \n"));
			this->m_srCommPropt += s;
		}




	s.Format(_T("\n Allowable byte sizes:%d \n"), this->m_commProp.wSettableData);
	this->m_srCommPropt += s;
 		if(this->m_commProp.wSettableData & DATABITS_5){
			s.Format(_T("5 data bits  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableData & DATABITS_6){
			s.Format(_T("6 data bits  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableData & DATABITS_7){
			s.Format(_T("7 data bits  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableData & DATABITS_8){
			s.Format(_T("8 data bits  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableData & DATABITS_16){
			s.Format(_T("16 data bits \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableData & DATABITS_16X){
			s.Format(_T("Special wide path through serial hardware lines \n"));
			this->m_srCommPropt += s;
		}
  
  
	s.Format(_T(" \n Stop bits/parity allowed:%d \n"), this->m_commProp.wSettableStopParity);
	this->m_srCommPropt += s;
 		if(this->m_commProp.wSettableStopParity & STOPBITS_10){
			s.Format(_T("1 stop bit \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableStopParity & STOPBITS_15){
			s.Format(_T("1.5 stop bits \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableStopParity & STOPBITS_20){
			s.Format(_T(" 2 stop bits \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableStopParity & PARITY_NONE){
			s.Format(_T("No parity \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableStopParity & PARITY_ODD){
			s.Format(_T(" Odd parity  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableStopParity & PARITY_EVEN){
			s.Format(_T(" Even parity \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableStopParity & PARITY_MARK){
			s.Format(_T(" Mark parity  \n"));
			this->m_srCommPropt += s;
		}
 		if(this->m_commProp.wSettableStopParity & PARITY_SPACE){
			s.Format(_T(" Space parity   \n"));
			this->m_srCommPropt += s;
		}


	if(this->m_commProp.dwCurrentTxQueue == 0){
		s.Format(_T("Driver's internal output buffer is not available \n"));
		this->m_srCommPropt += s;
	}else{
		s.Format(_T("Current Tx buffer size (in bytes):%d \n"), this->m_commProp.dwCurrentTxQueue);
		this->m_srCommPropt += s;

	}

	if(this->m_commProp.dwCurrentTxQueue == 0){
		s.Format(_T("Driver's internal input buffer is unavailable \n"));
		this->m_srCommPropt += s;
	}else{
		s.Format(_T("Current Rx buffer size (in bytes):%d \n"), this->m_commProp.dwCurrentRxQueue);
		this->m_srCommPropt += s;
	}

	s.Format(_T("Provider-specific data 1:%d \n"), this->m_commProp.dwProvSpec1);
	this->m_srCommPropt += s;

	s.Format(_T("Provider-specific data 2:%d \n"), this->m_commProp.dwProvSpec2);
	this->m_srCommPropt += s;
	
	s.Format(_T("Provider-specific data 3:%c \n"), this->m_commProp.wcProvChar);
	
	this->m_srCommPropt += s;

	return true;
}
