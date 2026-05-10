#include "stdafx.h"

#include <chrono>
#include <ctype.h>
#include <queue>
#include <stdlib.h>
#include <string.h>
#include <thread>

#include "MeGanglionLib.h"
//#include "ganglion_bglib\inc\cmd_def.h"
//#include "ganglion_bglib\inc\uart.h"
//#include "ganglion_bglib\inc\helpers.h"
// read Bluetooth_Smart_Software_v1.3.1_API_Reference.pdf to understand this code
enum State {
	NONE = 0,
	INIT_CALLED = 1,
	INITIAL_CONNECTION = 2,
	OPEN_CALLED = 3,
	CONFIG_CALLED = 4,
	CLOSE_CALLED = 5,
	GET_DATA_CALLED = 6,
	WRITE_TO_CLIENT_CHAR = 7
};

#define FIRST_HANDLE 0x0001
#define LAST_HANDLE 0xffff
//namespace GanglionLib {
volatile int exit_code = (int)SYNC_ERROR;
char uart_port[1024];
int timeout = 15;
std::queue<struct GanglionData> data_queue;
volatile bd_addr connect_addr;
volatile uint8 connection = -1;
volatile uint16 ganglion_handle_start = 0;
volatile uint16 ganglion_handle_end = 0;
volatile uint16 ganglion_handle_recv = 0;
volatile uint16 ganglion_handle_send = 0;
volatile uint16 client_char_handle = 0;
volatile State state =
State::NONE; // same callbacks are triggered by different methods we need to differ them
volatile bool should_stop_stream = true;

bool initialized = false;
std::thread read_characteristic_thread;

HANDLE serial_handle;

void uart_close()
{
	CloseHandle(serial_handle);
}

int read_message(int timeout_ms)
{
	unsigned char *data = NULL;
	struct ble_header hdr;
	int r;

	r = uart_rx(sizeof(hdr), (unsigned char *)&hdr, timeout_ms);
	if (!r) {
		return -1; // timeout
	} else if (r < 0) {
		exit_code = (int) PORT_OPEN_ERROR;
		return 1; // fails to read
	}
	if (hdr.lolen) {
		data = new unsigned char[hdr.lolen];
		r = uart_rx(hdr.lolen, data, UART_TIMEOUT);
		if (r <= 0) {
			exit_code = (int)PORT_OPEN_ERROR;
			delete[] data;
			return 1; // fails to read
		}
	}

	const struct ble_msg *msg = ble_get_msg_hdr(hdr);
	if (msg) {
		msg->handler(data);
	}
	delete[] data;
	return 0;
}

void output(uint8 len1, uint8 *data1, uint16 len2, uint8 *data2)
{
	if (uart_tx(len1, data1) || uart_tx(len2, data2)) {
		exit_code = (int) PORT_OPEN_ERROR;
	}
}


int reset_ble_dev()
{
	// Reset dongle to get it into known state
	ble_cmd_system_reset(0);
	uart_close();
	int i;
	for (i = 0; i < 5; i++) {
#ifdef _WIN32
		Sleep(500);
#else
		usleep(500000);
#endif
		if (!uart_open(uart_port)) {
			break;
		}
	}
	if (i == 5) {
		return (int)PORT_OPEN_ERROR;
	}
	return (int)GangCustomExitCodes::G_STATUS_OK;
}
int wait_for_callback(int num_seconds)
{
	auto start_time = std::chrono::high_resolution_clock::now();
	int run_time = 0;
	while ((run_time < num_seconds) && (exit_code == (int)SYNC_ERROR)) {
		if (read_message(UART_TIMEOUT) > 0) {
			break;
		}
		auto end_time = std::chrono::high_resolution_clock::now();
		run_time =
			std::chrono::duration_cast<std::chrono::seconds> (end_time - start_time).count();
	}
	return exit_code;
}


