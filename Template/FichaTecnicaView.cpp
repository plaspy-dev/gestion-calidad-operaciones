// FichaTecnicaView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "FichaTecnicaView.h"


// CFichaTecnicaView

IMPLEMENT_DYNCREATE(CFichaTecnicaView, CConectorFormView)

CFichaTecnicaView::CFichaTecnicaView()
	: CConectorFormView(CFichaTecnicaView::IDD)
{

}

CFichaTecnicaView::~CFichaTecnicaView()
{
}

void CFichaTecnicaView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ECONTRATO, m_ENumero);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_DINICIO, m_DTInicio);
	DDX_Control(pDX, IDC_DFINAL, m_DTFinal);
	DDX_Control(pDX, IDC_EPLAZO, m_EPlazo);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_EADICION, m_EAdicion);
	DDX_Control(pDX, IDC_EADICION2, m_EAdicion2);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDC_EREPRESENTANTE, m_ERepresentante);
	DDX_Control(pDX, IDC_EDIRECTOR, m_EDirector);
	DDX_Control(pDX, IDC_EINTERVENTOR, m_EInterventor);
	DDX_Control(pDX, IDC_ETELEFONO, m_ETelefono);
	DDX_Control(pDX, IDC_EMAIL, m_EEmail);
	DDX_Control(pDX, IDC_ECELULAR, m_ECelular);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservacionesGeneral);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_ETIEMPOS, m_ETiempo);
	DDX_Control(pDX, IDC_EADICION1, m_ETiempoAdicion1);
	DDX_Control(pDX, IDC_EADICION3, m_ETiempoAdicion2);
	DDX_Control(pDX, IDC_DACTAINICIO, m_DTActaInicio);
	DDX_Control(pDX, IDC_DTERMINACIONINICIAL, m_DTTerminacionInicial);
	DDX_Control(pDX, IDC_DREINICIO, m_DTReinicio);
	DDX_Control(pDX, IDC_DTERMINACIONFINAL, m_DTTerminacionFinal);
	DDX_Control(pDX, IDC_EOBSERVACIONESTIEMPOS, m_ETiemposObservaciones);
	DDX_Control(pDX, IDC_LPOLIZAS, m_LCPolizas);
}

BEGIN_MESSAGE_MAP(CFichaTecnicaView, CConectorFormView)
	ON_BN_CLICKED(IDOK, &CFichaTecnicaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFichaTecnicaView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ECONTRATO, &CFichaTecnicaView::OnEnKillfocusEcontrato)
END_MESSAGE_MAP()


// CFichaTecnicaView diagnostics

#ifdef _DEBUG
void CFichaTecnicaView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CFichaTecnicaView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CFichaTecnicaView message handlers
void CFichaTecnicaView::OnInitialUpdate() {

	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Ficha Técnica");

	m_EObjeto.InitMultiline();
	m_EObservacionesGeneral.InitMultiline();
	m_ETiemposObservaciones.InitMultiline();

	m_LCPolizas.AddColumn("Tipo");
	m_LCPolizas.AddColumn("Aseguradora");
	m_LCPolizas.AddColumn("Desde", CMyListCtrl::tipocol_fechahora);
	m_LCPolizas.AddColumn("Hasta", CMyListCtrl::tipocol_fechahora);

	m_LCPolizas.SetEdit(0);
	m_LCPolizas.SetEdit(1);
	m_LCPolizas.SetDateTimePicker(2, true);
	m_LCPolizas.SetDateTimePicker(3, true);
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCPolizas.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCPolizas.AutoSizeColumns();

	CQuery query("shared");
	query+="id";
	query+="nombre";

	m_pConector->Query(query.GetSelect("nReservado='3' AND (szReservado IS NULL OR szReservado!=-1)"), query_tipos, this);
	OnBnClickedCancel();
}

