#pragma once
#include "DigTrkCommandHandl2Polhemus.h"

class   AFX_EXT_CLASS CDigTrkCommandHandlxj :
	public CDigTrkCommandHandl2Polhemus
{
public:
	CDigTrkCommandHandlxj(void);
	~CDigTrkCommandHandlxj(void);

private:
	CDialog* m_pDlgDigitracker ;

public:
	CSerialPortxjx* getSerialPortxjx(void);
	int setupDigiTracker();
	int initDigiTracker();
	int setupSerialPort(void);
	int readDigiTrackData(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);
	int portCloseClean(void);
	int resetDigitTrackSystem(void);
	int digiTrackStop(void);
	int isReady4Read(void);

private:
	int setSerialPortxjx(CSerialPortxjx* pSerialPortxjx);

public:
	int digiTrackStart(void);
};
