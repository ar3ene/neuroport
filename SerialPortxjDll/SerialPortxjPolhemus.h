// SerialPortxjPolhemus.h: interface for the CSerialPortxjx class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJPOLHEMUS_H__842DAF7E_D394_475F_8A80_DAE1F5313FA4__INCLUDED_)
#define AFX_SERIALPORTXJPOLHEMUS_H__842DAF7E_D394_475F_8A80_DAE1F5313FA4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "DlgSPset.h"	// Added by ClassView

#include "SerialPortxj8PolhemusFile.h"

class  AFX_EXT_CLASS CSerialPortxjx : public CSerialPortxj9File  
{
public:
	CSerialPortxjx();
	virtual ~CSerialPortxjx();
public:

protected:
	CDlgSerialPortSetup *m_pDlgSPset;

private:
	//CDialog* m_pDlgDigitracker;

public:
	int showSerialPortSetDlg();
	int initDigiTracker(void);
};

#endif // !defined(AFX_SERIALPORTXJPOLHEMUS_H__842DAF7E_D394_475F_8A80_DAE1F5313FA4__INCLUDED_)
