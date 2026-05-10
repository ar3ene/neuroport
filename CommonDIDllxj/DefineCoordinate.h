#pragma once
#include <assert.h>
#include <math.h>
#include <vector>


///////////////////////////////////////////
//	constants to identify rotation axis
//	convention is :
//	XRotation is CCW, 
//	YRotation is CW, 
//	ZRotation is CCW
//	when looking toward origin along axis 
///////////////////////////////////
#define	XRotation		1
#define YRotation		2
#define ZRotation		3

#define SSL_FLAG_OUT   0 
#define SSL_FLAG_IN    1

#define MAGFWDMD_SPHEREMODE_STD       0	  //use the dewar center as the single sphere modal for FWD;
#define MAGFWDMD_SPHEREMODE_ONE       1	  //use users defined sphere as the single sphere modal for FWD;
#define MAGFWDMD_SPHEREMODE_DBM       2	  //use deware boundary multiple sphere;
#define MAGFWDMD_SPHEREMODE_MULT      3   //?
#define MAGFWDMD_SPHEREMODE_BEM      4   //BEM = boundary element methods
#define MAGFWDMD_SPHEREMODE_FEM      5   //FEM = finite element method (FEM) 
#define MAGFWDMD_SPHEREMODE_FDM      6   //FDM = finite element method (FEM) 


#define UNITDMODE_UNKNOWN -1//millimeter by default
#define UNITDMODE_MM      0  //millimeter by default
#define UNITDMODE_CM      1  //centimeter;
#define UNITDMODE_MT      2  //meter (ctf use it)
#define UNITDMODE_UD      3  //User defined;

#define COORDMODE_OPENGL     0  //Open GL and Jing     (X: left-right; Y:down-up;    Z:back-front);
#define COORDMODE_MATLAB     1  //Matlab and CTF/SAM   (X: front-back; Y:left-right; Z:down-up);
#define COORDMODE_D3DX       2  //Microsft D3d         (X: left-right; Y:down-up;    Z:front-back);

#define LEADFIED_NORM_COL		0 //for each source of each direction across all sensor;
#define LEADFIED_NORM_ROW		1 //for each source of each sensor  across all dirction;

#define GRID_CNTROUND_MIN  0.0001  //millimeter;
// CRS is column-row-slice
// RAS is right-anterior-superior.
//[0] = view type : 0 = +orig, 1 = +acpc, 2 = +tlrc
//ORIENT_SPECIFIC = Three integer codes describing the spatial orientation  of the dataset axes;
//(int)           
//[0] for the x - axis, 
//[1] for the y - axis,
//[2] for the z - axis.
//The possible codes are :
#define ORI_R2L_TYPE  0  /* Right to Left         */
#define ORI_L2R_TYPE  1  /* Left to Right         */
#define ORI_P2A_TYPE  2  /* Posterior to Anterior */
#define ORI_A2P_TYPE  3  /* Anterior to Posterior */
#define ORI_I2S_TYPE  4  /* Inferior to Superior  */
#define ORI_S2I_TYPE  5  /* Superior to Inferior  */
//Note that these codes must make sense(e.g., they can't
//									  all be 4).Only program to3d enforces this restriction,
//									  but if you create a nonsensical dataset, then bad things
//									  will happen at some point.
//
//									  Spatial xyz - coordinates in AFNI are sometimes used in
//									  dataset order, which refers to the order given here.
//									  They are also sometimes used in Dicom order, in which
//									  x = R - L, y = A - P, and z = I - S(R, A, I are < 0; L, P, S are > 0).
//									  There are utility functions for converting dataset
//									  ordered 3 - vectors to and from Dicom ordered 3 - vectors
//									  -- see the functions in file thd_coords.c.Distances
//									  in AFNI are always encoded in millimeters.
//ORIGIN = Three numbers giving the xyz - coordinates of the center of
//(float)  the(0, 0, 0) voxel in the dataset.The order of these numbers
//is the same as the order of the xyz - axes(cf.ORIENT_SPECIFIC).
//However, the AFNI convention is that R - L, A - P, and I - S are
//negative - to - positive.Thus, if the y - axis is P - A(say), then
//the y - origin is likely to be positive(and the y - delta, below,
//would be negative).These numbers are usually computed from
//the centering controls in to3d.
//
//DELTA = Three numbers giving the(x, y, z) voxel sizes, in the same order
//as ORIENT_SPECIFIC.That is, [0] = x - delta, [1] = y - delta, and
//[2] = z - delta.These values may be negative; in the example
//above, where the y - axis is P - A, then y - delta would be negative.
//The center of the(i, j, k) voxel is located at xyz - coordinates
//ORIGIN[0] + i*DELTA[0], ORIGIN[1] + j*DELTA[1], ORIGIN[2] + k*DELTA[2]

/*! Atlas distances for acpc->tlrc markers.
If you change these, change the helps below too */

#define ATLAS_FRONT_TO_AC 70.0
#define ATLAS_AC_TO_PC    23.0
#define ATLAS_PC_TO_BACK  79.0

#define ATLAS_BOT_TO_AC   42.0
#define ATLAS_AC_TO_TOP   74.0
#define ATLAS_AC_TO_LAT   68.0

