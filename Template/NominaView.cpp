// NominaView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "NominaView.h"


// CNominaView

IMPLEMENT_DYNCREATE(CNominaView, CConectorFormView)

CNominaView::CNominaView()
	: CConectorFormView(CNominaView::IDD)
{

}

CNominaView::~CNominaView()
{
}

void CNominaView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_DHASTA, m_DTHasta);
	DDX_Control(pDX, IDC_LNOMINA, m_LCNomina);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
}

BEGIN_MESSAGE_MAP(CNominaView, CConectorFormView)
	ON_BN_CLICKED(IDOK, &CNominaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNominaView::OnBnClickedCancel)
	ON_NOTIFY(NM_KILLFOCUS, IDC_DDESDE, &CNominaView::OnNMKillfocusDdesde)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// CNominaView diagnostics

#ifdef _DEBUG
void CNominaView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CNominaView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CNominaView message handlers

void CNominaView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Nómina");

	m_LCNomina.AddColumn("Nombre");
	m_LCNomina.AddColumn("Valor quincena", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("Retroactividad", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("Retención en la fuente", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("Subsidio de transporte", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("ISS", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("EPS", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("Neto", CListCtrlXP::tipocol_double);

	m_LCNomina.Mensaje="No hay empleados";
	m_LCNomina.AutoSizeColumns();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCNomina.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	OnBnClickedCancel();
}

void CNominaView::OnBnClickedOk()
{
	
}

void CNominaView::OnBnClickedCancel()
{
	Clean();
	m_szOldTime="";
	m_szCurrentID="";
	m_DTDesde.SetFocus();
}

void CNominaView::Clean() {
	
	m_EObservaciones.Text="";
	CMyTime tiempo(true);
	m_DTHasta.SetTime(tiempo);
	COleDateTimeSpan span(15,0,0,0);
	tiempo-= span;
	m_DTDesde.SetTime(tiempo);
	m_LCNomina.DeleteAllItems();
}

LRESULT CNominaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

void CNominaView::OnNMKillfocusDdesde(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMyTime tiempo;
	m_DTDesde.GetTime(tiempo);
	CString temp=tiempo.GetFormatoMysql();
	if(temp.IsEmpty() || tiempo==m_szOldTime)
		return;
	m_szOldTime= temp;

	*pResult = 0;
}
