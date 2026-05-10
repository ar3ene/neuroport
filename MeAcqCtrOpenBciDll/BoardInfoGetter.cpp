#include "stdafx.h"
#include "BoardInfoGetter.h"
#include <fstream>
#include <sstream>
#include <string.h>
#include <string>
#include <vector>

#include "BoardInfoGetter.h" //board_info_getter.h"
#include "AcqBoardConstant.h" //brainflow_constants.h"
#include "GetDllPath.h" //#include "get_dll_dir.h"
//
////#include "json\json.hpp" //json.hpp"
//
//#define JSON_FILE_NAME "brainflow_boards.json"
//
////using json = nlohmann::json;

//brainflow_boards_json[] = {
	//	{ "boards", {
	//		{ "-1",
	//		{ { "name", "Synthetic" },
	//		{ "sampling_rate", 250 },
	//		{ "package_num_channel", 0 },
	//		{ "battery_channel", 29 },
	//		{ "timestamp_channel", 30 },
	//		{ "num_rows", 31 },
	//		{ "eeg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "eeg_names", "Fz,C3,Cz,C4,Pz,PO7,Oz,PO8,F5,F7,F3,F1,F2,F4,F6,F8" },
	//		{ "emg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "ecg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "eog_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "accel_channels", { 17, 18, 19 } },
	//		{ "gyro_channels", { 20, 21, 22 } },
	//		{ "eda_channels", { 23 } },
	//		{ "ppg_channels", { 24, 25 } },
	//		{ "temperature_channels", { 26 } },
	//		{ "resistance_channels", { 27, 28 } }
	//		} },
	//		{ "0",
	//		{ { "name", "Cyton" },
	//		{ "sampling_rate", 250 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 22 },
	//		{ "num_rows", 23 },
	//		{ "eeg_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "eeg_names", "Fp1,Fp2,C3,C4,P7,P8,O1,O2" },
	//		{ "emg_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "ecg_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "eog_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "accel_channels", { 9, 10, 11 } },
	//		{ "analog_channels", { 19, 20, 21 } },
	//		{ "other_channels", { 12, 13, 14, 15, 16, 17, 18 } }
	//		} },
	//		{ "1",
	//		{ { "name", "Ganglion" },
	//		{ "sampling_rate", 200 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 13 },
	//		{ "num_rows", 14 },
	//		{ "eeg_channels", { 1, 2, 3, 4 } },
	//		{ "emg_channels", { 1, 2, 3, 4 } },
	//		{ "ecg_channels", { 1, 2, 3, 4 } },
	//		{ "eog_channels", { 1, 2, 3, 4 } },
	//		{ "accel_channels", { 5, 6, 7 } },
	//		{ "resistance_channels", { 8, 9, 10, 11, 12 } }
	//		} },
	//		{ "2",
	//		{ { "name", "CytonDaisy" },
	//		{ "sampling_rate", 125 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 30 },
	//		{ "num_rows", 31 },
	//		{ "eeg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "eeg_names", "Fp1,Fp2,C3,C4,P7,P8,O1,O2,F7,F8,F3,F4,T7,T8,P3,P4" },
	//		{ "emg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "ecg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "eog_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "accel_channels", { 17, 18, 19 } },
	//		{ "analog_channels", { 27, 28, 29 } },
	//		{ "other_channels", { 20, 21, 22, 23, 24, 25, 26 } }
	//		} },
	//		{ "3",
	//		{ { "name", "NovaXR" },
	//		{ "sampling_rate", 500 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 22 },
	//		{ "num_rows", 23 },
	//		{ "battery_channel", 21 },
	//		{ "eeg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 15, 16 } },
	//		{ "emg_channels", { 9, 10, 11, 12, 13, 14 } },
	//		{ "eda_channels", { 19 } },
	//		{ "ppg_channels", { 17, 18 } },
	//		{ "temperature_channels", { 20 } }
	//		} },
	//		{ "4",
	//		{ { "name", "GanglionWifi" },
	//		{ "sampling_rate", 1600 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 23 },
	//		{ "num_rows", 24 },
	//		{ "eeg_channels", { 1, 2, 3, 4 } },
	//		{ "emg_channels", { 1, 2, 3, 4 } },
	//		{ "ecg_channels", { 1, 2, 3, 4 } },
	//		{ "eog_channels", { 1, 2, 3, 4 } },
	//		{ "accel_channels", { 5, 6, 7 } },
	//		{ "analog_channels", { 15, 16, 17 } },
	//		{ "other_channels", { 8, 9, 10, 11, 12, 13, 14 } },
	//		{ "resistance_channels", { 18, 19, 20, 21, 22 } }
	//		} },
	//		{ "5",
	//		{ { "name", "CytonWifi" },
	//		{ "sampling_rate", 1000 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 22 },
	//		{ "num_rows", 23 },
	//		{ "eeg_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "emg_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "ecg_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "eog_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "accel_channels", { 9, 10, 11 } },
	//		{ "analog_channels", { 19, 20, 21 } },
	//		{ "other_channels", { 12, 13, 14, 15, 16, 17, 18 } }
	//		} },
	//		{ "6",
	//		{ { "name", "CytonDaisyWifi" },
	//		{ "sampling_rate", 1000 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 30 },
	//		{ "num_rows", 31 },
	//		{ "eeg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "emg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "ecg_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "eog_channels", { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } },
	//		{ "accel_channels", { 17, 18, 19 } },
	//		{ "analog_channels", { 27, 28, 29 } },
	//		{ "other_channels", { 20, 21, 22, 23, 24, 25, 26 } }
	//		} },
	//		{ "7",
	//		{ { "name", "BrainBit" },
	//		{ "sampling_rate", 250 },
	//		{ "timestamp_channel", 10 },
	//		{ "package_num_channel", 0 },
	//		{ "battery_channel", 9 },
	//		{ "num_rows", 11 },
	//		{ "eeg_channels", { 1, 2, 3, 4 } },
	//		{ "eeg_names", "T3,T4,O1,O2" },
	//		{ "resistance_channels", { 5, 6, 7, 8 } }
	//		} },
	//		{ "8",
	//		{ { "name", "Unicorn" },
	//		{ "sampling_rate", 250 },
	//		{ "timestamp_channel", 17 },
	//		{ "package_num_channel", 15 },
	//		{ "num_rows", 18 },
	//		{ "eeg_channels", { 0, 1, 2, 3, 4, 5, 6, 7 } },
	//		{ "eeg_names", "Fz,C3,Cz,C4,Pz,PO7,Oz,PO8" },
	//		{ "accel_channels", { 8, 9, 10 } },
	//		{ "gyro_channels", { 11, 12, 13 } },
	//		{ "other_channels", { 16 } },
	//		{ "battery_channel", 14 }
	//		} },
	//		{ "9",
	//		{ { "name", "CallibriEEG" },
	//		{ "sampling_rate", 250 },
	//		{ "timestamp_channel", 2 },
	//		{ "package_num_channel", 0 },
	//		{ "num_rows", 3 },
	//		{ "eeg_channels", { 1 } }
	//		} },
	//		{ "10",
	//		{ { "name", "CallibriEMG" },
	//		{ "sampling_rate", 1000 },
	//		{ "timestamp_channel", 2 },
	//		{ "package_num_channel", 0 },
	//		{ "num_rows", 3 },
	//		{ "emg_channels", { 1 } }
	//		} },
	//		{ "11",
	//		{ { "name", "CallibriECG" },
	//		{ "sampling_rate", 125 },
	//		{ "timestamp_channel", 2 },
	//		{ "package_num_channel", 0 },
	//		{ "num_rows", 3 },
	//		{ "ecg_channels", { 1 } }
	//		} },
	//		{ "12",
	//		{ { "name", "Fascia" },
	//		{ "sampling_rate", 500 },
	//		{ "package_num_channel", 0 },
	//		{ "timestamp_channel", 19 },
	//		{ "num_rows", 20 },
	//		{ "eeg_channels", { 2, 3, 4, 5, 6, 7, 8, 9 } },
	//		{ "accel_channels", { 10, 11, 12 } },
	//		{ "gyro_channels", { 13, 14, 15 } },
	//		{ "eda_channels", { 16 } }, { "ppg_channels", { 18 } },
	//		{ "temperature_channels", { 17 } },
	//		{ "other_channels", { 1 } }
	//		} },
	//		{ "13",
	//		{ { "name", "NotionOSC" },
	//		{ "sampling_rate", 250 },
	//		{ "timestamp_channel", 10 },
	//		{ "package_num_channel", 0 },
	//		{ "num_rows", 11 },
	//		{ "eeg_channels", { 1, 2, 3, 4, 5, 6, 7, 8 } },
	//		{ "eeg_names", "CP6,F6,C4,CP4,CP3,F5,C3,CP5" },
	//		{ "other_channels", { 9 } }
	//		} }
	//	}
	//	} };
	//// clang-format on

