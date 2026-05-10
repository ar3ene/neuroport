#pragma once
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
#include "..\CommonHardwareMesDll\HdwrConfigxj.h"
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"


#define NI9205_CDAQ9171_SRMAX  142900 //max sampling rate?	  7us | 142.9kHz	=142900/nChnl
#define NI9205CDAQ9171_SRMAX_C32 4460 // 142900/32=4465.625
#define NI9205CDAQ9171_SRMAX_C16 8930 // 142900/32=4465.625

#define NI9205_CHNL_AI_SINGLE_END 32
#define NI9205_CHNL_AI_PAIR_DIFF  16
#define NI9205_SIGNAL_MIN -10	 //V
#define NI9205_SIGNAL_MAX  10

#define NI_C32UNIPOL_SR_NUM 10
static int NI9205CDOG9171C32SR[] =
{
	4460,
	4000,
	3000,
	2230,
	1480,
	1000,
	500,
	250,
	10,
	1,
};

#define NI_C16UNIPOL_SR_NUM 10
static int NI9205CDOG9171C16SR[] =
{
	8930,
	//7000,
	6000,
	5000,
	4460,
	2230,
	//1480,
	1000,
	500,
	250,
	10,
	1,
};

#define NI9205DAQDRVWORK_UNKNOWN      0
#define NI9205DAQDRVWORK_FINDHDWR     1
#define NI9205DAQDRVWORK_READY2READ     2
#define NI9205DAQDRVWORK_READSNSSTAT     3
#define NI9205DAQDRVWORK_READ2STREAMDATA   4

enum  NI9205DAQACQ_STAGEX
{
	NI9205DAQACQ_STAGE_NOTBGN = -1,

	NI9205DAQACQ_STAGE_PORT_READY,
	NI9205DAQACQ_STAGE_PORT_OPENING,
	NI9205DAQACQ_STAGE_PORT_OPENED,

	NI9205DAQACQ_STAGE_HDWR00,
	NI9205DAQACQ_STAGE_HDWR_FINDING,
	NI9205DAQACQ_STAGE_HDWR_FOUND,

	NI9205DAQACQ_STAGE_AUTOSTART00,
	NI9205DAQACQ_STAGE_AUTOSTARTING,
	NI9205DAQACQ_STAGE_AUTOSTARTED,

	NI9205DAQACQ_STAGE_FIELDZERO00,
	NI9205DAQACQ_STAGE_FIELDZEROING,
	NI9205DAQACQ_STAGE_FIELDZEROED,

	NI9205DAQACQ_STAGE_CALIBRATEO00,
	NI9205DAQACQ_STAGE_CALIBRATING,
	NI9205DAQACQ_STAGE_CALIBRATED,

	NI9205DAQACQ_STAGE_SENSAXIS00,
	NI9205DAQACQ_STAGE_SENSAXISING,
	NI9205DAQACQ_STAGE_SENSAXISED,

	NI9205DAQACQ_STAGE_READY2ACQ,

	NI9205DAQACQ_STAGE_MONITORING,
	NI9205DAQACQ_STAGE_MONITORDONE,

	NI9205DAQACQ_STAGE_RECORDING,
	NI9205DAQACQ_STAGE_RECORDDONE,

	NI9205DAQACQ_STAGE_ACQ_COMPLETED

};

//#ifndef NI9205DAQREADSTREAM_MODE
enum  NI9205DAQREADSTREAM_MODE
{
	READSTREAM_READSMP1= 0,
	READSTREAM_READSMPN,

};
//#endif

#define MEACQMANAGE_DRIVER_NI9205CDAQ9171 _T("MeAcqDriverNI9205DAQ9171ConfigSection")

enum  TASK_NIAI_PIN2CHNLX //SINGLE2COM32
{
	TASK_NIAI_NOT_SET = 0,
	TASK_NIAI_1PIN_CHNL1,
	TASK_NIAI_2PIN_CHNL1,

};
static CStringA taskName[] = {
	"Unset",
	"NiAiSingle2Com32",
	"NiAiPair4Diff16"
};

