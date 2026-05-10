#pragma once
#include <iostream>
#include <string>
#include <regex>

#include "..\SerialPortxjDll\MegSerialPortxj.h"
#include "..\CommonToolDll\NeuromoreArray.h" //NeuromoreArray.h"

#include "NeuromoreOpenBciCommand.h"

enum Direction {
	Input = 1,
	Output = 2,
	AllDirections = Input | Output
};

enum DataBits {
	Data5 = 5,
	Data6 = 6,
	Data7 = 7,
	Data8 = 8,
	UnknownDataBits = -1
};

enum Parity {
	NoParity = 0,
	EvenParity = 2,
	OddParity = 3,
	SpaceParity = 4,
	MarkParity = 5,
	UnknownParity = -1
};

enum StopBits {
	OneStop = 1,
	OneAndHalfStop = 3,
	TwoStop = 2,
	UnknownStopBits = -1
};
 

enum FlowControl {
	NoFlowControl,
	HardwareControl,
	SoftwareControl,
	UnknownFlowControl = -1
};
 

enum PinoutSignal {
	NoSignal = 0x00,
	TransmittedDataSignal = 0x01,
	ReceivedDataSignal = 0x02,
	DataTerminalReadySignal = 0x04,
	DataCarrierDetectSignal = 0x08,
	DataSetReadySignal = 0x10,
	RingIndicatorSignal = 0x20,
	RequestToSendSignal = 0x40,
	ClearToSendSignal = 0x80,
	SecondaryTransmittedDataSignal = 0x100,
	SecondaryReceivedDataSignal = 0x200
};

enum BaudRate {
	Baud1200 = 1200,
	Baud2400 = 2400,
	Baud4800 = 4800,
	Baud9600 = 9600,
	Baud19200 = 19200,
	Baud38400 = 38400,
	Baud57600 = 57600,
	Baud115200 = 115200,
	UnknownBaud = -1
};

enum OpenModeFlag {
	NotOpen = 0x0000,
	ReadOnly = 0x0001,
	WriteOnly = 0x0002,
	ReadWrite = ReadOnly | WriteOnly,
	Append = 0x0004,
	Truncate = 0x0008,
	Text = 0x0010,
	Unbuffered = 0x0020,
	NewOnly = 0x0040,
	ExistingOnly = 0x0080
};
enum SerialPortError {
	NoError,
	DeviceNotFoundError,
	PermissionError,
	OpenError,
	ParityError,
	FramingError,
	BreakConditionError,
	WriteError,
	ReadError,
	ResourceError,
	UnsupportedOperationError,
	UnknownError,
	TimeoutError,
	NotOpenError
};

//struct serial_struct {
//	int     type;
//	int     line;
//	unsigned int    port;
//	int     irq;
//	int     flags;
//	int     xmit_fifo_size;
//	int     custom_divisor;
//	int     baud_base;
//	unsigned short  close_delay;
//	char    io_type;
//	char    reserved_char[1];
//	int     hub6;
//	unsigned short  closing_wait;
//	unsigned short  closing_wait2;
//	unsigned char   *iomem_base;
//	unsigned short  iomem_reg_shift;
//	unsigned int    port_high;
//	unsigned long   iomap_base;
//};

class CNeuromoreSerialPort {
public:
	CNeuromoreSerialPort();
	CNeuromoreSerialPort(CString portName, CNeuromoreSerialPort* parent);
	CNeuromoreSerialPort(const char* portName, CNeuromoreSerialPort* parent);
	virtual ~CNeuromoreSerialPort();
public:


	CString				mPortName;

	// qt port wrapped by this class
	//serial_struct*				mQtPort;
	CMegSerialPortxj*				mQtPort;
public:
	CString GetPortName() { return mPortName; }

	// init / reset serial port (do this before / after using it)
	bool Init(const char* portName = NULL);
	bool IsInitialized() const { return (mQtPort != NULL); }
	void Reset();

