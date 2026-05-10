#include "stdafx.h"
#include "PenSetupxj.h"
#include "DlgPenSetup.h"

CPenSetupxj::CPenSetupxj()
{
}


CPenSetupxj::~CPenSetupxj()
{
}


int CPenSetupxj::setupPen(CPen* pPen, CWnd* pView)
{
	CDlgPenSetup ddl;
	//ddl.m_pMegDrawxj = this->m_pMegDrawxj;
	ddl.m_pView =  pView;
	ddl.m_pPenSet = pPen;

	//if (updateMEGData()){
	//	ddl.m_pMegData = m_pMegData;
	//}

	if (ddl.DoModal() == IDOK){
		return true;
		//this->m_pMegDrawxj->m_penOverlay.DeleteObject();
		//this->m_pMegDrawxj->m_penOverlay.CreatePen(ddl.m_nPenStyle,ddl.m_nPenWidth,ddl.m_color);
	}

	return false;
}