void CFichaTecnicaView::OnBnClickedOk()
{
	CQuery contrato("contratos");
	CString temp;
	CMyTime tiempo;

	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Debe selecccionar un tipo de contrato.", 2, "ficha tecnica");
		return;
	}
	temp.Format("%d",m_CBTipo.SelectedData);
	contrato["tipo"]=temp;
	contrato["objeto"]=m_EObjeto.Text;
	m_DTInicio.GetTime(tiempo);
	contrato["inicial"]= tiempo.GetFormatoMysql();
	m_DTFinal.GetTime(tiempo);
	contrato["final"]= tiempo.GetFormatoMysql();
	contrato["valor"]= m_EValor.Text;
	
	if(m_szID.IsEmpty()) { // nuevo
		CStringArray valores;
		if(m_pConector->Find(contrato.GetInsert(), this, &valores)<1)
			return;
		m_szID=valores[0];
	} else {
		m_pConector->Query(contrato.GetUpdate("id='" +  m_szID + "'"));
	}

	CQuery detalle("datos_generales_contrato");

	detalle["plazo"]=m_EPlazo.Text;
	detalle["adicion"]=m_EAdicion.Text;
	detalle["adicion2"]=m_EAdicion2.Text;
	detalle["total"]=m_ETotal.Text;
	detalle["representante_legal"]=m_ERepresentante.Text;
	detalle["director"]=m_EDirector.Text;
	detalle["interventor"]=m_EInterventor.Text;
	detalle["telefono"]=m_ETelefono.Text;
	detalle["email"]=m_EEmail.Text;
	detalle["celular"]=m_ECelular.Text;
	detalle["observaciones"]=m_EObservacionesGeneral.Text;

	if(m_szDetalleID.IsEmpty()) {
		detalle["contrato"]= m_szID;
		m_pConector->Query(detalle.GetInsert());
	} else {
		m_pConector->Query(detalle.GetUpdate("contrato='" + m_szID + "'"));
	}
	// insertamos los tiempos
	CQuery tiempos("tiempo_contrato");

	tiempos["tiempos"]=m_ETiempo.Text;
	tiempos["adicion1"]=m_ETiempoAdicion1.Text;
	tiempos["adicion2"]= m_ETiempoAdicion2.Text;
	tiempos["observaciones"]= m_ETiemposObservaciones.Text;
	m_DTActaInicio.GetTime(tiempo);
	tiempos["acta_inicio"]=tiempo.GetFormatoMysql();
	m_DTTerminacionInicial.GetTime(tiempo);
	tiempos["terminacion_inicial"]= tiempo.GetFormatoMysql();
	m_DTReinicio.GetTime(tiempo);
	tiempos["reinicio"]= tiempo.GetFormatoMysql();
	m_DTTerminacionFinal.GetTime(tiempo);
	tiempos["terminacion_final"]= tiempo.GetFormatoMysql();
	
	if(m_szTiemposID.IsEmpty()) {
		tiempos["contrato"]= m_szID;
		m_pConector->Query(tiempos.GetInsert());
	} else {
		m_pConector->Query(tiempos.GetUpdate("contrato='" + m_szID + "'"));
	}

	OnBnClickedCancel();
}

void CFichaTecnicaView::OnBnClickedCancel()
{
	Clean();
	m_szID="";
	m_szDetalleID="";
	m_szTiemposID="";
	m_szNumero="";
	m_szPolizasID="";
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM contratos",query_maxcontrato, this);
	m_LCPolizas.AddItem("Anticipo");
	m_LCPolizas.AddItem("Cumplimiento");
	m_LCPolizas.AddItem("Salarios y Prestaciones");
	m_LCPolizas.AddItem("Calidad");
	m_LCPolizas.AutoSizeColumns();
	SetError(&m_ENumero, "Listo");
}

void CFichaTecnicaView::Clean() {

	m_EObjeto.Text="";
	m_CBTipo.Text="";

	CMyTime tiempo(true);
	m_DTInicio.SetTime(tiempo);
	tiempo.m_status= COleDateTime::error;
	m_DTFinal.SetTime(tiempo);

	m_EPlazo.Text="";
	m_EValor.Text="";
	m_EAdicion.Text="";
	m_EAdicion2.Text="";
	m_ETotal.Text="";
	m_ERepresentante.Text="";
	m_EDirector.Text="";
	m_EInterventor.Text="";
	m_ETelefono.Text="";
	m_EEmail.Text="";
	m_ECelular.Text="";
	m_EObservacionesGeneral.Text="";

	// tiempos
	m_ETiempo.Text="";
	m_ETiempoAdicion1.Text="";
	m_ETiempoAdicion2.Text="";
	m_DTActaInicio.SetTime(tiempo);
	m_DTTerminacionInicial.SetTime(tiempo);
	m_DTReinicio.SetTime(tiempo);
	m_DTTerminacionFinal.SetTime(tiempo);
	m_ETiemposObservaciones.Text="";

	// polizas

	m_LCPolizas.DeleteAllItems();
}

