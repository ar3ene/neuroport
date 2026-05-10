#pragma once
#include <string>
#include <tuple>
#include "..\MeAcqCtrExgDll\ExgCommandOpenBci.h"

#define OPENBCI_RAWADS_SZ 3
#define OPENBCI_RAWAUX_SZ 2
#define WIFISHIELD_SAMPLRATE 1000;  //sample rate used by OpenBCI board...set by its Arduino code

#define MAX_CAPTURE_SAMPLES (86400 * 250) // should be enough for one day of capturing
#define OPENBCI_WIFI_SERVICENAME "HTTP"
#define OPENBCI_WIFI_HTTP_PORT 80
//#define OPENBCI_SERVERPORT 80
//#define	 OPENBCI_WIFI_PORT 80		 //192.168.0.1
#define	 OPENBCI_WIFI_IPADRES "192.168.4.1"		 //direct mode, or Hotspot  http://192.168.4.1   192.168.0.1
#define	 OPENBCI_WIFI_IPADRES_LOCAL "192.168.4.2"	//echo - ne "W1\tMyWiFi\t1234\ta1:b2:c3:d4:e5:f6\t1" | nc 192.168.4.1 7878 - u - w 1 | hexdump - C

#define OPENBCI_WIFI_WEBADRS 192.168.1.100  //http://192.168.1.100/wifi to start the WiFi Manager

#define IPV4_MULTICASET_ADRES "239.255.255.250" // MULTICAST Address   224.0.0.0 - 239.255.255.255 ;224.0.0.0 through 224.0.0.255 is reserved for local purposes
#define UDP_MULTICASET_PORTNUM 		  1900
#define UDP_MULTICASET_SERVICENAME    "1900"
//#define  OPENBCI_WIFISHIELD_UUID  "openbci-2af1.local" 		 // shield_uuid
// #define MULTICAST_ADRES       "streaming_board://225.1.1.1:6677" //from "224.0.0.0" to "239.255.255.255"

// to control the WiFi Shield through HTTP commands :https://app.swaggerhub.com/apis/pushtheworld/openbci-wifi-server/2.0.0

static char MULTICAST_WIFISHIELD_OPENBCI[] = "M-SEARCH * HTTP/1.1\r\n"\
"HOST: 239.255.255.250:1900\r\n"\
"MAN: \"ssdp:discover\"\r\n"\
"MX: 3\r\n"\
"ST: urn:schemas-upnp-org:device:Basic:1\r\n"\
"\r\n"; 
// "USER-AGENT: RTLINUX/5.0 UDAP/2.0 printer/4\r\n\r\n";

static char GETWIFISHIELD_HTTP1_1[] = "GET / HTTP/1.1\r\n\r\n";

#define LOCAL_IPADRES_SZ 80
#define ADS1299_Vref 4.5
#define ADS1299_gain 24.0


const int nOpenBciPkgSz33 = 33;// static  static constexpr int nOpenBciPkgSz33 = 33;
const int nOpenBciPkg6Transact = 6; // should be even for correct parsing in daisy//constexpr
const int nOpenBciPTsz4Transact = 198; //==nOpenBciPkgSz33 * nOpenBciPkg6Transact;
//const double eeg_scale = ADS1299_Vref / float((pow(2, 23) - 1)) / ADS1299_gain * 1000000.;
//const double accel_scale = 0.002 / (pow(2, 4));
//const double eeg_scale = ADS1299_Vref / float((pow(2, 23) - 1)) / ADS1299_gain * 1000000.;
//const double accel_scale = 0.002 / (pow(2, 4));
//float eeg_scale = ADS1299_Vref / float((pow(2, 23) - 1)) / ADS1299_gain * 1000000.;
//float accel_scale = 0.002 / (pow(2, 4));
static int threshold_railed = int(pow(2, 23) - 1000);  //fully railed should be +/- 2^23, so set this threshold close to that value
static int threshold_railed_warn = int(pow(2, 23)*0.9); //set a somewhat smaller value as the warning threshold


#define CYTON_WIFI_SR16000 "~0"
#define CYTON_WIFI_SR8000 "~1"
#define CYTON_WIFI_SR4000 "~2"
#define CYTON_WIFI_SR2000 "~3"
#define CYTON_WIFI_SR1000 "~4"
#define CYTON_WIFI_SR500 "~5"
#define CYTON_WIFI_SR250 "~6"

#define CYTON_WIFI_GETSR "~~"

