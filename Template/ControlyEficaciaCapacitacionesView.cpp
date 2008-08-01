// ControlyEficaciaCapacitacionesView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "ControlyEficaciaCapacitacionesView.h"


// CControlyEficaciaCapacitacionesView

IMPLEMENT_DYNCREATE(CControlyEficaciaCapacitacionesView, CConectorFormView)

CControlyEficaciaCapacitacionesView::CControlyEficaciaCapacitacionesView()
	: CConectorFormView(CControlyEficaciaCapacitacionesView::IDD)
{

}

CControlyEficaciaCapacitacionesView::~CControlyEficaciaCapacitacionesView()
{
}

void CControlyEficaciaCapacitacionesView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_EPERSONAL, m_EPersonal);
	DDX_Control(pDX, IDC_EEFICACIA, m_EEficacia);
	DDX_Control(pDX, IDC_BUTTON2, m_BCancelar);
	DDX_Control(pDX, IDC_BUTTON1, m_BAceptar);
}

BEGIN_MESSAGE_MAP(CControlyEficaciaCapacitacionesView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CControlyEficaciaCapacitacionesView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BUTTON1, &CControlyEficaciaCapacitacionesView::OnBnClickedAceptar)
	ON_BN_CLICKED(IDC_BUTTON2, &CControlyEficaciaCapacitacionesView::OnBnClickedCancelar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// CControlyEficaciaCapacitacionesView diagnostics

#ifdef _DEBUG
void CControlyEficaciaCapacitacionesView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CControlyEficaciaCapacitacionesView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CControlyEficaciaCapacitacionesView message handlers

void CControlyEficaciaCapacitacionesView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Control y eficacia de capacitación");
	
	m_EObjetivo.InitMultiline();
	m_EPersonal.InitMultiline();
	m_EEficacia.InitMultiline();

	OnBnClickedCancelar();
}

void CControlyEficaciaCapacitacionesView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CControlyEficaciaCapacitacionesView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("capacitacion");

	query+="objetivo";
	query+="personal";
	query+="fecha";
	query+="eficacia";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"),query_capacitacion, this);
}

void CControlyEficaciaCapacitacionesView::OnBnClickedAceptar()
{
	CMyTime tiempo;
	CQuery query("capacitacion");

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["objetivo"]=m_EObjetivo.Text;
	query["personal"]=m_EPersonal.Text;
	query["eficacia"]=m_EEficacia.Text;

	if(m_szCurrentID.IsEmpty()) {

		m_pConector->Query(query.GetInsert());
	} else {

		CString temp;
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}
	OnBnClickedCancelar();
}

void CControlyEficaciaCapacitacionesView::OnBnClickedCancelar()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM capacitacion", query_numero, this);	
}

void CControlyEficaciaCapacitacionesView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EObjetivo.Text="";
	m_EPersonal.Text="";
	m_EEficacia.Text="";
}

LRESULT CControlyEficaciaCapacitacionesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentID=query[0];
			} else if(query.GetID()==query_capacitacion) {

				m_szCurrentID= m_szOldNumero;

				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EObjetivo.Text= query["objetivo"];
				m_EPersonal.Text= query["personal"];
				m_EEficacia.Text= query["eficacia"];
			}
			break;
	}
	return 0;
}