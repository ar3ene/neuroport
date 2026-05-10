#pragma once
#include <assert.h>
#include <math.h>
#include <vector>
#include <set>
#include <map>
#include <string>
#include "DefinesMacromedix.h"
#include "DefineCoordinate.h"

//the maximum breadth, above and behind the ears;
//#define HHEAD_WIDE      148 //mm 13.9-14.3-15.2-16.1-16.5
//#define HHEAD_WIDE_MALE 152 //mm 13.9-14.3-15.2-16.1-16.5
//#define HHEAD_WIDE_FEML 144 //mm 13.3-13.7-14.4-15.0-15.8

//left-right tragion
#define HHEAD_WIDE      139 //mm 
#define HHEAD_WIDE_MALE 145 //mm 13.9-13.5-14.5-15.5-15.9
#define HHEAD_WIDE_FEML 133 //mm 12.5-12.8-13.3-14.3-15.0
#define HHEAD_WIDE_MIN  125 //mm 
#define HHEAD_WIDE_MAX  159 //mm 

//Glabella to back of head
#define HHEAD_LONG      192 //mm 
#define HHEAD_LONG_MALE 197 //mm 13.9-13.5-14.5-15.5-15.9
#define HHEAD_LONG_FEML 187 //mm 12.5-12.8-13.3-14.3-15.0
#define HHEAD_WONG_MIN  172 //mm 
#define HHEAD_WONG_MAX  213 //mm 

//for boundary element method and finite element methods
struct VT3X
{	    //Medical 3D point for triangle-polygonizing;
	double m[3];
	double  dV;	 //scalar value;
	__int64 idx;
	VT3X()
	{
		for (int i = 0; i < 3; i++) {
			m[i] = 0;
 		}
		dV = 0;
		idx = -1;
	}
	inline  VT3X(const double& xx, const double& yy, const double& zz) { m[0] = xx; m[1] = yy; m[2] = zz; }
	inline  VT3X(const double& a) { std::fill(&m[0], &m[3], a); }

	VT3X& operator=(const VT3X& v)
	{
		//std::copy(&v.m[0], &v.m[3], &m[0]);
		m[0] = v.m[0];
		m[1] = v.m[1];
		m[2] = v.m[2];

		return *this;
	}

	VT3X(const VT3X& v)
	{
		m[0] = v.x();
		m[1] = v.y();
		m[2] = v.z();
	}

	inline       double& x() { return m[0]; }
	inline const double& x() const { return m[0]; }

	inline       double& y() { return m[1]; }
	inline const double& y() const { return m[1]; }

	inline       double& z() { return m[2]; }
	inline const double& z() const { return m[2]; }

	inline double operator*(const VT3X& v) const { return m[0] * v.x() + m[1] * v.y() + m[2] * v.z(); }
	inline double operator<(const VT3X& v) const { return ((m[0] != v.x()) ? (m[0] < v.x()) : ((m[1] != v.y()) ? (m[1] < v.y()) : (m[2] < v.z()))); }

	inline double norm()  const { return sqrt(norm2()); }
	inline double norm2() const { return m[0] * m[0] + m[1] * m[1] + m[2] * m[2]; }

	inline bool operator==(const VT3X& v) const { return (m[0] == v.x() && m[1] == v.y() && m[2] == v.z()); }
	inline bool operator!=(const VT3X& v) const { return (m[0] != v.x() || m[1] != v.y() || m[2] != v.z()); }

	inline void operator+=(const VT3X& v) { m[0] += v.x(); m[1] += v.y(); m[2] += v.z(); }
	inline void operator-=(const VT3X& v) { m[0] -= v.x(); m[1] -= v.y(); m[2] -= v.z(); }
	inline void operator*=(const double& d) { m[0] *= d; m[1] *= d; m[2] *= d; }
	inline void operator/=(const double& d) { operator*=(1.0 / d); }

	inline void multadd(const double& d, const VT3X& v) { m[0] += d*v.x(); m[1] += d*v.y(); m[2] += d*v.z(); }

