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
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_CFUENTE, m_CBFuente);
	DDX_Control(pDX, IDC_DCUMPLIMIENTO, m_DTCumplimiento);
	DDX_Control(pDX, IDC_DEJECUCION, m_DTEjecucion);
	DDX_Control(pDX, IDC_CESTADO, m_CBEstado);
	DDX_Control(pDX, IDC_ERESPONSABLE, m_EResponsable);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ESEGUIMIENTO, m_ESeguimiento);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LISTADO, m_LCListado);
}

BEGIN_MESSAGE_MAP(CNoConformidadesView, CConectorFormView)
	ON_BN_CLICKED(IDOK, &CNoConformidadesView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNoConformidadesView::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LISTADO, &CNoConformidadesView::OnNMDblclkListado)
	ON_NOTIFY(NM_RCLICK, IDC_LISTADO, &CNoConformidadesView::OnNMRClickListado)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_SIZE()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CNoConformidadesView::OnEnKillfocusEnumero)
	ON_WM_DESTROY()
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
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
	m_EObservaciones.InitMultiline();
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


	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=10 AND (szReservado IS NULL OR szReservado!=-1)"), query_fuente, this);
	m_pConector->Query(query.GetSelect("nReservado=11 AND (szReservado IS NULL OR szReservado!=-1)"), query_estado, this);

	OnBnClickedCancel();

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

void CNoConformidadesView::OnBnClickedOk()
{
	CQuery noconformidades("no_conformidades");
	CString temp;
	CMyTime tiempo;
	if(m_CBFuente.SelectedIndex==-1) {

		SetErrorEx(&m_CBFuente, "Por favor seleccione una fuente", 2, "noconformidades");
		return;
	}
	if(m_CBEstado.SelectedIndex==-1) {

		SetErrorEx(&m_CBEstado, "Por favor seleccione un estado.", 2, "noconformidades");
		return;
	}
	
	temp.Format("%d", m_CBFuente.SelectedData);
	noconformidades["fuente"]= temp;
	m_DTCumplimiento.GetTime(tiempo);
	noconformidades["fechaplanificada"]= tiempo.GetFormatoMysql();
	m_DTEjecucion.GetTime(tiempo);
	noconformidades["fechafinal"]= tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBEstado.SelectedData);
	noconformidades["estado"]= temp;
	noconformidades["responsablecierre"]= m_EResponsable.Text;
	noconformidades["observaciones"]=m_EObservaciones.Text;
	noconformidades["seguimiento"]= m_ESeguimiento.Text;
	m_DTFecha.GetTime(tiempo);
	noconformidades["fecha"]= tiempo.GetFormatoMysql();

	int pos= -1;
	if(m_szCurrentID.IsEmpty()) {
		pos= m_LCListado.AddItem("");
		m_pConector->Query(noconformidades.GetInsert(), query_insertar, this);
	} else {
		for(int i=0;i<m_LCListado.GetItemCount(); i++) {
			if(m_LCListado.GetItemText(i, 0)==m_szCurrentID) {
				pos=i;
				break;
			}
		}
		m_pConector->Query(noconformidades.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	if(pos!=-1) {
		m_LCListado.SetItemText(pos, 1, m_CBFuente.Text);
		m_DTCumplimiento.GetTime(tiempo);
		m_LCListado.SetItemText(pos, 2, tiempo.GetFecha());
		m_DTEjecucion.GetTime(tiempo);
		m_LCListado.SetItemText(pos, 3, tiempo.GetFecha());
		m_LCListado.SetItemText(pos, 4, m_CBEstado.Text);
		m_LCListado.SetItemText(pos, 5, m_EResponsable.Text);
		m_LCListado.SetItemText(pos, 6, m_EObservaciones.Text);
		m_LCListado.SetItemText(pos, 7, m_ESeguimiento.Text);
		m_DTFecha.GetTime(tiempo);
		m_LCListado.SetItemText(pos, 8, tiempo.GetFecha());
	}
	OnBnClickedCancel();
}

void CNoConformidadesView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM no_conformidades", query_numero, this);	
}

