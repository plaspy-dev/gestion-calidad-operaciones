// NoConformidadesView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "NoConformidadesView.h"


// CNoConformidadesView

IMPLEMENT_DYNCREATE(CNoConformidadesView, CConectorFormView)

CNoConformidadesView::CNoConformidadesView()
	: CConectorFormView(CNoConformidadesView::IDD)
{

}

CNoConformidadesView::~CNoConformidadesView()
{
}

void CNoConformidadesView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LISTADO, m_LCListado);
}

BEGIN_MESSAGE_MAP(CNoConformidadesView, CConectorFormView)	
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CNoConformidadesView diagnostics

#ifdef _DEBUG
void CNoConformidadesView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CNoConformidadesView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CNoConformidadesView message handlers

void CNoConformidadesView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();

	GetDocument()->SetTitle("Consolidado de no conformidades");
	
	m_LCListado.AddColumn("Consecutivo");
	m_LCListado.AddColumn("Fuente");
	m_LCListado.AddColumn("Fecha cumplimiento");
	m_LCListado.AddColumn("Fecha final de ejecución");
	m_LCListado.AddColumn("Estado");
	m_LCListado.AddColumn("Responsable");
	m_LCListado.AddColumn("Observaciones");
	m_LCListado.AddColumn("Seguimiento");
	m_LCListado.AddColumn("Fecha");

	m_LCListado.AutoSizeColumns();

	m_LCListado.Mensaje="Cargando 'no conformidades'";

	CQuery noconformidades("no_conformidades");
	noconformidades+="id";
	noconformidades+="fuente";
	noconformidades+="fechaplanificada";
	noconformidades+="fechafinal";
	noconformidades+="estado";
	noconformidades+="responsablecierre";
	noconformidades+="observaciones";
	noconformidades+="seguimiento";
	noconformidades+="fecha";

	m_pConector->Query(noconformidades.GetSelect(),query_noconformidades, this);
}


LRESULT CNoConformidadesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_noconformidades) {

				int pos= m_LCListado.AddItem(query["id"]);
				m_LCListado.SetItemText(pos, 1, query["fuente"]);
				CMyTime tiempo(query["fechaplanificada"]);
				m_LCListado.SetItemText(pos, 2, tiempo.GetFecha());
				tiempo.SetStringDateTime(query["fechafinal"]);
				m_LCListado.SetItemText(pos, 3, tiempo.GetFecha());
				m_LCListado.SetItemText(pos, 4, query["estado"]);
				m_LCListado.SetItemText(pos, 5, query["responsablecierre"]);
				m_LCListado.SetItemText(pos, 6, query["observaciones"]);
				m_LCListado.SetItemText(pos, 7, query["seguimiento"]);
				tiempo.SetStringDateTime(query["fecha"]);
				m_LCListado.SetItemText(pos, 8, tiempo.GetFecha());

			}
			break;
		case QUERY_END:
			if(query.GetID()==query_noconformidades) {
				m_LCListado.Mensaje="No se encontraron 'no conformidades'";
				m_LCListado.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CNoConformidadesView::OnSize(UINT nType, int cx, int cy)
{
	CConectorFormView::OnSize(nType, cx, cy);
	if(::IsWindow(m_LCListado)) {
		
		CRect rect;
		m_LCListado.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.bottom=cy-5;
		rect.right=cx-5;
		m_LCListado.MoveWindow(rect);
	}
}