	inline VT3X operator+(const VT3X& v)  const { return VT3X(m[0] + v.x(), m[1] + v.y(), m[2] + v.z()); }
	inline VT3X operator-(const VT3X& v)  const { return VT3X(m[0] - v.x(), m[1] - v.y(), m[2] - v.z()); }
	inline VT3X operator^(const VT3X& v)  const { return VT3X(m[1] * v.z() - m[2] * v.y(), m[2] * v.x() - m[0] * v.z(), m[0] * v.y() - m[1] * v.x()); }
	inline VT3X operator*(const double& d) const { return VT3X(d*m[0], d*m[1], d*m[2]); }
	inline VT3X operator/(const double& d) const { return VT3X(m[0] / d, m[1] / d, m[2] / d); }

	inline double operator() (const int i) const
	{
		assert(i >= 0 && i<3);
		return m[i];
	}

	inline double& operator()(const int i)
	{
		assert(i >= 0 && i<3);
		return m[i];
	}

	inline VT3X operator-() { return VT3X(-m[0], -m[1], -m[2]); }

	inline double det(const VT3X& y2, const VT3X& y3) const
	{
		return (*this)*(y2^y3); // y1.det(y2, y3):= y1/(y2^y3)
	}

	inline double solangl(const VT3X& v1, const VT3X& v2, const VT3X& v3) const
	{
		// De Munck : Good sign directly
		const VT3X Y1 = v1 - *this;
		const VT3X Y2 = v2 - *this;
		const VT3X Y3 = v3 - *this;
		const double y1 = Y1.norm();
		const double y2 = Y2.norm();
		const double y3 = Y3.norm();
		const double d = Y1*(Y2^Y3);
		return 2.*atan2(d, (y1*y2*y3 + y1*(Y2*Y3) + y2*(Y3*Y1) + y3*(Y1*Y2)));
	}

	inline void normalize()
	{
		*this /= (*this).norm();
	}



}; //VT3X

struct VTXpnv
{	    //Medical 3D point for triangle-polygonizing;
	double pos[3];
	double nml[3];
	double  dV;	 //scalar value;
	__int64 idx;
	VTXpnv()
	{
		for (int i = 0; i < 3; i++) {
			pos[i] = 0;
			nml[i] = 0;
		}
		dV = 0;
		idx = -1;
	}

}; //VTXpnv



//for BEM/FEM mesh
struct TRIANGLEX
{
	VT3X* Vtx[3]; //V1, V2, V3;
	VT3X nml;// [3]; //triangle normal;
	double area;
	__int64 idx;

	TRIANGLEX()
	{
		nml.m[0] = nml.m[1] = nml.m[2] = 0;
		area = 0;
		idx = -1;
	}
	TRIANGLEX(VT3X* pts[3], const unsigned index = -1)//: idx(index)
	{
		idx = index;
		for (unsigned i = 0; i<3; ++i)
			Vtx[i] = pts[i];
	}

	/// Create a new triangle from a 3 vertices.

	TRIANGLEX(VT3X& p1, VT3X& p2, VT3X& p3, const unsigned index = -1)// : idx(index)
	{
		idx = index;
		Vtx[0] = &p1;
		Vtx[1] = &p2;
		Vtx[2] = &p3;
	}

	/// Create a new triangle from a 3 vertex adresses.

	TRIANGLEX(VT3X* p1, VT3X* p2, VT3X* p3, const unsigned index = -1)// : idx(index)
	{
		idx = index;
		Vtx[0] = p1;
		Vtx[1] = p2;
		Vtx[2] = p3;
	}

	/// Operators
	// Having both [] and () doing different things is prone to errors. Also the %3 in indexing seems vety costly.

	VT3X*   operator[](const unsigned& vindex) { return Vtx[vindex % 3]; } // 0 <= 'index' <= '2'
	const VT3X*   operator[](const unsigned& vindex) const { return Vtx[vindex % 3]; }
	VT3X&   operator()(const unsigned& vindex) { return *Vtx[vindex % 3]; } // 0 <= 'index' <= '2'
	const VT3X&   operator()(const unsigned& vindex) const { return *Vtx[vindex % 3]; }

	bool      operator==(const TRIANGLEX& T)     const { return (T[0] == Vtx[0])&(T[1] == Vtx[1])&(T[2] == Vtx[2]); }

	//VT3X
	VT3X&        getVTXpnv(const unsigned& vindex) { return operator()(vindex); }

	//const VT3X&        VT3X(const unsigned& vindex) const { return operator()(vindex); }


	/// Iterators.

