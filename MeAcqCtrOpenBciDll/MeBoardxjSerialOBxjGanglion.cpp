#include "stdafx.h"
#include "MeBoardxjSerialOBxjGanglion.h"


CMeBoardxjSerialOBxjGanglion::CMeBoardxjSerialOBxjGanglion()
{
	//is_cheking_impedance = false;
	m_sName = "Ganglion";
	m_dSmpRate = 200; //256?
	m_nChnlNumPkg = 0;

	m_nNumRows = 14;
	//m_vChnlName.assign({ "Fp1", "Fp2", "C3", "C4", "P7", "P8", "O1", "O2" });
	//m_vChnlBattery.push_back(29);
	m_vChnlTimeStmp.assign({ 12 });
	for (int c = 0; c < 4; c++) {
		m_vChnlEeg.push_back(1 + c);
		m_vChnlEmg.push_back(1 + c);
		m_vChnlEcg.push_back(1 + c);
		m_vChnlEog.push_back(1 + c);

	}
	m_vChnlAcc.assign({ 5, 6, 7 });
	m_vChnlRsist.assign({ 8, 9, 10, 11, 12 });
	//m_vChnlAnlg.assign({ 19, 20, 21 });
	//m_vChnlOther.assign({ 12, 13, 14, 15, 16, 17, 18 });

}


CMeBoardxjSerialOBxjGanglion::~CMeBoardxjSerialOBxjGanglion()
{
}
