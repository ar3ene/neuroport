
#pragma once

#define CUTEDGE_COLOR_GRAY  0
#define CUTEDGE_COLOR_RED	1
#define CUTEDGE_COLOR_GREEN 2
#define CUTEDGE_COLOR_BLUE  3



class AFX_EXT_CLASS C3DSelectxj  
{
public:
	C3DSelectxj();
	virtual ~C3DSelectxj();

public:
	unsigned int m_uMax;
	unsigned int m_uMin;
	UINT m_uCutEdgeColorMode;
	COLORREF m_colorFrame;
	COLORREF m_colorSelect;
	COLORREF m_colorNonSelect;
	COLORREF m_colorCutEdge;
	__int64 m_nX,m_nY, m_nZ;	 //center point;
	__int64 m_nW,m_nH,m_nD;		 //size of the cube;
	double m_dSpaceX;
	double m_dSpaceY;
	double m_dSpaceZ;
	BOOL m_bShowSelect;

private:
	int serialize20050516(CArchive& ar);
public:
	int serialize(CArchive& ar);
	C3DSelectxj& operator =(const C3DSelectxj &adxj);

	int setDrawCutEdgeColor();
	bool isSameSelection(C3DSelectxj* p3DSelectxj);
	int getSelectRange(__int64& nXb, __int64& nXe, __int64& nYb, __int64& nYe, __int64& nZb, __int64& nZe);
	int getSelect8Pts4Draw(double& dXb, double& dXe, double& dYb, double& dYe, double& dZb, double& dZe);
	int getSelectResolution(double dResX, double dResY, double dResZ);
public:
	int synLocation(C3DSelectxj* pSelectx);
	int zoomSize(int nS);
	int setLocation(double location[3], double dSize);
};
