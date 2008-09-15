// FactibilidadYRevisionView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "FactibilidadYRevisionView.h"


// CFactibilidadYRevisionView

IMPLEMENT_DYNCREATE(CFactibilidadYRevisionView, CFormView)

CFactibilidadYRevisionView::CFactibilidadYRevisionView()
	: CFormView(CFactibilidadYRevisionView::IDD)
{

}

CFactibilidadYRevisionView::~CFactibilidadYRevisionView()
{
}

void CFactibilidadYRevisionView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CFactibilidadYRevisionView, CFormView)
END_MESSAGE_MAP()


// CFactibilidadYRevisionView diagnostics

#ifdef _DEBUG
void CFactibilidadYRevisionView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CFactibilidadYRevisionView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CFactibilidadYRevisionView message handlers
