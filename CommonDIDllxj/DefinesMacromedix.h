#pragma once
//define the compiler version for many important function
#define XJCV_ACADEMIC   0 
#define XJCV_STANDARD   1 
#define XJCV_PROFESION  2 
#define XJCV_ENTEPRISE  3 

const static int XJCOMPILE_VERSION = XJCV_ENTEPRISE;
const static int XJCOMPILE_UIDATE  = 20140120;

//**** The following defines are using by surface rendering, valume rendering and
//all segmentation

//******define COLOR for unsigned short*****************\\;
#define SA_COLOR(x) (x & 0x0FFF) //new for 12 bits;= 4095, sqr = 63.999,half = 
#define SA_MARKS(x) (x & 0xF000) //new for 8 bits MARKS (0-15); F value is 15, and 16 resolution;
#define SA_MAX_COLOR (0x0FFF - 1)
//add Dec. 22, 04 jing
#define SA_CUT_COLOR(x) (x = (x & 0xF000))
#define SA_CUT_MARKS(x) (x = (x & 0x0FFF))
#define SA_SET_COLOR(x,v) (x = ((x &0xF000) | (v&0x0FFF)))

//the entire 8bits for mark, which can clearn all marks;
#define SA_MKS 0xF000u	//=SA_MK15
#define SA_MKS_F(x) (x &= 0x0FFF) //
#define SA_MKS_T(x) (x |= 0xF000) //
#define IS_SA_MKS(x)  (0 != (x & SA_MKS)) //
#define IS_NON_MKS(x) (0 == (x & SA_MKS)) //

//unknow mark
#define IS_SA_MK_Mk(x,m) (m == (x & 0xF000))
#define SA_MK_MK_T(x,m)  ((IS_NON_MKS(x))?(x |= m) : x) //(x |= m)
#define SA_MK_MK_F(x,m)  ((IS_SA_MK_Mk(x,m))?(x &= 0x0FFF):x)
#define SA_MK_MK_XT(x,m,b) (((x & 0xF000) == 0)?(x |= m):b++)
#define SA_MK_MK_XF(x,m,b) ((IS_SA_MK_Mk(x,m))?(x &= 0x0FFF):b++)

//mark 1;0x1000;
#define SA_MK1 0x1000u
#define IS_SA_MK1(x) (SA_MK1 == (x & 0xF000))
#define SA_MK1_T(x) ((IS_NON_MKS(x))?(x |= SA_MK1):x)  //(x |= SA_MK1)
#define SA_MK1_F(x) ((IS_SA_MK1(x))?(x &= 0x0FFF):x)
#define SA_MK1_REVERSE(x) (x ^= SA_MK1)
//#define SA_MK1_XF(x) (IS_SA_MK1(x)?(x &= 0x0FFF):)
//#define SA_MK1_XT(x) (IS_NON_MKS(x)?(x |= SA_MK1):x)
//#define SA_MK1_F(x) (x &= 0x0FFF) //(x = ((x & 0x0FFF)|(x & 0x4FFF))

//mark2;0x4000
#define SA_MK2 0x2000u
#define IS_SA_MK2(x) (SA_MK2 == (x & 0xF000))
#define SA_MK2_T(x)  ((IS_NON_MKS(x))?(x |= SA_MK2):x);
#define SA_MK2_F(x)  ((IS_SA_MK2(x))?(x &= 0x0FFF):x);
#define SA_MK2_REVERSE(x) (x ^= SA_MK2)
//#define SA_MK2_XT(x)  (IS_NON_MK(x)?(x |= SA_MK2):x)
//#define SA_MK2_XF(x) (IS_SA_MK2(x)?(x &= 0x0FFF):x)
//#define SA_MK2_F(x)  (x &= 0x0FFF) //(x = ((x & 0x0FFF) | (x & 0x1FFF))

//mark3;0x4000
//const unsigned short MK1_2 = 0x1000|0x4000;
#define SA_MK3 0x3000u
#define IS_SA_MK3(x) (SA_MK3 == (x & 0xF000))
#define SA_MK3_T(x)  ((IS_NON_MKS(x))?(x |= SA_MK3):x)
#define SA_MK3_F(x)  ((IS_SA_MK3(x))?(x &= SA_MK3):x)
#define SA_MK3_REVERSE(x) (x ^= SA_MK3)
//#define SA_MK3_XT(x) (IS_NON_MK(x)?(x |= SA_MK3):)
//#define SA_MK3_XF(x) (IS_SA_MK3(x)?(x &= 0x0FFF):)

