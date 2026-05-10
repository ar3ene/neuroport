#pragma once

#include "CFacePolhemusAcq08Settings.h"

class    AFX_EXT_CLASS  CFacePolhemusAcqxj : public CFacePolhemusAcq08Settings
{
public:
	CFacePolhemusAcqxj();
	virtual ~CFacePolhemusAcqxj();
public:
	CDialog* m_pDlgPhUsbFastrak;	//new polhemus fastrak device with usb connection
	CDialog* m_pDlgDigitDataAcquirePolhemus;

public:
	CDialog* showDlgAcqPolhemusStd(CDigitTrackFacexj* pDtf, CWnd* pView, int (*updtCbk)(float x, float y, float z));
	CDialog* showDlgAcqPolhemusPro(CDigitTrackFacexj* pDtf,CWnd* pView, int (*updtCbk)(float x, float y, float z));
	CDialog* showDlgAcqPolhemusAct(int bPhUsbFstrk);
	int get3MainDigitTraceToolbars(CWnd** ppWnd3A);
	int setCurntDigiTrackRecord2AllDlg(void);
	int getSnsPosition(double* pdXyzOrn6);

};