	//const_iterator begin() const { return const_iterator(Vtx); }
	//const_iterator end()   const { return const_iterator(Vtx + 3); }
	//iterator       begin() { return iterator(Vtx); }
	//iterator       end() { return iterator(Vtx + 3); }

	//  These (s[1-3]) are ugly.. Remove ?

	const VT3X&  s1()    const { return *Vtx[0]; }
	const VT3X&  s2()    const { return *Vtx[1]; }
	const VT3X&  s3()    const { return *Vtx[2]; }

	VT3X&  s1() { return *Vtx[0]; }
	VT3X&  s2() { return *Vtx[1]; }
	VT3X&  s3() { return *Vtx[2]; }

	//Normal&  normal() { return normal_; }
	const VT3X&  normal() const { return nml; }

	double& getArea() { return area; }
	const double&  getArea()   const { return area; }

	//unsigned& index() { return idx; }
	//const unsigned& index()  const { return ind; }

	// These two methods are ugly and used exactly once. There is probably a better way.
	const VT3X&  prev(const VT3X V) 	const
	{
		if (&V == Vtx[0]) {
			return *Vtx[2];
		} else if (&V == Vtx[1]) {
			return *Vtx[0];
		} else if (&V == Vtx[2]) {
			return *Vtx[1];
		} else {
			static VT3X v;
			return v;
		}
	}
	const VT3X& next(const VT3X& V) const
	{
		if (&V == Vtx[0]) {
			return *Vtx[1];
		} else if (&V == Vtx[1]) {
			return *Vtx[2];
		} else if (&V == Vtx[2]) {
			return *Vtx[0];
		} else {
			static VT3X v;
			return v;
		}
	}

	VT3X center() const
	{
		return (*Vtx[0] + *Vtx[1] + *Vtx[2]) / 3;
	}

	bool contains(const VT3X& p) const
	{
		for (unsigned i = 0; i<3; ++i)
			if (&VT3X(i) == &p)
				return true;
		return false;
	}

	/// flip two of the three VT3X address

	void flip() { std::swap(Vtx[0], Vtx[1]); }

};// TRIANGLEX;

typedef struct DOMAINX
{
	std::string name_;      ///< Name of the domain.
	double      dConduct;// sigma_;     ///< Conductivity of the domain.
	bool        outermost_; ///< Is it an outermost domain

	DOMAINX()
	{
		dConduct = 0;
		outermost_ = false;
	}
}DOMAINX;


typedef std::vector<TRIANGLEX*>              VectPTriangle;
typedef std::vector<VT3X*>                VectPVertex;
typedef VectPVertex::iterator               vertex_iterator;
typedef VectPVertex::const_iterator         const_vertex_iterator;
typedef VectPVertex::const_reverse_iterator const_vertex_reverse_iterator;

typedef struct MESHX
{
	std::string                           name_;         ///< Name of the mesh.
	std::map<const VTXpnv*, VectPTriangle> links_;        ///< links[&v] are the triangles that contain vertex v.
	VTXpnv*                             all_vertices_; ///< Pointer to all the vertices.
	VectPVertex                           vertices_;     ///< Vector of pointers to the mesh vertices.
	bool                                  outermost_;    ///< Is it an outermost mesh ? (i.e does it touch the Air domain)
	bool                                  allocate_;     ///< Are the vertices allocate within the mesh or shared ?
	std::set<VT3X>                      set_vertices_;
	/// handle multiple 0 conductivity domains
	bool     current_barrier_;
	bool     isolated_;


	MESHX()
	{
		all_vertices_ = NULL;
		current_barrier_ = 0;
		isolated_ = 0;
	}
}MESHX;

enum GEOMTRY_TYPE
{
	GMT_IDENTITY,
	GMT_INVERSE,
	GMT_INDICATOR
};
typedef struct GEOMETRYX
{
	int  nVersion;
	GEOMTRY_TYPE nGmType;
	VTXpnv* pVertices;
	std::vector<MESHX*> meshes;
	std::vector<DOMAINX>   domains_;
	bool      has_cond_;
	bool      is_nested_;
	size_t    size_;   // total number = nb of vertices + nb of triangles
	/// handle multiple 0 conductivity domains
	std::set<VTXpnv>     invalid_vertices_;  ///< \brief  does not equal to the vertices of invalid meshes because there are shared vertices
	size_t               nb_current_barrier_triangles_;  ///< \brief number of triangles with 0 normal current. Including triangles of invalid meshes.
	std::vector<std::string> geo_group_;  ///< \brief Mesh names that belong to different isolated groups.

	GEOMETRYX()
	{
		nVersion = 0;
		has_cond_ = 0;
		is_nested_ = false;
		size_ = 0;
	}
}GEOMETRYX;