int open_ble_dev()
{
	exit_code = (int)SYNC_ERROR;
	// send command to connect
	state = State::INITIAL_CONNECTION;
	ble_cmd_gap_connect_direct(&connect_addr, gap_address_type_random, 40, 60, 100, 0);
	int res = wait_for_callback(timeout);
	if (res != (int)GangCustomExitCodes::G_STATUS_OK) {
		return res;
	}
	state = State::OPEN_CALLED;

	exit_code = (int)SYNC_ERROR;
	uint8 primary_service_uuid[] = { 0x00, 0x28 };
	ble_cmd_attclient_read_by_group_type(
		connection, FIRST_HANDLE, LAST_HANDLE, 2, primary_service_uuid);

	res = wait_for_callback(timeout);
	if (res != (int)GangCustomExitCodes::G_STATUS_OK) {
		return res;
	}

	// from siliconlabs forum - write 0x00001 to enable notifications
	// copypasted in start_stream method but lets keep it in 2 places
	uint8 configuration[] = { 0x01, 0x00 };
	state = State::WRITE_TO_CLIENT_CHAR;
	exit_code = (int) SYNC_ERROR;
	ble_cmd_attclient_attribute_write(connection, client_char_handle, 2, &configuration);
	ble_cmd_attclient_execute_write(connection, 1);
	return wait_for_callback(timeout);
}


	void read_characteristic_worker()
	{
		while (!should_stop_stream) {
			read_message(UART_TIMEOUT);
		}
	}

	int initialize(void *param)
	{
		if (!initialized) {
			if (param == NULL) {
				return (int)GangCustomExitCodes::PORT_OPEN_ERROR;
			}
			struct GanglionInputData *input = (struct GanglionInputData *)param;
			strcpy(uart_port, input->uart_port);
			timeout = input->timeout;
			bglib_output = output;
			exit_code = (int)GangCustomExitCodes::SYNC_ERROR;
			initialized = true;
		}
		return (int)GangCustomExitCodes::G_STATUS_OK;
	}

	int open_ganglion(void *param)
	{
		if (uart_open(uart_port)) {
			return (int)GangCustomExitCodes::PORT_OPEN_ERROR;
		}
		int res = reset_ble_dev();
		if (res != (int)GangCustomExitCodes::G_STATUS_OK) {
			return res;
		}
		exit_code = (int)GangCustomExitCodes::SYNC_ERROR;
		state = State::OPEN_CALLED;
		ble_cmd_gap_discover(gap_discover_observation);

		res = wait_for_callback(timeout);
		if (res != (int)GangCustomExitCodes::G_STATUS_OK) {
			return res;
		}
		ble_cmd_gap_end_procedure();
		return open_ble_dev();
	}

	int open_ganglion_mac_addr(void *param)
	{
		if (uart_open(uart_port)) {
			return (int)GangCustomExitCodes::GANGLION_NOT_FOUND_ERROR;
		}
		int res = reset_ble_dev();
		if (res != (int)GangCustomExitCodes::G_STATUS_OK) {
			return res;
		}
		exit_code = (int)GangCustomExitCodes::SYNC_ERROR;
		state = State::OPEN_CALLED;
		char *mac_addr = (char *)param;
		// convert string mac addr to bd_addr struct
		for (int i = 0; i < strlen(mac_addr); i++) {
			mac_addr[i] = tolower(mac_addr[i]);
		}
		short unsigned int addr[6];
		if (sscanf(mac_addr, "%02hx:%02hx:%02hx:%02hx:%02hx:%02hx", &addr[5], &addr[4], &addr[3],
			&addr[2], &addr[1], &addr[0]) == 6) {
			for (int i = 0; i < 6; i++) {
				connect_addr.addr[i] = addr[i];
			}
		} else {
			return (int)GangCustomExitCodes::INVALID_MAC_ADDR_ERROR;
		}
		return open_ble_dev();
	}

#ifdef __linux__
	int stop_stream(void *param)
	{
		// dirty hack to solve https://github.com/Andrey1994/brainflow/issues/24
		// for Ubuntu callbacks for config_board are not triggered often if streaming is running.
		// Assumption - maybe serial buffer size is smaller in Ubuntu and notification messages fill
		// entire buffer. Solution for this assumption - call ble_cmd_attclient_attribute_write all
		// the time in the thread instead single invocation.
		// No idea about value for serial buffer size, educated guess - maybe its equal to page
		// size(4kb) and no idea about ways to check/change it
		if (!initialized) {
			return (int)GangCustomExitCodes::GANGLION_IS_NOT_OPEN_ERROR;
		}
		if (!should_stop_stream) {
			should_stop_stream = true;
			read_characteristic_thread.join();
		}
		exit_code = (int)GangCustomExitCodes::SYNC_ERROR;
		char *config = (char *)param;
		int len = strlen(config);
		state = State::CONFIG_CALLED;
		if (!ganglion_handle_send) {
			return (int)GangCustomExitCodes::SEND_CHARACTERISTIC_NOT_FOUND_ERROR;
		}
		volatile bool stop_config_thread = false;
		std::thread config_thread = std::thread([&]() {
			while (!stop_config_thread) {
				ble_cmd_attclient_attribute_write(
					connection, ganglion_handle_send, 1, (uint8 *)"s");
			}
		});
		int res = wait_for_callback(timeout);
		stop_config_thread = true;
		config_thread.join();
		// need to remove generated by thread above messages from serial port buffer
		int l = 1;
		unsigned char temp_data;
		while (l > 0) {
			l = uart_rx(l, &temp_data, 1000);
		}
		return res;
	}
