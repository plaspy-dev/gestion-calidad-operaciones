// OrdenDeCompraView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "OrdenDeCompraView.h"


// COrdenDeCompraView

IMPLEMENT_DYNCREATE(COrdenDeCompraView, CConectorFormView)

COrdenDeCompraView::COrdenDeCompraView()
	: CConectorFormView(COrdenDeCompraView::IDD)
{

}

COrdenDeCompraView::~COrdenDeCompraView()
{
}

void COrdenDeCompraView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CPROVEEDOR, m_CBProveedor);
	DDX_Control(pDX, IDC_EDIRECCION, m_EDireccion);
	DDX_Control(pDX, IDC_ECOTIZACION, m_ENoCotizacion);
	DDX_Control(pDX, IDC_LCOMPRA, m_LCCompra);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ESUBTOTAL, m_ESubTotal);
	DDX_Control(pDX, IDC_EDESCUENTO, m_EDescuento);
	DDX_Control(pDX, IDC_EIVA, m_EIVA);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}

BEGIN_MESSAGE_MAP(COrdenDeCompraView, CConectorFormView)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &COrdenDeCompraView::OnEnKillfocusEnumero)
	ON_CBN_SELCHANGE(IDC_CPROVEEDOR, &COrdenDeCompraView::OnCbnSelchangeCproveedor)
	ON_EN_KILLFOCUS(IDC_EDESCUENTO, &COrdenDeCompraView::OnEnKillfocusEdescuento)
	ON_EN_KILLFOCUS(IDC_EIVA, &COrdenDeCompraView::OnEnKillfocusEiva)
	ON_EN_KILLFOCUS(IDC_ETOTAL, &COrdenDeCompraView::OnEnKillfocusEtotal)
END_MESSAGE_MAP()


// COrdenDeCompraView diagnostics

#ifdef _DEBUG
void COrdenDeCompraView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void COrdenDeCompraView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG

// COrdenDeCompraView message handlers
void COrdenDeCompraView::OnEnKillfocusEnumero()
{
	
}

void COrdenDeCompraView::OnCbnSelchangeCproveedor()
{
	
}

void COrdenDeCompraView::OnEnKillfocusEdescuento()
{
	
}

void COrdenDeCompraView::OnEnKillfocusEiva()
{
	
}

void COrdenDeCompraView::OnEnKillfocusEtotal()
{
	
}

void COrdenDeCompraView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
}