//for smooth the 3D object;
struct TRISETSx
{
	int nTri;
	VTXpnv* pTri; // [nTri*3];
	TRISETSx()
	{
		nTri = 0;
		pTri = NULL;
	}
};

struct TRIANGPNX
{
	VT3X v0, v1, v2;
	VT3X n0, n1, n2;
};

struct ANA_VOLMX
{
	//dimension;
	__int64 m_nH;
	__int64 m_nW;
	__int64 m_nD;

	//space;
	double m_dSpaceX;
	double m_dSpaceY;
	double m_dSpaceZ;

	//view range, 3D for anatomically constrained sources;
	__int64 m_nViewMin3D;
	__int64 m_nViewMax3D;

	//data;
	unsigned short* m_pSA;

	//Image-center in mm is 0.0,0.0,0.0 in 3D; XYZido in mm = 0 - m_ImgCntVl_XYZido*spaceXYZ;
	//Image-center in voxel  is related to XYZido; XYZido in voxel is 0,0,0
	double XyzrIdoMm_ImgCnt[4];   //must have, relative to fiducial center in  mm;   the fiducial center will be 0,0,0;
	BOOL bIsFiducialMarked;
	BOOL bIsCoregisted;

	double     m_dNRxyz[3];
	unsigned short m_u3DRendMkCompnents;//what we say in 3D will be used; = ;

	ANA_VOLMX()
	{
		this->m_nD = 0;
		this->m_nH = 0;
		this->m_nW = 0;
		this->m_dSpaceX = 1;
		this->m_dSpaceY = 1;
		this->m_dSpaceZ = 1;

		this->m_nViewMin3D = 1;
		this->m_nViewMax3D = SA_MAX_COLOR;

		this->m_pSA = NULL;

		for (int i = 0; i < 3; i++) {
			XyzrIdoMm_ImgCnt[i] = 0;
		}

		bIsCoregisted = false;
		bIsFiducialMarked = false;

		this->m_dNRxyz[0] = 0.5;
		this->m_dNRxyz[1] = 0.5;
		this->m_dNRxyz[2] = 0.5;

		m_u3DRendMkCompnents = RND3D_VXL_ALL;
	}
	~ANA_VOLMX()
	{
		clean();
	}

	int clean()
	{
		if (this->m_pSA) {
			delete[]this->m_pSA;
			this->m_pSA = NULL;
		}

		this->m_dSpaceX = 0;
		this->m_dSpaceY = 0;
		this->m_dSpaceZ = 0;

		this->m_nD = 0;
		this->m_nH = 0;
		this->m_nW = 0;

		return true;
	}

	unsigned short getGrayScaleFidCntMm3Dx(double* p, BOOL bCkVisible)
	{
		if (!p) return 0;  //assuming at least p[3];
		return getGrayScaleFidCntMm3D(p[0], p[1], p[2], bCkVisible);
	}

