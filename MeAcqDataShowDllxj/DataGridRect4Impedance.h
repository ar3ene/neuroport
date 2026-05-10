#pragma once


struct SnsrLocIndImp
{
	double x, y;
	int nChnlID;  //channel index;
	int nCxcID;  //	or CxC ID
	SnsrLocIndImp(double x, double y, int i) { this->x = x; this->y = y; this->nChnlID = i; }
	SnsrLocIndImp() { this->x = 0; this->y = 0; this->nChnlID = -1; this->nCxcID = -1; }
};
struct SRangeImp
{
	double xb, xe, yb, ye;//x begin, x end; y begin,y end;
	SRangeImp() { xb = xe = yb = ye = 0; }
};

struct SPointImp
{
	double x, y;

	SPointImp(double x, double y) { this->x = x; this->y = y; }
	SPointImp() { this->x = 0; this->y = 0; }
};

class CDataGridRect4Impedance
{
public:
	CDataGridRect4Impedance();
	~CDataGridRect4Impedance();
public:
public:
	//1. flatten sensor location;
	BOOL m_bSnsLocNml2Siz;
	int m_nCntSnsr2DNumb;
	SnsrLocIndImp* m_pSnsrLocIndx2D;
	SRangeImp m_rngSnsrLoc2D;	    //xb,xe,yb,ye

	double m_dRawSnsLoc2CntMapZoom;
	//2. sensor location matrix;
	int m_nPadCnt4Sns;
	double m_dStepX;
	double m_dStepY;
	int m_nW;
	int m_nH;            //size for grid == m_nCntSnsrLocMtxSiz
	SPointImp** m_ppCntSnsrLocMtx;//square m_nW == m_nH = m_nCntSnsrLocMtxSiz;

	//3. sensor weight matrix;
	//NmlSnsrWt4CntmpPxl** m_ppSnsrWt4GridMtx;//square m_nW == m_nH = m_nCntSnsrLocMtxSiz;

	//4. Grid data;
	double** m_ppdDataGrd;     //[m_nW][m_nH];
	int m_nXb, m_nXe; //index: 0 -> m_nW-1
	int m_nYb, m_nYe; //index: 0 -> m_nH-1;
	//VRange m_rngDataVraw;       //data range of the data grid; 
	//VRange m_rngDataVgrd;	   //data range of the raw data; this allow us to correct it;
	double m_dGrdAbsMax;
	double m_dGrdAbsMin;
	double* m_pdX;         //size = m_nW; coordinates with sensor;
	double* m_pdY;         //size = m_nH; coordinates with sensor;


	//contour mode;
	//int m_nLvlNum;
	//double* m_pLvlValue;

	//6. smooth;
	int m_nFindSnsrRadius;

	//7. CxC data central channel ID
	int m_nCentralChnl;

	//friend class CContourLineMapxj;
public:
	double** initDataGridRect(int nW, int nH);
	int cleanDataGridRect(void);

	SnsrLocIndImp* checkInitSnsrLoc2D(int nChl);
	int cleanSnsrLoc2D(void);
	int findCloesestSensor(int x, int y);
	int resetSnsrLoc2D(void);


};