#define SA_MK4 0x4000u	 //SA_MK4 0x4000u is designed for fill empty area,
#define IS_SA_MK4(x) (SA_MK4 == (x & 0xF000))
#define SA_MK4_T(x)  ((IS_NON_MKS(x))?(x |= SA_MK4):x)
#define SA_MK4_F(x)  (IS_SA_MK4(x)?(x &= 0x0FFF):x)
#define SA_MK4_REVERSE(x) (x ^= SA_MK4)
//#define SA_MK4_XT(x) (IS_NON_MK(x)?(x |= SA_MK4):)
//#define SA_MK4_XF(x) (IS_SA_MK4(x)?(x &= 0x0FFF):)

//since SA_MKS is 0xF00 (0-15), in 3D and 2D display, SAM_MK14  shows as Max range;
#define SA_MK14 0xE000u
#define IS_SA_MK14(x) (SA_MK14 == (x & 0xF000))
#define SA_MK14_T(x)  ((IS_NON_MKS(x))?(x |= SA_MK14):x)
#define SA_MK14_F(x)  (IS_SA_MK14(x)?(x &= 0x0FFF):x)
#define SA_MK14_REVERSE(x) (x ^= SA_MK14)

#define IS_SA_NON_MK1(x) (IS_SA_MK2(x) || IS_SA_MK3(x)||IS_SA_MK4(x))
#define IS_SA_NON_MK2(x) (IS_SA_MK1(x) || IS_SA_MK3(x)||IS_SA_MK4(x))//
#define IS_SA_NON_MK3(x) (IS_SA_MK1(x) || IS_SA_MK2(x)||IS_SA_MK4(x))//
#define IS_SA_NON_MK4(x) (IS_SA_MK1(x) || IS_SA_MK2(x)||IS_SA_MK3(x))//


//******************begin define unsinged int 32bit ************************\\

#define U32B_COLOR(x) (x & 0x00FFFFFF) //new for 12 bits;= 4095, sqr = 63.999,half = 
#define U32B_MARKS(x) (x & 0xFF000000) //new for 8 bits MARKS (0-15); F value is 15, and 16 resolution;
#define U32B_MAX_COLOR (0x00FFFFFF) // - 1)

//add Sept. 9, 014 jing
#define U32B_CUT_COLOR(x) (x = (x & 0xFF000000))
#define U32B_CUT_MARKS(x) (x = (x & 0x00FFFFFF))
#define U32B_SET_COLOR(x,v) (x = ((x & 0xFF000000) | (v&0x00FFFFFF)))

//the entire 8bits for mark, which can clearn all marks;
#define U32B_MKS 0xFF000000u	//=U32B_MK15
#define U32B_MKS_F(x) (x &= 0x00FFFFFF) //
#define U32B_MKS_T(x) (x |= 0xFF000000) //
#define IS_U32B_MKS(x)  (0 != (x & U32B_MKS)) //
#define IS_NON_U32BMKS(x) (0 == (x & U32B_MKS)) //

//unknow mark
#define IS_U32B_MK_Mk(x,m) (m == (x & 0xFF000000))
#define U32B_MK_MK_T(x,m)  ((IS_NON_U32BMKS(x))?(x |= m) : x) //(x |= m)
#define U32B_MK_MK_F(x,m)  ((IS_U32B_MK_Mk(x,m))?(x &= 0x00FFFFFF):x)
#define U32B_MK_MK_XT(x,m,b) (((x & 0xFF000000) == 0)?(x |= m):b++)
#define U32B_MK_MK_XF(x,m,b) ((IS_U32B_MK_Mk(x,m))?(x &= 0x00FFFFFF):b++)

//mark 1;0x10000000;
#define U32B_MK1 0x10000000u
#define IS_U32B_MK1(x) (U32B_MK1 == (x & 0xFF000000))
#define U32B_MK1_T(x) ((IS_NON_U32BMKS(x))?(x |= U32B_MK1):x)  //(x |= U32B_MK1)
#define U32B_MK1_F(x) ((IS_U32B_MK1(x))?(x &= 0x00FFFFFF):x)
#define U32B_MK1_REVERSE(x) (x ^= U32B_MK1)

//mark2;0x40000000
#define U32B_MK2 0x20000000u
#define IS_U32B_MK2(x) (U32B_MK2 == (x & 0xFF000000))
#define U32B_MK2_T(x)  ((IS_NON_MKS(x))?(x |= U32B_MK2):x);
#define U32B_MK2_F(x)  ((IS_U32B_MK2(x))?(x &= 0x00FFFFFF):x);
#define U32B_MK2_REVERSE(x) (x ^= U32B_MK2)

