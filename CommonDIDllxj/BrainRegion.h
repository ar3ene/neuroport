#pragma once
#include "DefineCoordinate.h"

/*
BTI/4D: m    ALS Ori=between-ears, no-scale
CTF   cm/mm	 ALS Ori=between-ears, no-scale
Neuromg m    RAS Ori=between-ears, no scale;

MNI    mm    RAS Ori=Ant-commisur, scale-match;
TT	   mm    RAS Ori=Ant-commisur, scale-match
FreeSu mm	 RAS Ori=Center of Vlm, no
NIFTI  mm    RAS Ori=Center of Coil, no
DICOM  mm    LPS  None            , no
Analyz mm    LAS none             , no

*/

typedef struct MI_COORD_D3D
{
	//Nasion, left pre-auricular point (LPA), and right pre-auricular point (RPA).
	//Origin: Midway on the line joining LPA and RPA.

	int ornXYZ[4];		 //my software use Direct3D coordinates;
	CPoint3Di iNLRITB[6];//voxel index for nasion, left, right, inion, top, bottom;
	CPoint3Dd dNLRITB[6];//distance in millimeter  for nasion, left, right, inion, top, bottom;
	CString sName;

	MI_COORD_D3D()
	{
		ornXYZ[0] = ORI_R2L_TYPE;
		ornXYZ[1] = ORI_I2S_TYPE;
		ornXYZ[2] = ORI_A2P_TYPE;
		ornXYZ[3] = -1;

		sName = _T("D3D Me");
	}

}MI_COORD_D3D;

typedef struct MI_COORD_CTF
{
	int ornXYZ[4];	  //CTF, BrainStorm,
	CPoint3Di iNLR[3];//voxel index for nasion, left, right, inion, top, bottom;
	CPoint3Dd dNLR[3];//distance in millimeter  for nasion, left, right, inion, top, bottom;
	CString sName;

	MI_COORD_CTF()
	{
		ornXYZ[0] = ORI_P2A_TYPE;  // From the origin towards the Nasion (exactly through).
		ornXYZ[1] = ORI_R2L_TYPE;  //From the origin towards LPA in the plane defined by (NAS,LPA,RPA), and orthogonal. to X axis.
		ornXYZ[2] = ORI_I2S_TYPE;  //From the origin towards the top of the head.
		ornXYZ[3] = -1;

		sName = _T("D3D Me");
	}

}MI_COORD_CTF;

typedef struct MI_COORD_Neuromag
{
	//Based on : Nasion, left pre - auricular point(LPA), and right pre - auricular point(RPA).
	//Origin : Intersection of the line L through LPA and RPA and a plane orthogonal to L and passing through the nasion.
	int ornXYZ[4];	  //CTF, BrainStorm,
	CPoint3Di iNLR[3];//voxel index for nasion, left, right, inion, top, bottom;
	CPoint3Dd dNLR[3];//distance in millimeter  for nasion, left, right, inion, top, bottom;
	CString sName;

	MI_COORD_Neuromag()
	{
		ornXYZ[0] = ORI_L2R_TYPE;  // From the origin towards the RPA point (exactly through)
		ornXYZ[1] = ORI_P2A_TYPE;  //From the origin towards the nasion (exactly through)
		ornXYZ[2] = ORI_I2S_TYPE;  //From the origin towards the top of the head //from the origin upwards orthogonal to the XY-plane
		ornXYZ[3] = -1;

		sName = _T("Neuromag");
	}

}MI_COORD_Neuromag;

typedef struct MI_COORD_BTI4D
{
	//Based on : Nasion, left pre - auricular point(LPA), and right pre - auricular point(RPA).
	//Origin : between LPA and RPA.
	int ornXYZ[4];	  //CTF, BrainStorm,
	CPoint3Di iNLR[3];//voxel index for nasion, left, right, inion, top, bottom;
	CPoint3Dd dNLR[3];//distance in millimeter  for nasion, left, right, inion, top, bottom;
	CString sName;

	MI_COORD_BTI4D()
	{
		ornXYZ[0] = ORI_P2A_TYPE;  // From the origin towards the RPA point (exactly through)
		ornXYZ[1] = ORI_R2L_TYPE;  //From the origin towards the nasion (exactly through)
		ornXYZ[2] = ORI_I2S_TYPE;  //From the origin towards the top of the head
		ornXYZ[3] = -1;

		sName = _T("MI_COORD_BTI4D");
	}

}MI_COORD_BTI4D;

