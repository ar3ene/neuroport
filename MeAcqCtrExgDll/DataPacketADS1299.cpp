#include "stdafx.h"
#include "DataPacketADS1299.h"


CDataPacketADS1299::CDataPacketADS1299()
{
	ZeroMemory(values, sizeof(values));// = new int[nValues];
	ZeroMemory(auxValues, sizeof(auxValues));// = new int[nValues];
	ZeroMemory(rawValues, sizeof(rawValues));// = new int[nValues];
	ZeroMemory(rawAuxValues, sizeof(rawAuxValues));// = new int[nValues];
	interpolated = false; // default
}


CDataPacketADS1299::~CDataPacketADS1299()
{
}

int CDataPacketADS1299::copyTo(CDataPacketADS1299 &target, int target_startInd_values, int target_startInd_aux)
{
	target.sampleIndex = sampleIndex;
	return copyValuesAndAuxTo(target, target_startInd_values, target_startInd_aux);
}
int CDataPacketADS1299::copyValuesAndAuxTo(CDataPacketADS1299 &target, int target_startInd_values, int target_startInd_aux)
{
	//int nvalues = MAX_EEGCHNL4CYTONDAISY;// values.length;
	//int nvalues = nTotalValue;// values.length;
	for (int i = 0; i < nTotalValue; i++) {
		target.values[target_startInd_values + i] = values[i];
		for (int ii = 0; ii < 3; ii++) {
			target.rawValues[target_startInd_values + i][ii] = rawValues[i][ii];
		}
	}

	//nvalues = nTotalAuxValue;// auxValues.length;
	for (int i = 0; i < nTotalAuxValue; i++) {
		target.auxValues[target_startInd_aux + i] = auxValues[i];
		for (int ii = 0; ii < 2; ii++) {
			target.rawAuxValues[target_startInd_aux + i][ii] = rawAuxValues[i][ii];
		}
	}

	return true;
}