#pragma once
#include "ExgDeviceBci.h"

class  AFX_EXT_CLASS CExgDeviceBciOpenCyton : public CExgDeviceBci {

public:
	//enum { TYPE_ID = HDWR_COM_OPENBCI_CYTON };
	CExgDeviceBciOpenCyton(); //CExgDriver* driver
	~CExgDeviceBciOpenCyton();

public://inline virtual;
	CExgDevice* Clone() { return new CExgDeviceBciOpenCyton(); }

	// information
	double GetSampleRate() const { return 250; }	// sample rate of the neuro sensors (same for all)
	double GetLatency() const { return 0.1; }
	double GetExpectedJitter() const { return 0.1; }
	double GetTimeoutLimit() const override { return 60; } // Long timeout limit because channel config takes so long
	bool IsWireless() const override { return true; }


	// custom sensor
	//inline CMeAcgChannelxj* GetAccForwardSensor() const { return m_aAclChnlFwd; }
	//inline CMeAcgChannelxj* GetAccUpSensor() const { return m_aAclChnlUp; }
	//inline CMeAcgChannelxj* GetAccLeftSensor() const { return m_aAclChnlLft; }

	// information
	uint32 GetType() const override { return m_uDeviceType; }
	const char* GetTypeName() const override { return "openbci"; }
	const char* GetHardwareName() const override { return "OpenBCI"; }
	const char* GetUuid() const override { return "5108993a-fe1b-11e4-a322-1697f925ec7b"; }
	static const char* GetRuleName() { return "DEVICE_OpenBCI"; }

public: //has function body
	int makeAcgSns(DEVICE_LINK_TYPE nDeviceType) override;


};
//
//	int acgSns2chnl(int nTrial, __int64 nSample);
//// base class commons
//int CExgDeviceBciOpenCyton::acgSns2chnl(int nTrial, __int64 nSample)
//{
//	//check
//
//	ASSERT(0 < m_chnlGeomAry.Size());
//	CExgDeviceBci::acgSns2chnl(nTrial, nSample);//not use created because it can be edited;
//	return true;
//
//	//m_aAclChnlFwd = new CMeAcgChannelxj();
//	//m_aAclChnlFwd->m_sNameRaw = m_aAclChnlFwd->m_sNameShow = "Acc (Forward)";
//	//m_aAclChnlFwd->m_dAcqSampleRate = 250;
//	//m_aAclChnlFwd->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
//	//m_aAclChnlFwd->m_dMaxPhysical = 1996.1;// GetChannel()->SetMaxValue(1996.1);
//	//m_aAclChnlFwd->m_sUnit = "mm/s^2";// GetChannel()->SetUnit("mm/s^2");
//	//AddSensor(m_aAclChnlFwd);
//
//	//m_aAclChnlUp = new CMeAcgChannelxj();// , 250);
//	//m_aAclChnlUp->m_sNameRaw = m_aAclChnlFwd->m_sNameShow = "Acc (Up)";
//	//m_aAclChnlUp->m_dAcqSampleRate = 250;
//	//m_aAclChnlUp->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
//	//m_aAclChnlUp->m_dMaxPhysical = 1996.1;//GetChannel()->SetMaxValue(1996.1);
//	//m_aAclChnlUp->m_sUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");
//	//AddSensor(m_aAclChnlUp);
//
//	//m_aAclChnlLft = new CMeAcgChannelxj();//, 250);
//	//m_aAclChnlLft->m_sNameRaw = m_aAclChnlFwd->m_sNameShow = "Acc (Left)";
//	//m_aAclChnlLft->m_dAcqSampleRate = 250;
//	//m_aAclChnlLft->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
//	//m_aAclChnlLft->m_dMaxPhysical = 1996.1;//GetChannel()->SetMaxValue(1996.1);
//	//m_aAclChnlLft->m_sUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");
//	//AddSensor(m_aAclChnlLft);
//
//
//	//m_aAclChnlFwd = new CMeAcgChannelxj("Acc (Forward)", 250);
//	//m_aAclChnlFwd->m_dChnlValueMin = -2000.0;// GetChannel()->SetMinValue(-2000.0);
//	//m_aAclChnlFwd->m_dChnlValueMax = 1996.1;// GetChannel()->SetMaxValue(1996.1);
//	//m_aAclChnlFwd->m_sChnlUnit = "mm/s^2";// GetChannel()->SetUnit("mm/s^2");
//	//AddSensor(m_aAclChnlFwd);
//
//	//m_aAclChnlUp = new CMeAcgChannelxj("Acc (Up)", 250);
//	//m_aAclChnlUp->m_dChnlValueMin = -2000.0;// GetChannel()->SetMinValue(-2000.0);
//	//m_aAclChnlUp->m_dChnlValueMax = 1996.1;//GetChannel()->SetMaxValue(1996.1);
//	//m_aAclChnlUp->m_sChnlUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");
//	//AddSensor(m_aAclChnlUp);
//
//	//m_aAclChnlLft = new CMeAcgChannelxj("Acc (Left)", 250);
//	//m_aAclChnlLft->m_dChnlValueMin = -2000.0;// GetChannel()->SetMinValue(-2000.0);
//	//m_aAclChnlLft->m_dChnlValueMax = 1996.1;//GetChannel()->SetMaxValue(1996.1);
//	//m_aAclChnlLft->m_sChnlUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");
//	//AddSensor(m_aAclChnlLft);
//}
//