	unsigned short getGrayScaleFidCntMm3D(double x, double y, double z, BOOL bCkVisible)
	{
		__int64 ix = (x - XyzrIdoMm_ImgCnt[0]) / this->m_dSpaceX;	 //x- 2017-09-19
		if (ix < 0) ix = 0;
		if (ix >= this->m_nW) ix = this->m_nW - 1;

		__int64 iy = (y - XyzrIdoMm_ImgCnt[1]) / this->m_dSpaceY;
		if (iy < 0) iy = 0;
		if (iy >= this->m_nH) iy = this->m_nH - 1;

		__int64 iz = (z - XyzrIdoMm_ImgCnt[2]) / this->m_dSpaceZ;
		if (iz < 0) iz = 0;
		if (iz >= this->m_nD) iz = this->m_nD - 1;

		//

		__int64 i = (ix*this->m_nH*this->m_nD) + iy*this->m_nD + iz;
		//copy from 3D rendering : what you see is what you get;

		unsigned short c = 0; 


			//display selected points;
			switch (m_u3DRendMkCompnents) {
				case RND3D_VXL_ALL:
					c = SA_COLOR(m_pSA[i]); //do not filter any point 
					break;
				case RND3D_VXL_MKS_ALL:
					if (IS_SA_MKS(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				case RND3D_VXL_MK_1_3:
					if (IS_SA_MK1(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					} else if (IS_SA_MK2(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					} else if (IS_SA_MK3(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					} else {
						;// return false;
					}
					break;
				case RND3D_VXL_MK1:
					if (IS_SA_MK1(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //;
					}
					break;
				case RND3D_VXL_MK2:
					if (IS_SA_MK2(m_pSA[i])) {
						return true;
					}
					break;
				case RND3D_VXL_MK3:
					if (IS_SA_MK3(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				case RND3D_VXL_MK4_FILL:
					if (IS_SA_MK_Mk(m_pSA[i], SA_MK4)) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				case RND3D_VXL_MK1_NON:
					if (!IS_SA_MK1(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				case RND3D_VXL_MK2_NON:
					if (!IS_SA_MK2(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				case RND3D_VXL_MK3_NON:
					if (!IS_SA_MK3(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				case RND3D_VXL_MK4_FILL_NON:
					if (!IS_SA_MK4(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				case RND3D_VXL_MKS_NON:
					//if(!IS_SA_MKS(pSA[nDataID])){
					if (IS_NON_MKS(m_pSA[i])) {
						c = SA_COLOR(m_pSA[i]); //return true;
					}
					break;
				default:
					assert(false);//return false; //error;
			}

		if (bCkVisible) {
			int max = m_nViewMax3D;
			int min = m_nViewMin3D;

			if (c > max) c = 0; //out of range;
			if (c < min) c = 0; //out of range;
		}

		return c;
	}

	int grdn2dirStd(MAGFIELD* pPosDir, BOOL bCkVisible)
	{
		if (!pPosDir) return false;

		//find idex
		__int64 ix = (pPosDir->pos[0] - XyzrIdoMm_ImgCnt[0]) / this->m_dSpaceX;	 //x- 2017-09-19
		if (ix < 0) ix = 0;
		if (ix >= this->m_nW) ix = this->m_nW - 1;

		__int64 iy = (pPosDir->pos[1] - XyzrIdoMm_ImgCnt[1]) / this->m_dSpaceY;
		if (iy < 0) iy = 0;
		if (iy >= this->m_nH) iy = this->m_nH - 1;

		__int64 iz = (pPosDir->pos[2] - XyzrIdoMm_ImgCnt[2]) / this->m_dSpaceZ;
		if (iz < 0) iz = 0;
		if (iz >= this->m_nD) iz = this->m_nD - 1;

		//

		__int64 i = (ix*this->m_nH*this->m_nD) + iy*this->m_nD + iz;
		unsigned short c = SA_COLOR(this->m_pSA[i]);


		if (bCkVisible) {
			int max = m_nViewMax3D;
			int min = m_nViewMin3D;

			if (c > max) c = 0; //out of range;
			if (c < min) c = 0; //out of range;
		}
		if (c <= 0) {
			pPosDir->nOrn = 0;
			return false;
		}

		//all gradient normal computing assuming the x,y, and z are in the range;
		__int64 syz = m_nH* m_nD;// pRD->nH * pRD->nD;   //should be nW*nH?
		__int64 sz = m_nD;       // pRD->nD;

		__int64 idx = ix *syz + iy*sz + iz;
		//M3DSRP* pC = &m_pSA[idx];

		__int64 xc = ix*syz, xm = (ix - 1)*syz, xp = (ix + 1)*syz;
		__int64 yc = iy*sz, ym = (iy - 1)*sz, yp = (iy + 1)*sz;
		__int64 zc = iz, zm = (iz - 1), zp = (iz + 1);
		//float ratio = pRD->nNmlRatio;

		//D3DXVECTOR3	nml(0,0,0);
		//nml.x =nml.y=nml.z=0;
		pPosDir->orn[0] = (m_pSA[xm + yc + zc] - m_pSA[xp + yc + zc])*m_dNRxyz[0];//x direction;
		pPosDir->orn[0] += (m_pSA[xm + yp + zc] - m_pSA[xp + yp + zc])*m_dNRxyz[0];//x direction;
		pPosDir->orn[0] += (m_pSA[xm + ym + zc] - m_pSA[xp + ym + zc])*m_dNRxyz[0];
		pPosDir->orn[0] += (m_pSA[xm + yc + zm] - m_pSA[xp + yc + zm])*m_dNRxyz[0];//x direction;
		pPosDir->orn[0] += (m_pSA[xm + yc + zp] - m_pSA[xp + yc + zp])*m_dNRxyz[0];//x direction;

		pPosDir->orn[1] = (m_pSA[xc + ym + zc] - m_pSA[xc + yp + zc])*m_dNRxyz[1];//y direction;
		pPosDir->orn[1] += (m_pSA[xm + ym + zc] - m_pSA[xm + yp + zc])*m_dNRxyz[1];//y direction;
		pPosDir->orn[1] += (m_pSA[xp + ym + zc] - m_pSA[xp + yp + zc])*m_dNRxyz[1];
		pPosDir->orn[1] += (m_pSA[xc + ym + zm] - m_pSA[xc + yp + zm])*m_dNRxyz[1];//y direction;
		pPosDir->orn[1] += (m_pSA[xc + ym + zp] - m_pSA[xc + yp + zp])*m_dNRxyz[1];//y direction;

		pPosDir->orn[2] = (m_pSA[xc + yc + zm] - m_pSA[xc + yc + zp])*m_dNRxyz[2];//z direction;
		pPosDir->orn[2] += (m_pSA[xm + yc + zm] - m_pSA[xm + yc + zp])*m_dNRxyz[2];//z direction;
		pPosDir->orn[2] += (m_pSA[xp + yc + zm] - m_pSA[xp + yc + zp])*m_dNRxyz[2];
		pPosDir->orn[2] += (m_pSA[xc + ym + zm] - m_pSA[xc + ym + zp])*m_dNRxyz[2];//z direction;
		pPosDir->orn[2] += (m_pSA[xc + yp + zm] - m_pSA[xc + yp + zp])*m_dNRxyz[2];//z direction;

		double nn = ::sqrt(pPosDir->orn[0] * pPosDir->orn[0] + pPosDir->orn[1] * pPosDir->orn[1] + pPosDir->orn[2] * pPosDir->orn[2]);
		if (nn != 0.0) {
			pPosDir->orn[0] /= nn;
			pPosDir->orn[1] /= nn;
			pPosDir->orn[2] /= nn;
		} else {
			//TRACE("Skiped one \n");
			////ASSERT(false);
			//return false;
		}
		return true;
	}

	int grdn2dirPro(MAGFIELD* pPosDir, BOOL bCkVisible)
	{
		if (!pPosDir) return false;

		//find idex
		__int64 ix = (pPosDir->pos[0] - XyzrIdoMm_ImgCnt[0]) / this->m_dSpaceX;	 //x- 2017-09-19
		if (ix < 0) ix = 0;
		if (ix >= this->m_nW) ix = this->m_nW - 1;

		__int64 iy = (pPosDir->pos[1] - XyzrIdoMm_ImgCnt[1]) / this->m_dSpaceY;
		if (iy < 0) iy = 0;
		if (iy >= this->m_nH) iy = this->m_nH - 1;

		__int64 iz = (pPosDir->pos[2] - XyzrIdoMm_ImgCnt[2]) / this->m_dSpaceZ;
		if (iz < 0) iz = 0;
		if (iz >= this->m_nD) iz = this->m_nD - 1;

		//

		__int64 i = (ix*this->m_nH*this->m_nD) + iy*this->m_nD + iz;
		unsigned short c = SA_COLOR(this->m_pSA[i]);


		if (bCkVisible) {
			int max = m_nViewMax3D;
			int min = m_nViewMin3D;

			if (c > max) c = 0; //out of range;
			if (c < min) c = 0; //out of range;
		}
		if (c <= 0) {
			pPosDir->nOrn = 0;
			pPosDir->orn[0] = pPosDir->orn[1] = pPosDir->orn[2] = 0;
			return false;
		}

		//all gradient normal computing assuming the x,y, and z are in the range;
		__int64 syz = m_nH* m_nD;// pRD->nH * pRD->nD;   //should be nW*nH?
		__int64 sz = m_nD;        

		__int64 idx = ix *syz + iy*sz + iz;

		__int64 xc = ix*syz, xm = (ix - 1)*syz, xp = (ix + 1)*syz;
		__int64 yc = iy*sz, ym = (iy - 1)*sz, yp = (iy + 1)*sz;
		__int64 zc = iz, zm = (iz - 1), zp = (iz + 1);

		pPosDir->orn[0] = (m_pSA[xm + yc + zc] - m_pSA[xp + yc + zc])*m_dNRxyz[0];//x direction;
		pPosDir->orn[0] += (m_pSA[xm + yp + zc] - m_pSA[xp + yp + zc])*m_dNRxyz[0];//x direction;
		pPosDir->orn[0] += (m_pSA[xm + ym + zc] - m_pSA[xp + ym + zc])*m_dNRxyz[0];
		pPosDir->orn[0] += (m_pSA[xm + yc + zm] - m_pSA[xp + yc + zm])*m_dNRxyz[0];//x direction;
		pPosDir->orn[0] += (m_pSA[xm + yc + zp] - m_pSA[xp + yc + zp])*m_dNRxyz[0];//x direction;

		pPosDir->orn[1] = (m_pSA[xc + ym + zc] - m_pSA[xc + yp + zc])*m_dNRxyz[1];//y direction;
		pPosDir->orn[1] += (m_pSA[xm + ym + zc] - m_pSA[xm + yp + zc])*m_dNRxyz[1];//y direction;
		pPosDir->orn[1] += (m_pSA[xp + ym + zc] - m_pSA[xp + yp + zc])*m_dNRxyz[1];
		pPosDir->orn[1] += (m_pSA[xc + ym + zm] - m_pSA[xc + yp + zm])*m_dNRxyz[1];//y direction;
		pPosDir->orn[1] += (m_pSA[xc + ym + zp] - m_pSA[xc + yp + zp])*m_dNRxyz[1];//y direction;

		pPosDir->orn[2] = (m_pSA[xc + yc + zm] - m_pSA[xc + yc + zp])*m_dNRxyz[2];//z direction;
		pPosDir->orn[2] += (m_pSA[xm + yc + zm] - m_pSA[xm + yc + zp])*m_dNRxyz[2];//z direction;
		pPosDir->orn[2] += (m_pSA[xp + yc + zm] - m_pSA[xp + yc + zp])*m_dNRxyz[2];
		pPosDir->orn[2] += (m_pSA[xc + ym + zm] - m_pSA[xc + ym + zp])*m_dNRxyz[2];//z direction;
		pPosDir->orn[2] += (m_pSA[xc + yp + zm] - m_pSA[xc + yp + zp])*m_dNRxyz[2];//z direction;

		double nn = ::sqrt(pPosDir->orn[0] * pPosDir->orn[0] + pPosDir->orn[1] * pPosDir->orn[1] + pPosDir->orn[2] * pPosDir->orn[2]);
		if (nn != 0.0) {
			pPosDir->orn[0] /= nn;
			pPosDir->orn[1] /= nn;
			pPosDir->orn[2] /= nn;
		} else {
			//TRACE("Skiped one \n");
			////ASSERT(false);
			//return false;
		}
		return true;
	}

};

struct ANA_VOLM_MESHS
{
	VTXpnv*         pVtxs;
	double          dIso;             //isotropical value;
	__int64         nW, nH, nD;
	int             nStepx, nStepy, nStepz; //typically, steps in x,y and z directions are the same;
	double          fSpacX, fSpacY, fSpacZ;

	__int64         nViewMin, nViewMax;	  //local copy of range (int,   e.g. MRI/Ct) for checking sanity;	;
	double          dMin, dMax;			  //local copy of range (float, e.g. MEG/EEg)) for checking sanity;
	double			cnt[4]; //x,y,z,r;
	int             nMeshLayer;
	int             nAllocate;

	TRIANGLEX*         pTrns;
	__int64  nTrns;
	__int64  nTrnCrnt;

	ANA_VOLM_MESHS()
	{
		pVtxs = NULL;
		dIso = 1.0;
		nW = nH = nD = 0;
		nViewMin = nViewMax = 0;
		nStepx = nStepy = nStepz = 0;
		fSpacX = fSpacY = fSpacZ = 0;
		dMin = dMax = 0;
		nMeshLayer = 0;
		nAllocate = 0;

		pTrns = NULL;
		nTrns = 0;
		nTrnCrnt = -1;
	}
};




class CDefineAnaGeoMeshTriVtx
{
public:
	CDefineAnaGeoMeshTriVtx();
	~CDefineAnaGeoMeshTriVtx();
};

