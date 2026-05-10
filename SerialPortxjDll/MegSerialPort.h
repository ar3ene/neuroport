#pragma once
#include "SerialPortDefineBasic.h"

#define ME_NUM_COM_MIN 99 //On Windows NT, NI-VISA limits the number of COM ports to 99
#define ME_NUM_COM_MAX 256 //Windows 7/8/10 limits the number of COM ports to 256
//#define MAX_COMPORT				150
#define DEFAULT_PORT            0
#define CYTON_DAISY_BAUDRATE  CBR_115200 //CBR_57600


#define READ_TIMEOUT            1000
#define PURGE_FLAGS             PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR 

#define EEG_READ_BUF_SZ 4096 
#define COM_READ_BUF_SZ 4096 // set the buffer size to a value larger than the number of bytes you expect to read or write.  set the I/O receive buffer, I/O transmit buffer, or both. Size is the size of the buffer in bytes. 
#define COM_BUFSZ_READ_DEFAULT 8192//#define MAX_WRITE_BUFFER        1024
#define COM_BUFSZ_WRIT_DEFAULT 1024   //#define MAX_READ_BUFFER        1024 

#define COM_READOVLP_WAITIME 1000 //milliseconds;

#define EEG_BCI_OPEN_CYTON		      1	/*  or Pohemus */
#define EEG_BCI_OPEN_CYTON_DAISY	  2	/*  or Pohemus */

enum COM_ACCESS_MODE {
	COM_IO_NONE=0,
	ComReadOnly=1,
	ComWriteOnly=2,
	ComReadWrite=3
};

enum COM_PARITY_BITS {
	SP_PARITY_NONE=0,
	SP_PARITY_ODD= 1,
	SP_PARITY_EVEN= 2,
	SP_PARITY_MARK = 3,
	SP_PARITY_SPACE= 4
};

enum COM_SYNCH_MODE {
	COM_SYNCH_NONE=0,
	COM_SYNCH_BLOCK=1,
	COM_ASYNCH_OVLP=2  //asynchronized = overlappyed;
 };


struct ME_READDATA {
	char *m_pDataBuff; //1 BYTE ?128 to 127
	DWORD      m_dwDataSizeMax;
	DWORD      m_dwDataSize;
};


class  AFX_EXT_CLASS  CMegSerialPort {
public:
	CMegSerialPort();
	~CMegSerialPort();
public:
	DWORD m_dwDesiredAccess;
	int m_nReadWriteMode;

	DWORD m_dwFlagsAndAttributes;
	int m_nSynchMode;

	DWORD m_dwComPurgeFlag;
	DWORD m_dwComPurgeFlagUsed;

	int m_bOpenSyn;
	HANDLE m_hCom; //open more than one port? using manager/face

	DCB m_dcb;
	COMSTAT m_comStat;
	COMMPROP m_commProp;
	COMMTIMEOUTS m_comTimeOuts;
	int m_nParityBits;
	DWORD m_nBaudrate;


	BOOL m_bRtsCts;//hardware handshaking

	BOOL m_bIsReading;
	BOOL m_bStopReading;

	BOOL m_bIsWriting;
	BOOL m_bStopWriting;

	UINT  m_uCommEvtWaitTime;
	BOOL m_bWaitWaitEvtHandle;
	BOOL m_bWaitCommEvt;
	DWORD m_dwEvtMask;
	DWORD m_dwEvtWait;
	DWORD m_dwEvtWaitLast;
	DWORD m_dwSetCommMask;

	DWORD m_dwComErr;
	DWORD m_dwModemStat;

	char m_chReadBuffer[COM_READ_BUF_SZ];	/* input buffer */

	DWORD m_dwReadBuff;  // size of input buffer
	DWORD m_dwReadSizeCurnt;
	DWORD m_dwReadSizeTotal;

	DWORD m_dwWriteBuff; // size of output buffer
	DWORD m_dwWriteSizeCurnt;
	DWORD m_dwWriteSizeTotal;

	DWORD m_dwReadOLWaitTime;
	DWORD m_dwWriteOLWaitTime;

	unsigned long m_ulSerBreakDelay;	// delay after a serial break 
	TCHAR m_ucReadBuffer[COM_READ_BUF_SZ];	/* input buffer */
	int		m_nIndexBuffer;	/* index of buffer */
	int		m_nNumBytes;	/* number of bytes read or sent */


