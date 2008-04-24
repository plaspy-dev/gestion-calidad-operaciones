// CAdquisicionesDeBienesYServicios.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "AdquisicionesDeBienesYServicios.h"


// CAdquisicionesDeBienesYServicios

IMPLEMENT_DYNCREATE(CAdquisicionesDeBienesYServicios, CConectorFormView)

CAdquisicionesDeBienesYServicios::CAdquisicionesDeBienesYServicios()
	: CConectorFormView(CAdquisicionesDeBienesYServicios::IDD)
{

}

CAdquisicionesDeBienesYServicios::~CAdquisicionesDeBienesYServicios()
{
}

void CAdquisicionesDeBienesYServicios::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CPROVEEDOR, m_CBProveedor);
	DDX_Control(pDX, IDC_BAGREGARPROVEEDOR, m_BAgregarProveedor);
	DDX_Control(pDX, IDC_EBIEN, m_EBien);
	DDX_Control(pDX, IDC_BAGREGARBIEN, m_BAgregarBien);
	DDX_Control(pDX, IDC_LBIENESYSERVICIOS, m_LCElementos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}

BEGIN_MESSAGE_MAP(CAdquisicionesDeBienesYServicios, CConectorFormView)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CAdquisicionesDeBienesYServicios::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BAGREGARPROVEEDOR, &CAdquisicionesDeBienesYServicios::OnBnClickedBagregarproveedor)
	ON_BN_CLICKED(IDC_BAGREGARBIEN, &CAdquisicionesDeBienesYServicios::OnBnClickedBagregarbien)
	ON_BN_CLICKED(IDOK, &CAdquisicionesDeBienesYServicios::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAdquisicionesDeBienesYServicios::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_CBN_SELCHANGE(IDC_CPROVEEDOR, &CAdquisicionesDeBienesYServicios::OnCbnSelchangeCproveedor)
END_MESSAGE_MAP()


// CAdquisicionesDeBienesYServicios diagnostics

#ifdef _DEBUG
void CAdquisicionesDeBienesYServicios::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CAdquisicionesDeBienesYServicios::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CAdquisicionesDeBienesYServicios message handlers

void CAdquisicionesDeBienesYServicios::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Adquisición de bienes y servicios");

	m_LCElementos.AddColumn("Bien o servicio");
	m_EObservaciones.Mensaje="Observaciones";
	m_EObservaciones.InitMultiline();

	CQuery query("proveedores");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_proveedores, this);

	OnBnClickedCancel();
}

void CAdquisicionesDeBienesYServicios::OnEnKillfocusEnumero()
{
	CString temp=m_ENumero.Text;
	if(temp.IsEmpty() || m_szCurrentNumero==temp)
		return;
	m_szCurrentNumero=temp;

	CQuery query("adquisicion");
	query+="fecha";
	query+="observaciones";
	
	m_pConector->Query(query.GetSelect("id='" +temp +"'"), query_adquisicion, this);
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBagregarproveedor()
{
	if(m_CBProveedor.SelectedIndex==-1) {
		SetErrorEx(&m_CBProveedor, "Debe seleccionar un proveedor", 2, "bienes y servicios");
		return;
	}
	m_LCElementos.SetEdit(m_LCElementos.AddColumn(m_CBProveedor.Text));
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBagregarbien()
{
	if(m_EBien.Text.IsEmpty()) {
		SetErrorEx(&m_EBien, "Debe ingresar un bien o servicio", 2, "bienes y servicios");
		return;
	}
	int pos=0;
	for(int i=0; i<m_LCElementos.GetItemCount(); i++) {
		pos=i;
		if(m_LCElementos.GetItemData(i)==-1) {
			break;
		}
	}
	m_LCElementos.InsertItem(pos, m_EBien.Text);
}

void CAdquisicionesDeBienesYServicios::OnBnClickedOk()
{
	
}

void CAdquisicionesDeBienesYServicios::Clean() {

	m_szCurrentID="";
	m_EObservaciones.Text="";
	m_CBProveedor.Text="";
	m_EBien.Text="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);

	m_LCElementos.DeleteAllItems();
	while(m_LCElementos.GetColumnCount()>1) 
		m_LCElementos.DeleteColumn(1);

	m_LCElementos.SetItemData(m_LCElementos.AddItem("---"), -1);
	m_LCElementos.SetItemData(m_LCElementos.AddItem("---"), -1);
	m_LCElementos.AddItem("Tiempo de entrega");	
	m_LCElementos.AddItem("Garantia");
	m_LCElementos.AddItem("Forma de pago");
	m_LCElementos.AddItem("Valor final");
	m_LCElementos.AddItem("Forma de pago");
	m_LCElementos.AddItem("Experiencia");
}

void CAdquisicionesDeBienesYServicios::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM adquisicion", query_numero, this);
}

LRESULT CAdquisicionesDeBienesYServicios::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szCurrentNumero = query[0];
			} else if(query.GetID()==query_adquisicion) {
				m_szCurrentID= m_szCurrentNumero;
				CMyTime tiempo(query["fecha"]);
				m_EObservaciones.Text= query["observaciones"];
				m_DTFecha.SetTime(tiempo);
			} else if(query.GetID()==query_proveedores) {
				m_CBProveedor.SetItemData(m_CBProveedor.AddString(query["nombre"]), atoi(query["id"]));
			}
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

void CAdquisicionesDeBienesYServicios::OnCbnSelchangeCproveedor()
{
	if(m_CBProveedor.SelectedIndex!=-1) {
		CString temp=m_CBProveedor.Text;

	}
}
