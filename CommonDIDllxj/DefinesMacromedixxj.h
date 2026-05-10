#pragma once
#include "definesmacromedix.h"

/* call back the mainframe about a function so as to automatically complete some task;    */
#define WMU_MAINVIEW_AVERAGE_DONE   (WM_APP+860)
#define WMU_MAINVIEW_CMB_TRL_DONE   (WM_APP+861)   //combine trials;
#define WMU_MAINVIEW_CUT2TRL_DONE   (WM_APP+862)   //combine trials;
#define WMU_MAINVIEW_WAVECXC_DONE   (WM_APP+863)   //combine trials;
#define WMU_MAINVIEW_SPCTMCMP_DONE   (WM_APP+871)
#define WMU_MAINVIEW_SPCTMCXC_DONE   (WM_APP+871)
#define WMU_MAINVIEW_VIRTSNS_DONE   (WM_APP+881)
#define WMU_MAINVIEW_NETWORK_DONE   (WM_APP+883)
#define WMU_MAINVIEW_AI_CMP_DONE    (WM_APP+886)
#define WMU_MAINVIEW_SRCSCAN_DONE   (WM_APP+898)
#define WMU_VIEW_MARK_CLS_TRIG_WAVE   (WM_APP+899)


//IndexArray = x + y * InSizeX + z * InSizeX * InSizeY;
//IndexArray = x + InSizeX * (y + z * InSizeY);

#define XYZ2ID(x,y,z) (x*m_nH*m_nD  + y*m_nD + z) //for anatomical data, keep it consistently will be ok;
#define XYZ2AI(x,y,z) (x*ss  + y*m_nD + z)        //ss=m_nH*m_nD;	for anatomical data;

#define XYZV2SI(x,y,z,v)  ((x*(m_nD*m_nH) + y*m_nD + z)*m_nDataPts4Voxel+v) //for volumetric source imaging;

#define TF2ID(t,f) (t*m_nFrq+f)	   //for time-frequency analysis;

#define DPLSNS2ID(d, s) (d*m_nSns+s) //for dipole-sensor leadfield;
#define DPSNLF2ID(d,s,lf) (d*m_nSns*m_nLfd + s*m_nLfd +lf)  //for dipole-sensor-lead field;


#define SSDELETEX(p)      { if(p) { delete[] p;   p=NULL; } }
#define MyMsgBx4U(msg)	 AfxMessageBox(_T(msg))

//source virtual sensor wave--source ID type
#define VIRT_SNS_DATAID_MOMENT 0
#define VIRT_SNS_DATAID_COVSUM 1
#define VIRT_SNS_DATAID_COVSUM_R 2
#define VIRT_SNS_DATAID_COVSUM_T 3
#define VIRT_SNS_DATAID_COVSUM_G 4
#define VIRT_SNS_DATAID_COVSUM_Rabs 5
#define VIRT_SNS_DATAID_COVSUM_Tabs 6
#define VIRT_SNS_DATAID_R 7
#define VIRT_SNS_DATAID_T 8
#define VIRT_SNS_DATAID_G 9




class CDefinesMacromedixxj :public CDefinesMacromedix //AFX_EXT_CLASS
{
public:
	CDefinesMacromedixxj(void);
	~CDefinesMacromedixxj(void);
};