void CNoConformidadesView::Clean()
{
	m_szCurrentID="";
	m_CBFuente.Text="";
	CMyTime tiempo(true);
	m_DTCumplimiento.SetTime(tiempo);
	m_CBEstado.Text="";
	m_EResponsable.Text="";
	m_EObservaciones.Text="";
	m_ESeguimiento.Text="";
	m_DTFecha.SetTime(tiempo);
	tiempo.m_status= COleDateTime::error;
	m_DTEjecucion.SetTime(tiempo);
}

void CNoConformidadesView::OnEditar() {

	if(m_LCListado.SelectedIndex==-1)
		return;
	m_szOldNumero="";
	m_ENumero.Text= m_LCListado.GetItemText(m_LCListado.SelectedIndex, 0);
	OnEnKillfocusEnumero();
}

void CNoConformidadesView::OnEliminar() {
	
	if(m_LCListado.SelectedIndex==-1)
		return;
	if(m_LCListado.GetItemData(m_LCListado.SelectedIndex)) {
		CString temp;
		temp.Format("DELETE FROM no_conformidades WHERE id='%d'", m_LCListado.GetItemData(m_LCListado.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCListado.DeleteItem(m_LCListado.SelectedIndex);	
}

void CNoConformidadesView::OnNMDblclkListado(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CNoConformidadesView::OnNMRClickListado(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 2000, "&Editar");
		menu.AppendMenu(MF_STRING, 2001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

LRESULT CNoConformidadesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				 m_ENumero.Text=m_szOldNumero=query[0];
			} else if(query.GetID()==query_noconformidades) {

				int pos= m_LCListado.AddItem(query["id"]);
				int old= m_CBFuente.SelectedIndex;
				m_CBFuente.SelectedData=atoi(query["fuente"]);
				m_LCListado.SetItemText(pos, 1, m_CBFuente.Text);
				m_CBFuente.SelectedIndex=old;
				CMyTime tiempo(query["fechaplanificada"]);
				m_LCListado.SetItemText(pos, 2, tiempo.GetFecha());
				tiempo.SetStringDateTime(query["fechafinal"]);
				m_LCListado.SetItemText(pos, 3, tiempo.GetFecha());

				old= m_CBEstado.SelectedIndex;
				m_CBEstado.SelectedData= atoi(query["estado"]);
				m_LCListado.SetItemText(pos, 4, m_CBEstado.Text);
				m_CBEstado.SelectedIndex=old;

				m_LCListado.SetItemText(pos, 5, query["responsablecierre"]);
				m_LCListado.SetItemText(pos, 6, query["observaciones"]);
				m_LCListado.SetItemText(pos, 7, query["seguimiento"]);
				tiempo.SetStringDateTime(query["fecha"]);
				m_LCListado.SetItemText(pos, 8, tiempo.GetFecha());

			} else if(query.GetID()==query_noconformidad) {
				
				m_szCurrentID= m_szOldNumero;
				m_CBFuente.SelectedData=atoi(query["fuente"]);
				CMyTime tiempo(query["fechaplanificada"]);
				m_DTCumplimiento.SetTime(tiempo);
				tiempo.SetStringDateTime(query["fechafinal"]);
				m_DTEjecucion.SetTime(tiempo);
				m_CBEstado.SelectedData= atoi(query["estado"]);
				m_EResponsable.Text=query["responsablecierre"];
				m_EObservaciones.Text= query["observaciones"];
				m_ESeguimiento.Text=query["seguimiento"];
				tiempo.SetStringDateTime(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
			} else if(query.GetID()==query_insertar) {
				for(int i=0; i<m_LCListado.GetItemCount(); i++) {
					if(m_LCListado.GetItemText(i, 0).IsEmpty()) {
						m_LCListado.SetItemText(i, 0, query[0]);
						break;
					}
				}
			} else if(query.GetID()==query_fuente) {
				m_CBFuente.SetItemData(m_CBFuente.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_estado) {
				m_CBEstado.SetItemData(m_CBEstado.AddString(query["nombre"]), atoi(query["id"]));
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

void CNoConformidadesView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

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

	m_pConector->Query(noconformidades.GetSelect("id='" + temp + "'"),query_noconformidad, this);
}

void CNoConformidadesView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}
