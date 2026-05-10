#pragma once
#include "ExgDevice.h"

//#include "NeuromoreElectrodes.h"

class  AFX_EXT_CLASS CExgDeviceBci : public CExgDevice {
public:
	CExgDeviceBci();
	~CExgDeviceBci();
public:
	//enum { BASE_TYPE_ID = 0x02 };


public:
	void Update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta) ;

	virtual void Configure(CHdwrConfigxj* pHwConfig) override;
	
	virtual int acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial);


	uint32 GetNumNeuroSensors() const { return m_chnlGeomAry.Size(); }
	//CMeAcgChannelxj* GetNeuroSensor(uint32 index) const { return m_aEegChnl[index]; }
	//CMeAcgChannelxj* FindNeuroSensorByName(const char* electrodeName) const;
	virtual bool ShowNeuroChannels() const { return m_chnlGeomAry.Size() > 1; }

	// true if device provides the contact quality for a sensor
	virtual bool HasEegContactQualityIndicator() { return false; }

	 CAcqChnlGeomxj* GetElectrodePosition(uint32 neuroSensorIndex) const;
	 void SetElectrodePosition(uint32 neuroSensorIndex, CAcqChnlGeomxj* electrode);

	// BCI impedance test
	virtual bool HasImpedanceTestMode() const { return false; }
	virtual double GetImpedance(uint32 neuroSensorIndex) { return 0.0; }


};

/*
protected:
CMeAcgChannelxj*					m_aAclChnlFwd;
CMeAcgChannelxj*					m_aAclChnlUp;
CMeAcgChannelxj*					m_aAclChnlLft;

CManageEelectrodes ee;//setup;
public:

*/
//virtual int makeAcgSns() = 0;				// add default positions of the neuro sensors to the mElectrodes array. Always implement this even if there are no default positions.

// get/set position of electrodes
// CNeuromoreArray<CAcqChnlGeomxj*> GetElectrodes() 
//{
//	if (m_pHdwr) { return m_chnlGeomAry; } else return NULL;
//}
//
//
//// electrode configuration (subset of device definitions)
//void CExgDeviceBci::ConfigureElectrodes(const Core::Json& jsonParser)
//{
//	Json::Item rootItem = jsonParser.GetRootItem();
//
//	String itemName;
//
//	// iterate over electrodes, try to find them in the config and configure them
//	const uint32 numElectrodes = GetNumNeuroSensors();
//	for (uint32 i = 0; i < numElectrodes; ++i) {
//		Sensor* sensor = GetNeuroSensor(i);
//
//		// electrode object name is like "electrode1" (its 1-indexed)
//		itemName.Format("eeg%i", i + 1);
//		Json::Item electrodeItem = rootItem.Find(itemName.AsChar());
//		if (electrodeItem.IsNull() == false) {
//			// electrode enabled?
//			Json::Item enableItem = electrodeItem.Find("enable");
//			if (enableItem.IsBool() && enableItem.GetBool() == false)
//				sensor->SetEnabled(false);
//			else
//				sensor->SetEnabled(true);
//
//			// electrode name (is also position)
//			Json::Item nameItem = electrodeItem.Find("name");
//			EEGElectrodes::Electrode electrode = EEGElectrodes::Electrode();
//			if (nameItem.IsString() == true) {
//				// get electrode by name
//				const String& name = nameItem.GetString();
//				electrode = GetEEGElectrodes()->GetElectrodeByID(name);
//
//				// TODO also allow some type of custom electrode position // TODO for this, we need to rotate (or map) the spherical coordinates in Electrode class, they are un-intuitive (rotated, Cz should be 0,0 or something)
//
//				sensor->SetName(name);
//			} else {
//				sensor->SetName(mDefaultElectrodes[i].GetName());
//			}
//
//		} else // default config
//		{
//			sensor->SetEnabled(true);
//			sensor->SetName(mDefaultElectrodes[i].GetName());
//		}
//	}
//}
//
//
//void CExgDeviceBci::WriteElectrodeConfig(Core::Json& jsonParser) const
//{
//	Json::Item rootItem = jsonParser.GetRootItem();
//
//	String itemName;
//
//	// iterate over electrodes, try to find them in the config and configure them
//	const uint32 numElectrodes = GetNumNeuroSensors();
//	for (uint32 i = 0; i < numElectrodes; ++i) {
//		Sensor* sensor = GetNeuroSensor(i);
//
//		// electrode object name is like "electrode1" (its 1-indexed)
//		itemName.Format("eeg%i", i + 1);
//
//		// don't add a duplicate item
//		if (rootItem.Find(itemName.AsChar()).IsNull() == false) {
//			LogWarning("Error writing electrode configuration: electrode '%s' already exists.", itemName.AsChar());
//			continue;
//		}
//
//		Json::Item electrodeItem = rootItem.AddObject(itemName.AsChar());
//
//		// add electrode settings
//		electrodeItem.AddBool("enable", sensor->IsEnabled());
//		electrodeItem.AddString("name", mElectrodes[i].GetName());
//	}
//}
