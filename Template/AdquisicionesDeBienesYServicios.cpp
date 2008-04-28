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
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCElementos.SetImageList(&m_imageList2,LVSIL_SMALL);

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
	CString temp=m_CBProveedor.Text;
	for(int i=0; i<m_LCElementos.GetColumnCount(); i++) {
		char texto[1024];
		LVCOLUMN col;
		col.mask=LVCF_TEXT;
		col.cchTextMax= 1024;
		col.pszText= texto;
		m_LCElementos.GetColumn(i, &col);
		if(temp==col.pszText) {
			m_LCElementos.DeleteColumn(i);
			m_BAgregarProveedor.SetWindowText("Agregar");
			return;
		}
	}
	m_LCElementos.SetEdit(m_LCElementos.AddColumn(m_CBProveedor.Text));
	m_CBProveedor.Text="";
	m_CBProveedor.SetFocus();
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBagregarbien()
{
	if(m_EBien.Text.IsEmpty()) {
		SetErrorEx(&m_EBien, "Debe ingresar un bien o servicio", 2, "bienes y servicios");
		return;
	}
	int pos=0;
	for(int i=0; m_LCElementos.GetItemCount(); i++) {
		pos=i;
		if(m_LCElementos.GetItemData(i)==-1) {
			break;
		}
	}
	m_LCElementos.InsertItem(pos, m_EBien.Text);
	m_EBien.Text="";
	m_EBien.SetFocus();
}