#define HDWRACQ_NI_CDAQ9171 _T("cDAQ-9171")	 //device	L"cDAQ-9171"	ATL::CStringT<wchar_t,StrTraitMFC_DLL<wchar_t,ATL::ChTraitsCRT<wchar_t> > >
#define HDWRLINK_NI_DSUB9205 _T("NI 9205 (DSUB)")  //device	L"NI 9205 (DSUB)"	ATL::CStringT<wchar_t,StrTraitMFC_DLL<wchar_t,ATL::ChTraitsCRT<wchar_t> > >



class AFX_EXT_CLASS CMeDeviceNI9205 :	public  CHardWareInfoxj
{
public:
	CMeDeviceNI9205();
	~CMeDeviceNI9205();
private:

public:
	int configure(CHdwrConfigxj* pHwConfig);
	int makeAcgSns(int nDeviceType);
	int acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial);

	int cleanSns();

};

//enum NI9205_LINK_PIN_MODEX
//{
//	NIAI_SING2COM32BIPOL = 0,	  //typicall unipolar EEG commaon-references;
//	NIAI_PAIR4DIF16UNIPOL,	      //bipolar connection
//};
 //	int addAcgSns(int nID);
	//int CMeDeviceNI9205::addAcgSns(int nID)
	//{

	//	//maximum, support 21 channels?
	//	if (nID < 0) return false;
	//	if (nID >= 21) return false;

	//	//a new Geometry;
	//	CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
	//	if (!pChGeom) goto ErrorEnd;
	//	pChGeom->nGeoType = GEOM_MEG_SNSR;
	//	pChGeom->geom.pMsns = new CMEGSensorxj();
	//	if (!pChGeom->geom.pMsns) goto ErrorEnd;
	//	pChGeom->geom.pMsns->m_nChannelType = CHNL_TYPE_MEG_SNSR;
	//	pChGeom->geom.pMsns->setAcqSnsParam(MESNS_HDW_MODE_OPM, 0, &HDW_MOPM21[nID], true, true, true, true);
	//	//pChGeom->geom.pMsns->m_sNameRaw = pChGeom->geom.pMsns->m_sNameShow = QZFM_MOPM21[nID].sName;
	//	//pChGeom->geom.pMsns->setSnsPos(MESNS_HDW_MODE_OPM, 0, QZFM_MOPM21[nID].dPosX, QZFM_MOPM21[nID].dPosY, QZFM_MOPM21[nID].dPosZ);
	//	//if (pQzfm) {
	//	//	pChGeom->pExData = pQzfm;
	//	//	pChGeom->nExType = ACQ_DRIVER_NI9205cDAQ9171;
	//	//	//pChGeom->nExSize = sizeof(QZFM4DTParamV1);

	//	//	pQzfm->pAcqChnl = pChGeom;	//reciprocal references;
	//	//} else {
	//	pChGeom->pExData = NULL;
	//	//}
	//	m_chnlGeomAry.Add(pChGeom);

	//	CAcqChnlGeomxj* pRaw = new CAcqChnlGeomxj();
	//	if (pRaw) {
	//		(*pRaw) = (*pChGeom);
	//		//QZFM4DTParamV1* pExData = new 	QZFM4DTParamV1();	assert(pChGeom->pExData);
	//		//if (pExData) {
	//		//	(*pExData) = (*pQzfm);
	//		//	pRaw->pExData = pExData;
	//		//	pRaw->nExType = ACQ_DRIVER_QUSPIN;
	//		//	pRaw->nExSize = sizeof(QZFM4DTParamV1);
	//		//} else {
	//		//	pRaw->pExData = NULL;
	//		//}
	//		m_acgRaw.Add(pRaw);
	//	}

	//	m_sHdwChnlModuleName = _T("OPM MEG System");

	//	return true;

	//ErrorEnd:

	//	return false;

	//}