typedef struct MI_COORD_TALAIRACH
{
	//Talairach-Tournoux (TT) coordinate 
	//The origin of the Talairach coordinate system is the anterior commissure
	int ornXYZ[4];	  //based on single speciment,
	CPoint3Di iAPM[3];//voxel index for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CPoint3Dd dAPM[3];//distance in millimeter  for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CString sName;

	MI_COORD_TALAIRACH()
	{
		ornXYZ[0] = ORI_L2R_TYPE;  // goes towards the right side of the brain //extends from the left side of the brain to the right side
		ornXYZ[1] = ORI_P2A_TYPE;  //goes towards the front of the brain, along the line connecting PC and AC; points from posterior to anterior.
		ornXYZ[2] = ORI_I2S_TYPE;  //goes towards the top of the brain//points from inferior to superior.
		ornXYZ[3] = -1;

		sName = _T("Tal");
	}

}MI_COORD_TALAIRACH;

typedef struct MI_COORD_MNI
{
	//The origin of the MNI coordinate system is the anterior commissure
	int ornXYZ[4];	  // 
	CPoint3Di iAPM[3];//voxel index for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CPoint3Dd dAPM[3];//distance in millimeter  for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CString sName;

	MI_COORD_MNI()
	{
		ornXYZ[0] = ORI_L2R_TYPE;  // extends from the left side of the brain to the right side
		ornXYZ[1] = ORI_P2A_TYPE;  //points from posterior to anterior.
		ornXYZ[2] = ORI_I2S_TYPE;  //points from inferior to superior.
		ornXYZ[3] = -1;

		sName = _T("MNI");
	}

}MI_COORD_MNI;

typedef struct MI_COORD_ACPC
{
	//the origin of the TT coordinate system is in the anterior commmisura AC
	int ornXYZ[4];	  //used in the Talairach atlas, but without the piecewise linear scaling applied to the brain,
	CPoint3Di iAPM[3];//voxel index for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CPoint3Dd dAPM[3];//distance in millimeter  for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CString sName;

	MI_COORD_ACPC()
	{
		ornXYZ[0] = ORI_L2R_TYPE;  // goes towards the right side of the brain.
		ornXYZ[1] = ORI_P2A_TYPE;  //goes towards the front of the brain, along the line connecting PC and AC
		ornXYZ[2] = ORI_I2S_TYPE;  //goes towards the top of the brain
		ornXYZ[3] = -1;

		sName = _T("D3D Me");
	}

}MI_COORD_ACPC;

typedef struct MI_COORD_DICOM
{
	//radiological coordinate system
	int ornXYZ[4];	  //used in the Talairach atlas, but without the piecewise linear scaling applied to the brain,
	CPoint3Di iAPM[3];//voxel index for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CPoint3Dd dAPM[3];//distance in millimeter  for anterior commissure (AC),posterior commissure (PC), middle of interhemisphereic point (MIH);
	CString sName;

	MI_COORD_DICOM()
	{
		ornXYZ[0] = ORI_R2L_TYPE;  // x increases from right to left
		ornXYZ[1] = ORI_A2P_TYPE;  //increases from anterior to posterior
		ornXYZ[2] = ORI_I2S_TYPE;  //increases from inferior to superior
		ornXYZ[3] = -1;

		sName = _T("D3D Me");
	}

}MI_COORD_DICOM;

typedef struct MI_COORD_MRI
{
	//Origin: Coordinates of the first voxel at the bottom-left-posterior of the MRI volume: (1,1,1)

	int ornXYZ[4];		 //my software use Direct3D coordinates;
	CString sName;

	MI_COORD_MRI()
	{
		ornXYZ[0] = ORI_L2R_TYPE;	 //left>right
		ornXYZ[1] = ORI_P2A_TYPE;	 //posterior>anterior
		ornXYZ[2] = ORI_I2S_TYPE;	 //bottom>top
		ornXYZ[3] = -1;

		sName = _T("index voxels in the space of the MRI is bottom-left-posterior");
	}

}MI_COORD_MRI;