#define U32B_MK3 0x30000000u
#define IS_U32B_MK3(x) (U32B_MK3 == (x & 0xFF000000))
#define U32B_MK3_T(x)  ((IS_NON_MKS(x))?(x |= U32B_MK3):x)
#define U32B_MK3_F(x)  ((IS_U32B_MK3(x))?(x &= U32B_MK3):x)
#define U32B_MK3_REVERSE(x) (x ^= U32B_MK3)

#define U32B_MK4 0x40000000u	 //U32B_MK4 0x4000u is designed for fill empty area,
#define IS_U32B_MK4(x) (U32B_MK4 == (x & 0xFF000000))
#define U32B_MK4_T(x)  ((IS_NON_MKS(x))?(x |= U32B_MK4):x)
#define U32B_MK4_F(x)  (IS_U32B_MK4(x)?(x &= 0x00FFFFFF):x)
#define U32B_MK4_REVERSE(x) (x ^= U32B_MK4)

//since SA_MKS is 0xF00 (0-15), in 3D and 2D display, shows as Max range;
#define U32B_MK24 0xFF000000						  //24-32 BITS USED FOR markers (>24)
#define IS_U32B_MK24(x) (U32B_MK24 == (x & 0xFF000000))
#define U32B_MK24_T(x)  ((IS_NON_MKS(x))?(x |= U32B_MK24):x)
#define U32B_MK24_F(x)  (IS_U32B_MK24(x)?(x &= 0x00FFFFFF):x)
#define U32B_MK24_REVERSE(x) (x ^= U32B_MK24)

#define IS_U32B_NON_MK1(x) (IS_U32B_MK2(x) || IS_U32B_MK3(x)||IS_U32B_MK4(x))
#define IS_U32B_NON_MK2(x) (IS_U32B_MK1(x) || IS_U32B_MK3(x)||IS_U32B_MK4(x))//
#define IS_U32B_NON_MK3(x) (IS_U32B_MK1(x) || IS_U32B_MK2(x)||IS_U32B_MK4(x))//
#define IS_U32B_NON_MK4(x) (IS_U32B_MK1(x) || IS_U32B_MK2(x)||IS_U32B_MK3(x))//

//****************** end define unsinged int 32bit ************************\\


//define data type, 

//scan type;
#define SCAN_DT_NON 1
#define SCAN_DT_2D  2
#define SCAN_DT_3D  3

//scan view;
#define SCAN_VT_AXIAL    1
#define SCAN_VT_CORONAL  2
#define SCAN_VT_SAGITTAL 3

//define edit mode (EM);
#define EM_NORMAL 0
#define EM_SELECT_AREA 1//
#define EM_PICK_PIXEL 2
#define EM_PICK_PIXEL_MK2 3
#define EM_FILL_PIXEL 4		 //this will look the default pixel value;
#define EM_FILL_PIXEL_MK2 5  //this will look the default pixel value;
#define EM_ERASE 6
#define EM_CLEAR 7
#define EM_PAINT 8

#define EM_SELECT_MATCH_MK1  10
#define EM_SELECT_MARK_MK1   11
#define EM_SELECT_BORDER_MK2 12
#define EM_SELECT_MARK_MK2	 13

#define EM_SELECT_FILL_LOW	 14 //added for filling 0 or lower voxel;
#define EM_PICK_FILL_LOW	 15 //added for filling 0 or lower voxel;
#define EM_FILL_LOW	 16			//added for filling 0 or lower voxel;

#define EM_PICK_3DPT 21    //Pick 3D points in 3D view;
#define EM_SEGMENT   31    //Dilation 3D points in 3D view;

//Image segmentation;
#define DBL_RF_XJ(x) if(x <= (2.2204460492503131e-016)) x = 0

#define MAX_FIDUCIALPTS 6
//obsolete;
#define D3ITEM_PTS 1
#define D3ITEM_SFS 2

//erase backup step;
#define SGMT_ADV_BACKUP_STEP 300


//FOLLOW FOR SEGMENTATION;
#define	SGMT_NORMAL	1
#define	SGMT_SHOW_POINT_RANGE	2
#define	SGMT_SHOW_SPIN_SLICE	3

#define	SGMT_PONT_FIND_MK1	10
#define	SGMT_PONT_FIND_MK2	11
#define	SGMT_PONT_FIND_MK3	12
#define	SGMT_PONT_MATCH_MK1	13
#define	SGMT_PONT_MATCH_MK2	14
#define	SGMT_PONT_MATCH_MK3	15

