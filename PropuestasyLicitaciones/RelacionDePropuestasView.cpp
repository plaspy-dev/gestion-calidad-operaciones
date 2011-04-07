// RelacionDePropuestasView.cpp : implementation file
//

#include "stdafx.h"
# include "PropuestasyLicitaciones.h"
#include "RelacionDePropuestasView.h"


// CRelacionDePropuestasView

IMPLEMENT_DYNCREATE(CRelacionDePropuestasView, CFormViewOrganizationExample17)

CRelacionDePropuestasView::CRelacionDePropuestasView()
	: CFormViewOrganizationExample17(CRelacionDePropuestasView::IDD)
{
	m_dwCurrentID=0;
	SetParametros("RG-EB-MP-100","2","03/03/2010");
}

CRelacionDePropuestasView::~CRelacionDePropuestasView()
{
}

void CRelacionDePropuestasView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_DPUBLICACION, m_DTPublicacion);
	DDX_Control(pDX, IDC_ELUGAR, m_ELugar);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_CUG, m_CBUG);
	DDX_Control(pDX, IDC_ECODIGO, m_ECodigo);
	DDX_Control(pDX, IDC_CPRODUCTO, m_CBProducto);
	DDX_Control(pDX, IDC_ECIUDAD, m_ECiudad);
	DDX_Control(pDX, IDC_EENTIDAD, m_EEntidad);
	DDX_Control(pDX, IDC_EPROCESO, m_EProceso);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_EVPLIEGOS, m_EValorPliego);
	DDX_Control(pDX, IDC_EVAPROXIMADO, m_EValorAproximado);
	DDX_Control(pDX, IDC_ELUGARCIERRE, m_ELugarCierre);
	DDX_Control(pDX, IDC_DFECHACIERRE, m_DTFechaCierre);
	DDX_Control(pDX, IDC_DAPERTURAREAL, m_DTAperturaReal);
	DDX_Control(pDX, IDC_DCIERREREAL, m_DTCierreReal);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_BAGREGAR, m_BAgregar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelar);
	DDX_Control(pDX, IDC_LPROPUESTAS, m_LCPropuestas);
	DDX_Control(pDX, IDC_EEJECUCION, m_EEjecucion);
	DDX_Control(pDX, IDC_DEXPRESIONINTERES, m_DTExpresionInteres);
	DDX_Control(pDX, IDC_DLISTACORTA, m_DTListaCorta);
}

BEGIN_MESSAGE_MAP(CRelacionDePropuestasView, CFormViewOrganizationExample17)
	ON_NOTIFY(NM_KILLFOCUS, IDC_DFECHA, &CRelacionDePropuestasView::OnNMKillfocusDfecha)
	ON_BN_CLICKED(IDC_BAGREGAR, &CRelacionDePropuestasView::OnBnClickedBagregar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CRelacionDePropuestasView::OnBnClickedBcancelar)
	ON_NOTIFY(NM_RCLICK, IDC_LPROPUESTAS, &CRelacionDePropuestasView::OnNMRClickLpropuestas)
	ON_NOTIFY(NM_DBLCLK, IDC_LPROPUESTAS, &CRelacionDePropuestasView::OnNMDblclkLpropuestas)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000,OnEditar)
	ON_COMMAND(2001,OnEliminar)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPROPUESTAS, &CRelacionDePropuestasView::OnLvnKeydownLpropuestas)
END_MESSAGE_MAP()


// CRelacionDePropuestasView diagnostics

#ifdef _DEBUG
void CRelacionDePropuestasView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CRelacionDePropuestasView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG

void CRelacionDePropuestasView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Relación de propuestas");

	m_EObservaciones.InitMultiline();
	m_EObjeto.InitMultiline();

	m_DTFecha.SetFormat("MM/yyyy");

	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("No."), CListCtrlXP::tipocol_numero);
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Fecha publicación"), CListCtrlXP::tipocol_fechahora);
	m_LCPropuestas.AddColumn("Lugar publicación");
	m_LCPropuestas.AddColumn("Tipo");
	m_LCPropuestas.AddColumn("UG");
	m_LCPropuestas.AddColumn("Código");
	m_LCPropuestas.AddColumn("Producto");
	m_LCPropuestas.AddColumn("Ciudad");
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Tiempo ejecución"), CListCtrlXP::tipocol_numero);
	m_LCPropuestas.AddColumn("Entidad");
	m_LCPropuestas.AddColumn("Proceso");
	m_LCPropuestas.AddColumn("Objeto");
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Valor pliego"), CListCtrlXP::tipocol_double);
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Valor aproximado"), CListCtrlXP::tipocol_double);
	m_LCPropuestas.AddColumn("Lugar cierre esperado");
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Fecha cierre esperado"), CListCtrlXP::tipocol_fechahora);
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Fecha expresión de interés"), CListCtrlXP::tipocol_fechahora);
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Fecha lista corta"), CListCtrlXP::tipocol_fechahora);
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Apertura real"), CListCtrlXP::tipocol_fechahora);
	m_LCPropuestas.SetType(m_LCPropuestas.AddColumn("Cierre real"), CListCtrlXP::tipocol_fechahora);
	m_LCPropuestas.AddColumn("Observaciones");

	m_LCPropuestas.AutoSizeColumns();
	m_LCPropuestas.Mensaje="Cargando propuestas";

	CRect rect;
	m_LCPropuestas.GetWindowRect(rect);
	m_LCPropuestas.SetMinSize(CSize (rect.Width(), rect.Height()));
	m_LCPropuestas.SetMaxSize(CSize(-1,-1));

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=18 AND (szReservado IS NULL OR szReservado!=-1)"), query_tipo, this);
	m_pConector->Query(query.GetSelect("nReservado=19 AND (szReservado IS NULL OR szReservado!=-1)"), query_UG, this);
	m_pConector->Query(query.GetSelect("nReservado=20 AND (szReservado IS NULL OR szReservado!=-1)"), query_producto, this);

	m_BAgregar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnNMKillfocusDfecha(NULL, NULL);
}

// CRelacionDePropuestasView message handlers

void CRelacionDePropuestasView::OnNMKillfocusDfecha(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	tiempo.SetDate(tiempo.GetYear(), tiempo.GetMonth(), 1);
	CString temp= tiempo.GetFormatoMysql();
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	m_LCPropuestas.Mensaje="Cargando propuestas";
	CQuery query("propuesta");

	query+="id";
	query+="fecha";
	query+="publicacion";
	query+="lugar";
	query+="tipo";
	query+="UG";
	query+="codigo";
	query+="producto";
	query+="ciudad";
	query+="entidad";
	query+="proceso";
	query+="objeto";
	query+="valorpliego";
	query+="valoraprox";
	query+="ejecucion";
	query+="lugarcierre";
	query+="fechacierre";
	query+="aperturareal";
	query+="cierrereal";
	query+="observaciones";
	query+="expresioninteres";
	query+="listacorta";

	m_pConector->Query(query.GetSelect("fecha='" + temp + "'"), query_propuestas, this);

	if(pResult)
		*pResult = 0;
}

