#include "stdafx.h"
#include "NeuromoreElectrodes.h"


CNeuromoreElectrodes::CNeuromoreElectrodes()
{
	// initialize
	Init();

}


CNeuromoreElectrodes::~CNeuromoreElectrodes()
{
}
// initialize all electrodes
void CNeuromoreElectrodes::Init()
{
	// reserve memory to avoid allocations
	//mElectrodes.Reserve( 1+464 );
	mElectrodes.Reserve(1 + 464 - 127);

	// default electrode (the +1)
	mElectrodes.Add(NeuroElectrode());


	// 10-20 System
	mElectrodes.Add(NeuroElectrode("Fpz", 90.000, 0.000));
	mElectrodes.Add(NeuroElectrode("Fp1", 108.000, 0.000));
	mElectrodes.Add(NeuroElectrode("Fp2", 72.000, 0.000));
	mElectrodes.Add(NeuroElectrode("F7", 144.000, 0.000));
	mElectrodes.Add(NeuroElectrode("F8", 36.000, 0.000));
	mElectrodes.Add(NeuroElectrode("F3", 129.254, 29.833));
	mElectrodes.Add(NeuroElectrode("F4", 50.746, 29.833));
	mElectrodes.Add(NeuroElectrode("Fz", 90.000, 45.000));
	mElectrodes.Add(NeuroElectrode("T7", 180.000, 0.000));
	mElectrodes.Add(NeuroElectrode("T8", 0.000, 0.000));
	mElectrodes.Add(NeuroElectrode("C3", 180.000, 45.000));
	mElectrodes.Add(NeuroElectrode("C4", 0.000, 45.000));
	mElectrodes.Add(NeuroElectrode("Cz", 0.000, 90.000));
	mElectrodes.Add(NeuroElectrode("P7", -144.000, 0.000));
	mElectrodes.Add(NeuroElectrode("P8", -36.000, 0.000));
	mElectrodes.Add(NeuroElectrode("P3", -129.254, 29.833));
	mElectrodes.Add(NeuroElectrode("P4", -50.746, 29.833));
	mElectrodes.Add(NeuroElectrode("Pz", -90.000, 45.000));
	mElectrodes.Add(NeuroElectrode("O1", -108.000, 0.000));
	mElectrodes.Add(NeuroElectrode("O2", -72.000, 0.000));
	mElectrodes.Add(NeuroElectrode("Oz", -90.000, 0.000));

	// 10-10 System
	mElectrodes.Add(NeuroElectrode("F9", 144.000, -22.500));
	mElectrodes.Add(NeuroElectrode("FT9", 162.000, -22.500));
	mElectrodes.Add(NeuroElectrode("T9", 180.000, -22.500));
	mElectrodes.Add(NeuroElectrode("TP9", -162.000, -22.500));
	mElectrodes.Add(NeuroElectrode("P9", -144.000, -22.500));
	mElectrodes.Add(NeuroElectrode("AF7", 126.000, 0.000));
	mElectrodes.Add(NeuroElectrode("FT7", 162.000, 0.000));
	mElectrodes.Add(NeuroElectrode("TP7", -162.000, 0.000));
	mElectrodes.Add(NeuroElectrode("PO7", -126.000, 0.000));
	mElectrodes.Add(NeuroElectrode("AF3", 113.312, 15.040));
	mElectrodes.Add(NeuroElectrode("F5", 138.891, 15.619));
	mElectrodes.Add(NeuroElectrode("FC5", 158.854, 20.773));
	mElectrodes.Add(NeuroElectrode("C5", 180.000, 22.500));
	mElectrodes.Add(NeuroElectrode("CP5", -158.854, 20.773));
	mElectrodes.Add(NeuroElectrode("P5", -138.891, 15.619));
	mElectrodes.Add(NeuroElectrode("PO3", -113.312, 15.040));
	mElectrodes.Add(NeuroElectrode("F1", 112.953, 40.722));
	mElectrodes.Add(NeuroElectrode("FC1", 133.587, 58.627));
	mElectrodes.Add(NeuroElectrode("C1", 180.000, 67.500));
	mElectrodes.Add(NeuroElectrode("CP1", -133.587, 58.627));
	mElectrodes.Add(NeuroElectrode("F6", 41.109, 15.619));
	mElectrodes.Add(NeuroElectrode("P6", -41.109, 15.619));
	mElectrodes.Add(NeuroElectrode("F2", 67.047, 40.722));
	mElectrodes.Add(NeuroElectrode("P1", -112.953, 40.722));
	mElectrodes.Add(NeuroElectrode("P2", -67.047, 40.722));
	mElectrodes.Add(NeuroElectrode("AFz", 90.000, 22.500));
	mElectrodes.Add(NeuroElectrode("FCz", 90.000, 67.500));
	mElectrodes.Add(NeuroElectrode("CPz", -90.000, 67.500));
	mElectrodes.Add(NeuroElectrode("POz", -90.000, 22.500));
	mElectrodes.Add(NeuroElectrode("FC2", 46.413, 58.627));
	mElectrodes.Add(NeuroElectrode("C2", 0.000, 67.500));
	mElectrodes.Add(NeuroElectrode("CP2", -46.413, 58.627));
	mElectrodes.Add(NeuroElectrode("AF4", 66.688, 15.040));
	mElectrodes.Add(NeuroElectrode("PO4", -66.688, 15.040));
	mElectrodes.Add(NeuroElectrode("FC3", 151.481, 40.847));
	mElectrodes.Add(NeuroElectrode("FC4", 28.519, 40.847));
	mElectrodes.Add(NeuroElectrode("CP4", -28.519, 40.847));
	mElectrodes.Add(NeuroElectrode("FC6", 21.146, 20.773));
	mElectrodes.Add(NeuroElectrode("C6", 0.000, 22.500));
	mElectrodes.Add(NeuroElectrode("CP6", -21.146, 20.773));
	mElectrodes.Add(NeuroElectrode("AF8", 54.000, 0.000));
	mElectrodes.Add(NeuroElectrode("FT8", 18.000, 0.000));
	mElectrodes.Add(NeuroElectrode("TP8", -18.000, 0.000));
	mElectrodes.Add(NeuroElectrode("PO8", -54.000, 0.000));
	mElectrodes.Add(NeuroElectrode("F10", 36.000, -22.500));
	mElectrodes.Add(NeuroElectrode("FT10", 18.000, -22.500));
	mElectrodes.Add(NeuroElectrode("T10", 0.000, -22.500));
	mElectrodes.Add(NeuroElectrode("TP10", -18.000, -22.500));
	mElectrodes.Add(NeuroElectrode("P10", -36.000, -22.500));

	// 10-20 modifications (renamed electrodes, used by Mitsar; apparently there are two conventions for 10-20)
	// see page 2 of https://www.acns.org/pdf/guidelines/Guideline-5.pdf 
	mElectrodes.Add(NeuroElectrode("T3", 180.000, 0.000));		// same as T7
	mElectrodes.Add(NeuroElectrode("T4", 0.000, 0.000));			// same as T8
	mElectrodes.Add(NeuroElectrode("T5", -144.000, 0.000));		// same as P7
	mElectrodes.Add(NeuroElectrode("T6", -36.000, 0.000));		// same as P8

	// 10-5 System
	// 258 electrodes
	mElectrodes.Add(NeuroElectrode("Nz", 90.000, -22.500));
	mElectrodes.Add(NeuroElectrode("NFpz", 90.000, -11.250));
	mElectrodes.Add(NeuroElectrode("AFpz", 90.000, 11.250));
	mElectrodes.Add(NeuroElectrode("AFFz", 90.000, 33.750));
	mElectrodes.Add(NeuroElectrode("FFCz", 90.000, 56.250));
	mElectrodes.Add(NeuroElectrode("FCCz", 90.000, 78.750));
	mElectrodes.Add(NeuroElectrode("CCPz", -90.000, 78.750));
	mElectrodes.Add(NeuroElectrode("CPPz", -90.000, 56.250));
	mElectrodes.Add(NeuroElectrode("PPOz", -90.000, 33.750));
	mElectrodes.Add(NeuroElectrode("POOz", -90.000, 11.250));
	mElectrodes.Add(NeuroElectrode("OIz", -90.000, -11.250));
	mElectrodes.Add(NeuroElectrode("Iz", -90.000, -22.500));
	mElectrodes.Add(NeuroElectrode("N1h", 99.000, -22.500));
	mElectrodes.Add(NeuroElectrode("N1", 108.000, -22.500));
	mElectrodes.Add(NeuroElectrode("AFp9", 117.000, -22.500));
	mElectrodes.Add(NeuroElectrode("AF9", 126.000, -22.500));
	mElectrodes.Add(NeuroElectrode("AFF9", 135.000, -22.500));
	mElectrodes.Add(NeuroElectrode("FFT9", 153.000, -22.500));
	mElectrodes.Add(NeuroElectrode("FTT9", 171.000, -22.500));
	mElectrodes.Add(NeuroElectrode("TTP9", -171.000, -22.500));
	mElectrodes.Add(NeuroElectrode("TPP9", -153.000, -22.500));
	mElectrodes.Add(NeuroElectrode("PPO9", -135.000, -22.500));
	mElectrodes.Add(NeuroElectrode("PO9", -126.000, -22.500));
	mElectrodes.Add(NeuroElectrode("POO9", -117.000, -22.500));
	mElectrodes.Add(NeuroElectrode("I1", -108.000, -22.500));
	mElectrodes.Add(NeuroElectrode("I1h", -99.000, -22.500));
	mElectrodes.Add(NeuroElectrode("NFp1h", 99.000, -11.250));
	mElectrodes.Add(NeuroElectrode("NFp1", 108.000, -11.250));
	mElectrodes.Add(NeuroElectrode("AFp9h", 117.000, -11.250));
	mElectrodes.Add(NeuroElectrode("AF9h", 126.000, -11.250));
	mElectrodes.Add(NeuroElectrode("AFF9h", 135.000, -11.250));
	mElectrodes.Add(NeuroElectrode("F9h", 144.000, -11.250));
	mElectrodes.Add(NeuroElectrode("FFT9h", 153.000, -11.250));
	mElectrodes.Add(NeuroElectrode("FT9h", 162.000, -11.250));
	mElectrodes.Add(NeuroElectrode("FTT9h", 171.000, -11.250));
	mElectrodes.Add(NeuroElectrode("T9h", 180.000, -11.250));
	mElectrodes.Add(NeuroElectrode("TTP9h", -171.000, -11.250));
	mElectrodes.Add(NeuroElectrode("TP9h", -162.000, -11.250));
	mElectrodes.Add(NeuroElectrode("TPP9h", -153.000, -11.250));
	mElectrodes.Add(NeuroElectrode("P9h", -144.000, -11.250));
	mElectrodes.Add(NeuroElectrode("PPO9h", -135.000, -11.250));
	mElectrodes.Add(NeuroElectrode("PO9h", -126.000, -11.250));
	mElectrodes.Add(NeuroElectrode("POO9h", -117.000, -11.250));
	mElectrodes.Add(NeuroElectrode("OI1", -108.000, -11.250));
	mElectrodes.Add(NeuroElectrode("OI1h", -99.000, -11.250));
	mElectrodes.Add(NeuroElectrode("Fp1h", 99.000, 0.000));
	mElectrodes.Add(NeuroElectrode("AFp7", 117.000, 0.000));
	mElectrodes.Add(NeuroElectrode("AFF7", 135.000, 0.000));
	mElectrodes.Add(NeuroElectrode("FFT7", 153.000, 0.000));
	mElectrodes.Add(NeuroElectrode("FTT7", 171.000, 0.000));
	mElectrodes.Add(NeuroElectrode("TTP7", -171.000, 0.000));
	mElectrodes.Add(NeuroElectrode("TPP7", -153.000, 0.000));
	mElectrodes.Add(NeuroElectrode("PPO7", -135.000, 0.000));
	mElectrodes.Add(NeuroElectrode("POO7", -117.000, 0.000));
	mElectrodes.Add(NeuroElectrode("O1h", -99.000, 0.000));
	mElectrodes.Add(NeuroElectrode("N2h", 81.000, -22.500));
	mElectrodes.Add(NeuroElectrode("N2", 72.000, -22.500));
	mElectrodes.Add(NeuroElectrode("AFp10", 63.000, -22.500));
	mElectrodes.Add(NeuroElectrode("AF10", 54.000, -22.500));
	mElectrodes.Add(NeuroElectrode("AFF10", 45.000, -22.500));
	mElectrodes.Add(NeuroElectrode("FFT10", 27.000, -22.500));
	mElectrodes.Add(NeuroElectrode("FTT10", 9.000, -22.500));
	mElectrodes.Add(NeuroElectrode("TTP10", -9.000, -22.500));
	mElectrodes.Add(NeuroElectrode("TPP10", -27.000, -22.500));
	mElectrodes.Add(NeuroElectrode("PPO10", -45.000, -22.500));
	mElectrodes.Add(NeuroElectrode("PO10", -54.000, -22.500));
	mElectrodes.Add(NeuroElectrode("POO10", -63.000, -22.500));
	mElectrodes.Add(NeuroElectrode("I2", -72.000, -22.500));
	mElectrodes.Add(NeuroElectrode("I2h", -81.000, -22.500));
	mElectrodes.Add(NeuroElectrode("NFp2h", 81.000, -11.250));
	mElectrodes.Add(NeuroElectrode("NFp2", 72.000, -11.250));
	mElectrodes.Add(NeuroElectrode("AFp10h", 63.000, -11.250));
	mElectrodes.Add(NeuroElectrode("AF10h", 54.000, -11.250));
	mElectrodes.Add(NeuroElectrode("AFF10h", 45.000, -11.250));
	mElectrodes.Add(NeuroElectrode("F10h", 36.000, -11.250));
	mElectrodes.Add(NeuroElectrode("FFT10h", 27.000, -11.250));
	mElectrodes.Add(NeuroElectrode("FT10h", 18.000, -11.250));
	mElectrodes.Add(NeuroElectrode("FTT10h", 9.000, -11.250));
	mElectrodes.Add(NeuroElectrode("T10h", 0.000, -11.250));
	mElectrodes.Add(NeuroElectrode("TTP10h", -9.000, -11.250));
	mElectrodes.Add(NeuroElectrode("TP10h", -18.000, -11.250));
	mElectrodes.Add(NeuroElectrode("TPP10h", -27.000, -11.250));
	mElectrodes.Add(NeuroElectrode("P10h", -36.000, -11.250));
	mElectrodes.Add(NeuroElectrode("PPO10h", -45.000, -11.250));
	mElectrodes.Add(NeuroElectrode("PO10h", -54.000, -11.250));
	mElectrodes.Add(NeuroElectrode("POO10h", -63.000, -11.250));
	mElectrodes.Add(NeuroElectrode("OI2", -72.000, -11.250));
	mElectrodes.Add(NeuroElectrode("OI2h", -81.000, -11.250));
	mElectrodes.Add(NeuroElectrode("Fp2h", 81.000, 0.000));
	mElectrodes.Add(NeuroElectrode("AFp8", 63.000, 0.000));
	mElectrodes.Add(NeuroElectrode("AFF8", 45.000, 0.000));
	mElectrodes.Add(NeuroElectrode("FFT8", 27.000, 0.000));
	mElectrodes.Add(NeuroElectrode("FTT8", 9.000, 0.000));
	mElectrodes.Add(NeuroElectrode("TTP8", -9.000, 0.000));
	mElectrodes.Add(NeuroElectrode("TPP8", -27.000, 0.000));
	mElectrodes.Add(NeuroElectrode("PPO8", -45.000, 0.000));
	mElectrodes.Add(NeuroElectrode("POO8", -63.000, 0.000));
	mElectrodes.Add(NeuroElectrode("O2h", -81.000, 0.000));
	mElectrodes.Add(NeuroElectrode("T7h", 180.000, 11.250));
	mElectrodes.Add(NeuroElectrode("C5h", 180.000, 33.750));
	mElectrodes.Add(NeuroElectrode("C3h", 180.000, 56.250));
	mElectrodes.Add(NeuroElectrode("C1h", 180.000, 78.750));
	mElectrodes.Add(NeuroElectrode("T8h", 0.000, 11.250));
	mElectrodes.Add(NeuroElectrode("C6h", 0.000, 33.750));
	mElectrodes.Add(NeuroElectrode("C4h", 0.000, 56.250));
	mElectrodes.Add(NeuroElectrode("C2h", 0.000, 78.750));
	mElectrodes.Add(NeuroElectrode("F7h", 141.913, 7.907));
	mElectrodes.Add(NeuroElectrode("F8h", 38.087, 7.907));
	mElectrodes.Add(NeuroElectrode("P7h", -141.913, 7.907));
	mElectrodes.Add(NeuroElectrode("P8h", -38.087, 7.907));
	mElectrodes.Add(NeuroElectrode("F5h", 134.752, 22.998));
	mElectrodes.Add(NeuroElectrode("F6h", 45.248, 22.998));
	mElectrodes.Add(NeuroElectrode("P5h", -134.752, 22.998));
	mElectrodes.Add(NeuroElectrode("P6h", -45.248, 22.998));
	mElectrodes.Add(NeuroElectrode("F3h", 122.046, 35.889));
	mElectrodes.Add(NeuroElectrode("F4h", 57.954, 35.889));
	mElectrodes.Add(NeuroElectrode("P3h", -122.046, 35.889));
	mElectrodes.Add(NeuroElectrode("P4h", -57.954, 35.889));
	mElectrodes.Add(NeuroElectrode("F1h", 102.055, 43.890));
	mElectrodes.Add(NeuroElectrode("F2h", 77.945, 43.890));
	mElectrodes.Add(NeuroElectrode("P1h", -102.055, 43.890));
	mElectrodes.Add(NeuroElectrode("P2h", -77.945, 43.890));
	mElectrodes.Add(NeuroElectrode("CP3", -151.481, 40.847));
	mElectrodes.Add(NeuroElectrode("FT7h", 160.798, 10.433));
	mElectrodes.Add(NeuroElectrode("FT8h", 19.202, 10.433));
	mElectrodes.Add(NeuroElectrode("TP7h", -160.798, 10.433));
	mElectrodes.Add(NeuroElectrode("TP8h", -19.202, 10.433));
	mElectrodes.Add(NeuroElectrode("FC5h", 155.912, 30.952));
	mElectrodes.Add(NeuroElectrode("FC6h", 24.088, 30.952));
	mElectrodes.Add(NeuroElectrode("CP5h", -155.912, 30.952));
	mElectrodes.Add(NeuroElectrode("CP6h", -24.088, 30.952));
	mElectrodes.Add(NeuroElectrode("FC3h", 144.625, 50.235));
	mElectrodes.Add(NeuroElectrode("FC4h", 35.375, 50.235));
	mElectrodes.Add(NeuroElectrode("CP3h", -144.625, 50.235));
	mElectrodes.Add(NeuroElectrode("CP4h", -35.375, 50.235));
	mElectrodes.Add(NeuroElectrode("FC1h", 115.626, 64.984));
	mElectrodes.Add(NeuroElectrode("FC2h", 64.374, 64.984));
	mElectrodes.Add(NeuroElectrode("CP1h", -115.626, 64.984));
	mElectrodes.Add(NeuroElectrode("CP2h", -64.374, 64.984));
	mElectrodes.Add(NeuroElectrode("AF5", 120.854, 7.908));
	mElectrodes.Add(NeuroElectrode("AF6", 59.146, 7.908));
	mElectrodes.Add(NeuroElectrode("PO5", -120.854, 7.908));
	mElectrodes.Add(NeuroElectrode("PO6", -59.146, 7.908));
	mElectrodes.Add(NeuroElectrode("AF1", 102.721, 20.458));
	mElectrodes.Add(NeuroElectrode("AF2", 77.279, 20.458));
	mElectrodes.Add(NeuroElectrode("PO1", -102.721, 20.458));
	mElectrodes.Add(NeuroElectrode("PO2", -77.279, 20.458));
	mElectrodes.Add(NeuroElectrode("AF7h", 123.694, 4.005));
	mElectrodes.Add(NeuroElectrode("AF8h", 56.306, 4.005));
	mElectrodes.Add(NeuroElectrode("PO7h", -123.694, 4.005));
	mElectrodes.Add(NeuroElectrode("PO8h", -56.306, 4.005));
	mElectrodes.Add(NeuroElectrode("AF5h", 117.408, 11.630));
	mElectrodes.Add(NeuroElectrode("AF6h", 62.592, 11.630));
	mElectrodes.Add(NeuroElectrode("PO5h", -117.408, 11.630));
	mElectrodes.Add(NeuroElectrode("PO6h", -62.592, 11.630));
	mElectrodes.Add(NeuroElectrode("AF3h", 108.359, 18.087));
	mElectrodes.Add(NeuroElectrode("AF4h", 71.641, 18.087));
	mElectrodes.Add(NeuroElectrode("PO3h", -108.359, 18.087));
	mElectrodes.Add(NeuroElectrode("PO4h", -71.641, 18.087));
	mElectrodes.Add(NeuroElectrode("AF1h", 96.517, 21.977));
	mElectrodes.Add(NeuroElectrode("AF2h", 83.483, 21.977));
	mElectrodes.Add(NeuroElectrode("PO1h", -96.517, 21.977));
	mElectrodes.Add(NeuroElectrode("PO2h", -83.483, 21.977));
	mElectrodes.Add(NeuroElectrode("AFp3", 106.794, 7.311));
	mElectrodes.Add(NeuroElectrode("AFp4", 73.206, 7.311));
	mElectrodes.Add(NeuroElectrode("POO3", -106.794, 7.311));
	mElectrodes.Add(NeuroElectrode("POO4", -73.206, 7.311));
	mElectrodes.Add(NeuroElectrode("AFp5", 112.551, 3.800));
	mElectrodes.Add(NeuroElectrode("AFp6", 67.449, 3.800));
	mElectrodes.Add(NeuroElectrode("POO5", -112.551, 3.800));
	mElectrodes.Add(NeuroElectrode("POO6", -67.449, 3.800));
	mElectrodes.Add(NeuroElectrode("AFp1", 99.082, 10.141));
	mElectrodes.Add(NeuroElectrode("AFp2", 80.918, 10.141));
	mElectrodes.Add(NeuroElectrode("POO1", -99.082, 10.141));
	mElectrodes.Add(NeuroElectrode("POO2", -80.918, 10.141));
	mElectrodes.Add(NeuroElectrode("AFF3", 120.670, 22.700));
	mElectrodes.Add(NeuroElectrode("AFF4", 59.330, 22.700));
	mElectrodes.Add(NeuroElectrode("PPO3", -120.670, 22.700));
	mElectrodes.Add(NeuroElectrode("PPO4", -59.330, 22.700));
	mElectrodes.Add(NeuroElectrode("AFF5", 129.623, 11.966));
	mElectrodes.Add(NeuroElectrode("AFF6", 50.377, 11.966));
	mElectrodes.Add(NeuroElectrode("PPO5", -129.623, 11.966));
	mElectrodes.Add(NeuroElectrode("PPO6", -50.377, 11.966));
	mElectrodes.Add(NeuroElectrode("AFF1", 107.147, 30.720));
	mElectrodes.Add(NeuroElectrode("AFF2", 72.853, 30.720));
	mElectrodes.Add(NeuroElectrode("PPO1", -107.147, 30.720));
	mElectrodes.Add(NeuroElectrode("PPO2", -72.853, 30.720));
	mElectrodes.Add(NeuroElectrode("AFF7h", 132.702, 6.068));
	mElectrodes.Add(NeuroElectrode("AFF8h", 47.298, 6.068));
	mElectrodes.Add(NeuroElectrode("PPO7h", -132.702, 6.068));
	mElectrodes.Add(NeuroElectrode("PPO8h", -47.298, 6.068));
	mElectrodes.Add(NeuroElectrode("AFF5h", 125.648, 17.573));
	mElectrodes.Add(NeuroElectrode("AFF6h", 54.352, 17.573));
	mElectrodes.Add(NeuroElectrode("PPO5h", -125.648, 17.573));
	mElectrodes.Add(NeuroElectrode("PPO6h", -54.352, 17.573));
	mElectrodes.Add(NeuroElectrode("AFF3h", 114.474, 27.207));
	mElectrodes.Add(NeuroElectrode("AFF4h", 65.526, 27.207));
	mElectrodes.Add(NeuroElectrode("PPO3h", -114.474, 27.207));
	mElectrodes.Add(NeuroElectrode("PPO4h", -65.526, 27.207));
	mElectrodes.Add(NeuroElectrode("AFF1h", 98.854, 32.973));
	mElectrodes.Add(NeuroElectrode("AFF2h", 81.146, 32.973));
	mElectrodes.Add(NeuroElectrode("PPO1h", -98.854, 32.973));
	mElectrodes.Add(NeuroElectrode("PPO2h", -81.146, 32.973));
	mElectrodes.Add(NeuroElectrode("FFC3", 139.449, 36.019));
	mElectrodes.Add(NeuroElectrode("FFC4", 40.551, 36.019));
	mElectrodes.Add(NeuroElectrode("CPP3", -139.449, 36.019));
	mElectrodes.Add(NeuroElectrode("CPP4", -40.551, 36.019));
	mElectrodes.Add(NeuroElectrode("FFC5", 148.658, 18.605));
	mElectrodes.Add(NeuroElectrode("FFC6", 31.342, 18.605));
	mElectrodes.Add(NeuroElectrode("CPP5", -148.658, 18.605));
	mElectrodes.Add(NeuroElectrode("CPP6", -31.342, 18.605));
	mElectrodes.Add(NeuroElectrode("FFC1", 121.162, 50.192));
	mElectrodes.Add(NeuroElectrode("FFC2", 58.838, 50.192));
	mElectrodes.Add(NeuroElectrode("CPP1", -121.162, 50.192));
	mElectrodes.Add(NeuroElectrode("CPP2", -58.838, 50.192));
	mElectrodes.Add(NeuroElectrode("FFT7h", 151.293, 9.383));
	mElectrodes.Add(NeuroElectrode("FFT8h", 28.707, 9.383));
	mElectrodes.Add(NeuroElectrode("TPP7h", -151.293, 9.383));
	mElectrodes.Add(NeuroElectrode("TPP8h", -28.707, 9.383));
	mElectrodes.Add(NeuroElectrode("FFC5h", 144.847, 27.547));
	mElectrodes.Add(NeuroElectrode("FFC6h", 35.153, 27.547));
	mElectrodes.Add(NeuroElectrode("CPP5h", -144.847, 27.547));
	mElectrodes.Add(NeuroElectrode("CPP6h", -35.153, 27.547));
	mElectrodes.Add(NeuroElectrode("FFC3h", 131.815, 43.741));
	mElectrodes.Add(NeuroElectrode("FFC4h", 48.185, 43.741));
	mElectrodes.Add(NeuroElectrode("CPP3h", -131.815, 43.741));
	mElectrodes.Add(NeuroElectrode("CPP4h", -48.185, 43.741));
	mElectrodes.Add(NeuroElectrode("FFC1h", 106.951, 54.636));
	mElectrodes.Add(NeuroElectrode("FFC2h", 73.049, 54.636));
	mElectrodes.Add(NeuroElectrode("CPP1h", -106.951, 54.636));
	mElectrodes.Add(NeuroElectrode("CPP2h", -73.049, 54.636));
	mElectrodes.Add(NeuroElectrode("FCC3", 165.214, 43.935));
	mElectrodes.Add(NeuroElectrode("FCC4", 14.786, 43.935));
	mElectrodes.Add(NeuroElectrode("CCP3", -165.214, 43.935));
	mElectrodes.Add(NeuroElectrode("CCP4", -14.786, 43.935));
	mElectrodes.Add(NeuroElectrode("FCC5", 169.351, 22.070));
	mElectrodes.Add(NeuroElectrode("FCC6", 10.649, 22.070));
	mElectrodes.Add(NeuroElectrode("CCP5", -169.351, 22.070));
	mElectrodes.Add(NeuroElectrode("CCP6", -10.649, 22.070));
	mElectrodes.Add(NeuroElectrode("FCC1", 152.968, 64.990));
	mElectrodes.Add(NeuroElectrode("FCC2", 27.032, 64.990));
	mElectrodes.Add(NeuroElectrode("CCP1", -152.968, 64.990));
	mElectrodes.Add(NeuroElectrode("CCP2", -27.032, 64.990));
	mElectrodes.Add(NeuroElectrode("FTT7h", 170.382, 11.048));
	mElectrodes.Add(NeuroElectrode("FTT8h", 9.618, 11.048));
	mElectrodes.Add(NeuroElectrode("TTP7h", -170.382, 11.048));
	mElectrodes.Add(NeuroElectrode("TTP8h", -9.618, 11.048));
	mElectrodes.Add(NeuroElectrode("FCC5h", 167.745, 33.045));
	mElectrodes.Add(NeuroElectrode("FCC6h", 12.255, 33.045));
	mElectrodes.Add(NeuroElectrode("CCP5h", -167.745, 33.045));
	mElectrodes.Add(NeuroElectrode("CCP6h", -12.255, 33.045));
	mElectrodes.Add(NeuroElectrode("FCC3h", 160.973, 54.657));
	mElectrodes.Add(NeuroElectrode("FCC4h", 19.027, 54.657));
	mElectrodes.Add(NeuroElectrode("CCP3h", -160.973, 54.657));
	mElectrodes.Add(NeuroElectrode("CCP4h", -19.027, 54.657));
	mElectrodes.Add(NeuroElectrode("FCC1h", 134.645, 74.147));
	mElectrodes.Add(NeuroElectrode("FCC2h", 45.355, 74.147));
	mElectrodes.Add(NeuroElectrode("CCP1h", -134.645, 74.147));
	mElectrodes.Add(NeuroElectrode("CCP2h", -45.355, 74.147));

	// Others
	// Note: wrong position: electrodes can lie only on the sphere so we use the outer most electrode positions. 
	mElectrodes.Add(NeuroElectrode("A1", 180.000, -22.500));		// left ear: drawn at same pos as T9
	mElectrodes.Add(NeuroElectrode("A2", 0.000, -22.500));		// left ear: drawn at same pos as T10
	mElectrodes.Add(NeuroElectrode("LPA", 180.000, -22.500));	// same as A1
	mElectrodes.Add(NeuroElectrode("RPA", 0.000, -22.500));		// same as A2
	mElectrodes.Add(NeuroElectrode("LM", -162.000, -22.500));	// not sure what position this is
	mElectrodes.Add(NeuroElectrode("RM", -18.000, -22.500));	    // not sure what position this is
	mElectrodes.Add(NeuroElectrode("Nose", 90.000, -22.500));


	// Others
	// 127 electrodes
	//mElectrodes.Add( NeuroElectrode("1",  36.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("2",  47.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("3",  56.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("4",  72.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("5",  78.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("6",  90.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("7",  126.000,  74.000) );
	//mElectrodes.Add( NeuroElectrode("8",  54.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("9",  64.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("10",  73.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("11",  90.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("12",  102.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("13",  126.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("14",  72.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("15",  81.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("16",  90.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("17",  90.000,  -33.750) );
	//mElectrodes.Add( NeuroElectrode("18",  99.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("19",  108.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("20",  108.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("21",  126.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("22",  108.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("23",  116.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("24",  126.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("25",  126.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("26",  126.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("27",  133.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("28",  142.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("29",  144.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("30",  150.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("31",  162.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("32",  -162.000,  74.000) );
	//mElectrodes.Add( NeuroElectrode("33",  144.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("34",  150.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("35",  159.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("36",  162.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("37",  174.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("38",  -162.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("39",  162.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("40",  167.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("41",  176.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("42",  180.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("43",  -162.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("44",  150.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("45",  180.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("46",  -176.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("47",  -167.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("48",  -162.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("49",  170.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("50",  -159.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("51",  -150.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("52",  -144.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("53",  -138.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("54",  -126.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("55",  -90.000,  74.000) );
	//mElectrodes.Add( NeuroElectrode("56",  -170.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("57",  -157.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("58",  -142.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("59",  -133.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("60",  -126.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("61",  -114.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("62",  -90.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("63",  -150.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("64",  -139.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("65",  -125.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("66",  -116.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("67",  -108.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("68",  -90.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("69",  -130.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("70",  -122.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("71",  -108.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("72",  -99.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("73",  -90.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("74",  -110.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("75",  -100.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("76",  -90.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("77",  -81.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("78",  -72.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("79",  -66.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("80",  -54.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("81",  -18.000,  74.000) );
	//mElectrodes.Add( NeuroElectrode("82",  -90.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("83",  -80.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("84",  -72.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("85",  -64.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("86",  -54.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("87",  -42.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("88",  -18.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("89",  -70.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("90",  -59.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("91",  -55.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("92",  -47.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("93",  -36.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("94",  -18.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("95",  -50.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("96",  -41.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("97",  -38.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("98",  -30.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("99",  -18.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("100",  -30.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("101",  -23.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("102",  -21.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("103",  -13.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("104",  0.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("105",  6.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("106",  18.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("107",  54.000,  74.000) );
	//mElectrodes.Add( NeuroElectrode("108",  -10.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("109",  -4.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("110",  4.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("111",  18.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("112",  30.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("113",  54.000,  58.000) );
	//mElectrodes.Add( NeuroElectrode("114",  10.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("115",  0.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("116",  13.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("117",  21.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("118",  36.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("119",  54.000,  42.000) );
	//mElectrodes.Add( NeuroElectrode("120",  30.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("121",  18.000,  -22.000) );
	//mElectrodes.Add( NeuroElectrode("122",  30.000,  -6.000) );
	//mElectrodes.Add( NeuroElectrode("123",  38.000,  10.000) );
	//mElectrodes.Add( NeuroElectrode("124",  54.000,  26.000) );
	//mElectrodes.Add( NeuroElectrode("125",  50.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("126",  70.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("127",  110.000,  -38.000) );
	//mElectrodes.Add( NeuroElectrode("128",  130.000,  -38.000) );

	// initialize hash map
	const uint32 numElectrodes = mElectrodes.Size();
	mElectrodesHashmap.reserve(numElectrodes);
	for (uint32 i = 0; i<numElectrodes; ++i) {
		mElectrodesHashmap[mElectrodes[i].GetName()] = mElectrodes[i];
	}
}