	//open/close/states
	bool Open() { if (IsInitialized()) return mQtPort->open(ReadWrite);	return false; }
	void Close() { if (IsInitialized()) mQtPort->close(); }
	bool IsOpen() const { if (IsInitialized()) return mQtPort->isOpen();					return false; }
	bool IsWriteable() const { if (IsInitialized()) return mQtPort->isWritable();				return false; }
	bool IsReadable() const { if (IsInitialized()) return mQtPort->isReadable();				return false; }
	uint32 GetNumBytesAvailable() { if (IsInitialized()) return mQtPort->bytesAvailable();			return 0; }
	bool Flush() { if (IsInitialized()) return mQtPort->flush();						return false; }
	bool Clear() { if (IsInitialized()) return mQtPort->clear();						return false; }

	// configure port								  
	enum EParity {
		NO_PARITY = 0,
		EVEN_PARITY = 2,
		ODD_PARITY = 3
	};

	//bool SetBaudRate(uint32 rate) { if (IsInitialized()) return mQtPort->setBaudRate(rate);							return false; }
	//bool SetParity(EParity parity) { if (IsInitialized()) return mQtPort->setParity((Parity)parity);		return false; }
	//bool SetNumDataBits(uint32 numBits) { if (IsInitialized()) return mQtPort->setDataBits((DataBits)numBits); return false; }
	//bool SetNumStopBits(uint32 numBits) { if (IsInitialized()) return mQtPort->setStopBits((StopBits)numBits); return false; }

	// nonblocking read/write
	//int Write(const char* data, uint32 numBytes) { if (IsInitialized()) return mQtPort->write(data, numBytes); return 0; }
	//int Read(char* data, uint32 numBytes) { if (IsInitialized()) return mQtPort->read(data, numBytes);  return 0; }
	//bool GetChar(char* character) { if (IsInitialized()) return mQtPort->getChar(character);  return false; }
	//void UngetChar(char character) { if (IsInitialized()) mQtPort->ungetChar(character); }

	// read/write line
	//bool CanReadLine() { if (IsInitialized()) return mQtPort->canReadLine();  return false; }
	//int ReadLine(CString& outLine) { if (!IsInitialized()) return 0; int size = mQtPort->readLine(outLine.AsChar(), outLine.GetLength()); outLine.Resize(size); return size; }
	//int WriteLine(const CString& line) { if (IsInitialized()) return mQtPort->write(line.AsChar(), line.GetLength()) + mQtPort->write("\n", 1); return 0; }

	//CString ReadAll() { if (IsInitialized()) return FromQtCString(QCString::fromLatin1(mQtPort->readAll()));  return ""; }

	//// wait max. msec milliseconds for data, return false if timeout was reached
	//bool WaitForRead(uint32 msec) { if (!IsInitialized()) return false; /*if (GetNumBytesAvailable() > 0) return true; */return mQtPort->waitForReadyRead(msec); }
	//bool WaitForWrite(uint32 msec) { if (IsInitialized()) return mQtPort->waitForBytesWritten(msec); return false; }

	//void PrintError() { Core::LogError("SerialPort: Error %i (%s)", mQtPort->error(), FromQtCString(mQtPort->errorCString()).AsChar()); }

	//
	// helpers
	//

	static CNeuromoreArray<CString> FindPortsByDescription(const char* description);
	static CNeuromoreArray<CString> FindPortsByUsbID(uint16 productID, uint16 vendorID);

	static CNeuromoreArray<CString> FindBluetoothPorts();
	static CNeuromoreArray<CString> FindAllPorts();

	static CString& LogPortsToCString(CString& inOutCString);

	static CString CreateWindowsCOMPortName(uint32 portNumber, bool doubleDigitEscape = true);
	static CString FormatWindowsCOMPortName(const char* portName, bool doubleDigitEscape = true);
	static uint32 ExtractPortNumber(const char* portName);

//signals:
//	void DataAvailable();


};