enum class BrainFlowExitCodes : int
{
	STATUS_OK = 0,
	PORT_ALREADY_OPEN_ERROR = 1,
	UNABLE_TO_OPEN_PORT_ERROR = 2,
	SET_PORT_ERROR = 3,
	BOARD_WRITE_ERROR = 4,
	INCOMMING_MSG_ERROR = 5,
	INITIAL_MSG_ERROR = 6,
	BOARD_NOT_READY_ERROR = 7,
	STREAM_ALREADY_RUN_ERROR = 8,
	INVALID_BUFFER_SIZE_ERROR = 9,
	STREAM_THREAD_ERROR = 10,
	STREAM_THREAD_IS_NOT_RUNNING = 11,
	EMPTY_BUFFER_ERROR = 12,
	INVALID_ARGUMENTS_ERROR = 13,
	UNSUPPORTED_BOARD_ERROR = 14,
	BOARD_NOT_CREATED_ERROR = 15,
	ANOTHER_BOARD_IS_CREATED_ERROR = 16,
	GENERAL_ERROR = 17,
	SYNC_TIMEOUT_ERROR = 18,
	JSON_NOT_FOUND_ERROR = 19,
	NO_SUCH_DATA_IN_JSON_ERROR = 20
};

typedef enum MeBfExitCodes
{
	STATUS_OK = 0,
	PORT_ALREADY_OPEN_ERROR = 1,
	UNABLE_TO_OPEN_PORT_ERROR = 2,
	SET_PORT_ERROR = 3,
	BOARD_WRITE_ERROR = 4,
	INCOMMING_MSG_ERROR = 5,
	INITIAL_MSG_ERROR = 6,
	BOARD_NOT_READY_ERROR = 7,
	STREAM_ALREADY_RUN_ERROR = 8,
	INVALID_BUFFER_SIZE_ERROR = 9,
	STREAM_THREAD_ERROR = 10,
	STREAM_THREAD_IS_NOT_RUNNING = 11,
	EMPTY_BUFFER_ERROR = 12,
	INVALID_ARGUMENTS_ERROR = 13,
	UNSUPPORTED_BOARD_ERROR = 14,
	BOARD_NOT_CREATED_ERROR = 15,
	ANOTHER_BOARD_IS_CREATED_ERROR = 16,
	GENERAL_ERROR = 17,
	SYNC_TIMEOUT_ERROR = 18,
	JSON_NOT_FOUND_ERROR = 19,
	NO_SUCH_DATA_IN_JSON_ERROR = 20
};// MeBrainFlowExitCodes;



enum class FilterTypes : int
{
	BUTTERWORTH = 0,
	CHEBYSHEV_TYPE_1 = 1,
	BESSEL = 2
};

enum class AggOperations : int
{
	MEAN = 0,
	MEDIAN = 1,
	EACH = 2
};

enum class WindowFunctions : int
{
	NO_WINDOW = 0,
	HANNING = 1,
	HAMMING = 2,
	BLACKMAN_HARRIS = 3
};

enum class DetrendOperations : int
{
	NONE = 0,
	CONSTANT = 1,
	LINEAR = 2
};

enum class IpProtocolType {
	NONE = 0,
	UDP = 1,
	TCP = 2
};
enum  OPENBCI_WIFI_READSTREAM_MODE
{
	OBW_READSTREAM0FAST = 0,
	OBW_READSTREAM1BASIC,
	OBW_READSTREAM2STD,
	OBW_READSTREAM3PROF,

};



// we pass this structure from user API as a json string
struct BrainFlowInputParams {
	std::string serial_port;
	std::string mac_address;
	std::string ip_address;
	int ip_port;
	int ip_protocol;
	std::string other_info;	  //master board id
	int timeout;
	std::string serial_number;

	BrainFlowInputParams()
	{
		serial_port = "";
		mac_address = "";
		ip_address = "";
		ip_port = 0;
		ip_protocol = (int)IpProtocolType::NONE;
		other_info = "";
		timeout = 10;
		serial_number = "";
	}

	// default copy constructor and assignment operator are ok, need less operator to use in map
	bool operator< (const struct BrainFlowInputParams &other) const
	{
		return std::tie(serial_port, mac_address, ip_address, ip_port, ip_protocol, other_info,
						timeout, serial_number) < std::tie(other.serial_port, other.mac_address,
						other.ip_address, other.ip_port, other.ip_protocol,
						other.other_info, timeout, serial_number);

		//return std::tie(serial_port, mac_address, ip_address, ip_port, ip_protocol, other_info,
		//				timeout) < std::tie(other.serial_port, other.mac_address, other.ip_address,
		//				other.ip_port, other.ip_protocol, other.other_info, timeout);
	}
};



