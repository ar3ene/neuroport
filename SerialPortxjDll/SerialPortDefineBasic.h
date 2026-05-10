#pragma once
/* message handler */
#define WM_COM_PORT_TO			WM_USER+2

#define COMM_OK                 1
#define COMM_IRQ_IN_USE         -1
#define COMM_OUT_OF_MEMORY      -2
#define COMM_NOT_INITIALIZED    -3
#define COMM_OUT_BUFFER_FULL    -4
#define COMM_NOT_PRESENT        -5
#define COMM_NO_DATA			-6

#define COMM_ERROR_SETTIMEOUT		-10
#define COMM_ERROR_SETBREAK			-11
#define COMM_ERROR_CLEARBREAK		-12
#define COMM_ERROR_CLEARBUFFER		-13
#define COMM_ERROR_CREATEEVENT		-14
#define COMM_ERROR_WRITE			-15
#define COMM_ERROR_WRITETIMEOUT		-16
#define COMM_ERROR_READ				-17
#define COMM_ERROR_READTIMEOUT		-18
#define COMM_ERROR_WAIT				-19
#define COMM_ERROR_WAITTIMEOUT		-20
#define COMM_ERROR_GETOVERLAPPED	-21

#define COMM_ERR_OVERRUN        0x02
#define COMM_ERR_PARITY         0x04
#define COMM_ERR_FRAME          0x08
#define COMM_ERR_BREAK          0x10

#define SP1_ADDRESS  0x03F8
#define SP2_ADDRESS  0x03E8
#define SP3_ADDRESS  0x03F8


class   AFX_EXT_CLASS  CSerialPortDefineBasic {
public:
	CSerialPortDefineBasic();
	~CSerialPortDefineBasic();
};

