// VerificacionDeCompetenciasView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "VerificacionDeCompetenciasView.h"


// CVerificacionDeCompetenciasView

IMPLEMENT_DYNCREATE(CVerificacionDeCompetenciasView, CConectorFormView)

CVerificacionDeCompetenciasView::CVerificacionDeCompetenciasView()
	: CConectorFormView(CVerificacionDeCompetenciasView::IDD)
{

}

CVerificacionDeCompetenciasView::~CVerificacionDeCompetenciasView()
{
}

void CVerificacionDeCompetenciasView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_ECONTRATO, m_EContrato);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EACTIVIDADES, m_EActividades);
	DDX_Control(pDX, IDC_LREQUISITOS, m_LCRequisitos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_EAUTORIZACION, m_EAutorizacion);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
}

BEGIN_MESSAGE_MAP(CVerificacionDeCompetenciasView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CVerificacionDeCompetenciasView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CVerificacionDeCompetenciasView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CVerificacionDeCompetenciasView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// CVerificacionDeCompetenciasView diagnostics

#ifdef _DEBUG
void CVerificacionDeCompetenciasView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CVerificacionDeCompetenciasView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CVerificacionDeCompetenciasView message handlers

void CVerificacionDeCompetenciasView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Verificación de competencias");

	m_EActividades.InitMultiline();
	m_EObservaciones.InitMultiline();

	m_LCRequisitos.AddColumn("Requisito");
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Descripción"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Evidencias consultadas"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Cumple"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Observaciones"));

	m_LCRequisitos.AddItem("Educación");
	m_LCRequisitos.AddItem("Formación");
	m_LCRequisitos.AddItem("Experiencia");
	m_LCRequisitos.AddItem("Habilidades");

	m_LCRequisitos.AutoSizeColumns();

	OnBnClickedCancel();
}

void CVerificacionDeCompetenciasView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CVerificacionDeCompetenciasView::Clean() {

	m_EContrato.Text="";
	m_ENombre.Text="";
	m_ECargo.Text="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EActividades.Text="";
	m_EObservaciones.Text="";
	m_EAutorizacion.Text="";
	for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {
		for(int j=1; j<m_LCRequisitos.GetColumnCount(); j++) {
			m_LCRequisitos.SetItemText(i, j, "");
		}
		m_LCRequisitos.SetItemData(i, 0);
	}
}

LRESULT CVerificacionDeCompetenciasView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_verficacion) {

				m_szCurrentID= m_szOldNumero;
				m_EContrato.Text=query["contrato"];
				m_ENombre.Text=query["nombre"];
				m_ECargo.Text=query["cargo"];
				m_EActividades.Text=query["actividades"];
				m_EObservaciones.Text=query["observaciones"];
				m_EAutorizacion.Text=query["autorizacion"];
				m_DTFecha.SetTime(CMyTime(query["fecha"]));

				CQuery requisitos("requisito_verificaion");

				requisitos+="id";
				requisitos+="requisito";
				requisitos+="descripcion";
				requisitos+="evidencias";
				requisitos+="cumple";
				requisitos+="observaciones";

				m_pConector->Query(requisitos.GetSelect("verificacion='" +m_szCurrentID +"'"), query_requisitos, this);

			} else if(query.GetID()==query_requisitos) {

				int pos=-1;
				for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {
					if(m_LCRequisitos.GetItemText(i, 0)==query["requisito"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1) {
					pos= m_LCRequisitos.AddItem(query["requisito"]);
				}
				m_LCRequisitos.SetItemText(pos, 1, query["descripcion"]);
				m_LCRequisitos.SetItemText(pos, 2, query["evidencias"]);
				m_LCRequisitos.SetItemText(pos, 3, query["cumple"]);
				m_LCRequisitos.SetItemText(pos, 4, query["observaciones"]);
				m_LCRequisitos.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_requisitos) {
				m_LCRequisitos.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CVerificacionDeCompetenciasView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("verificacion");

	query+="contrato";
	query+="nombre";
	query+="cargo";
	query+="actividades";
	query+="observaciones";
	query+="autorizacion";
	query+="fecha";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"),query_verficacion, this);
}

void CVerificacionDeCompetenciasView::OnBnClickedOk()
{
	CQuery query("verificacion");
	CString temp;
	CMyTime tiempo;
	
	if(m_EContrato.Text.IsEmpty()) {
		
		SetErrorEx(&m_EContrato, "Por favor ingrese un contrato", 2, "verificacioncompetencias");
		return;
	}
	if(m_ENombre.Text.IsEmpty()) {

		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre", 2, "verificacioncompetencias");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {

		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "verificacioncompetencias");
		return;
	}

	query["contrato"]=m_EContrato.Text;
	query["nombre"]=m_ENombre.Text;
	query["cargo"]=m_ECargo.Text;
	query["actividades"]=m_EActividades.Text;
	query["observaciones"]=m_EObservaciones.Text;
	query["autorizacion"]=m_EAutorizacion.Text;
	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {

		CQuery requisitos("requisito_verificaion");

		requisitos["requisito"]=m_LCRequisitos.GetItemText(i, 0);
		requisitos["descripcion"]=m_LCRequisitos.GetItemText(i, 1);
		requisitos["evidencias"]=m_LCRequisitos.GetItemText(i, 2);
		requisitos["cumple"]=m_LCRequisitos.GetItemText(i, 3);
		requisitos["observaciones"]=m_LCRequisitos.GetItemText(i, 4);

		if(m_LCRequisitos.GetItemData(i)) {
			temp.Format("id='%d'", m_LCRequisitos.GetItemData(i));
			m_pConector->Query(requisitos.GetUpdate(temp));
		} else {
			requisitos["verificacion"]=m_szCurrentID;
			m_pConector->Query(requisitos.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CVerificacionDeCompetenciasView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM verificacion", query_numero, this);
}