#define	SGMT_RECT_FIND_MK1	20
#define	SGMT_RECT_FIND_MK2	21
#define	SGMT_RECT_FIND_MK3	22
#define	SGMT_RECT_MATCH_MK1	23
#define	SGMT_RECT_MATCH_MK2	24
#define	SGMT_RECT_MATCH_MK3	25

#define	SGMT_ELPS_FIND_MK1	30
#define	SGMT_ELPS_FIND_MK2	31
#define	SGMT_ELPS_FIND_MK3	32
#define	SGMT_ELPS_MATCH_MK1	33
#define	SGMT_ELPS_MATCH_MK2	34
#define	SGMT_ELPS_MATCH_MK3	35

#define	SGMT_PLGN_FIND_MK1	40
#define	SGMT_PLGN_FIND_MK2	41
#define	SGMT_PLGN_FIND_MK3	42
#define	SGMT_PLGN_MATCH_MK1	43
#define	SGMT_PLGN_MATCH_MK2	44
#define	SGMT_PLGN_MATCH_MK3	45



//segmentation;		
#define	SGMT_STD_RECT_FIND_CORE_MK1	60  //FIND the core
#define	SGMT_STD_ELPS_FIND_CORE_MK1	61
#define	SGMT_STD_PLGN_FIND_CORE_MK1	62
#define	SGMT_STD_RECT_SLCT_MATCH_MK1_2D	63 //mark only the matched points in the selected area
#define	SGMT_STD_ELPS_SLCT_MATCH_MK1_2D	64
#define	SGMT_STD_PLGN_SLCT_MATCH_MK1_2D	65

#define	SGMT_STD_RECT_FIND_BORDER_MK2	70
#define	SGMT_STD_ELPS_FIND_BORDER_MK2	71
#define	SGMT_STD_PLGN_FIND_BORDER_MK2	72
#define	SGMT_STD_RECT_MATCH_BORDER_MK2	73											
#define	SGMT_STD_ELPS_MATCH_BORDER_MK2	74											
#define	SGMT_STD_PLGN_MATCH_BORDER_MK2	75											
//#define	SGMT_FIND_BORDR_MK2	76	

#define	SGMT_STD_RECT_FIND_BORDER_MK3	80
#define	SGMT_STD_ELPS_FIND_BORDER_MK3	81
#define	SGMT_STD_PLGN_FIND_BORDER_MK3	82
#define	SGMT_STD_RECT_MATCH_BORDER_MK3	83											
#define	SGMT_STD_ELPS_MATCH_BORDER_MK3	84											
#define	SGMT_STD_PLGN_MATCH_BORDER_MK3	85											
//#define	SGMT_FIND_BORDR_MK2	76	

//for filling the low value voxels, we use the
//the MKF, 0xF00000;
#define	SGMT_FLV_PONT_LOW_VOXEL_MK4	90	//added	for	filling	0	or	lower	voxel;				
#define	SGMT_FLV_RECT_LOW_VOXEL_MK4	91	//added	for	filling	0	or	lower	voxel;				
#define	SGMT_FLV_ELPS_LOW_VOXEL_MK4	92	//added	for	filling	0	or	lower	voxel;				
#define	SGMT_FLV_PLGN_LOW_VOXEL_MK4	93	//added	for	filling	0	or	lower	voxel;				
//#define	SGMT_FLV_USER_DFNP_LOW_VOXEL_MKF	97	//added	for	filling	0	or	lower	voxel	by	user	defined	parameters;

#define	SGMT_ERODE	100	//										
#define	SGMT_ERODE_HOLE	101	//
#define	SGMT_ERODE_SHELL	102	//
#define	SGMT_DILATE	103	//

#define	SGMT_SELECT_RECT	120	
#define	SGMT_SELECT_ELPS	121	
#define	SGMT_SELECT_PLGN	122	

#define	SGMT_PEN_DRAW	140	
#define	SGMT_PEN_MAK1	141	
#define	SGMT_PEN_MAK2	142	
#define	SGMT_PEN_MAK3	143	

#define	SGMT_ERASHER_VXL	160	
#define	SGMT_ERASHER_MK1	161	
#define	SGMT_ERASHER_MK2	162	
#define	SGMT_ERASHER_MK3	163

#define	SGMT_GRDNNB_RECT	170		 //gradient neighber -watershed holes;
#define	SGMT_GRDNNB_ELPS	171	
#define	SGMT_GRDNNB_PLGN	172	
 


