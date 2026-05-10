#pragma once
#define MAX_EEGCHNL4CYTONDAISY 16
#define MAX_AUXCHNL4CYTONDAISY 3
#define MAX_BYTE_EEGDATA  3
#define MAX_BYTE_AUX_DATA  2 

class AFX_EXT_CLASS CDataPacketADS1299 {
public:
	CDataPacketADS1299();
	~CDataPacketADS1299();
public:

	int sampleIndex;
	int nTotalValue;
	int values[MAX_EEGCHNL4CYTONDAISY];
	byte rawValues[MAX_EEGCHNL4CYTONDAISY][MAX_BYTE_EEGDATA];

	int nTotalAuxValue;
	int auxValues[MAX_AUXCHNL4CYTONDAISY];
	byte rawAuxValues[MAX_AUXCHNL4CYTONDAISY][MAX_BYTE_AUX_DATA];
	boolean interpolated;
public:
	int copyTo(CDataPacketADS1299 &target) { return copyTo(target, 0, 0); };
	int copyTo(CDataPacketADS1299 &target, int target_startInd_values, int target_startInd_aux);
	int copyValuesAndAuxTo(CDataPacketADS1299 &target, int target_startInd_values, int target_startInd_aux);

};