	CString m_stCurrentPortName; //each class, only the current is associated with a port;
	CString m_strEvtWaitLog;
	CString m_sEvtW;
	CString m_sReadData;
	CString m_sWriteData;


	OVERLAPPED* m_pOLEvt;//this event is open and close at the class construction;
	OVERLAPPED* m_pOLWrite;//zero, set valide hEvent if necessary;
	OVERLAPPED* m_pOLRead; //use pointer to indicate if we have overlap events!

	CWinThread  *m_pSPReadT;
	ME_READDATA m_RDS;

	int m_bConnected;
 	CString m_sLinkDeviceType;
	int m_nLinkDeviceID;
	DWORD m_uDigitrackSystem;


	CString m_sMessage;
	CString m_sErrorLast;


	int m_nListItemID;

public:
	CString getLastError() const;
public:
	int initSerialPort();

	int purgeComDefORW();
	int purgeAll();//clear
	int purgeRead();
	int purgeWrite();
 	int abortRead();
	int abortWrite();
	int clearBufRead();
	int clearBufWrite();
	int clearBuf();

	int clearReadErr();
	int getReadInQueSize();

	int flushSyn();
	int flushSend();

	int suspend(void);//suspend
	int resume(void);//continue
	int serialBreak(void);//break=suspend->wait->resume


	int accessFlag2ioMode();
	int attributeFlag2synchMode();
	int getErrorMsg(LPTSTR lpszFunction, BOOL bShowMsg);
	CString getErrorMsg4OpenPort(DWORD dwError, int bGetError);
	int cleanOverlpEvtReadWrite(int bEvt, int bRead, int bWrite);
	CString GetErrorMessage(DWORD dwErrorCode);
	CString getLastErrorAsString(int nTrace);
};


