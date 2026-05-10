#pragma once

#include "..\MeAcqDataShowDllxj\FaceAcqShowxj.h"
#include "..\MeAcqDataShowDllxj\AcqDrawxj.h"
#include "..\MeAcqControllerDllxj\FaceMeAcqxj.h"

#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\CommonToolDll\AcqTimeDhms.h"
//
//#include "..\MeAcqControllerDllxj\VirtMeSystemxj.h"
//#include "..\MeAcqDataProcessDllxj\FaceAcqDataPrcsxj.h"
//#include "..\MeAcqDataProcessDllxj\EegImpedancexj.h"

#include "..\WifixjDll\WifiUtility.h"

#include "../PhdigitalDataDll/DigitTrackFacexj.h" //jing
#include "../PhDigitalAcqDll/CFacePolhemusAcqxj.h"
#include "../PhNdiAcqDll/CFaceNdiPhAcqxj.h"


#include "StaticAcqFlag.h"
#include "DlgSetupAcq.h"

#define ACQ_STOP_SLEEP_TIME 300
//#define ACQ_ONLINE_PROCESS   //use rundti


class CStaticMeAcqView : public CStatic
{
	DECLARE_DYNAMIC(CStaticMeAcqView)

public:
	CStaticMeAcqView();
	virtual ~CStaticMeAcqView();

protected:
	DECLARE_MESSAGE_MAP()
public:

	int m_uWorkMode;

	int m_nAcqStage;

	CHdwrConfigxj* m_pHdwrConfigUser;

	CFaceMeAcqxj* m_pFaceMeAcqxj;
	CFaceMegSerialPortxj* m_pFaceserialPort;

	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pTrialAcq;	//=m_pMegDAta->m_pTrialAcq for all devices for both monitoring and recordings;

	CFaceAcqShowxj m_faceAcqShow;
  	CAcqDrawxj* m_pAcqDraw;

	//CFaceAcqDataPrcsxj m_faceAcqDataPrcs;
	//CEegImpedancexj m_eegImpedance;

	CWifiUtility* m_pWifiUti;

	CDigitTrackFacexj* m_pDigitTrackFacexj;	  //data
	CFacePolhemusAcqxj m_facePolhemusAcq;
	CFaceNdiPhAcqxj m_faceNdiPhAcq;

	int(*m_cbfDigitTrackCallbackFunction)(float x, float y, float z);
	int(*m_cbfInvalidViewers)(bool bErase);
	int m_bDigitizeSnsPosition;

	CBitmap* m_pBitmapMemo;
	CDC* m_pDcMemo;

	CDlgSetupAcq* m_pDlgSetupAcq;

	CDialog* m_pDlgParent;

public:
	int manageAcqInitInfo(int nKeep);

 	int checkInitAcqface();
	int cleanAcqface();

	int checkInitConfigHdwrUser();
	int checkInitFaceSerialPort();
	int findConnectHdwr();
	int checkInitAcgSns();
	int cleanHardware();

	int checkinitMegDataParam();
	int cleanDataParam();

	int updateAcqData();
	int checkInitDraw();
	int cleanAcqDraw();
	int _cleanMemoDraw();

	int setupAcq();
	int checkInitDataTmp4Acq(BOOL bRecord);

public:
	int connectCom2device(CMegSerialPortxj* pCom);
	int checkSelectHdwrSupport();
	int checkInit4Record();
	int cleanWifiUti();
	int cleanDigitTrack();
};

//CHardWareInfoxj* m_pHdwInfo;
//CMeAcqTrialxj* m_pTrialRecord;