//3D co-registration;
#define VOLUM_IMG_CNT_NON  -1  //not define;
#define VOLUM_IMG_CNT_DIM  0  //volumetric imaging center is the dimensional center = (W/2),H/2,D/2;
#define VOLUM_IMG_CNT_FID  1  //volumetric imaging center is the fiduciary center   = (left point + right point)/2.0;
#define VOLUM_IMG_CNT_RAW  2  //volumetric imaging center is IMPORTED;
#define VOLUM_IMG_CNT_USE  3  //volumetric imaging center is defined by users   

//3D display;
#define EM_DISPLAY_POINT_RANGE 40
#define EM_3D_ROTATION 41

//3D Render types: volume rendering and surface rendering;
#define SHOW3D_RNDTYPE_VLM 0 //Volume rendering;
#define SHOW3D_RNDTYPE_SFC 1 //Surface rendering;

//volume rendering modules: the fastmome and minisafe is same in 
//surface rendering;
#define VLM_RND_MODUL_NMLFAST 0
#define VLM_RND_MODUL_NMLSAFE 1
#define VLM_RND_MODUL_VTXSMOG 2
#define VLM_RND_MODUL_RAWCOLOR 3

//3D rendering (both volume rendering and surface rendering;
//merge components;
#define RND3D_VXL_MERGE_NON 0
#define RND3D_VXL_MERGE_SAM 1
#define RND3D_VXL_MERGE_DPL 2

//2005 there should have selections in the future;
#define RND3D_SELETION_NON 0
#define RND3D_SELETION_HID 1
#define RND3D_SELETION_SHW 2

//3D Render components for showing;
#define VS3D_NORMAL  1 //obsolete, should be deleted;

#define RND3D_VIEWANALYZE 0 //all points;

//3D rendering special for segmentation;;//Special display mode;
#define RND3D_VXL_ALL 100     //all points;
#define RND3D_VXL_MKS_ALL 101 // Mark1, mark2, mark3 and fill		//high light marks should be the default for segmentation;
#define RND3D_VXL_MK_1_3  102 //  //obsolete Show all points with marked points with different color (mark lights on);

#define RND3D_VXL_MK1 103
#define RND3D_VXL_MK2 104
#define RND3D_VXL_MK3 105 
#define RND3D_VXL_MK4_FILL 106 //show Markx, filled with something;

#define RND3D_VXL_MK1_NON 107
#define RND3D_VXL_MK2_NON 108
#define RND3D_VXL_MK3_NON 109      //;
#define RND3D_VXL_MK4_FILL_NON 110 //show Markx, filled with something;
#define RND3D_VXL_MKS_NON 111     // Non-marked points;


//3D selection is a cube, so here cube is the selector;
//#define RND3D_VXL_CUBE_EDGE_GRAYSCALE  1000 //(obsolete)Raw color, with mark lights on 
//#define RND3D_VXL_CUBE_HIDE            1001 //(obsolete)hide the selected area;		       (obsolete, cube in is more accurate);
//#define RND3D_VXL_CUBE_SHOW            1002 //(obsolete)show the selected area, hide other;  (obsolete, cube out is more accurate);
//#define RND3D_VXL_CUBE_EDGE_NMLLITMKS  1001 //(obsolete)normal show with mark lights on (obsolete, cube hide automatically show it);
																				 
#define RND3D_VXL_CUBE_ALL            0 //surface view, no selection;
#define RND3D_VXL_CUBE_IN             1 //crop, Select point inside the cube;
#define RND3D_VXL_CUBE_OUT            2 //cut, Select point outside the cube;


#define TISSUE_TYPE_UNKNOWN -1
#define TISSUE_TYPE_RAW	   0
#define TISSUE_TYPE_SKIN   1
#define TISSUE_TYPE_BONE   2
#define TISSUE_TYPE_VESSEL 3
#define TISSUE_TYPE_MUSCLE 4
#define TISSUE_TYPE_BRAIN  5
#define TISSUE_TYPE_TUMOR  6
#define TISSUE_TYPE_HEART  7
#define TISSUE_TYPE_LUNG   8
#define TISSUE_TYPE_LIVER  9
#define TISSUE_TYPE_BLOOD  10
#define TISSUE_TYPE_UserDef1  11
#define TISSUE_TYPE_UserDef2  12

 
//following is for 2D show;
#define ATMDTARND_PLANE_CORONAL 10
#define ATMDTARND_PLANE_SAGITTAL 11
#define ATMDTARND_PLANE_AXIAL 12

 
#define MI_NOTE_ARRY  200
#define MI_NOTE_RECT  201
#define MI_NOTE_ELPS  202
#define MI_NOTE_PLGN  203