LRESULT CFichaTecnicaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contrato) {

				m_szID=query["id"];
				m_CBTipo.SelectedData= atoi(query["tipo"]);
				m_EObjeto.Text= query["objeto"];
				CMyTime tiempo(query["inicial"]);
				m_DTInicio.SetTime(tiempo);
				tiempo.SetStringDateTime(query["final"]);
				m_DTFinal.SetTime(tiempo);
				m_EValor.Text= query["valor"];
				
				CQuery detalle("datos_generales_contrato");
				detalle+="plazo";
				detalle+="adicion";
				detalle+="adicion2";
				detalle+="total";
				detalle+="representante_legal";
				detalle+="director";
				detalle+="interventor";
				detalle+="telefono";
				detalle+="email";
				detalle+="celular";
				detalle+="observaciones";
				
				m_pConector->Query(detalle.GetSelect("contrato='" +  m_szID + "'"), query_detalle, this);
				CQuery tiempos("tiempo_contrato");

				tiempos+="tiempos";
				tiempos+="acta_inicio";
				tiempos+="terminacion_inicial";
				tiempos+="reinicio";
				tiempos+="adicion1";
				tiempos+="adicion2";
				tiempos+="terminacion_final";
				tiempos+="observaciones";

				m_pConector->Query(tiempos.GetSelect("contrato='" +  m_szID + "'"), query_tiempos, this);

				CQuery polizas("poliza_contrato");

				polizas+="id";
				polizas+="tipo";
				polizas+="aseguradora";
				polizas+="desde";
				polizas+="hasta";

				m_LCPolizas.DeleteAllItems();
				m_LCPolizas.Mensaje="Cargando polizas";

				m_pConector->Query(polizas.GetSelect("contrato='" +  m_szID + "'"), query_polizas, this);

			} else if(query.GetID()==query_maxcontrato) {
				m_szDetalleID="";
				m_szTiemposID="";
				m_szPolizasID="";
				m_szID="";
				m_ENumero.Text=m_szNumero=query[0];
				m_ENumero.SetSel(0,-1);
			} else if(query.GetID()==query_tipos) {
				m_CBTipo.SetItemData(m_CBTipo.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_detalle) {

				m_szDetalleID= m_szID;
				m_EPlazo.Text=query["plazo"];
				m_EAdicion.Text=query["adicion"];
				m_EAdicion2.Text=query["adicion2"];
				m_ETotal.Text=query["total"];
				m_ERepresentante.Text=query["representante_legal"];
				m_EDirector.Text=query["director"];
				m_EInterventor.Text=query["interventor"];
				m_ETelefono.Text=query["telefono"];
				m_EEmail.Text= query["email"];
				m_ECelular.Text= query["celular"];
				m_EObservacionesGeneral.Text= query["observaciones"];
			} else if(query.GetID()==query_tiempos) {
				
				m_szTiemposID= m_szID;

				m_ETiempo.Text=query["tiempos"];
				m_ETiempoAdicion1.Text=query["adicion1"];
				m_ETiempoAdicion2.Text=query["adicion2"];
				m_ETiemposObservaciones.Text=query["observaciones"];

				CMyTime tiempo(query["acta_inicio"]);

				m_DTActaInicio.SetTime(tiempo);
				tiempo.SetStringDateTime(query["terminacion_inicial"]);
				m_DTTerminacionInicial.SetTime(tiempo);
				tiempo.SetStringDateTime(query["reinicio"]);
				m_DTReinicio.SetTime(tiempo);
				tiempo.SetStringDateTime(query["terminacion_final"]);
				m_DTTerminacionFinal.SetTime(tiempo);
			} else if(query.GetID()==query_polizas) {
				m_szPolizasID= m_szID;

				int pos= m_LCPolizas.AddItem(query["tipo"]);
				m_LCPolizas.SetItemData(pos, atoi(query["id"]));
				m_LCPolizas.SetItemText(pos, 1, query["aseguradora"]);
				m_LCPolizas.SetItemText(pos, 2, query["desde"]);
				m_LCPolizas.SetItemText(pos, 3, query["hasta"]);
			}
			break;
		case QUERY_EMPTY:
			if(query.GetID()==query_contrato) {
				OnBnClickedCancel();
			}
			break;
		case THREAD_END:
			if(query.GetID()==query_polizas) {
				m_LCPolizas.AutoSizeColumns();
				m_LCPolizas.Mensaje="No se encontraron polizas.";
			}
			break;
	}
	return 0;
}
void CFichaTecnicaView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CFichaTecnicaView::OnEnKillfocusEcontrato()
{
	CString temp= m_ENumero.Text;
	if(temp==m_szNumero || temp.IsEmpty())
		return;
	m_szNumero= temp;

	CQuery query("contratos");

	query+="id";
	query+="tipo";
	query+="objeto";
	query+="inicial";
	query+="final";
	query+="valor";
	m_pConector->Query(query.GetSelect("id=" + m_szNumero), query_contrato, this);
}
