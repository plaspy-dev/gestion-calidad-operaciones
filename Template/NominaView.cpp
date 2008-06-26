// NominaView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "NominaView.h"
#include "FiltroDlg.h"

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
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BVER, m_BVerTodas);
}

BEGIN_MESSAGE_MAP(CNominaView, CConectorFormView)
	ON_BN_CLICKED(IDOK, &CNominaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNominaView::OnBnClickedCancel)
	ON_NOTIFY(NM_KILLFOCUS, IDC_DDESDE, &CNominaView::OnNMKillfocusDdesde)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_MESSAGE(WM_LISTANOTIFICACION, OnListaNotificacion)
	ON_BN_CLICKED(IDC_BMENOS, &CNominaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDC_BMAS, &CNominaView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BVER, &CNominaView::OnBnClickedBver)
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
	m_LCNomina.AddColumn("Pensión", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("EPS", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("Neto", CListCtrlXP::tipocol_double);

	m_LCNomina.Mensaje="No hay empleados";
	m_LCNomina.AutoSizeColumns();

	m_LCNomina.SetEdit(0);
	CmEdit *edit= (CmEdit *)m_LCNomina.SetEdit(1);
	edit->ModifyStyle(0, ES_NUMBER);
	edit= (CmEdit *)m_LCNomina.SetEdit(2);
	edit->ModifyStyle(0, ES_NUMBER);
	edit= (CmEdit *)m_LCNomina.SetEdit(3);
	edit->ModifyStyle(0, ES_NUMBER);
	edit= (CmEdit *)m_LCNomina.SetEdit(4);
	edit->ModifyStyle(0, ES_NUMBER);
	edit= (CmEdit *)m_LCNomina.SetEdit(5);
	edit->ModifyStyle(0, ES_NUMBER);
	edit= (CmEdit *)m_LCNomina.SetEdit(6);
	edit->ModifyStyle(0, ES_NUMBER);
	edit= (CmEdit *)m_LCNomina.SetEdit(7);
	edit->ModifyStyle(0, ES_NUMBER);


	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCNomina.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	OnBnClickedCancel();
}

void CNominaView::OnBnClickedOk()
{
	CQuery query("nomina");
	CMyTime tiempo;
	CString temp;

	if(!m_LCNomina.GetItemCount()) {
		SetErrorEx(&m_LCNomina, "Por lo menos ingrese un empleado", 2);
		return;
	}
	m_DTDesde.GetTime(tiempo);
	query["desde"]=tiempo.GetFormatoMysql();
	m_DTHasta.GetTime(tiempo);
	query["hasta"]= tiempo.GetFormatoMysql();
	query["observaciones"]=m_EObservaciones.Text;

	if(m_szCurrentID.IsEmpty()) {

		m_pConector->Query(query.GetInsert());
		m_DTDesde.GetTime(tiempo);
		m_szCurrentID= tiempo.GetFormatoMysql();
	} else {
		m_pConector->Query(query.GetUpdate("desde='" + m_szCurrentID +"'"));
	}
	
	for(int i=0; i<m_LCNomina.GetItemCount(); i++) {
		
		CQuery empleados("empleado_nomina");
		empleados["nombre"]=m_LCNomina.GetItemText(i, 0);
		empleados["valor"]=m_LCNomina.GetItemText(i, 1);
		empleados["retroactividad"]=m_LCNomina.GetItemText(i,2);
		empleados["retencion"]=m_LCNomina.GetItemText(i,3);
		empleados["transporte"]=m_LCNomina.GetItemText(i,4);
		empleados["iss"]=m_LCNomina.GetItemText(i,5);
		empleados["eps"]=m_LCNomina.GetItemText(i,6);
		empleados["neto"]=m_LCNomina.GetItemText(i,7);
		if(m_LCNomina.GetItemData(i)) {

			temp.Format("id='%d'", m_LCNomina.GetItemData(i));
			m_pConector->Query(empleados.GetUpdate(temp));
		} else {
			empleados["nomina"]= m_szCurrentID;
			m_pConector->Query(empleados.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CNominaView::OnBnClickedCancel()
{
	Clean();
	m_szOldTime="";
	m_szCurrentID="";
	m_DTDesde.SetFocus();
}

void CNominaView::Clean() {

	m_szCurrentID="";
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
			if(query.GetID()==query_nomina) {

				m_szCurrentID= query["desde"];
				CMyTime tiempo(m_szCurrentID);
				m_DTDesde.SetTime(tiempo);
				tiempo.SetStringDateTime(query["hasta"]);
				m_DTHasta.SetTime(tiempo);
				m_EObservaciones.Text=query["observaciones"];

				CQuery empleados("empleado_nomina");
				
				empleados+="id";
				empleados+="nombre";
				empleados+="valor";
				empleados+="retroactividad";
				empleados+="retencion";
				empleados+="transporte";
				empleados+="iss";
				empleados+="eps";
				empleados+="neto";
				m_pConector->Query(empleados.GetSelect("nomina='" + m_szCurrentID + "'"), query_empleados, this);
				m_LCNomina.Mensaje="Cargando nómina";

			} else if(query.GetID()==query_empleados) {

				int i= m_LCNomina.AddItem(query["nombre"]);
				m_LCNomina.SetItemText(i, 1, query["valor"]);
				m_LCNomina.SetItemText(i,2, query["retroactividad"]);
				m_LCNomina.SetItemText(i,3,query["retencion"]);
				m_LCNomina.SetItemText(i,4,query["transporte"]);
				m_LCNomina.SetItemText(i,5,query["iss"]);
				m_LCNomina.SetItemText(i,6,query["eps"]);
				m_LCNomina.SetItemText(i,7,query["neto"]);
				m_LCNomina.SetItemData(i, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_empleados) {
				m_LCNomina.AutoSizeColumns();
				m_LCNomina.Mensaje="No se encontraron resultados";
			}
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
	Clean();
	CQuery query("nomina");
	query+="desde";
	query+="hasta";
	query+="observaciones";

	m_pConector->Query(query.GetSelect("desde='" + m_szOldTime + "'"), query_nomina, this);

	*pResult = 0;
}

LRESULT CNominaView::OnListaNotificacion(WPARAM wParam, LPARAM lParam) {

	int total=0;
	CString temp;
	switch(lParam) {
		case 1:
			total=(int) atoi(m_LCNomina.GetItemText(wParam, 1))*0.03875;
			temp.Format("%d",total);
			m_LCNomina.SetItemText(wParam, 5, temp);
			total= (int) atoi(m_LCNomina.GetItemText(wParam, 1))*0.04;
			temp.Format("%d",total);
			m_LCNomina.SetItemText(wParam, 6, temp);
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			total= atoi(m_LCNomina.GetItemText(wParam, 1));
			total+= atoi(m_LCNomina.GetItemText(wParam, 2));
			total-= atoi(m_LCNomina.GetItemText(wParam, 3));
			total+= atoi(m_LCNomina.GetItemText(wParam, 4));
			total-= atoi(m_LCNomina.GetItemText(wParam, 5));
			total-= atoi(m_LCNomina.GetItemText(wParam, 6));
			temp.Format("%d", total);
			m_LCNomina.SetItemText(wParam, 7, temp);
			break;
	}
	return 0;
}

void CNominaView::OnBnClickedBmenos()
{
	if(m_LCNomina.SelectedIndex==-1)
		return;
	if(m_LCNomina.GetItemData(m_LCNomina.SelectedIndex)) {
		CString temp;
		temp.Format("DELETE FROM empleado_nomina WHERE id='%d'", m_LCNomina.GetItemData(m_LCNomina.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCNomina.DeleteItem(m_LCNomina.SelectedIndex);
}

void CNominaView::OnBnClickedBmas()
{
	int pos= m_LCNomina.AddItem("Nuevo");
	CString temp;
	m_LCNomina.EditCampo(0, pos);
}

void CNominaView::OnBnClickedBver()
{
	CFiltroDlg dlg(m_pConector, "SELECT desde,hasta,observaciones FROM nomina ORDER BY desde", "Seleccione una nomina");
	if(dlg.DoModal()==IDOK) {
		CMyTime tiempo(dlg.GetSeleccion());
		m_szOldTime="";
		m_DTDesde.SetTime(tiempo);
		LRESULT resultado;
		OnNMKillfocusDdesde(NULL,&resultado);
	}
}
