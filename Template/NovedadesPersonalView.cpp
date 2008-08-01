// NovedadesPersonalView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "NovedadesPersonalView.h"


// CNovedadesPersonalView

IMPLEMENT_DYNCREATE(CNovedadesPersonalView, CConectorFormView)

CNovedadesPersonalView::CNovedadesPersonalView()
	: CConectorFormView(CNovedadesPersonalView::IDD)
{

}

CNovedadesPersonalView::~CNovedadesPersonalView()
{
}

void CNovedadesPersonalView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EPROYECTO, m_EProyecto);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_DHASTA, m_DTHasta);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_EINFORMADOR, m_EInformador);
	DDX_Control(pDX, IDC_EAPROBADOR, m_EAprobador);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
}

BEGIN_MESSAGE_MAP(CNovedadesPersonalView, CConectorFormView)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CNovedadesPersonalView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CNovedadesPersonalView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNovedadesPersonalView::OnBnClickedCancel)
END_MESSAGE_MAP()


// CNovedadesPersonalView diagnostics

#ifdef _DEBUG
void CNovedadesPersonalView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CNovedadesPersonalView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CNovedadesPersonalView message handlers

void CNovedadesPersonalView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Novedades de personal");

	m_EObservaciones.InitMultiline();

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=15 AND (szReservado IS NULL OR szReservado!=-1)"), query_tipos, this);

	OnBnClickedCancel();
}

void CNovedadesPersonalView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CNovedadesPersonalView::Clean() {

	m_szCurrentID="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_ENombre.Text="";
	m_ECargo.Text="";
	m_EProyecto.Text="";
	m_CBTipo.Text="";
	m_DTDesde.SetTime(tiempo);
	m_DTHasta.SetTime(tiempo);
	m_EObservaciones.Text="";
	m_EInformador.Text="";
	m_EAprobador.Text="";
}

LRESULT CNovedadesPersonalView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szOldNumero=query[0];
			} else if(query.GetID()==query_tipos) {
				m_CBTipo.SetItemData(m_CBTipo.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_novedades) {

				m_szCurrentID= m_szOldNumero;
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_ENombre.Text= query["nombre"];
				m_ECargo.Text= query["cargo"];
				m_EProyecto.Text= query["proyecto"];
				m_EObservaciones.Text= query["observaciones"];
				m_CBTipo.SelectedData= atoi(query["tipo"]);
				tiempo.SetStringDateTime(query["desde"]);
				m_DTDesde.SetTime(tiempo);
				tiempo.SetStringDateTime(query["hasta"]);
				m_EInformador.Text= query["informador"];
				m_EAprobador.Text= query["aprobador"];
			}
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

void CNovedadesPersonalView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("novedad");

	query+="fecha";
	query+="nombre";
	query+="cargo";
	query+="proyecto";
	query+="observaciones";
	query+="tipo";
	query+="desde";
	query+="hasta";
	query+="informador";
	query+="aprobador";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"),query_novedades, this);
}

void CNovedadesPersonalView::OnBnClickedOk()
{
	CQuery query("novedad");
	CMyTime tiempo;
	CString temp;

	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre", 2, "novedades");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "novedades");
		return;
	}
	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo", 2, "novedades");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["nombre"]= m_ENombre.Text;
	query["cargo"]= m_ECargo.Text;
	query["proyecto"]= m_EProyecto.Text;
	query["observaciones"]= m_EObservaciones.Text;
	temp.Format("%d", m_CBTipo.SelectedData);
	query["tipo"]= temp;
	m_DTDesde.GetTime(tiempo);
	query["desde"]= tiempo.GetFormatoMysql();
	m_DTHasta.GetTime(tiempo);
	query["hasta"]= tiempo.GetFormatoMysql();
	query["informador"]= m_EInformador.Text;
	query["aprobador"]= m_EAprobador.Text;

	if(m_szCurrentID.IsEmpty()) {
		m_pConector->Query(query.GetInsert());
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	OnBnClickedCancel();
}

void CNovedadesPersonalView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM novedad", query_numero, this);	
}
