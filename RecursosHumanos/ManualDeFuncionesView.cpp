// ManualDeFuncionesView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "ManualDeFuncionesView.h"
# include "../comun/comun.h"

// CManualDeFuncionesView

IMPLEMENT_DYNCREATE(CManualDeFuncionesView, CConectorFormView)

CManualDeFuncionesView::CManualDeFuncionesView()
	: CConectorFormView(CManualDeFuncionesView::IDD)
{

}

CManualDeFuncionesView::~CManualDeFuncionesView()
{
}

void CManualDeFuncionesView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_EUNIDAD, m_EUnidad);
	DDX_Control(pDX, IDC_ERESPONSABLE, m_EResponsable);
	DDX_Control(pDX, IDC_ECARGOS, m_ESubordinados);
	DDX_Control(pDX, IDC_EELABORADOR, m_EElaborador);
	DDX_Control(pDX, IDC_EPROPOSITOS, m_EPropositos);
	DDX_Control(pDX, IDC_EFUNCIONES, m_EFunciones);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
}

BEGIN_MESSAGE_MAP(CManualDeFuncionesView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CManualDeFuncionesView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CManualDeFuncionesView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CManualDeFuncionesView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CManualDeFuncionesView::OnBnClickedBfiltro)
END_MESSAGE_MAP()


// CManualDeFuncionesView diagnostics

#ifdef _DEBUG
void CManualDeFuncionesView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CManualDeFuncionesView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CManualDeFuncionesView message handlers

void CManualDeFuncionesView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Manual de funciones");
	
	m_EFunciones.InitMultiline();
	m_EPropositos.InitMultiline();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CManualDeFuncionesView::OnDestroy()
{
	CConectorFormView::OnDestroy();
}

void CManualDeFuncionesView::OnEnKillfocusEnumero()
{
	Clean();

	CQuery query("funciones");

	query+="fecha";
	query+="cargo";
	query+="unidadprincipal";
	query+="responsableante";
	query+="cargossubordinados";
	query+="elaboradopor";
	query+="propositos";
	query+="funciones";

	m_pConector->Query(query.GetSelect("id='" + m_szOldNumero + "'"),query_funciones, this);
}

void CManualDeFuncionesView::OnBnClickedOk()
{
	CQuery query("funciones");
	CMyTime tiempo;


	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["cargo"]=m_ENombre.Text;
	query["unidadprincipal"]=m_EUnidad.Text;
	query["responsableante"]=m_EResponsable.Text;
	query["cargossubordinados"]=m_ESubordinados.Text;
	query["elaboradopor"]=m_EElaborador.Text;
	query["propositos"]=m_EPropositos.Text;
	query["funciones"]=m_EFunciones.Text;
	
	if(m_szCurrentID.IsEmpty()) {

		m_pConector->Query(query.GetInsert(), query_insertar, this);
	} else {

		CString temp;
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	OnBnClickedCancel();
}

void CManualDeFuncionesView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_szCurrentID="";
	m_ENombre.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM funciones", query_numero, this);
}

void CManualDeFuncionesView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_ENombre.Text="";
	m_EUnidad.Text="";
	m_EResponsable.Text="";
	m_ESubordinados.Text="";
	m_EElaborador.Text="";
	m_EPropositos.Text="";
	m_EFunciones.Text="";
}

LRESULT CManualDeFuncionesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_szOldNumero=query[0];
			} else if(query.GetID()==query_funciones) {

				m_szCurrentID= m_szOldNumero;

				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_ENombre.Text= query["cargo"];
				m_EUnidad.Text= query["unidadprincipal"];
				m_EResponsable.Text= query["responsableante"];
				m_ESubordinados.Text= query["cargossubordinados"];
				m_EElaborador.Text= query["elaboradopor"];
				m_EPropositos.Text= query["propositos"];
				m_EFunciones.Text= query["funciones"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_insertar) {
				m_pConector->Query(InsertModification(query[0]));
			}
			break;
	}
	return 0;
}


void CManualDeFuncionesView::OnBnClickedBfiltro()
{
	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre", 2, "CManualDeFuncionesView");
		return ;
	}

	CQuery query("funciones");

	query["Número"]="id";
	query["Cargo"]="cargo";
	query["Fecha"]="DATE_FORMAT(fecha,'%d/%m/%Y')";	

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("cargo LIKE '%"+ m_ENombre.Text + "%'"), "Nombre " + m_ENombre.Text);
	if(dlg) {
		m_szOldNumero="";
		m_szOldNumero= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}	
}
