#pragma once

enum SerialExitCodes {
	OK = 0,
	OPEN_PORT_ERROR = -1,
	GET_PORT_STATE_ERROR = -2,
	SET_PORT_STATE_ERROR = -3,
	SET_TIMEOUT_ERROR = -4,
	CLOSE_ERROR = -5
};

class AFX_EXT_CLASS  CMeSerial
{
public:
	CMeSerial();
	CMeSerial(const CString portName); //CMeSerial(const char *port_name)
	~CMeSerial();
protected:
	CString port_name;// char port_name[1024];
 	HANDLE port_descriptor;
public:
	int open_serial_port();
	bool is_port_open();
	int set_serial_port_settings(int ms_timeout = 1000);
	int read_from_serial_port(void *bytes_to_read, int size);
	int send_to_serial_port(const void *message, int length);
	int close_serial_port();
	CString get_port_name();
 

};
	//char *get_port_name()
	//{
	//	return port_name;
	//}
//#ifdef _WIN32
//	HANDLE port_descriptor;
//#else
//	int port_descriptor;
//#endif