#define ATLAS_BBOX_LAT    80.0    /* dimensions used for         */
#define ATLAS_BBOX_ANT    80.0    /* Talairach view clipping box */
#define ATLAS_BBOX_POS   110.0
#define ATLAS_BBOX_INF    55.0
#define ATLAS_BBOX_SUP    85.0

#define ATLAS_BBOX_INF_NEW 65.0   /* 3/06/96: extra 10 mm for cerebellum */

#define ATLAS_ALIGNBOX_LAT  95.0  /* dimensions used for AC-PC */
#define ATLAS_ALIGNBOX_ANT  95.0  /* aligned view clipping box */
#define ATLAS_ALIGNBOX_POS 140.0  /* (3/25/95)                 */
#define ATLAS_ALIGNBOX_SUP 100.0
#define ATLAS_ALIGNBOX_INF  70.0

#define MAX_ALLOWED_DEVIATION 2.0
#define MIN_ALLOWED_DEVIATION 0.5

#define BRAIN_REGION_ANY           0
#define BRAIN_REGION_LFT_FRNT      1  //LEFT FRONTAL
#define BRAIN_REGION_RIT_FRNT      2
#define BRAIN_REGION_LFT_TMPL      3  //LEFT FRONTAL
#define BRAIN_REGION_RIT_TMPL      4
#define BRAIN_REGION_LFT_PARI      5  //LEFT FRONTAL
#define BRAIN_REGION_RIT_PARI      6
#define BRAIN_REGION_LFT_OCIP      7  //LEFT FRONTAL
#define BRAIN_REGION_RIT_OCIP      8
#define BRAIN_REGION_LFT_INSU      9  //LEFT FRONTAL
#define BRAIN_REGION_RIT_INSU      10
#define BRAIN_REGION_CEREBELM      11
#define BRAIN_REGION_DIENCEPH      12 //Diencephalon = thalamus & hypothalamus
#define BRAIN_REGION_MIDBRAIN       13// 


#define MAX_BRAIN_AREA_LABEL   1106 //MAX?


typedef struct CPoint2Dd {
	double x, y;
	CPoint2Dd(double x, double y) { this->x = x; this->y = y; }
	CPoint2Dd() {}
}CPoint2Dd;

typedef struct CPoint3Dd {
	double x, y, z;
	int bSet;

	CPoint3Dd(double x, double y, double z) { this->x = x; this->y = y; this->z = z;bSet = false; }
	CPoint3Dd() { x = 0; y = 0; z = 0; bSet = false; }
}CPoint3Dd;

typedef struct CPoint3Di {
	int x, y, z;
	int bSet;

	CPoint3Di(int x, int y, int z) { this->x = x; this->y = y; this->z = z; bSet = false; }
	CPoint3Di() { this->x = 0; this->y = 0; this->z = 0; bSet = false; }
}CPoint3Di;

typedef struct CRange2Dd {
	double xb, xe, yb, ye;//x begin, x end; y begin,y end;
}CRange2Dd;

typedef struct CRange3Dd {
	double xb, xe, yb, ye, zb, ze;//x begin, x end; y begin,y end; z begin, z end;
}CRange3Dd;


typedef struct SpherRDA {
	double radius;
	double decl;
	double azim;
} SpherRDA;

typedef struct MriViewSCA {
	double sag;
	double cor;
	double axi;
} MriViewSCA;

typedef struct CartXYZ {
	double x;
	double y;
	double z;
} CartXYZ;


typedef struct HeadPositionx {
	double         x;
	double         y;
	double         z;
	double         azimuth;
	double         declination;
} HeadPositionx;

typedef struct CPoint3Du { //point_3D union
	union {
		CartXYZ		c;
		SpherRDA	s;
		MriViewSCA	m;
		double		a[3];
	};
	CPoint3Du() { c.x = 0.0; c.y = 0.0; c.z = 0.0; }

	CPoint3Du(const double x, const double y, const double z) { c.x = x; c.y = y; c.z = z; }

	bool operator==(const CPoint3Du & p) { return ((c.x == p.c.x) && (c.y == p.c.y) && (c.z == p.c.z)); }

}CPoint3Du;
/// fiducials struct
typedef struct Fid3Points {
	CPoint3Du	nasion;
	CPoint3Du	leftEar;
	CPoint3Du	rightEar;
}Fid3Points;

/* ==========================================================================
*
*	FIELD's will be of the following types:
*
*			position		orientation
*			========		===========
*	Cartesian:	X, Y, Z			X, Y, Z
*
*	Spherical:	RHO, THETA, PHI		RHO, THETA, PHI
*
*	5-Parameter Q:	RHO, THETA, PHI		PSI, |Q|
*
*	Euler:		X, Y, Z			PSI, THETA, PHI
*
*
*	All parameters will be passed in fundamental SI units
*	such as meters, Ampere-meters, Tesla, volts, &
*	all angles will be in radians
* ==========================================================================
*/
// 'Magentic FIELD' -- position & orientation vector (either Cartesian or spherical)
typedef struct MAGFIELD {
	double		pos[3];		// position vector of field point
	double		orn[3];		// orientation vector (moments) of field point
	int         nPos;
	int         nOrn;
}MAGFIELD;