void CRelacionDePropuestasView::OnBnClickedBagregar()
{
	CQuery query("propuesta");
	CMyTime tiempo;
	CString temp;

	if(m_ELugar.Text.IsEmpty()) {

		SetErrorEx(&m_ELugar, "Debe ingresar un lugar de publicación", 2, "relaciondepropuestas");
		return;
	}

	if(m_CBTipo.SelectedIndex==-1) {

		SetErrorEx(&m_CBTipo, "Debe seleccionar un tipo", 2, "relaciondepropuestas");
		return;
	}
	if(m_CBUG.SelectedIndex==-1) {

		SetErrorEx(&m_CBUG, "Debe seleccionar una unidad de gestión", 2, "relaciondepropuestas");
		return;
	}
	if(m_CBProducto.SelectedIndex==-1) {

		SetErrorEx(&m_CBProducto, "Debe seleccionar un producto", 2, "relaciondepropuestas");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	tiempo.SetDate(tiempo.GetYear(), tiempo.GetMonth(), 1);
	query["fecha"]=tiempo.GetFormatoMysql();
	m_DTPublicacion.GetTime(tiempo);
	query["publicacion"]=tiempo.GetFormatoMysql();
	query["lugar"]=m_ELugar.Text;
	temp.Format("%d", m_CBTipo.SelectedData);
	query["tipo"]=temp;
	temp.Format("%d", m_CBUG.SelectedData);
	query["UG"]=temp;
	query["codigo"]=m_ECodigo.Text;
	temp.Format("%d", m_CBProducto.SelectedData);
	query["producto"]=temp;
	query["ciudad"]=m_ECiudad.Text;
	query["entidad"]=m_EEntidad.Text;
	query["proceso"]=m_EProceso.Text;
	query["objeto"]=m_EObjeto.Text;
	query["valorpliego"]=m_EValorPliego.GetNumero();
	query["valoraprox"]=m_EValorAproximado.GetNumero();
	query["ejecucion"]=m_EEjecucion.Text;
	query["lugarcierre"]=m_ELugarCierre.Text;
	m_DTFechaCierre.GetTime(tiempo);
	query["fechacierre"]=tiempo.GetFormatoMysql();
	m_DTAperturaReal.GetTime(tiempo);
	query["aperturareal"]=tiempo.GetFormatoMysql();
	m_DTCierreReal.GetTime(tiempo);
	query["cierrereal"]=tiempo.GetFormatoMysql();
	query["observaciones"]=m_EObservaciones.Text;
	m_DTExpresionInteres.GetTime(tiempo);
	query["expresioninteres"]= tiempo.GetFormatoMysql();
	m_DTListaCorta.GetTime(tiempo);
	query["listacorta"]= tiempo.GetFormatoMysql();

	if(m_dwCurrentID) {

		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		m_pConector->Query(InsertModification(temp));
	} else {
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	}

	OnBnClickedBcancelar();
}

void CRelacionDePropuestasView::OnBnClickedBcancelar()
{
	m_szCurrentNumero="";
	m_dwCurrentID=0;
	m_DTFecha.SetTime(CMyTime(true));
	Clean();
	m_DTFecha.SetFocus();
	m_BAgregar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnNMKillfocusDfecha(NULL, NULL);
}

void CRelacionDePropuestasView::OnNMRClickLpropuestas(NMHDR *pNMHDR, LRESULT *pResult)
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

void CRelacionDePropuestasView::OnNMDblclkLpropuestas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CRelacionDePropuestasView::OnDestroy()
{
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	tiempo.SetDate(tiempo.GetYear(), tiempo.GetMonth(), 1);
	m_szCurrentNumero= tiempo.GetFormatoMysql();
	CFormViewOrganizationExample17::OnDestroy();
}

void CRelacionDePropuestasView::Clean() {

	CMyTime tiempo(true);

	m_DTPublicacion.SetTime(CMyTime(true));
	m_ELugar.Text="";
	m_CBTipo.Text="";
	m_CBUG.Text="";
	m_ECodigo.Text="";
	m_CBProducto.Text="";
	m_ECiudad.Text="";
	m_EEntidad.Text="";
	m_EProceso.Text="";
	m_EObjeto.Text="";
	m_EValorPliego.Text="";
	m_EValorAproximado.Text="";
	m_EEjecucion.Text="";
	m_ELugarCierre.Text="";
	m_EObservaciones.Text="";
	
	tiempo.m_status= COleDateTime::error;
	m_DTFechaCierre.SetTime(tiempo);
	m_DTAperturaReal.SetTime(tiempo);
	m_DTCierreReal.SetTime(tiempo);
	m_DTExpresionInteres.SetTime(tiempo);
	m_DTListaCorta.SetTime(tiempo);
	
	m_LCPropuestas.DeleteAllItems();
	m_LCPropuestas.UpdateSize();
	m_BAgregar.SetWindowText("Agregar");
}

LRESULT CRelacionDePropuestasView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);

	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_propuestas) {

				query["fecha"];
				CString temp;
				temp.Format("%d", m_LCPropuestas.GetItemCount()+1);
				int pos= m_LCPropuestas.AddItem(temp);
				m_LCPropuestas.SetItemData(pos, atoi(query["id"]));
				CMyTime tiempo(query["publicacion"]);
				m_LCPropuestas.Text[pos][1]= tiempo.GetFecha();
				m_LCPropuestas.Text[pos][2]= query["lugar"];
				
				temp= m_CBTipo.Text;
				m_CBTipo.SelectedData= atoi(query["tipo"]);
				m_LCPropuestas.Text[pos][3]= m_CBTipo.Text;
				m_CBTipo.Text=temp;

				temp= m_CBUG.Text;
				m_CBUG.SelectedData= atoi(query["UG"]);
				m_LCPropuestas.Text[pos][4]= m_CBUG.Text;
				m_CBUG.Text= temp;

				m_LCPropuestas.Text[pos][5]= query["codigo"];

				temp= m_CBProducto.Text;
				m_CBProducto.SelectedData= atoi(query["producto"]);
				m_LCPropuestas.Text[pos][6]= m_CBProducto.Text;
				m_CBProducto.Text= temp;
				m_LCPropuestas.Text[pos][7]= query["ciudad"];
				m_LCPropuestas.Text[pos][8]= query["ejecucion"];
				m_LCPropuestas.Text[pos][9]= query["entidad"];
				m_LCPropuestas.Text[pos][10]= query["proceso"];
				m_LCPropuestas.Text[pos][11]= query["objeto"];
				m_LCPropuestas.Text[pos][12]= CEditFloat::GetFormatNumber(query["valorpliego"]);
				m_LCPropuestas.Text[pos][13]= CEditFloat::GetFormatNumber(query["valoraprox"]);
				m_LCPropuestas.Text[pos][14]= query["lugarcierre"];
				tiempo.SetStringDateTime(query["fechacierre"]);
				m_LCPropuestas.Text[pos][15]= tiempo.GetFecha();
				tiempo.SetStringDateTime(query["expresioninteres"]);
				m_LCPropuestas.Text[pos][16]= tiempo.GetFecha();
				tiempo.SetStringDateTime(query["listacorta"]);
				m_LCPropuestas.Text[pos][17]= tiempo.GetFecha();
				tiempo.SetStringDateTime(query["aperturareal"]);
				m_LCPropuestas.Text[pos][18]= tiempo.GetFecha();
				tiempo.SetStringDateTime(query["cierrereal"]);
				m_LCPropuestas.Text[pos][19]= tiempo.GetFecha();
				m_LCPropuestas.Text[pos][20]= query["observaciones"];

			} else if(query.GetID()==query_tipo) {
				m_CBTipo.SetItemData(m_CBTipo.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_UG) {
				m_CBUG.SetItemData(m_CBUG.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_producto) {
				m_CBProducto.SetItemData(m_CBProducto.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_insertar) {
				m_pConector->Query(InsertModification(query[0]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_propuestas) {
				m_LCPropuestas.Mensaje="No se encontraron propuestas";
				m_LCPropuestas.UpdateSize();
			}
			break;
	}
	return 0;
}

void CRelacionDePropuestasView::OnEditar() {
	
	if(m_LCPropuestas.SelectedIndex==-1)
		return;

	int pos= m_LCPropuestas.SelectedIndex;
	CMyTime tiempo;

	m_BAgregar.EnableWindow(m_pUsuario3->CanUpdate(this));
	m_dwCurrentID= m_LCPropuestas.GetItemData(pos);
	tiempo.ParseDateTime(m_LCPropuestas.Text[pos][1]);
	m_DTPublicacion.SetTime(tiempo);
	m_ELugar.Text= m_LCPropuestas.Text[pos][2];
	m_CBTipo.Text= m_LCPropuestas.Text[pos][3];
	m_CBUG.Text= m_LCPropuestas.Text[pos][4];
	m_ECodigo.Text= m_LCPropuestas.Text[pos][5];
	m_CBProducto.Text= m_LCPropuestas.Text[pos][6];
	m_ECiudad.Text= m_LCPropuestas.Text[pos][7];
	m_EEjecucion.Text= m_LCPropuestas.Text[pos][8];
	m_EEntidad.Text= m_LCPropuestas.Text[pos][9];
	m_EProceso.Text= m_LCPropuestas.Text[pos][10];
	m_EObjeto.Text= m_LCPropuestas.Text[pos][11];
	m_EValorPliego.SetNumero(CEditFloat::GetNormal(m_LCPropuestas.Text[pos][12]));
	m_EValorAproximado.SetNumero(CEditFloat::GetNormal(m_LCPropuestas.Text[pos][13]));
	
	m_ELugarCierre.Text= m_LCPropuestas.Text[pos][14];

	tiempo.ParseDateTime(m_LCPropuestas.Text[pos][15]);
	m_DTFechaCierre.SetTime(tiempo);
	tiempo.ParseDateTime(m_LCPropuestas.Text[pos][16]);
	m_DTExpresionInteres.SetTime(tiempo);
	tiempo.ParseDateTime(m_LCPropuestas.Text[pos][17]);
	m_DTListaCorta.SetTime(tiempo);
	tiempo.ParseDateTime(m_LCPropuestas.Text[pos][18]);
	m_DTAperturaReal.SetTime(tiempo);
	tiempo.ParseDateTime(m_LCPropuestas.Text[pos][19]);
	m_DTCierreReal.SetTime(tiempo);
	m_EObservaciones.Text= m_LCPropuestas.Text[pos][20];

	m_BAgregar.SetWindowText("Editar");

	CString temp;
	temp.Format("%d", m_dwCurrentID);
	SetModificacion(temp);
}

void CRelacionDePropuestasView::OnEliminar() {

	if(m_LCPropuestas.SelectedIndex==-1)
		return;
	if(m_LCPropuestas.GetItemData(m_LCPropuestas.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM propuesta WHERE id='%d'", m_LCPropuestas.GetItemData(m_LCPropuestas.SelectedIndex));
		m_pConector->Query(temp);
		temp.Format("%d", m_LCPropuestas.GetItemData(m_LCPropuestas.SelectedIndex));
		m_pConector->Query(InsertModification(temp));
	}
	m_LCPropuestas.DeleteItem(m_LCPropuestas.SelectedIndex);
}

void CRelacionDePropuestasView::OnLvnKeydownLpropuestas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnEliminar();
	*pResult = 0;
}
