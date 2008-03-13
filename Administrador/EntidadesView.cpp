// EntidadesView.cpp : implementation file
//

#include "stdafx.h"
#include "Administrador.h"
#include "EntidadesView.h"


// CEntidadesView

IMPLEMENT_DYNCREATE(CEntidadesView, CConectorFormView)

CEntidadesView::CEntidadesView()
	: CConectorFormView(CEntidadesView::IDD)
{

}

CEntidadesView::~CEntidadesView()
{
}

void CEntidadesView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CEntidadesView, CConectorFormView)
END_MESSAGE_MAP()


// CEntidadesView diagnostics

#ifdef _DEBUG
void CEntidadesView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CEntidadesView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CEntidadesView message handlers

void CEntidadesView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
}
