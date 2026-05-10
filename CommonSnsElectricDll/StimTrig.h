#pragma once
//#include "Geomxj.h"
#include "..\CommonSnsElectricDll\Geomxj.h"

#define TRIG_SOURCE_PORT_PARAL1 0
#define TRIG_SOURCE_PORT_PARAL2 1
#define TRIG_SOURCE_PORT_PARAL3 2
#define TRIG_SOURCE_PORT_PARAL4 3
#define TRIG_SOURCE_PORT_PARAL5 4
#define TRIG_SOURCE_PORT_PARAL6 5
#define TRIG_SOURCE_PORT_SERIAL1 6
#define TRIG_SOURCE_PORT_SERIAL2 7
#define TRIG_SOURCE_PORT_SERIAL3 8
#define TRIG_SOURCE_PORT_SERIAL4 9
#define TRIG_SOURCE_PORT_SERIAL5 10
#define TRIG_SOURCE_PORT_SERIAL6 11



struct ACQ_TRIG_MARK
{
	int nVersion;
	CString sName;
	int nSrcType;
	unsigned int uPattern; //0x0001
	unsigned int uMask;
	unsigned int uOffset;
	int bSynchronize; //synchronize with acq;
	int bAverage;	  //acq averaging;
	CString sAvrgName;  //give a name to the averaged trail

	//jing specific;
	unsigned __int64 nDataPt2TrigB;
	unsigned __int64 nDataPt2TrigE;

	int nListId;

	ACQ_TRIG_MARK()
	{
		reset();
	}

	int reset()
	{
  		nVersion = 1;
		sName = _T("Trigger");
		nSrcType = TRIG_SOURCE_PORT_PARAL1;
		uPattern = 0x0000001;//find this;
		uMask = 0xFFFFFFFF;
		uOffset = 0;
		bSynchronize = false;
		bAverage = false;
		sAvrgName = _T("TrigAverage");
		nDataPt2TrigB = 0;
		nDataPt2TrigE = 0;

		nListId = -1;
		return true;
	}
	
	CString getTrigSrcType()
	{
		CString s(_T("Trig"));
		switch (nSrcType) {
			case 	 TRIG_SOURCE_PORT_PARAL1:
			case 	 TRIG_SOURCE_PORT_PARAL2:
			case 	 TRIG_SOURCE_PORT_PARAL3:
			case 	 TRIG_SOURCE_PORT_PARAL4:
			case 	 TRIG_SOURCE_PORT_PARAL5:
			case 	 TRIG_SOURCE_PORT_PARAL6:
				{
					s.Format(_T("Parallel Port%d"), nSrcType);
				}
				break;
			case  TRIG_SOURCE_PORT_SERIAL1:
			case  TRIG_SOURCE_PORT_SERIAL2:
			case  TRIG_SOURCE_PORT_SERIAL3:
			case  TRIG_SOURCE_PORT_SERIAL4:
			case  TRIG_SOURCE_PORT_SERIAL5:
			case  TRIG_SOURCE_PORT_SERIAL6:
				{
					s.Format(_T("Serial Port%d"), nSrcType);
				}
				break;
			default:
				s = _T("Trigger Unknown");
		}
		return s;
	}

};

class AFX_EXT_CLASS CStimTrig : public CGeomxj
{
public:
	CStimTrig();
	~CStimTrig();
public:
	CString m_sName;
	CString m_sInfo;
	int m_nStimpolarity;//add to stim geom in the future
	int m_nStimChnlType;

	ACQ_TRIG_MARK* m_pAcqTrigMark;//trial trigger;
 
	int m_nCurrent;
	CPtrArray m_pAryAcqTrgMk; //ACQ_TRIG_MARK setup 


public:
	int cleanTrigMk(int nTrgTrl, int nTrgAcq);
	ACQ_TRIG_MARK* getSelectStim(int nListId);
	ACQ_TRIG_MARK* getAcqStim(int nId);
	int deleteTrig(int nId);

};
 