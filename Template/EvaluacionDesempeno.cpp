// EvaluacionDesempeno.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "EvaluacionDesempeno.h"


// CEvaluacionDesempeno

IMPLEMENT_DYNCREATE(CEvaluacionDesempeno, CConectorFormView)

CEvaluacionDesempeno::CEvaluacionDesempeno()
	: CConectorFormView(CEvaluacionDesempeno::IDD)
{

}

CEvaluacionDesempeno::~CEvaluacionDesempeno()
{
}

void CEvaluacionDesempeno::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EAREA, m_EArea);
	DDX_Control(pDX, IDC_EEVALUADOR, m_EEvaluador);
	DDX_Control(pDX, IDC_EPERIODO, m_EPeriodo);
	DDX_Control(pDX, IDC_CPRUEBA, m_CPrueba);
	DDX_Control(pDX, IDC_EPROYECTO, m_EProyecto);
	DDX_Control(pDX, IDC_LEVALUACION, m_LCEvaluacion);
	DDX_Control(pDX, IDC_EFORTALEZA, m_EFortalezas);
	DDX_Control(pDX, IDC_EOPORTUNIDADES, m_EOportunidades);
	DDX_Control(pDX, IDC_ECAPACITACION, m_ECapacitacion);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}

BEGIN_MESSAGE_MAP(CEvaluacionDesempeno, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CEvaluacionDesempeno::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CEvaluacionDesempeno::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CEvaluacionDesempeno::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// CEvaluacionDesempeno diagnostics

#ifdef _DEBUG
void CEvaluacionDesempeno::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CEvaluacionDesempeno::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CEvaluacionDesempeno message handlers

void CEvaluacionDesempeno::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Evaluación de desempeño");

	m_EFortalezas.InitMultiline();
	m_EOportunidades.InitMultiline();
	m_ECapacitacion.InitMultiline();
	m_EObservaciones.InitMultiline();

	m_LCEvaluacion.AddColumn("Aspectos a evaluar");
	m_LCEvaluacion.SetEdit(m_LCEvaluacion.AddColumn("Peso"));
	m_LCEvaluacion.SetEdit(m_LCEvaluacion.AddColumn("Valor"));

	m_LCEvaluacion.AutoSizeColumns();
	m_LCEvaluacion.Mensaje="No hay aspectos";


	CQuery query("shared");
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=12 AND (szReservado IS NULL OR szReservado!=-1)"), query_aspectosevaluacion, this);

	OnBnClickedCancel();
}

void CEvaluacionDesempeno::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CEvaluacionDesempeno::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery evaluacion("evaluacion_desempeno");

	evaluacion+="nombre";
	evaluacion+="cargo";
	evaluacion+="area";
	evaluacion+="evaluador";
	evaluacion+="periodo";
	evaluacion+="periododeprueba";
	evaluacion+="proyectoasignado";
	evaluacion+="fortalezas";
	evaluacion+="oportunidades";
	evaluacion+="capacitacion";
	evaluacion+="observaciones";

	m_pConector->Query(evaluacion.GetSelect("id='" + temp + "'"),query_evaluacion, this);
}

