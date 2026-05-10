#include "stdafx.h"
#include "MeSerial.h"


CMeSerial::CMeSerial()
{
}
CMeSerial::CMeSerial(const CString portName)
{
	port_name = portName;//strcpy_s(this->port_name, port_name);
	port_descriptor = NULL;

}

CMeSerial::~CMeSerial()
{
	close_serial_port();

}

bool CMeSerial::is_port_open()
{
	return (this->port_descriptor != NULL);
}

int CMeSerial::open_serial_port()
{
	this->port_descriptor =
		CreateFile(this->port_name, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
	if (this->port_descriptor == INVALID_HANDLE_VALUE)
		return SerialExitCodes::OPEN_PORT_ERROR;
	return SerialExitCodes::OK;
}
CString CMeSerial::get_port_name()
{
	return port_name;
}

int CMeSerial::set_serial_port_settings(int ms_timeout)
{
	DCB dcb_serial_params = { 0 };
	COMMTIMEOUTS timeouts = { 0 };
	dcb_serial_params.DCBlength = sizeof(dcb_serial_params);
	if (GetCommState(this->port_descriptor, &dcb_serial_params) == 0) {
		CloseHandle(this->port_descriptor);
		return SerialExitCodes::GET_PORT_STATE_ERROR;
	}

	dcb_serial_params.BaudRate = CBR_115200;
	dcb_serial_params.ByteSize = 8;
	dcb_serial_params.StopBits = ONESTOPBIT;
	dcb_serial_params.Parity = NOPARITY;
	if (SetCommState(this->port_descriptor, &dcb_serial_params) == 0) {
		CloseHandle(this->port_descriptor);
		return SerialExitCodes::SET_PORT_STATE_ERROR;
	}

	timeouts.ReadIntervalTimeout = ms_timeout;
	timeouts.ReadTotalTimeoutConstant = ms_timeout;
	timeouts.ReadTotalTimeoutMultiplier = 100;
	timeouts.WriteTotalTimeoutConstant = 50;
	timeouts.WriteTotalTimeoutMultiplier = 10;
	if (SetCommTimeouts(this->port_descriptor, &timeouts) == 0) {
		CloseHandle(this->port_descriptor);
		return SerialExitCodes::SET_TIMEOUT_ERROR;
	}
	return OK;
}

int CMeSerial::read_from_serial_port(void *bytes_to_read, int size)
{
	DWORD readed;
	if (!ReadFile(this->port_descriptor, bytes_to_read, size, &readed, NULL))
		return 0;
	return (int)readed;
}

int CMeSerial::send_to_serial_port(const void *message, int length)
{
	DWORD bytes_written;
	if (!WriteFile(this->port_descriptor, message, length, &bytes_written, NULL))
		return 0;
	return bytes_written;
}

int CMeSerial::close_serial_port()
{
	if (this->is_port_open()) {
		CloseHandle(this->port_descriptor);
		this->port_descriptor = NULL;
	}
	return SerialExitCodes::OK;
}