class  AFX_EXT_CLASS CAcqBoardConstant
{
public:
	CAcqBoardConstant();
	~CAcqBoardConstant();
};

/*
 These are directly copied from BrainFlow and Wifi shield sources;
 239.255.255.250 (IPv4 site-local address)
 [FF02::C] (IPv6 link-local)
 [FF05::C] (IPv6 site-local)
 [FF08::C] (IPv6 organization-local)
 [FF0E::C] (IPv6 global)
 What is the 239.255.255.250 IP address traffic seen many times in the switch's multicast table?
 This address is used for UPnP (Universal Plug and Play)/SSDP (Simple Service Discovery Protocol) by various vendors to advertise the capabilities of (or discover) devices on a VLAN. MAC OS, Microsoft Windows, IOS and other operating systems and applications use this protocol.
 Since each client device will most likely be using this protocol to advertise its capabilities to other devices, UPnP/SSDP traffic volume can quickly increase due to flooding of the traffic on a network proportional to the amount of new devices and services connecting to the network.

enum class BoardIds : int
{
	STREAMING_BOARD = -2,
	SYNTHETIC_BOARD = -1,
	CYTON_BOARD = 0,
	GANGLION_BOARD = 1,
	CYTON_DAISY_BOARD = 2,
	NOVAXR_BOARD = 3,
	GANGLION_WIFI_BOARD = 4,
	CYTON_WIFI_BOARD = 5,
	CYTON_DAISY_WIFI_BOARD = 6,
	BRAINBIT_BOARD = 7,
	UNICORN_BOARD = 8,
	CALLIBRI_EEG_BOARD = 9,
	CALLIBRI_EMG_BOARD = 10,
	CALLIBRI_ECG_BOARD = 11,
	FASCIA_BOARD = 12,
	NOTION_OSC_BOARD = 13
};

typedef enum MeBoardIds //by jing
{
	STREAMING_BOARD = -2,
	SYNTHETIC_BOARD = -1,
	CYTON_BOARD = 0,
	GANGLION_BOARD = 1,
	CYTON_DAISY_BOARD = 2,
	NOVAXR_BOARD = 3,
	GANGLION_WIFI_BOARD = 4,
	CYTON_WIFI_BOARD = 5,
	CYTON_DAISY_WIFI_BOARD = 6,
	BRAINBIT_BOARD = 7,
	UNICORN_BOARD = 8,
	CALLIBRI_EEG_BOARD = 9,
	CALLIBRI_EMG_BOARD = 10,
	CALLIBRI_ECG_BOARD = 11,
	FASCIA_BOARD = 12,
	NOTION_OSC_BOARD = 13
};// MeBoardIds;
*/
//typedef enum CustomExitCodes {
//	STATUS_OK = 0,
//	PORT_ALREADY_OPEN_ERROR = 1,
//	UNABLE_TO_OPEN_PORT_ERROR = 2,
//	SET_PORT_ERROR = 3,
//	BOARD_WRITE_ERROR = 4,
//	INCOMMING_MSG_ERROR = 5,
//	INITIAL_MSG_ERROR = 6,
//	BOARD_NOT_READY_ERROR = 7,
//	STREAM_ALREADY_RUN_ERROR = 8,
//	INVALID_BUFFER_SIZE_ERROR = 9,
//	STREAM_THREAD_ERROR = 10,
//	STREAM_THREAD_IS_NOT_RUNNING = 11,
//	EMPTY_BUFFER_ERROR = 12,
//	INVALID_ARGUMENTS_ERROR = 13,
//	UNSUPPORTED_BOARD_ERROR = 14,
//	BOARD_NOT_CREATED_ERROR = 15,
//	ANOTHER_BOARD_IS_CREATED_ERROR = 16,
//	GENERAL_ERROR = 17,
//	SYNC_TIMEOUT_ERROR = 18,
//	JSON_NOT_FOUND_ERROR = 19,
//	NO_SUCH_DATA_IN_JSON_ERROR = 20
//} CustomExitCodes;

//typedef enum BoardIds{
//	STREAMING_BOARD = -2,
//	SYNTHETIC_BOARD = -1,
//	CYTON_BOARD = 0,
//	GANGLION_BOARD = 1,
//	CYTON_DAISY_BOARD = 2,
//	NOVAXR_BOARD = 3,
//	GANGLION_WIFI_BOARD = 4,
//	CYTON_WIFI_BOARD = 5,
//	CYTON_DAISY_WIFI_BOARD = 6,
//	BRAINBIT_BOARD = 7,
//	UNICORN_BOARD = 8
//} BoardIds;