//define display focus scale;
#define ANA2DSHOW_FOCUSCALE_256 0
#define ANA2DSHOW_FOCUSCALE_512 1
#define ANA2DSHOW_FOCUSCALE_768 2
#define ANA2DSHOW_FOCUSCALE_1024 3
#define ANA2DSHOW_FOCUSCALE_RAW 4
#define ANA2DSHOW_IMPORT_NONMARKS 6

#define ANA3DSHOW_PADSLICES 2 //2 begin, 2 end, each direction 4 (obsolete in D3D rendering);

#define MI3DSHOW_CONSTRAST_MIN        0.01
#define MI3DSHOW_CONSTRAST_MAX        100.0
#define MI3DSHOW_CONSTRAST_DEFAULT    1.0
#define MI3DSHOW_CONSTRAST_SCRL_MIN 1 //-100 //1-10000/100 -> 0.01-100.0 (float is not supported by scroll range;
#define MI3DSHOW_CONSTRAST_SCRL_MAX  400 //1-10000/100 -> 0.01-100.0 (float is not supported by scroll range;
#define MI3DSHOW_CONSTRAST_SCRL_DIVID 80.0 //100.0 //1-10000/100 -> 0.01-100.0 (float is not supported by scroll range;
										 
#define MI3DSHOW_BRIGHT_MIN -2047//255 //4094   //0X0FFF = 4095;
#define MI3DSHOW_BRIGHT_MAX  2047//255		      //color code max is 15 or 255?
#define MI3DSHOW_BRIGHT_DEFAULT 0		//color code max is 255
#define MI3DSHOW_BRIGHT_LIMIT(x) {if(x < MI3DSHOW_BRIGHT_MIN) x= MI3DSHOW_BRIGHT_MIN;if(x > MI3DSHOW_BRIGHT_MAX) x=	MI3DSHOW_BRIGHT_MAX;}
//color code max is 15 (255?)


//for 2D viewer ;
#define MV_VIEWMODE_NORMAL 10
#define MV_VIEWMODE_VIEWPT 11
#define MV_VIEWMODE_VIEWRANGE 12
#define MV_VIEWMODE_BRIGHTNESS 13
#define MV_VIEWMODE_CONTRAST 14
#define MV_VIEWMODE_CONTRAST_BRIGHTNESS 18 //

#define MV_VIEWMODE_MOVING 16
#define MV_VIEWMODE_ANIMATION 17


#define MV_EDITMODE_REPORT 20  //2004-02-01 added
#define MV_EDITMODE_ZOOM 30
#define MV_EDITMODE_CUT_SLICE 41
#define MV_EDITMODE_CLEAN_SLICE 42
#define MV_EDITMODE_RELOCATE_SLICE 43
#define MV_EDITMODE_EXCHANGE_SLICE 44
#define MV_EDITMODE_ADD_EMPTY_SLICE 45

//analysis;
#define MV_ANALYZE_DISTANCE  100
#define MV_ANALYZE_ANGLE_2PT 101
#define MV_ANALYZE_ANGLE_3PT 102
#define MV_ANALYZE_AREA_RECT 103
#define MV_ANALYZE_AREA_ELPS 104
#define MV_ANALYZE_AREA_POLG 105

//for mode;
#define ATMDTARND_VIEWMODE_NORMAL 20
#define ATMDTARND_VIEWMODE_VIEWPT 21
#define ATMDTARND_VIEWMODE_VIEWRANGE 22
#define ATMDTARND_VIEWMODE_BRIGHTNESS 23
#define ATMDTARND_VIEWMODE_CONTRAST 24
#define ATMDTARND_VIEWMODE_MOVING 25
#define ATMDTARND_VIEWMODE_POPUPZOOMWND 26


//measure the pixel value;
#define MI_SGMNT_PSPM_2D_VSB  60
#define MI_SGMNT_PSPM_2D_MK1  61
#define MI_SGMNT_PSPM_2D_MK2  62
#define MI_SGMNT_PSPM_2D_MK3  63
#define MI_SGMNT_PSPM_2D_MKS  64

//measure the pixel value;
#define MI_SGMNT_PSPM_3D_VSB  80
#define MI_SGMNT_PSPM_3D_MK1  81
#define MI_SGMNT_PSPM_3D_MK2  82
#define MI_SGMNT_PSPM_3D_MK3  83
#define MI_SGMNT_PSPM_3D_MKS  84

//MSI 3D VIEWER
#define MSISHOW3D_BUSY   001

#define MSISHOW3D_NORMAL 300
#define MSISHOW3D_ROTATE 301
#define MSISHOW3D_ZOOM   302
#define MSISHOW3D_MOVE   303