/*

//COM	== serial port;
//LPT == parallel port;
//the number of COM and LPT ports is only limited by available interrupts, I/O addresses and, ultimately, 4,294,967,295 (32 bits).


Do not use the following reserved names for the name of a file:

COM1, COM2, COM3, COM4, COM5, COM6, COM7, COM8, COM9,
LPT1, LPT2, LPT3, LPT4, LPT5, LPT6, LPT7, LPT8, and LPT9.
CON, PRN, AUX, NUL,

This works because COM1?COM9 are part of the reserved names in the NT namespace,
although using the "\\.\" prefix will also work with these device names.
By comparison, if you have a 100 port serial expansion board installed and
want to open COM56, you cannot open it using "COM56" because there is no predefined
NT namespace for COM56. You will need to open it using "\\.\COM56"
because "\\.\" goes directly to the device namespace without attempting to locate
a predefined alias.

using the CreateFile function with "\\.\PhysicalDiskX" (where X is a valid integer value)
or "\\.\CdRomX". This allows you to access those devices directly, bypassing the file system.


The data/parity/stop (D/P/S) conventional notation specifies the framing of a serial connection.
The most common usage on microcomputers is 8/N/1 (8N1). This specifies 8 data bits, no parity,
1 stop bit. In this notation, the parity bit is not included in the data bits. 7/E/1 (7E1) means
that an even parity bit is added to the 7 data bits for a total of 8 bits between the start and stop bits.
If a receiver of a 7/E/1 stream is expecting an 8/N/1 stream, half the possible bytes will be interpreted
as having the high bit set.


Flow control
Main article: Flow control (data)

In many circumstances a transmitter might be able to send data faster than the receiver is able
to process it. To cope with this, serial lines often incorporate a "handshaking" method, usually
distinguished between hardware and software handshaking.

Hardware handshaking is done with extra signals, often the RS-232 RTS/CTS or DTR/DSR signal circuits.
Generally, the RTS and CTS are turned off and on from alternate ends to control data flow, for instance
when a buffer is almost full. DTR and DSR are usually on all the time and, per the RS-232 standard and
its successors, are used to signal from each end that the other equipment is actually present and
powered-up. However, manufacturers have over the years built many devices that implemented
non-standard variations on the standard, for example, printers that use DTR as flow control.

Software handshaking is done for example with ASCII control characters XON/XOFF to control the flow of data.
The XON and XOFF characters are sent by the receiver to the sender to control when the sender will send data,
that is, these characters go in the opposite direction to the data being sent. The circuit starts in
the "sending allowed" state. When the receiver's buffers approach capacity, the receiver sends
the XOFF character to tell the sender to stop sending data. Later, after the receiver has emptied
its buffers, it sends an XON character to tell the sender to resume transmission. It is an example
of in-band signaling, where control information is sent over the same channel as its data.

The advantage of hardware handshaking is that it can be extremely fast; it doesn't impose any particular
meaning such as ASCII on the transferred data; and it is stateless. Its disadvantage is that it requires
more hardware and cabling, and these must be compatible at both ends.

The advantage of software handshaking is that it can be done with absent or incompatible hardware handshaking
circuits and cabling. The disadvantage, common to all in-band control signaling, is that it introduces
complexities in ensuring that a) control messages get through even when data messages are blocked,
and b) data can never be mistaken for control signals. The former is normally dealt with by
the operating system or device driver; the latter normally by ensuring that control codes are "escaped"
(such as in the Kermit protocol) or omitted by design (such as in ANSI terminal control).

If no handshaking is employed, an overrun receiver might simply fail to receive data from the transmitter.
Approaches for preventing this include reducing the speed of the connection so that the receiver can always
keep up; increasing the size of buffers so it can keep up averaged over a longer time; using delays after
time-consuming operations (e.g. in termcap) or employing a mechanism to resend data which has been corrupted
(e.g. TCP).


Members of the COMMTIMEOUTS structure are all in milliseconds.
Total timeout = time coefficient ? number of characters required to read / write + time constant

For example, to read 10 characters, the total timeout for the read operation is calculated as:
Read total timeout = ReadTotalTimeoutMultiplier ? 10 + ReadTotalTimeoutConstant
It can be seen that the setting of interval timeout and total timeout is irrelevant,
which can facilitate the communication program to flexibly set various timeouts.

If all write timeout parameters are 0, no write timeout is used.
If ReadIntervalTimeout is 0, read interval timeout is not used.

If ReadTotalTimeoutMultiplier and ReadTotalTimeoutConstant are both 0,
the read timeout is not used.

If the read interval timeout is set to MAXDWORD and both the read time coefficient and the read time constant
are 0, the read operation returns immediately after reading the contents of the input buffer,
regardless of whether the required character was read.

When reading and writing to the serial port with overlap,
although ReadFile and WriteFile may return before completing the operation,
the timeout still works.In this case, the timeout specifies the completion time of the operation,
not the return time of ReadFile and WriteFile.


//purgecomm
Before reading and writing the serial port, we must use the PurgeComm () function to empty the buffer,
the function prototype:
BOOL PurgeComm (HANDLE hFile, / / ??serial handle DWORD dwFlags / / need to complete the operation);
parameter dwFlags specified to complete the operation, you can Is a combination of the following values:
PURGE_TXABORT interrupts all writes and returns immediately,
even if the write operation has not been completed.

PURGE_RXABORT interrupts all read operations and returns immediately,
even if the read operation has not been completed.
PURGE_TXCLEAR clear output buffer PURGE_RXCLEAR clear input buffer



BOOL ReadFile( HANDLE hFile, // Serial port handle
// The address of the data storage read in,
// The data read in will be stored in a memory area with the value of the pointer
LPVOID lpBuffer,
// The number of bytes of data to read
DWORD nNumberOfBytesToRead,
// points to a DWORD value, which returns the number of bytes actually read by the read operation
LPDWORD lpNumberOfBytesRead,
// In the overlap operation, this parameter points to an OVERLAPPED structure. When the operation is synchronized, this parameter is NULL.
LPOVERLAPPED lpOverlapped );


BOOL WriteFile( HANDLE hFile, // Serial port handle
// The address of the data store written,
// That is the value of the first address of the pointer
LPCVOID lpBuffer,
// The number of bytes of data to write
DWORD nNumberOfBytesToWrite,
// points to a DWORD value that returns the number of bytes actually written
LPDWORD lpNumberOfBytesWritten,
// When overlapping, this parameter points to an OVERLAPPED structure,
// This parameter is NULL when synchronizing.
LPOVERLAPPED lpOverlapped );


Synchronous or asynchronous ReadFile and WriteFile functions should be consistent with
the CreateFile function. The ReadFile function simply completes the operation by reading
the specified number of characters in the serial input buffer.

//int setSerialPortHandle(const HANDLE hCom);

*/
