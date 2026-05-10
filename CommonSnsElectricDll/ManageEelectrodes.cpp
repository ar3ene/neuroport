#include "stdafx.h"
#include "ManageEelectrodes.h"


CManageEelectrodes::CManageEelectrodes()
{
	Init();

}


CManageEelectrodes::~CManageEelectrodes()
{
}
// initialize all electrodes
void CManageEelectrodes::Init()
{
	// reserve memory to avoid allocations
	//m_paElectrodes.Reserve( 1+464 );
	//m_paElectrodes.Reserve(1 + 464 - 127);

	// default electrode (the +1)
	m_paElectrodes.Add(new CEEGelectrodexj());


	// 10-20 System
	m_paElectrodes.Add(new CEEGelectrodexj("Fpz", 90.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("Fp1", 108.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("Fp2", 72.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("F7", 144.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("F8", 36.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("F3", 129.254, 29.833));
	m_paElectrodes.Add(new CEEGelectrodexj("F4", 50.746, 29.833));
	m_paElectrodes.Add(new CEEGelectrodexj("Fz", 90.000, 45.000));
	m_paElectrodes.Add(new CEEGelectrodexj("T7", 180.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("T8", 0.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("C3", 180.000, 45.000));
	m_paElectrodes.Add(new CEEGelectrodexj("C4", 0.000, 45.000));
	m_paElectrodes.Add(new CEEGelectrodexj("Cz", 0.000, 90.000));
	m_paElectrodes.Add(new CEEGelectrodexj("P7", -144.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("P8", -36.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("P3", -129.254, 29.833));
	m_paElectrodes.Add(new CEEGelectrodexj("P4", -50.746, 29.833));
	m_paElectrodes.Add(new CEEGelectrodexj("Pz", -90.000, 45.000));
	m_paElectrodes.Add(new CEEGelectrodexj("O1", -108.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("O2", -72.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("Oz", -90.000, 0.000));

	// 10-10 System
	m_paElectrodes.Add(new CEEGelectrodexj("F9", 144.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FT9", 162.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("T9", 180.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("TP9", -162.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("P9", -144.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("AF7", 126.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("FT7", 162.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("TP7", -162.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("PO7", -126.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("AF3", 113.312, 15.040));
	m_paElectrodes.Add(new CEEGelectrodexj("F5", 138.891, 15.619));
	m_paElectrodes.Add(new CEEGelectrodexj("FC5", 158.854, 20.773));
	m_paElectrodes.Add(new CEEGelectrodexj("C5", 180.000, 22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("CP5", -158.854, 20.773));
	m_paElectrodes.Add(new CEEGelectrodexj("P5", -138.891, 15.619));
	m_paElectrodes.Add(new CEEGelectrodexj("PO3", -113.312, 15.040));
	m_paElectrodes.Add(new CEEGelectrodexj("F1", 112.953, 40.722));
	m_paElectrodes.Add(new CEEGelectrodexj("FC1", 133.587, 58.627));
	m_paElectrodes.Add(new CEEGelectrodexj("C1", 180.000, 67.500));
	m_paElectrodes.Add(new CEEGelectrodexj("CP1", -133.587, 58.627));
	m_paElectrodes.Add(new CEEGelectrodexj("F6", 41.109, 15.619));
	m_paElectrodes.Add(new CEEGelectrodexj("P6", -41.109, 15.619));
	m_paElectrodes.Add(new CEEGelectrodexj("F2", 67.047, 40.722));
	m_paElectrodes.Add(new CEEGelectrodexj("P1", -112.953, 40.722));
	m_paElectrodes.Add(new CEEGelectrodexj("P2", -67.047, 40.722));
	m_paElectrodes.Add(new CEEGelectrodexj("AFz", 90.000, 22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FCz", 90.000, 67.500));
	m_paElectrodes.Add(new CEEGelectrodexj("CPz", -90.000, 67.500));
	m_paElectrodes.Add(new CEEGelectrodexj("POz", -90.000, 22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FC2", 46.413, 58.627));
	m_paElectrodes.Add(new CEEGelectrodexj("C2", 0.000, 67.500));
	m_paElectrodes.Add(new CEEGelectrodexj("CP2", -46.413, 58.627));
	m_paElectrodes.Add(new CEEGelectrodexj("AF4", 66.688, 15.040));
	m_paElectrodes.Add(new CEEGelectrodexj("PO4", -66.688, 15.040));
	m_paElectrodes.Add(new CEEGelectrodexj("FC3", 151.481, 40.847));
	m_paElectrodes.Add(new CEEGelectrodexj("FC4", 28.519, 40.847));
	m_paElectrodes.Add(new CEEGelectrodexj("CP4", -28.519, 40.847));
	m_paElectrodes.Add(new CEEGelectrodexj("FC6", 21.146, 20.773));
	m_paElectrodes.Add(new CEEGelectrodexj("C6", 0.000, 22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("CP6", -21.146, 20.773));
	m_paElectrodes.Add(new CEEGelectrodexj("AF8", 54.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("FT8", 18.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("TP8", -18.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("PO8", -54.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("F10", 36.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FT10", 18.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("T10", 0.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("TP10", -18.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("P10", -36.000, -22.500));

	// 10-20 modifications (renamed electrodes, used by Mitsar; apparently there are two conventions for 10-20)
	// see page 2 of https://www.acns.org/pdf/guidelines/Guideline-5.pdf 
	m_paElectrodes.Add(new CEEGelectrodexj("T3", 180.000, 0.000));		// same as T7
	m_paElectrodes.Add(new CEEGelectrodexj("T4", 0.000, 0.000));			// same as T8
	m_paElectrodes.Add(new CEEGelectrodexj("T5", -144.000, 0.000));		// same as P7
	m_paElectrodes.Add(new CEEGelectrodexj("T6", -36.000, 0.000));		// same as P8

	// 10-5 System
	// 258 electrodes
	m_paElectrodes.Add(new CEEGelectrodexj("Nz", 90.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("NFpz", 90.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AFpz", 90.000, 11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AFFz", 90.000, 33.750));
	m_paElectrodes.Add(new CEEGelectrodexj("FFCz", 90.000, 56.250));
	m_paElectrodes.Add(new CEEGelectrodexj("FCCz", 90.000, 78.750));
	m_paElectrodes.Add(new CEEGelectrodexj("CCPz", -90.000, 78.750));
	m_paElectrodes.Add(new CEEGelectrodexj("CPPz", -90.000, 56.250));
	m_paElectrodes.Add(new CEEGelectrodexj("PPOz", -90.000, 33.750));
	m_paElectrodes.Add(new CEEGelectrodexj("POOz", -90.000, 11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("OIz", -90.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("Iz", -90.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("N1h", 99.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("N1", 108.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp9", 117.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("AF9", 126.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF9", 135.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT9", 153.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT9", 171.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP9", -171.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP9", -153.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO9", -135.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("PO9", -126.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("POO9", -117.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("I1", -108.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("I1h", -99.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("NFp1h", 99.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("NFp1", 108.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp9h", 117.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AF9h", 126.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF9h", 135.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("F9h", 144.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT9h", 153.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("FT9h", 162.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT9h", 171.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("T9h", 180.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP9h", -171.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("TP9h", -162.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP9h", -153.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("P9h", -144.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO9h", -135.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("PO9h", -126.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("POO9h", -117.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("OI1", -108.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("OI1h", -99.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("Fp1h", 99.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp7", 117.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF7", 135.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT7", 153.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT7", 171.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP7", -171.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP7", -153.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO7", -135.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("POO7", -117.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("O1h", -99.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("N2h", 81.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("N2", 72.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp10", 63.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("AF10", 54.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF10", 45.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT10", 27.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT10", 9.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP10", -9.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP10", -27.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO10", -45.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("PO10", -54.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("POO10", -63.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("I2", -72.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("I2h", -81.000, -22.500));
	m_paElectrodes.Add(new CEEGelectrodexj("NFp2h", 81.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("NFp2", 72.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp10h", 63.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AF10h", 54.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF10h", 45.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("F10h", 36.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT10h", 27.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("FT10h", 18.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT10h", 9.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("T10h", 0.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP10h", -9.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("TP10h", -18.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP10h", -27.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("P10h", -36.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO10h", -45.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("PO10h", -54.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("POO10h", -63.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("OI2", -72.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("OI2h", -81.000, -11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("Fp2h", 81.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp8", 63.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF8", 45.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT8", 27.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT8", 9.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP8", -9.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP8", -27.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO8", -45.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("POO8", -63.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("O2h", -81.000, 0.000));
	m_paElectrodes.Add(new CEEGelectrodexj("T7h", 180.000, 11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("C5h", 180.000, 33.750));
	m_paElectrodes.Add(new CEEGelectrodexj("C3h", 180.000, 56.250));
	m_paElectrodes.Add(new CEEGelectrodexj("C1h", 180.000, 78.750));
	m_paElectrodes.Add(new CEEGelectrodexj("T8h", 0.000, 11.250));
	m_paElectrodes.Add(new CEEGelectrodexj("C6h", 0.000, 33.750));
	m_paElectrodes.Add(new CEEGelectrodexj("C4h", 0.000, 56.250));
	m_paElectrodes.Add(new CEEGelectrodexj("C2h", 0.000, 78.750));
	m_paElectrodes.Add(new CEEGelectrodexj("F7h", 141.913, 7.907));
	m_paElectrodes.Add(new CEEGelectrodexj("F8h", 38.087, 7.907));
	m_paElectrodes.Add(new CEEGelectrodexj("P7h", -141.913, 7.907));
	m_paElectrodes.Add(new CEEGelectrodexj("P8h", -38.087, 7.907));
	m_paElectrodes.Add(new CEEGelectrodexj("F5h", 134.752, 22.998));
	m_paElectrodes.Add(new CEEGelectrodexj("F6h", 45.248, 22.998));
	m_paElectrodes.Add(new CEEGelectrodexj("P5h", -134.752, 22.998));
	m_paElectrodes.Add(new CEEGelectrodexj("P6h", -45.248, 22.998));
	m_paElectrodes.Add(new CEEGelectrodexj("F3h", 122.046, 35.889));
	m_paElectrodes.Add(new CEEGelectrodexj("F4h", 57.954, 35.889));
	m_paElectrodes.Add(new CEEGelectrodexj("P3h", -122.046, 35.889));
	m_paElectrodes.Add(new CEEGelectrodexj("P4h", -57.954, 35.889));
	m_paElectrodes.Add(new CEEGelectrodexj("F1h", 102.055, 43.890));
	m_paElectrodes.Add(new CEEGelectrodexj("F2h", 77.945, 43.890));
	m_paElectrodes.Add(new CEEGelectrodexj("P1h", -102.055, 43.890));
	m_paElectrodes.Add(new CEEGelectrodexj("P2h", -77.945, 43.890));
	m_paElectrodes.Add(new CEEGelectrodexj("CP3", -151.481, 40.847));
	m_paElectrodes.Add(new CEEGelectrodexj("FT7h", 160.798, 10.433));
	m_paElectrodes.Add(new CEEGelectrodexj("FT8h", 19.202, 10.433));
	m_paElectrodes.Add(new CEEGelectrodexj("TP7h", -160.798, 10.433));
	m_paElectrodes.Add(new CEEGelectrodexj("TP8h", -19.202, 10.433));
	m_paElectrodes.Add(new CEEGelectrodexj("FC5h", 155.912, 30.952));
	m_paElectrodes.Add(new CEEGelectrodexj("FC6h", 24.088, 30.952));
	m_paElectrodes.Add(new CEEGelectrodexj("CP5h", -155.912, 30.952));
	m_paElectrodes.Add(new CEEGelectrodexj("CP6h", -24.088, 30.952));
	m_paElectrodes.Add(new CEEGelectrodexj("FC3h", 144.625, 50.235));
	m_paElectrodes.Add(new CEEGelectrodexj("FC4h", 35.375, 50.235));
	m_paElectrodes.Add(new CEEGelectrodexj("CP3h", -144.625, 50.235));
	m_paElectrodes.Add(new CEEGelectrodexj("CP4h", -35.375, 50.235));
	m_paElectrodes.Add(new CEEGelectrodexj("FC1h", 115.626, 64.984));
	m_paElectrodes.Add(new CEEGelectrodexj("FC2h", 64.374, 64.984));
	m_paElectrodes.Add(new CEEGelectrodexj("CP1h", -115.626, 64.984));
	m_paElectrodes.Add(new CEEGelectrodexj("CP2h", -64.374, 64.984));
	m_paElectrodes.Add(new CEEGelectrodexj("AF5", 120.854, 7.908));
	m_paElectrodes.Add(new CEEGelectrodexj("AF6", 59.146, 7.908));
	m_paElectrodes.Add(new CEEGelectrodexj("PO5", -120.854, 7.908));
	m_paElectrodes.Add(new CEEGelectrodexj("PO6", -59.146, 7.908));
	m_paElectrodes.Add(new CEEGelectrodexj("AF1", 102.721, 20.458));
	m_paElectrodes.Add(new CEEGelectrodexj("AF2", 77.279, 20.458));
	m_paElectrodes.Add(new CEEGelectrodexj("PO1", -102.721, 20.458));
	m_paElectrodes.Add(new CEEGelectrodexj("PO2", -77.279, 20.458));
	m_paElectrodes.Add(new CEEGelectrodexj("AF7h", 123.694, 4.005));
	m_paElectrodes.Add(new CEEGelectrodexj("AF8h", 56.306, 4.005));
	m_paElectrodes.Add(new CEEGelectrodexj("PO7h", -123.694, 4.005));
	m_paElectrodes.Add(new CEEGelectrodexj("PO8h", -56.306, 4.005));
	m_paElectrodes.Add(new CEEGelectrodexj("AF5h", 117.408, 11.630));
	m_paElectrodes.Add(new CEEGelectrodexj("AF6h", 62.592, 11.630));
	m_paElectrodes.Add(new CEEGelectrodexj("PO5h", -117.408, 11.630));
	m_paElectrodes.Add(new CEEGelectrodexj("PO6h", -62.592, 11.630));
	m_paElectrodes.Add(new CEEGelectrodexj("AF3h", 108.359, 18.087));
	m_paElectrodes.Add(new CEEGelectrodexj("AF4h", 71.641, 18.087));
	m_paElectrodes.Add(new CEEGelectrodexj("PO3h", -108.359, 18.087));
	m_paElectrodes.Add(new CEEGelectrodexj("PO4h", -71.641, 18.087));
	m_paElectrodes.Add(new CEEGelectrodexj("AF1h", 96.517, 21.977));
	m_paElectrodes.Add(new CEEGelectrodexj("AF2h", 83.483, 21.977));
	m_paElectrodes.Add(new CEEGelectrodexj("PO1h", -96.517, 21.977));
	m_paElectrodes.Add(new CEEGelectrodexj("PO2h", -83.483, 21.977));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp3", 106.794, 7.311));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp4", 73.206, 7.311));
	m_paElectrodes.Add(new CEEGelectrodexj("POO3", -106.794, 7.311));
	m_paElectrodes.Add(new CEEGelectrodexj("POO4", -73.206, 7.311));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp5", 112.551, 3.800));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp6", 67.449, 3.800));
	m_paElectrodes.Add(new CEEGelectrodexj("POO5", -112.551, 3.800));
	m_paElectrodes.Add(new CEEGelectrodexj("POO6", -67.449, 3.800));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp1", 99.082, 10.141));
	m_paElectrodes.Add(new CEEGelectrodexj("AFp2", 80.918, 10.141));
	m_paElectrodes.Add(new CEEGelectrodexj("POO1", -99.082, 10.141));
	m_paElectrodes.Add(new CEEGelectrodexj("POO2", -80.918, 10.141));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF3", 120.670, 22.700));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF4", 59.330, 22.700));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO3", -120.670, 22.700));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO4", -59.330, 22.700));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF5", 129.623, 11.966));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF6", 50.377, 11.966));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO5", -129.623, 11.966));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO6", -50.377, 11.966));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF1", 107.147, 30.720));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF2", 72.853, 30.720));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO1", -107.147, 30.720));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO2", -72.853, 30.720));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF7h", 132.702, 6.068));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF8h", 47.298, 6.068));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO7h", -132.702, 6.068));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO8h", -47.298, 6.068));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF5h", 125.648, 17.573));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF6h", 54.352, 17.573));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO5h", -125.648, 17.573));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO6h", -54.352, 17.573));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF3h", 114.474, 27.207));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF4h", 65.526, 27.207));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO3h", -114.474, 27.207));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO4h", -65.526, 27.207));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF1h", 98.854, 32.973));
	m_paElectrodes.Add(new CEEGelectrodexj("AFF2h", 81.146, 32.973));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO1h", -98.854, 32.973));
	m_paElectrodes.Add(new CEEGelectrodexj("PPO2h", -81.146, 32.973));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC3", 139.449, 36.019));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC4", 40.551, 36.019));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP3", -139.449, 36.019));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP4", -40.551, 36.019));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC5", 148.658, 18.605));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC6", 31.342, 18.605));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP5", -148.658, 18.605));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP6", -31.342, 18.605));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC1", 121.162, 50.192));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC2", 58.838, 50.192));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP1", -121.162, 50.192));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP2", -58.838, 50.192));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT7h", 151.293, 9.383));
	m_paElectrodes.Add(new CEEGelectrodexj("FFT8h", 28.707, 9.383));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP7h", -151.293, 9.383));
	m_paElectrodes.Add(new CEEGelectrodexj("TPP8h", -28.707, 9.383));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC5h", 144.847, 27.547));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC6h", 35.153, 27.547));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP5h", -144.847, 27.547));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP6h", -35.153, 27.547));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC3h", 131.815, 43.741));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC4h", 48.185, 43.741));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP3h", -131.815, 43.741));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP4h", -48.185, 43.741));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC1h", 106.951, 54.636));
	m_paElectrodes.Add(new CEEGelectrodexj("FFC2h", 73.049, 54.636));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP1h", -106.951, 54.636));
	m_paElectrodes.Add(new CEEGelectrodexj("CPP2h", -73.049, 54.636));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC3", 165.214, 43.935));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC4", 14.786, 43.935));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP3", -165.214, 43.935));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP4", -14.786, 43.935));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC5", 169.351, 22.070));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC6", 10.649, 22.070));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP5", -169.351, 22.070));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP6", -10.649, 22.070));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC1", 152.968, 64.990));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC2", 27.032, 64.990));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP1", -152.968, 64.990));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP2", -27.032, 64.990));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT7h", 170.382, 11.048));
	m_paElectrodes.Add(new CEEGelectrodexj("FTT8h", 9.618, 11.048));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP7h", -170.382, 11.048));
	m_paElectrodes.Add(new CEEGelectrodexj("TTP8h", -9.618, 11.048));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC5h", 167.745, 33.045));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC6h", 12.255, 33.045));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP5h", -167.745, 33.045));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP6h", -12.255, 33.045));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC3h", 160.973, 54.657));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC4h", 19.027, 54.657));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP3h", -160.973, 54.657));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP4h", -19.027, 54.657));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC1h", 134.645, 74.147));
	m_paElectrodes.Add(new CEEGelectrodexj("FCC2h", 45.355, 74.147));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP1h", -134.645, 74.147));
	m_paElectrodes.Add(new CEEGelectrodexj("CCP2h", -45.355, 74.147));

	// Others
	// Note: wrong position: electrodes can lie only on the sphere so we use the outer most electrode positions. 
	m_paElectrodes.Add(new CEEGelectrodexj("A1", 180.000, -22.500));		// left ear: drawn at same pos as T9
	m_paElectrodes.Add(new CEEGelectrodexj("A2", 0.000, -22.500));		// left ear: drawn at same pos as T10
	m_paElectrodes.Add(new CEEGelectrodexj("LPA", 180.000, -22.500));	// same as A1
	m_paElectrodes.Add(new CEEGelectrodexj("RPA", 0.000, -22.500));		// same as A2
	m_paElectrodes.Add(new CEEGelectrodexj("LM", -162.000, -22.500));	// not sure what position this is
	m_paElectrodes.Add(new CEEGelectrodexj("RM", -18.000, -22.500));	    // not sure what position this is
	m_paElectrodes.Add(new CEEGelectrodexj("Nose", 90.000, -22.500));


	// Others
	// 127 electrodes
	//m_paElectrodes.Add( new CEEGelectrodexj("1",  36.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("2",  47.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("3",  56.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("4",  72.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("5",  78.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("6",  90.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("7",  126.000,  74.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("8",  54.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("9",  64.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("10",  73.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("11",  90.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("12",  102.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("13",  126.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("14",  72.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("15",  81.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("16",  90.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("17",  90.000,  -33.750) );
	//m_paElectrodes.Add( new CEEGelectrodexj("18",  99.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("19",  108.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("20",  108.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("21",  126.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("22",  108.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("23",  116.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("24",  126.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("25",  126.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("26",  126.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("27",  133.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("28",  142.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("29",  144.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("30",  150.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("31",  162.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("32",  -162.000,  74.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("33",  144.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("34",  150.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("35",  159.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("36",  162.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("37",  174.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("38",  -162.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("39",  162.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("40",  167.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("41",  176.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("42",  180.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("43",  -162.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("44",  150.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("45",  180.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("46",  -176.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("47",  -167.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("48",  -162.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("49",  170.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("50",  -159.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("51",  -150.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("52",  -144.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("53",  -138.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("54",  -126.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("55",  -90.000,  74.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("56",  -170.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("57",  -157.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("58",  -142.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("59",  -133.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("60",  -126.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("61",  -114.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("62",  -90.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("63",  -150.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("64",  -139.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("65",  -125.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("66",  -116.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("67",  -108.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("68",  -90.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("69",  -130.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("70",  -122.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("71",  -108.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("72",  -99.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("73",  -90.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("74",  -110.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("75",  -100.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("76",  -90.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("77",  -81.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("78",  -72.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("79",  -66.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("80",  -54.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("81",  -18.000,  74.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("82",  -90.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("83",  -80.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("84",  -72.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("85",  -64.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("86",  -54.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("87",  -42.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("88",  -18.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("89",  -70.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("90",  -59.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("91",  -55.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("92",  -47.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("93",  -36.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("94",  -18.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("95",  -50.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("96",  -41.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("97",  -38.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("98",  -30.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("99",  -18.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("100",  -30.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("101",  -23.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("102",  -21.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("103",  -13.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("104",  0.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("105",  6.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("106",  18.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("107",  54.000,  74.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("108",  -10.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("109",  -4.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("110",  4.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("111",  18.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("112",  30.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("113",  54.000,  58.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("114",  10.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("115",  0.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("116",  13.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("117",  21.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("118",  36.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("119",  54.000,  42.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("120",  30.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("121",  18.000,  -22.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("122",  30.000,  -6.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("123",  38.000,  10.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("124",  54.000,  26.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("125",  50.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("126",  70.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("127",  110.000,  -38.000) );
	//m_paElectrodes.Add( new CEEGelectrodexj("128",  130.000,  -38.000) );

	// initialize hash map
	const unsigned int num_paElectrodes = m_paElectrodes.GetSize();// Size();
	mElectrodesHashmap.reserve(num_paElectrodes);
	for (unsigned int i = 0; i < num_paElectrodes; ++i) {
		CEEGelectrodexj* pE = (CEEGelectrodexj*)m_paElectrodes.GetAt(i);
		if (!pE) continue;
		mElectrodesHashmap[pE->m_sGivenName] = pE;// m_paElectrodes[i];
		//mElectrodesHashmap[m_paElectrodes[i].GetName()] = m_paElectrodes[i];
	}
}


bool CManageEelectrodes::IsValidElectrodeID(const CString& electrodeID) const
{
	auto itr = mElectrodesHashmap.find(electrodeID);
	if (itr != mElectrodesHashmap.end())
		return true;
	else
		return false;
}


CEEGelectrodexj* CManageEelectrodes::GetElectrodeByID(const CString& electrodeID) const
{
	auto itr = mElectrodesHashmap.find(electrodeID);
	if (itr != mElectrodesHashmap.end()) {
		// found
		return itr->second;
	} else {
		CEEGelectrodexj* pE = new CEEGelectrodexj();
		if (pE) pE->m_sHardwareName = pE->m_sGivenName = electrodeID;
		return pE;
	}
}