#define MSISHOW3D_SENSOR_PICK  403
#define MSISHOW3D_SENSOR_MOVE  404
#define MSISHOW3D_SENSOR_ROTAT 405
#define MSISHOW3D_SENSOR_FIDUCIAL_SIZE 406
#define MSISHOW3D_SENSOR_SIZE 407
#define MSISHOW3D_SENSOR_ORNT_LENTH 408
#define MSISHOW3D_SENSOR__ORNT_SIZE 409

#define MSISHOW3D_SOURCE_VIEWPTCHANGE    610
#define MSISHOW3D_SOURCE_VIEWRANGECHANGE 611
#define MSISHOW3D_SOURCE_SELECTMOVE      612
#define MSISHOW3D_SOURCE_SELECTZOOM      613
#define MSISHOW3D_SOURCE_LOCI_SIZE      614
#define MSISHOW3D_SOURCE_CONNECT_SIZE      616
#define MSISHOW3D_SOURCE_CONNECT_PICK      617
#define MSISHOW3D_SOURCE_FIDUCIAL_SIZE   619

#define MSISHOW3D_STRUCT_POINT_RANGE 710
#define MSISHOW3D_STRUCT_GRAY_SCALE  711
#define MSISHOW3D_STRUCT_RENDER_STEP 712
#define MSISHOW3D_STRUCT_RENDER_SIZE 716
#define MSISHOW3D_STRUCT_SELECTMOVE  717
#define MSISHOW3D_STRUCT_SELECTZOOM  718
#define MSISHOW3D_STRUCT_FIDUCIAL_SIZE 719

#define MSISHOW3D_STRUCT_3DPICK_SGMENT 800
#define MSISHOW3D_STRUCT_3DPICK_LINK2D 801

#define MSISHOW3D_SPCTM_ZOOM_VALUE  901
#define MSISHOW3D_SPCTM_MOVE_CNTMAP 902

#define MSISHOW3D_COH_FIBER_SIZE    1002
#define MSISHOW3D_COH_FIBER_PICK    1003
 

#define MSISHOW3D_DIPOLE_SEED_SIZE 1018		 //obsolete?

//MSI 3D viewer;
//for MEG data analysis
 
#define MEGWKTRIAL_CURRENT 	    0			// currently active trial
#define MEGWKTRIAL_ALLTRLS		1			// ALL TRIALs
#define MEGWKTRIAL_PICKTRIG		2			// trials with a selected trigger

#define MEDATA_SELECT_MAX		3			// the maximum number of data selection;

#define MEDATA_SELECT_NON		-1			// no selection
#define MEDATA_SELECT_ACT		0			// selection for active state 
#define MEDATA_SELECT_CTL		1			// selection for control state 
#define MEDATA_SELECT_MAC		2			// results of active-control state 

#define CXCMTX_TYPE_NONE         -1  //NOT initialized yet or no Cxc
#define CXCMTX_TYPE_SUBADDCOV     0  //channel-cross-channel is add and sub, (c >= cc)->add; (c < cc)->sub;
#define CXCMTX_TYPE_ADDSUB_0D     1  //channel-cross-channel is add and sub, (c >= cc)->add; (c < cc)->sub;
#define CXCMTX_TYPE_ADDSUB_2D     2  //channel-cross-channel is add and sub, (c >= cc)->add; (c < cc)->sub;
#define CXCMTX_TYPE_SUBALL_0D     3  //channel-cross-channel is substraction, 
#define CXCMTX_TYPE_SUBALL_2D     4  //channel-cross-channel is substraction, 
#define CXCMTX_TYPE_ADDALL        5  //channel-cross-channel is addition, 
#define CXCMTX_TYPE_TIMALL        6  //channel-cross-channel is addition, 
#define CXCMTX_TYPE_ADDTIM        7  //channel-cross-channel is add and sub, (c >= cc)->add; (c < cc)->time;
#define CXCMTX_TYPE_COVARN        8  //channel-cross-channel is covariance,  
#define CXCMTX_TYPE_CORELT        9  //channel-cross-channel is correlation,  
#define CXCMTX_TYPE_CROSS_CORELT 10
#define CXCMTX_TYPE_PHASE_SLOP_INDEX 11
#define CXCMTX_TYPE_PHASE_LOCK_VALUE 12
#define CXCMTX_TYPE_PHASE_LAG_INDEX  13
#define CXCMTX_TYPE_WEIGHT_PHASE_LAG_INDEX 14
#define CXCMTX_TYPE_DIRECT_PHASE_INDEX  15
#define CXCMTX_TYPE_RHO_INDEX           16




