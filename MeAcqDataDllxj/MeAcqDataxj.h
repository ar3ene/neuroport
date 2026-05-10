#pragma once
#include "MeAcqData09Record.h"

class AFX_EXT_CLASS CMeAcqDataxj : public CMeAcqData09Record {
public:
	CMeAcqDataxj();
	~CMeAcqDataxj();
public:
	//3D coordinates of selected points in MSI for setting EEG, iEEG, SEEG electrodes;
	static double m_dMsiSelectX;
	static double m_dMsiSelectY;
	static double m_dMsiSelectZ;
	static int setMsiSelect3DPts2Me(double x, double y, double z);
	static int getMsiSelect3DPts2Me(double &x, double &y, double &z);
	static int getMsiSelect3DPtrs(double *&x, double *&y, double *&z);

	static int m_nSelectSeegProbeID;
	static int m_nSelectSeegProbeContactID;
	static double m_dSelectSeegProbeContactX;
	static double m_dSelectSeegProbeContactY;
	static double m_dSelectSeegProbeContactZ;
	static int setSeegProbContact2Me(double x, double y, double z);
	static int getSeegProbContact2Me(double &x, double &y, double &z);
public:
	CDialog* m_pDlgMegChnnlManager;
	CDialog* m_pDlgMegSensorSetup;
	CDialog* m_pDlgEegChnnlManager;
	CDialog* m_pDlgElectrodeSetup;


public:
	int setTrialDataF(__int64 nTrials, __int64 nChannels, __int64 nSample, double* pData);

	int showMEGChannelManagers(CWnd *pView, int(*cbfSensorSetting)(int, int), int nTrial = -1);
	int showMEGSensorSetupDlg(CWnd* pView);
	int showEEGChannelManagers(CWnd *pView, int(*cbfSensorSetting)(int, int), int nTrial = -1);
	int showEEGSensorSetupDlg(CWnd* pView);

};