//
//inline std::string get_json_config();
//inline bool check_file_exists(const std::string &name);
//inline std::string int_to_string(int val);
//inline int get_single_value(int board_id, const char *param_name, int *value);
//inline int get_array_value(int board_id, const char *param_name, int *output_array, int *len);
//
//
//int get_sampling_rate(int board_id, int *sampling_rate)
//{
//	return get_single_value(board_id, "sampling_rate", sampling_rate);
//}
//
//int get_package_num_channel(int board_id, int *package_num_channel)
//{
//	return get_single_value(board_id, "package_num_channel", package_num_channel);
//}
//
//int get_battery_channel(int board_id, int *battery_channel)
//{
//	return get_single_value(board_id, "battery_channel", battery_channel);
//}
//
//int get_num_rows(int board_id, int *num_rows)
//{
//	return get_single_value(board_id, "num_rows", num_rows);
//}
//
//int get_timestamp_channel(int board_id, int *timestamp_channel)
//{
//	return get_single_value(board_id, "timestamp_channel", timestamp_channel);
//}
//
//int get_eeg_channels(int board_id, int *eeg_channels, int *len)
//{
//	return get_array_value(board_id, "eeg_channels", eeg_channels, len);
//}
//
//int get_emg_channels(int board_id, int *emg_channels, int *len)
//{
//	return get_array_value(board_id, "emg_channels", emg_channels, len);
//}
//
//int get_ecg_channels(int board_id, int *ecg_channels, int *len)
//{
//	return get_array_value(board_id, "ecg_channels", ecg_channels, len);
//}
//
//int get_eog_channels(int board_id, int *eog_channels, int *len)
//{
//	return get_array_value(board_id, "eog_channels", eog_channels, len);
//}
//
//int get_eda_channels(int board_id, int *eda_channels, int *len)
//{
//	return get_array_value(board_id, "eda_channels", eda_channels, len);
//}
//
//int get_ppg_channels(int board_id, int *ppg_channels, int *len)
//{
//	return get_array_value(board_id, "ppg_channels", ppg_channels, len);
//}
//
//int get_accel_channels(int board_id, int *accel_channels, int *len)
//{
//	return get_array_value(board_id, "accel_channels", accel_channels, len);
//}
//
//int get_analog_channels(int board_id, int *analog_channels, int *len)
//{
//	return get_array_value(board_id, "analog_channels", analog_channels, len);
//}
//
//int get_gyro_channels(int board_id, int *gyro_channels, int *len)
//{
//	return get_array_value(board_id, "gyro_channels", gyro_channels, len);
//}
//
//int get_other_channels(int board_id, int *other_channels, int *len)
//{
//	return get_array_value(board_id, "other_channels", other_channels, len);
//}
//
//int get_temperature_channels(int board_id, int *temperature_channels, int *len)
//{
//	return get_array_value(board_id, "temperature_channels", temperature_channels, len);
//}
//
//inline std::string get_json_config()
//{
//	char lib_dir[1024];
//	bool res = get_dll_path(lib_dir);
//	std::string json_path = "";
//	if (res) {
//		json_path = std::string(lib_dir) + JSON_FILE_NAME;
//	} else {
//		json_path = JSON_FILE_NAME;
//	}
//	return json_path;
//}
//
//inline bool check_file_exists(const std::string &name)
//{
//	return false;
//	//if (FILE *file = fopen(name.c_str(), "r")) {
//	//	fclose(file);
//	//	return true;
//	//} else {
//	//	return false;
//	//}
//}
//
//inline std::string int_to_string(int val)
//{
//	std::ostringstream ss;
//	ss << val;
//	return ss.str();
//}
//
//inline int get_single_value(int board_id, const char *param_name, int *value)
//{
//	std::string json_file = get_json_config();
//	if (!check_file_exists(json_file)) {
//		return JSON_NOT_FOUND_ERROR;
//	}
//	//try {
//	//	std::ifstream json_stream(json_file);
//	//	json config = json::parse(json_stream);
//	//	int val = (int)config["boards"][int_to_string(board_id)][param_name];
//	//	*value = val;
//	//	return STATUS_OK;
//	//} catch (json::exception &e) {
//	//	return NO_SUCH_DATA_IN_JSON_ERROR;
//	//}
//}
//
//inline int get_array_value(int board_id, const char *param_name, int *output_array, int *len)
//{
//	std::string json_file = get_json_config();
//	if (!check_file_exists(json_file)) {
//		return JSON_NOT_FOUND_ERROR;
//	}
//	//try {
//	//	std::ifstream json_stream(json_file);
//	//	json config = json::parse(json_stream);
//	//	std::vector<int> values = config["boards"][int_to_string(board_id)][param_name];
//	//	if (!values.empty()) {
//	//		memcpy(output_array, &values[0], sizeof(int) * values.size());
//	//	}
//	//	*len = values.size();
//	//	return STATUS_OK;
//	//} catch (json::exception &e) {
//	//	return UNSUPPORTED_BOARD_ERROR;
//	//}
//}


CBoardInfoGetter::CBoardInfoGetter()
{
}


CBoardInfoGetter::~CBoardInfoGetter()
{
}