bool CNeuromoreElectrodes::IsValidElectrodeID(const CString& electrodeID) const
{
	auto itr = mElectrodesHashmap.find(electrodeID);
	if (itr != mElectrodesHashmap.end())
		return true;
	else
		return false;
}


CNeuromoreElectrodes::NeuroElectrode CNeuromoreElectrodes::GetElectrodeByID(const CString& electrodeID) const
{
	auto itr = mElectrodesHashmap.find(electrodeID);
	if (itr != mElectrodesHashmap.end()) {
		// found
		return itr->second;
	} else {
		return NeuroElectrode();
	}
}


Vector3 CNeuromoreElectrodes::Get3DPosition(const double radius, const NeuroElectrode& electrode) const
{
	// convert degrees in radians to match formula
	double thetaRadians = electrode.GetTheta() * 57.2957795130823208767;// Math::DegreesToRadians(electrode.GetTheta());
	double phiRadians = (electrode.GetPhi() - 90.0)* 57.2957795130823208767;// Math::DegreesToRadians(electrode.GetPhi() - 90.0);

	// calculate concrete coordinates on sphere with radius = 1
	double x = radius * sin(phiRadians) * cos(thetaRadians);
	double y = radius * sin(phiRadians) * sin(thetaRadians);
	double z = radius * cos(phiRadians);

	return Vector3(x, y, z);
}


Vector2 CNeuromoreElectrodes::Get2DPosition(const NeuroElectrode& electrode) const
{
	// get radius from 3D projection
	double radius = GetRadiusFrom3DProjection(electrode.GetPhi());
	double thetaRadians =  57.2957795130823208767*electrode.GetTheta();

	return Vector2(radius * cos(thetaRadians), radius * sin(thetaRadians));
}


double CNeuromoreElectrodes::GetRadiusFrom3DProjection(double phi) const
{
	return abs((phi - 90.0) / 90.0);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// constructor
CNeuromoreElectrodes::NeuroElectrode::NeuroElectrode()
{
	mTheta = 0.0;
	mPhi = 90.0;
}


// constructor
CNeuromoreElectrodes::NeuroElectrode::NeuroElectrode(const char* name, double theta, double phi)
{
	mName = name;
	mTheta = theta;
	mPhi = phi;
}


// get the name
const CString CNeuromoreElectrodes::NeuroElectrode::GetName() const
{
	return mName;// .AsChar();
}


// get the name as string object
const CString& CNeuromoreElectrodes::NeuroElectrode::GetNameString() const
{
	return mName;
}