void CEvaluacionDesempeno::OnBnClickedOk()
{
	CQuery evaluacion("evaluacion_desempeno");
	CString temp;

	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "Debe ingresar un nombre", 2, "evualacion desempeño");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Debe ingresar un cargo", 2, "evualacion desempeño");
		return;
	}

	evaluacion["nombre"]=m_ENombre.Text;
	evaluacion["cargo"]= m_ECargo.Text;
	evaluacion["area"]=m_EArea.Text;
	evaluacion["evaluador"]=m_EEvaluador.Text;
	evaluacion["periodo"]=m_EPeriodo.Text;
	temp.Format("%d", m_CPrueba.GetCheck());
	evaluacion["periododeprueba"]=temp;
	evaluacion["proyectoasignado"]=m_EProyecto.Text;
	evaluacion["fortalezas"]=m_EFortalezas.Text;
	evaluacion["oportunidades"]=m_EOportunidades.Text;
	evaluacion["capacitacion"]= m_ECapacitacion.Text;
	evaluacion["observaciones"]= m_EObservaciones.Text;
	
	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->Find(evaluacion.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, "Error conectando a la base de datos", 3, "evualacion desempeño");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(evaluacion.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	
	for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) {
		CQuery evaluaciones("aspectosdesempeno");

		evaluaciones["aspecto"]= m_LCEvaluacion.GetItemText(i, 0);
		evaluaciones["peso"]= m_LCEvaluacion.GetItemText(i, 1);
		evaluaciones["valor"]= m_LCEvaluacion.GetItemText(i, 2);

		if(m_LCEvaluacion.GetItemData(i)) {
			temp.Format("id='%d'", m_LCEvaluacion.GetItemData(i));
			m_pConector->Query(evaluaciones.GetUpdate(temp));
		} else {
			evaluaciones["evaluacion"]=m_szCurrentID;
			m_pConector->Query(evaluaciones.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CEvaluacionDesempeno::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szOldNumero="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM evaluacion_desempeno", query_numero, this);	
	Clean();
}

void CEvaluacionDesempeno::Clean()
{
	m_szCurrentID="";
	m_ENombre.Text="";
	m_ECargo.Text="";
	m_EArea.Text="";
	m_EEvaluador.Text="";
	m_EPeriodo.Text="";
	m_CPrueba.SetCheck(0);
	m_EProyecto.Text="";
	m_EFortalezas.Text="";
	m_EOportunidades.Text="";
	m_ECapacitacion.Text="";
	m_EObservaciones.Text="";

	m_LCEvaluacion.DeleteAllItems();
	for(int i=0;i<m_saAspectos.GetCount(); i++)
		m_LCEvaluacion.AddItem(m_saAspectos[i]);
}

LRESULT CEvaluacionDesempeno::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	CMySQLMessage query(lParam);
	
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text = m_szOldNumero= query[0];
			} else if(query.GetID()==query_evaluacion) {

				m_szCurrentID= m_szOldNumero;
				m_ENombre.Text= query["nombre"];
				m_ECargo.Text= query["cargo"];
				m_EArea.Text= query["area"];
				m_EEvaluador.Text= query["evaluador"];
				m_EPeriodo.Text= query["periodo"];
				m_CPrueba.SetCheck(atoi(query["periododeprueba"]));
				m_EProyecto.Text= query["proyectoasignado"];
				m_EFortalezas.Text= query["fortalezas"];
				m_EOportunidades.Text= query["oportunidades"];
				m_ECapacitacion.Text= query["capacitacion"];
				m_EObservaciones.Text= query["observaciones"];

				CQuery evaluaciones("aspectosdesempeno");

				evaluaciones+="id";
				evaluaciones+="aspecto";
				evaluaciones+="peso";
				evaluaciones+="valor";

				m_pConector->Query(evaluaciones.GetSelect("evaluacion='" + m_szCurrentID + "'"), query_aspectos,this);
			} else if(query.GetID()==query_aspectos) {
				CString aspecto=query["aspecto"];
				int pos=-1;
				for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) {
					if(m_LCEvaluacion.GetItemText(i, 0)==aspecto) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCEvaluacion.AddItem(aspecto);
				m_LCEvaluacion.SetItemData(pos, atoi(query["id"]));
				m_LCEvaluacion.SetItemText(pos, 1, query["peso"]);
				m_LCEvaluacion.SetItemText(pos, 2, query["valor"]);
			} else if(query.GetID()==query_aspectosevaluacion) {
				m_saAspectos.Add(query["nombre"]);
				m_LCEvaluacion.AddItem(query["nombre"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_aspectos || query.GetID()==query_aspectosevaluacion) {
				m_LCEvaluacion.AutoSizeColumns();
			}
			break;
	}
	return 0;
}