#define CXC_OPERATOR_NON       -1//no cross-channel operation;
#define CXC_OPERATOR_SUB       0 //cross-channel operation is substracting;
#define CXC_OPERATOR_ADD       1 //cross-channel operation is adding;
#define CXC_OPERATOR_TIM       2 //cross-channel operation is timing;
#define CXC_OPERATOR_COV       3 //cross-channel operation is covariance;
#define CXC_OPERATOR_CRL       4 //cross-channel operation is correlation;
//#define CXC_OPERATOR_DVD       3 //cross-channel operation is dividing;

#define SRC_SNS_GRD_NON      -1  //default best selection;
#define SRC_SNS_GRD_BST      0  //default best selection;
#define SRC_SNS_SUB_ADD_COV  1  //default best selection;
#define SRC_SNS_SUB_ADD_0D   2  //Add-Sub All channels with diagonal is zeor (sub);
#define SRC_SNS_SUB_ADD_2D   3  //Add-Sub All channels with diagnoal is 2*v  (add);
#define SRC_SNS_ALL_SUB_0D   4  //Substract All channel-cross; diagonal is 0 
#define SRC_SNS_ALL_SUB_2D   5  //Substract All channel-cross; diagonal is 0is 2*v  (add) 
#define SRC_SNS_UPTRI_SUB    6  //Substract-grid; using (sensor*sensor-sensor)/2 triangle;
#define SRC_SNS_UPTRI_ADD    7  //Add-grid;		 using (sensor*sensor-sensor)/2 triangle;
#define SRC_SNS_UPTRI_COV    8  //Time or covariance-grid; using (sensor*sensor-sensor)/2 triangle;
#define SRC_SNS_UPTRI_ALL    9  //ALL up triangle Sub,Add, Cov; using (sensor*sensor-sensor)/2 triangle;


//channel type for time-frequency analysis, cross channel analysis
#define TF_CHNL_TYPE_ALL_TYP     0		//ALL TYPE
#define TF_CHNL_TYPE_MEG_SNS     1
#define TF_CHNL_TYPE_EEG_SNS     2
#define TF_CHNL_TYPE_MEG_EEG     3

//cross channel analysis (covariance, coherence, correlation)
#define CxC_CHNL_TYPE_ALL_TYP     0		//ALL TYPE
#define CxC_CHNL_TYPE_MEG_SNS     1
#define CxC_CHNL_TYPE_EEG_SNS     2
#define CxC_CHNL_TYPE_MEG_EEG     3

#define CONTOURMAP_CHNL_TYPE_MEG_SNS     0
#define CONTOURMAP_CHNL_TYPE_EEG_SNS     1


class  CDefinesMacromedix //AFX_EXT_CLASS
{
public:
	CDefinesMacromedix(void);
	~CDefinesMacromedix(void);
};
 
//#define CXCMTX_TYPE_BASIC      0  // selected or sorted from forward computed amplitude

/*define fiducial points
#define ANA_FIDUCIAL_PT_LEFT_EAR 1
#define ANA_FIDUCIAL_PT_RIGHT_EAR 2
#define ANA_FIDUCIAL_PT_NASION 3
#define ANA_FIDUCIAL_PT_INION 4
#define ANA_FIDUCIAL_PT_TOP 5
#define ANA_FIDUCIAL_PT_BOTTOM 6
*/

//
//#define CXCMTX_TYPE_NONE -1
//#define CXCMTX_TYPE_COVARN     0  //covariance, match with the source localzation type;
//#define CXCMTX_TYPE_CORELT     1  //Compute type: correlation;
//#define CXCMTX_TYPE_SUBALL     2  //Compute type: grid minus;
//#define CXCMTX_TYPE_ADDALL     3  //Compute type: grid plus;
//#define CXCMTX_TYPE_ADDTIM     4  //Compute type: grid time;
//
//#define CXCMTX_TYPE_NONE                     -1 //no cross-channel operation;
//#define CXCMTX_TYPE_ADDSUB                   0 //data of two sensors are added/substract, together;
//#define CXCMTX_TYPE_ADDTIM                   1 //data of two sensors are time/abs(time);
//#define CXCMTX_TYPE_COVARN                     2 //data of two sensors are added/substract, together;
//#define CXCMTX_TYPE_CORELT                     3 //data of two sensors are time/abs(time);
//
//#define CXC_OPERATOR_NON                     -1 //no cross-channel operation;
//#define CXC_OPERATOR_ADD                   0 //data of two sensors are added/substract, together;
//#define CXC_OPERATOR_SUB                   1 //data of two sensors are time/abs(time);
