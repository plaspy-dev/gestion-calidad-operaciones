// CajaMenorView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "CajaMenorView.h"


// CCajaMenorView

IMPLEMENT_DYNCREATE(CCajaMenorView, CConectorFormView)

CCajaMenorView::CCajaMenorView()
	: CConectorFormView(CCajaMenorView::IDD)
{
	m_dwCurrentCaja=0;
}

CCajaMenorView::~CCajaMenorView()
{
}

void CCajaMenorView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ECODIGO, m_ECodigo);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_ECONCEPTO, m_EConcepto);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LCAJAMENOR, m_LCCaja);
}

BEGIN_MESSAGE_MAP(CCajaMenorView, CConectorFormView)
	ON_BN_CLICKED(IDOK, &CCajaMenorView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCajaMenorView::OnBnClickedCancel)
END_MESSAGE_MAP()


// CCajaMenorView diagnostics

#ifdef _DEBUG
void CCajaMenorView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCajaMenorView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCajaMenorView message handlers
void CCajaMenorView::OnInitialUpdate()
{
	AddAnchor(IDC_ECODIGO, TOP_LEFT);
	AddAnchor(IDC_EVALOR, TOP_LEFT);
	AddAnchor(IDC_ECONCEPTO, TOP_LEFT);
	AddAnchor(IDC_DFECHA, TOP_LEFT);
	AddAnchor(IDC_SCODIGO, TOP_LEFT);
	AddAnchor(IDC_SVALOR, TOP_LEFT);
	AddAnchor(IDC_SCONCEPTO, TOP_LEFT);
	AddAnchor(IDC_SFECHA, TOP_LEFT);
	AddAnchor(IDOK, TOP_LEFT);
	AddAnchor(IDCANCEL, TOP_LEFT);

	AddAnchor(IDC_LCAJAMENOR, TOP_LEFT, BOTTOM_RIGHT);

	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Caja menor");

	m_EConcepto.InitMultiline();

	CQuery query("caja_menor");
	query+="id";
	query+="fecha";
	query+="codigo";
	query+="concepto";
	query+="valor";

	m_pConector->Query(query.GetSelect(), query_cajamenor, this);
}

void CCajaMenorView::OnBnClickedOk()
{
	
}

void CCajaMenorView::OnBnClickedCancel()
{
	m_ECodigo.Text="";
	m_EConcepto.Text="";
	m_EValor.Text="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_ECodigo.SetFocus();
}

LRESULT CCajaMenorView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