typedef struct ELECT_POTENT {
	double		pos[3];		// position vector of field point
	double		orn[3];		// orientation vector (moments) of field point
	int         nPos;
	int         nOrn;
}ELECT_POTENT;

typedef struct R3Q3x3 {
	double Rq[3];       //source position/location;
	double Qv[3][3];    //two tangential or three  vectors indicating directions;
	int    nV;          //how many vectors; (1-3);   //if it is one, it should equal to the orientation of the source;
	R3Q3x3()
	{
		nV = 0;
		for (int i = 0; i < 3; i++) {
			Rq[i] = 0;
			for (int ii = 0; ii < 3; ii++) {
				Qv[i][ii] = 0;
			}
		}
	};
}R3Q3x3;//TNGPLNR0;

typedef struct R3Q3x3f
{
	float Rq[3];       //source position/location;
	float Qv[3][3];    //two tangential or three  vectors indicating directions;
	int    nV;          //how many vectors; (1-3);   //if it is one, it should equal to the orientation of the source;
	R3Q3x3f()
	{
		nV = 0;
		for (int i = 0; i < 3; i++) {
			Rq[i] = 0;
			for (int ii = 0; ii < 3; ii++) {
				Qv[i][ii] = 0;
			}
		}
	};
} R3Q3x3f;//minimaze memory usage;

typedef struct MATRIX4X4d {
	double	m[4][4];
} MATRIX4X4d;// 'XFORM' -- coordinate transformation data

typedef struct TRANSFORMX {
	double		Translat3[4];	// The translation or local origin
	double		Rotat3x3[4][4];	// 3 x 3 rotation matrix //change to 4x4 2011
}TRANSFORMX;

typedef struct CFiffCoordTransRec {
	int   from;		      /**< Source coordinate system. */
	int   to;		      /**< Destination coordinate system. */
	double rot[3][3];	      /**< The forward transform (rotation part) */
	double move[3];		      /**< The forward transform (translation part) */
	double invrot[3][3];	      /**< The inverse transform (rotation part) */
	double invmove[3];            /**< The inverse transform (translation part) */
}CFiffCoordTransRec; /**< Coordinate transformation descriptor */

using namespace std;

typedef vector<double> dblVector;
typedef vector< dblVector > dblVector2D;
typedef vector< dblVector2D > dblVector3D;

typedef vector< CPoint3Du > ptVector;
typedef vector< ptVector > ptVector2D;





class CDefineCoordinate {
public:
	CDefineCoordinate();
	~CDefineCoordinate();
};

/*

//I have an RAS from a voxel in MNI305 space(fsaverage space) which I want to convert to MNI152 space.Create a vector of the MNI305 space point like v = [R A S 1]'. Multiply this vector by the matrix below (ie, M*v)
//0.9975 - 0.0073    0.0176 - 0.0429
//0.0146    1.0009 - 0.0024    1.5496
//- 0.0130 - 0.0093    0.9971    1.1840
//Eg, if the RAS point is(10 - 20 35), then v = [10 - 20 35 1]', and M*v = [10.695 -18.409 36.137 1], so the RAS in MNI152 space would be 10.695 -18.409 36.137.
//The above matrix is V152*inv(T152)*R*T305*inv(V305), where V152 and V305 are the vox2ras matrices from the 152 and 305 spaces, T152 and T305 are the tkregister - vox2ras matrices from the 152 and 305 spaces, and R is from $FREESURFER_HOME / average / mni152.register.dat


[1] = func type:
If dataset is Anat type, then this is one of the
following codes:
#define ANAT_SPGR_TYPE   0
#define ANAT_FSE_TYPE    1
#define ANAT_EPI_TYPE    2
#define ANAT_MRAN_TYPE   3
#define ANAT_CT_TYPE     4
#define ANAT_SPECT_TYPE  5
#define ANAT_PET_TYPE    6
#define ANAT_MRA_TYPE    7
#define ANAT_BMAP_TYPE   8
#define ANAT_DIFF_TYPE   9
#define ANAT_OMRI_TYPE   10
#define ANAT_BUCK_TYPE   11

//#define FUNC_FIM_TYPE   0  /* 1 value           */
//#define FUNC_THR_TYPE   1  /* obsolete          */
//#define FUNC_COR_TYPE   2  /* fico: correlation */
//#define FUNC_TT_TYPE    3  /* fitt: t-statistic */
//#define FUNC_FT_TYPE    4  /* fift: F-statistic */
//#define FUNC_ZT_TYPE    5  /* fizt: z-score     */
//#define FUNC_CT_TYPE    6  /* fict: Chi squared */
//#define FUNC_BT_TYPE    7  /* fibt: Beta stat   */
//#define FUNC_BN_TYPE    8  /* fibn: Binomial    */
//#define FUNC_GT_TYPE    9  /* figt: Gamma       */
//#define FUNC_PT_TYPE    10 /* fipt: Poisson     */
//#define FUNC_BUCK_TYPE  11 /* fbuc: bucket      */

//*/