#else
	int gStopStream(void *param)
	{
		// hack above doesnt work well on windows and not needed for windows/macos
		if (!should_stop_stream) {
			should_stop_stream = true;
			read_characteristic_thread.join();
		}
		int res = config_board((char *)"s");
		while (!data_queue.empty()) {
			data_queue.pop();
		}
		return res;
	}
#endif

	int gStartStream(void *param)
	{
		int res = config_board((char *)"b");
		if (res != (int)GangCustomExitCodes::G_STATUS_OK) {
			return res;
		}
		// from silicanlabs forum - write 0x00001 to enable notifications
		uint8 configuration[] = { 0x01, 0x00 };
		state = State::WRITE_TO_CLIENT_CHAR;
		exit_code = (int)SYNC_ERROR;
		ble_cmd_attclient_attribute_write(connection, client_char_handle, 2, &configuration);
		res = wait_for_callback(timeout);
		if (res == (int)GangCustomExitCodes::G_STATUS_OK) {
			should_stop_stream = false;
			read_characteristic_thread = std::thread(read_characteristic_worker);
		}
		return res;
	}

	int close_ganglion(void *param)
	{
		if (!initialized) {
			return (int)GangCustomExitCodes::GANGLION_IS_NOT_OPEN_ERROR;
		}
		state = State::CLOSE_CALLED;

		if (!should_stop_stream) {
			gStopStream(NULL);
		}

		connection = -1;
		ganglion_handle_start = 0;
		ganglion_handle_end = 0;
		ganglion_handle_recv = 0;
		ganglion_handle_send = 0;

		uart_close();

		return (int)GangCustomExitCodes::G_STATUS_OK;
	}

	int get_data(void *param)
	{
		if (!initialized) {
			return (int)GangCustomExitCodes::GANGLION_IS_NOT_OPEN_ERROR;
		}
		if (should_stop_stream) {
			return (int)GangCustomExitCodes::NO_DATA_ERROR;
		}
		state = State::GET_DATA_CALLED;
		if (data_queue.empty()) {
			return (int)GangCustomExitCodes::NO_DATA_ERROR;
		}
		try {
			struct GanglionData *board_data = (struct GanglionData *)param;
			struct GanglionData data = data_queue.front();
			board_data->timestamp = data.timestamp;
			for (int i = 0; i < 20; i++) {
				board_data->data[i] = data.data[i];
			}
			data_queue.pop();
		} catch (...) {
			// todo ?
		}
		return (int)GangCustomExitCodes::G_STATUS_OK;
	}

	int config_board(void *param)
	{
		if (!initialized) {
			return (int)GangCustomExitCodes::GANGLION_IS_NOT_OPEN_ERROR;
		}
		exit_code = (int)GangCustomExitCodes::SYNC_ERROR;
		char *config = (char *)param;
		int len = strlen(config);
		state = State::CONFIG_CALLED;
		if (!ganglion_handle_send) {
			return (int)GangCustomExitCodes::SEND_CHARACTERISTIC_NOT_FOUND_ERROR;
		}
		ble_cmd_attclient_attribute_write(connection, ganglion_handle_send, len, (uint8 *)config);
		return wait_for_callback(timeout);
	}

	int release(void *param)
	{
		if (initialized) {
			close_ganglion(NULL);
			state = State::NONE;
			initialized = false;
			while (!data_queue.empty()) {
				data_queue.pop();
			}
		}
		return (int)GangCustomExitCodes::G_STATUS_OK;
	}

//} // GanglionLib


CMeGanglionLib::CMeGanglionLib()
{
}


CMeGanglionLib::~CMeGanglionLib()
{
}