void CAdquisicionesDeBienesYServicios::OnBnClickedOk()
{
	CQuery query("adquisicion");
	CStringArray valores;
	CString temp;
	CMyTime tiempo;


	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["observaciones"]=m_EObservaciones.Text;

	if(m_szCurrentID.IsEmpty()) {

		m_pConector->Find(query.GetInsert(), this, &valores);
		m_szCurrentID=valores[0];
	} else {
		m_pConector->Query(query.GetUpdate("id='" + m_szCurrentID +"'"));
	}

	int i=0;
	for(i=0; i<m_LCElementos.GetItemCount(); i++) {
		if(m_LCElementos.GetItemData(i)==-1) // este es el separador
			break;
		CQuery descripcion("descripcion_adquisicion");
		CString id;
		descripcion["adquisicion"]= m_szCurrentID;
		descripcion["descripcion"]= m_LCElementos.GetItemText(i, 0);
		
		DWORD_PTR data=m_LCElementos.GetItemData(i);
		if(data) {
			id.Format("%d", data);
			temp.Format("id='%d'", data);
			m_pConector->Query(descripcion.GetUpdate(temp));
		} else {
			m_pConector->Find(descripcion.GetInsert(), this, &valores);
			id=valores[0];
		}

		for(int j=1; j<m_LCElementos.GetColumnCount(); j++) {
			
			CQuery proveedores("proveedor_adquisicion");

			proveedores["descripcion_adquisicion"]=id;
			char texto[1024];
			LVCOLUMN col;
			col.mask=LVCF_TEXT;
			col.cchTextMax= 1024;
			col.pszText= texto;
			m_LCElementos.GetColumn(j, &col);
			int pos= m_CBProveedor.FindStringExact(-1, texto);
			temp.Format("%d", m_CBProveedor.GetItemData(pos));
			proveedores["proveedor"]=temp;
			proveedores["oferta"]= m_LCElementos.GetItemText(i, j);

			temp.Format("descripcion_adquisicion='%s' AND proveedor='%d'", id, m_CBProveedor.GetItemData(pos));
			m_pConector->Query(proveedores.GetUpdate(temp));
			temp= proveedores.GetInsert();
			temp.Replace("INSERT INTO ", "INSERT IGNORE INTO ");
			m_pConector->Query(temp);
		}
	}

	for(i++; i<m_LCElementos.GetItemCount(); i++) {

		CQuery descripcion("caracteristicas_proveedor_adquisicion");
		descripcion["adquisicion"]=m_szCurrentID;
		descripcion["objeto"]= m_LCElementos.GetItemText(i, 0);

		for(int j=1; j<m_LCElementos.GetColumnCount(); j++) {
			
			char texto[1024];
			LVCOLUMN col;
			col.mask=LVCF_TEXT;
			col.cchTextMax= 1024;
			col.pszText= texto;
			m_LCElementos.GetColumn(j, &col);
			int pos= m_CBProveedor.FindStringExact(-1, texto);
			temp.Format("%d", m_CBProveedor.GetItemData(pos));
			descripcion["proveedor"]=temp;
			descripcion["resultado"]= m_LCElementos.GetItemText(i, j);

			temp.Format("adquisicion='%s' AND proveedor='%d' AND objeto='%s'", m_szCurrentID, m_CBProveedor.GetItemData(pos), m_LCElementos.GetItemText(i, 0));
			m_pConector->Query(descripcion.GetUpdate(temp));
			temp= descripcion.GetInsert();
			temp.Replace("INSERT INTO ", "INSERT IGNORE INTO ");
			m_pConector->Query(temp);
		}
	}

	OnBnClickedCancel();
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
	m_LCElementos.AddItem("Tiempo de entrega");	
	m_LCElementos.AddItem("Garantia");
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

int CAdquisicionesDeBienesYServicios::GetProveedor(int proveedor) {
	
	int oldindex= m_CBProveedor.SelectedIndex;
	m_CBProveedor.SelectedData=proveedor;
	int col=-1;

	if(m_CBProveedor.SelectedIndex==-1) {
		m_CBProveedor.SelectedIndex=oldindex;
		return col;
	}
	CString szProveedor=m_CBProveedor.Text;

	for(int j=1; j<m_LCElementos.GetColumnCount(); j++) {
			
		char texto[1024];
		LVCOLUMN columna;
		columna.mask=LVCF_TEXT;
		columna.cchTextMax= 1024;
		columna.pszText= texto;
		m_LCElementos.GetColumn(j, &columna);
		if(szProveedor==texto) {
			col=j;
			break;
		}
	}
	if(col==-1) {
		col= m_LCElementos.AddColumn(szProveedor);
		m_LCElementos.AutoSizeColumns();
	}
	m_CBProveedor.SelectedIndex=oldindex;
	return col;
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

				CQuery descripcion("descripcion_adquisicion");
				descripcion+="id";
				descripcion+="descripcion";
				m_pConector->Query(descripcion.GetSelect("adquisicion='" + m_szCurrentID + "'"), query_descripcion, this);

				CQuery caracteristicas("caracteristicas_proveedor_adquisicion");
				
				caracteristicas+="objeto";
				caracteristicas+="proveedor";
				caracteristicas+="resultado";

				m_pConector->Query(caracteristicas.GetSelect("adquisicion='" + m_szCurrentID + "'"),query_caracteristicas, this);
				
			} else if(query.GetID()==query_descripcion) {

				int i;
				for(i=0; i<m_LCElementos.GetItemCount(); i++) {
					if(m_LCElementos.GetItemData(i)==-1)
						break;
				}
				m_LCElementos.InsertItem(i, query["descripcion"]);
				m_LCElementos.SetItemData(i, atoi(query["id"]));

				CQuery proveedores("proveedor_adquisicion");

				proveedores+="descripcion_adquisicion";
				proveedores+="proveedor";
				proveedores+="oferta";
				
				m_pConector->Query(proveedores.GetSelect("descripcion_adquisicion='" + query["id"] + "'"), query_proveedor, this);
			} else if(query.GetID()==query_proveedor) {
				
				int pos=-1;
				for(int i=0; i<m_LCElementos.GetItemCount(); i++) {
					if(m_LCElementos.GetItemData(i)==atoi(query["descripcion_adquisicion"])) {
						pos=i;
						break;
					}
				}
				if(pos!=-1) {
					int col= GetProveedor(atoi(query["proveedor"]));
					if(col!=-1) 
						m_LCElementos.SetItemText(pos, col, query["oferta"]);
				}
			} else if(query.GetID()==query_caracteristicas) {

				int pos=-1;
				for(int i=0; i<m_LCElementos.GetItemCount(); i++) {
					if(m_LCElementos.GetItemData(i))
						continue;
					if(m_LCElementos.GetItemText(i, 0)==query["objeto"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCElementos.AddItem(query["objeto"]);
				int col= GetProveedor(atoi(query["proveedor"]));
				if(col!=-1) 
					m_LCElementos.SetItemText(pos, col, query["resultado"]);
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
		CString temp;
		m_CBProveedor.GetLBText(m_CBProveedor.SelectedIndex, temp);
		for(int i=0; i<m_LCElementos.GetColumnCount(); i++) {
			char texto[1024];
			LVCOLUMN col;
			col.mask=LVCF_TEXT;
			col.cchTextMax= 1024;
			col.pszText= texto;
			m_LCElementos.GetColumn(i, &col);
			if(temp==texto) {
				m_BAgregarProveedor.SetWindowText("Quitar");
				return;
			}
		}
		m_BAgregarProveedor.SetWindowText("Agregar");
	}
}
