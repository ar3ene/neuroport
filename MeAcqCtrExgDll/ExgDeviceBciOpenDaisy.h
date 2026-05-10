#pragma once
#include "ExgDeviceBci.h"

class AFX_EXT_CLASS  CExgDeviceBciOpenDaisy : public CExgDeviceBci {
public:
	//enum { TYPE_ID =  HDWR_COM_OPENBCI_DAISY };
	CExgDeviceBciOpenDaisy();
	~CExgDeviceBciOpenDaisy();

public:
	CExgDevice* Clone() { return new CExgDeviceBciOpenDaisy(); }

	// information
 	double GetSampleRate() const { return 125; }

	double GetLatency() const override { return 0.1; }
	double GetExpectedJitter() const override { return 0.1; }
	bool IsWireless() const override { return true; }

	// custom sensor
	//inline CMeAcgChannelxj* GetAccForwardSensor() const { return m_aAclChnlFwd; }
	//inline CMeAcgChannelxj* GetAccUpSensor() const { return m_aAclChnlUp; }
	//inline CMeAcgChannelxj* GetAccLeftSensor() const { return m_aAclChnlLft; }



	// information
	uint32 GetType() const { return this->m_uDeviceType ; } //TYPE_ID
	const char* GetTypeName() const  { return "openbci16"; }
	const char* GetHardwareName() const  { return "OpenBCI + Daisy"; }
	const char* GetUuid() const  { return "23893c38-8ecd-11e5-8994-feff819cdc9f"; }
	static const char* GetRuleName() { return "DEVICE_OpenBCIDaisy"; }

public: //function body
	int makeAcgSns(DEVICE_LINK_TYPE nDeviceType) override;

};


//
//	int acgSns2chnl(int nTrial, __int64 nSample);
//
//// base class commons
//int CExgDeviceBciOpenDaisy::acgSns2chnl(int nTrial, __int64 nSample)
//{
//	//check
//
//	ASSERT(0 < m_chnlGeomAry.Size());
//	CExgDeviceBci::acgSns2chnl(nTrial, nSample);//not use created because it can be edited;
//	return true;
//
//	//m_aAclChnlFwd = new CMeAcgChannelxj();
//	//	m_aAclChnlFwd->m_sNameRaw = m_aAclChnlFwd->m_sNameShow = "Acc (Forward)";
//	//m_aAclChnlFwd->m_dAcqSampleRate = 250;
//	//	m_aAclChnlFwd->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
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
//}
//