typedef struct MI_COORD_NIfTI
{
	//allows two coordinate systems: one related to the scanner coordinate system (qform) and 
	//one related to a standard coordinate system (sform) such as MNI or Talairach-Tournoux (see below). 
	//The origin is generally the scanner origin, for example the center of the gradient coil
	int ornXYZ[4];		 //my software use Direct3D coordinates;
	CString sName;

	MI_COORD_NIfTI()
	{
		ornXYZ[0] = ORI_L2R_TYPE;	 //left>right	increases from left to right
		ornXYZ[1] = ORI_P2A_TYPE;	 //posterior>anterior
		ornXYZ[2] = ORI_I2S_TYPE;	 //bottom>top
		ornXYZ[3] = -1;

		sName = _T("index voxels in the space of the MRI is bottom-left-posterior");
	}

}MI_COORD_NIfTI;

typedef struct BaTalIdLabelx //BA_TAL_ID_LABELX
{
	int nID;
	PTCHAR sLabel;// CString sLabel;
	//BaTalIdLabelx()
	//{
	//	nID = 0;
	//	sLabel = _T("*.*");
	//}
}BA_TAL_ID_LABELX, *pBaTalIdLabelx;

typedef struct ME_BRAIN_POINT_LABEL
{

	int nList;			//
	int nIndex;			//
	int nBrainRegion;   //left frontal, temporal, etc;
	int nBrainArea;     //B1, somatosensory, etc.
	double dPoint[4];	//coordiante in mm, x,y, z and R;
	int nPoint[4];		//voxel, x,y, z and R;
	CString sName;

	ME_BRAIN_POINT_LABEL()
	{
		nList = -1;
		nIndex = -1;
		nBrainRegion = -1;
		nBrainArea = -1;
		dPoint[0] = dPoint[1] = dPoint[2] = dPoint[3] = 0;
		nPoint[0] = nPoint[1] = nPoint[2] = nPoint[3] = 0;
		sName = _T("Unknown Brain Area");
	}

}ME_BRAIN_POINT_LABEL;


class  AFX_EXT_CLASS  CBrainRegion {
public:
	CBrainRegion();
	~CBrainRegion();
public:
	CPtrArray m_paBrnPtLb;  ///ME_BRAIN_POINT_LABEL
	__int64 m_nPtSelect;


public:
	static double *m_dMsiSlt[4];
	static int setMsiSelectXyzPtr(double* pMsiX, double* pMsiY, double* pMsiZ);
	
public:int cleanPtrBal(CPtrArray& ptA);
	int cleanAll();
	CString getLabel4BrainRegion(int nBrainRegion);
	CString getLabel4BrainArea(int nArea);
	int pointInBrainRegion(const int nBr, const double* pPos4);
	ME_BRAIN_POINT_LABEL* getBrainPtLabel(int nId);
	int deleteBrainPtLabel(int nId);
};

//CPtrArray m_paAnyBrain;  ///ME_BRAIN_POINT_LABEL
//__int64 m_nAnyBrainSelect;

//CPtrArray m_paLeftFront;
//__int64 m_nLeftFrontSelect;

//CPtrArray m_paRightFront;
//__int64 m_nRightFrontSelect;

//CPtrArray m_paLeftTemporal;
//__int64 m_nLeftTemporalSelect;

//CPtrArray m_paRightTemporal;
//__int64 m_nRightTemporalSelect;

//CPtrArray m_paLeftParietal;
//__int64 m_nLeftParietalSelect;

//CPtrArray m_paRightParietal;
//__int64 m_nRightParietalSelect;

//CPtrArray m_paLeftOcciptal;
//__int64 m_nLeftOcciptalSelect;

//CPtrArray m_paRightOccipital;
//__int64 m_nRightOccipitalSelect;
