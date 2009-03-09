// CuentasPorView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "CuentasPorView.h"
# include "CuentaPorDlg.h"

# define IDC_TCUENTASPOR	1001

// CCuentasPorView

IMPLEMENT_DYNCREATE(CCuentasPorView, CConectorFormView)

CCuentasPorView::CCuentasPorView()
	: CConectorFormView(CCuentasPorView::IDD)
{
	m_dwSelectedItem=0;
}

CCuentasPorView::~CCuentasPorView()
{
}

void CCuentasPorView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCuentasPorView, CConectorFormView)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_TCUENTASPOR, OnDbClickedArbol)
	ON_NOTIFY(NM_RCLICK, IDC_TCUENTASPOR, OnRClickArbol)
	ON_NOTIFY(TLN_ITEMEXPANDING, IDC_TCUENTASPOR, OnExpand)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_TCUENTASPOR, OnColumnClick)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_COMMAND(4200, OnCuentasPorPagar)
	ON_COMMAND(4201, OnCuentasPorCobrar)
	ON_EN_CHANGE(ID_BESPACIO,OnEnChangeBuscar)
	ON_COMMAND(ID_BCANCELAR, OnCancelar)
	ON_UPDATE_COMMAND_UI(ID_BCANCELAR, OnUpdateCancelar)
	ON_COMMAND(ID_BVER, OnVerMenu)
	ON_COMMAND_RANGE(4100, 4102, OnVerChange)
	ON_COMMAND(2001, OnEliminar)
	ON_COMMAND(2000, OnVer)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CCuentasPorView diagnostics

#ifdef _DEBUG
void CCuentasPorView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCuentasPorView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCuentasPorView message handlers

void CCuentasPorView::OnInitialUpdate()
{
	GetDocument()->SetTitle("Cuentas por cobrar y pagar");

	DWORD style= 0x50810000 | WS_VISIBLE;
	style&=~WS_BORDER;
	CRect rect;
	GetClientRect(rect);
	m_TLResultados.Create(style, rect, this,IDC_TCUENTASPOR);

	m_TLResultados.SetStyle
		( 0
		| TLC_TREELIST								// TreeList or List
		| TLC_MULTIPLESELECT						// single or multiple select
		| TLC_SHOWSELACTIVE							// show active column of selected item
		| TLC_SHOWSELALWAYS							// show selected item always
		| TLC_SHOWSELFULLROWS						// show selected item in fullrow mode

		| TLC_HEADER								// show header
		| TLC_HGRID									// show horizonal grid lines
		| TLC_VGRID									// show vertical grid lines
		| TLC_TGRID									// show tree horizonal grid lines ( when HGRID & VGRID )
		| TLC_HGRID_EXT								// show extention horizonal grid lines
		| TLC_VGRID_EXT								// show extention vertical grid lines
		| TLC_HGRID_FULL							// show full horizonal grid lines

		| TLC_TREELINE								// show tree line
		| TLC_ROOTLINE								// show root line
		| TLC_BUTTON								// show expand/collapse button [+]
		);

	// AddAnchor(IDC_TCUENTASPOR, TOP_LEFT, BOTTOM_RIGHT);
	CConectorFormView::OnInitialUpdate();

	if(!m_wndToolBar.CreateEx(AfxGetMainWnd(), TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_HIDE_INPLACE | CBRS_SIZE_DYNAMIC, 
		CRect(0,0,0,0), IDR_TCORRESPONDENCIA+1) ||
		!m_wndToolBar.LoadToolBar(IDR_TCORRESPONDENCIA)) {
			TRACE0("No se pudo crear la barra de herramientas de cuentas\n");
	}
	CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();

	m_wndToolBar.EnableToolTips(true);
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	main->DockControlBar(&m_wndToolBar, AFX_IDW_DOCKBAR_TOP);

	POSITION pos= main->m_listControlBars.GetHeadPosition();
	for (int i=0;i < main->m_listControlBars.GetCount();i++)
	{
		CWnd *handle= (CWnd *)main->m_listControlBars.GetNext(pos);
		if(handle && handle->IsKindOf(RUNTIME_CLASS(CToolBarXP))) {
			m_wndPrincipal= (CToolBarXP *) handle;
			main->DockControlBarLeftOf(&m_wndToolBar,(CToolBar *)handle);
			break;
		}
	}

	// ID_BVER
	m_wndToolBar.SetButtonInfo(0, ID_BVER, TBSTYLE_BUTTON | TBSTYLE_DROPDOWN, 0);
	// ID_BESPACIO es para buscar
	m_wndToolBar.GetItemRect(1, &rect);
	rect.right= rect.left+ 80;
	if(!m_EBuscar.Create(WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | ES_MULTILINE, rect, &m_wndToolBar, ID_BESPACIO)) 
		TRACE("No se pudo crear la caja de busqueda.");
	m_EBuscar.SetFont(CFont::FromHandle ((HFONT)::GetStockObject (DEFAULT_GUI_FONT)));
	m_EBuscar.Mensaje="Buscar";
	m_wndToolBar.SetButtonInfo(1, ID_BESPACIO, TBBS_SEPARATOR, rect.Width());
	// ID_BESPACIO2
	// ID_BCANCELAR
	// ID_BBUSCAR


	m_TLResultados.InsertColumn("Tipo", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Contrato", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Concepto", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Beneficiario", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Valor", TLF_DEFAULT_RIGHT, 100);
	m_TLResultados.SetType(4, CMyListCtrl::tipocol_double);
	m_TLResultados.InsertColumn("Saldo", TLF_DEFAULT_RIGHT, 100);
	m_TLResultados.SetType(5, CMyListCtrl::tipocol_double);
	m_TLResultados.InsertColumn("Vencimiento", TLF_DEFAULT_RIGHT, 100);
	m_TLResultados.SetType(6, CMyListCtrl::tipocol_fechahora);
	
	m_TLResultados.AutosizeColumns();
	m_TLResultados.SetMessageLista("Cargando cuentas");
	m_TLResultados.SetCustomSort();
	m_TLResultados.SetSortColumn(6, true);

	OnColumnClick( NULL, NULL);
}

void CCuentasPorView::OnDestroy()
{
	CConectorFormView::OnDestroy();
}


LRESULT CCuentasPorView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_cuentas) {

				CMyTime fecha(query["vencimiento"]);
				HTREELISTITEM item= NULL;
				switch(m_TLResultados.GetSortedColumn()) {
					case 0:
						{
							CString temp;
							temp= query["tipo"]=="1" ? "CxC" : "CxP";
							item= GetGrupo( "Tipo: " + temp);
						}
						break;
					case 1:
						item= GetGrupo("Contrato: " + query["contrato"]);
						break;
					case 2:
						item= GetGrupo("Concepto: " + query["concepto"]);
						break;
					case 3:
						item= GetGrupo("Beneficiario: " + query["beneficiario"]);
						break;
					case 4:
						item= GetGrupo("Valor: " + CEditFloat::GetFormatNumber(query["valor"]));
						break;
					case 5:
						item= GetGrupo("Saldo: " + CEditFloat::GetFormatNumber(query["saldo"]));
						break;
					case 6:
						item= GetGrupo(fecha);
						break;
				}
				item= m_TLResultados.InsertItem(query["tipo"]=="1" ? "CxC" : "CxP", item);
				m_TLResultados.SetItemData(item, atoi(query["id"]));
				m_TLResultados.SetItemText(item, query["contrato"], 1);
				m_TLResultados.SetItemText(item, query["concepto"], 2);
				m_TLResultados.SetItemText(item, query["beneficiario"], 3);
				m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(query["valor"]), 4);
				m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(query["saldo"]), 5);
				m_TLResultados.SetItemText(item, fecha.GetFecha(), 6);
				if(m_dwSelectedItem==m_TLResultados.GetItemData(item)) 
					m_TLResultados.SelectItem(item);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_cuentas) {
				m_TLResultados.SetMessageLista("No se encontraron cuentas.");
				m_TLResultados.AutosizeColumns();
			}
			break;
	}
	return 0;
}

void CCuentasPorView::OnDbClickedArbol( NMHDR* pNMHDR, LRESULT* pResult) {

	LPNMTREELIST lpnmtl = ( LPNMTREELIST )pNMHDR;
	HTREELISTITEM item = 	lpnmtl->pItem;
	if(!item)
		return;
	OnVer();
	*pResult=0;
}

void CCuentasPorView::OnRClickArbol( NMHDR* pNMHDR, LRESULT* pResult) {

	LPNMTREELIST lpnmtl = ( LPNMTREELIST )pNMHDR;
	HTREELISTITEM item = 	lpnmtl->pItem;

	CNewMenu menu;
	menu.CreatePopupMenu();
	if(m_TLResultados.GetParentItem(item)) {
		menu.AppendMenu(MF_STRING, 2000, "&Abrir");
		menu.AppendMenu(MF_SEPARATOR);
		menu.AppendMenu(MF_STRING, 2001, "&Eliminar");
		menu.AppendMenu(MF_SEPARATOR);
	}

	m_TLResultados.GetMenuContextual(&menu);
	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	*pResult=0;
}

void CCuentasPorView::OnExpand( NMHDR* pNMHDR, LRESULT* pResult) {

	LPNMTREELIST lpnmtl = ( LPNMTREELIST )pNMHDR;
	HTREELISTITEM item = 	lpnmtl->pItem;
	if(!item)
		return;
	*pResult=0;
}

void CCuentasPorView::OnColumnClick( NMHDR* pNMHDR, LRESULT* pResult) {

	CWaitCursor wait;
	m_TLResultados.SetMessageLista("Cargando correspondencia");
	HTREELISTITEM item=m_TLResultados.GetSelectedItem();
	m_dwSelectedItem=0;
	if(item)
		m_dwSelectedItem= m_TLResultados.GetItemData(item);
	m_TLResultados.DeleteAllItems();
	// columna que se ordeno
	CString query,columna,ordenar;
	switch(m_TLResultados.GetSortedColumn()) {
		case 0:
			columna="cuenta.tipo";
			break;
		case 1:
			columna= "cuenta.contrato";
			break;
		case 2:
			columna="cuenta.concepto";
			break;
		case 3:
			columna="cuenta.beneficiario";
			break;
		case 4:
			columna="cuenta.valor";
			break;
		case 5:
			columna="cuenta.saldo";
			break;
		case 6:
			columna="cuenta.vencimiento";
			break;
	}
	if(!m_TLResultados.GetAscendentSort())
		ordenar= "DESC";
	CString toda;
	switch(AfxGetApp()->GetProfileInt("cuentas", "ver", 2)) {
		case 0:
			toda=" AND cuenta.tipo=1 ";
			/*m_TLResultados.SetColumnText(0, "De");
			m_TLResultados.SetColumnText(3, "Recibido");*/
			break;
		case 1:
			toda=" AND cuenta.tipo=0 ";
			/*m_TLResultados.SetColumnText(0, "Para");
			m_TLResultados.SetColumnText(3, "Enviado");*/
			break;
		default:
			/*m_TLResultados.SetColumnText(0, "De/Para");
			m_TLResultados.SetColumnText(3, "Recibido/Enviado");
			m_TLResultados.InsertColumn("Tipo",TLF_DEFAULT_LEFT, 100);*/
			break;
	}
	if(!m_EBuscar.Text.IsEmpty()) {
		toda+=" AND (cuenta.concepto LIKE '%" + m_EBuscar.Text + "%' ";
		toda+=" OR cuenta.beneficiario LIKE '%" + m_EBuscar.Text + "%'";
		toda+=" OR entidades.nombre LIKE '%" + m_EBuscar.Text + "%'";
		toda+=" OR shared.nombre LIKE '%" + m_EBuscar.Text + "%'";
		toda+=") ";
	}

	query= "SELECT cuenta.id AS id,IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central') AS contrato, \
		   cuenta.concepto AS concepto,cuenta.beneficiario AS beneficiario,cuenta.valor AS valor,cuenta.saldo AS saldo,cuenta.vencimiento AS vencimiento, \
		   cuenta.tipo AS tipo FROM cuenta \
		   LEFT JOIN contratos ON (contratos.id=cuenta.contrato) \
		   LEFT JOIN shared ON (shared.id=contratos.unidad) \
		   LEFT JOIN entidades ON (entidades.id=contratos.cliente) \
		   WHERE (cuenta.estado IS NULL OR cuenta.estado!=-1) " + toda + " ORDER BY " + columna + " " + ordenar;

	m_pConector->Query(query, query_cuentas, this);
	if(pResult)
		*pResult=0;
}

void CCuentasPorView::OnFileNew() {

	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 4200, "Cuenta por pagar");
	menu.AppendMenu(MF_STRING, 4201, "Cuenta por cobrar");

	CRect rect;

	m_wndPrincipal->GetItemRect(0, rect);
	m_wndPrincipal->ClientToScreen(rect);

	m_wndPrincipal->SetButtonStyle (0, m_wndPrincipal->GetButtonStyle (0)|TBBS_INDETERMINATE);
	m_wndPrincipal->UpdateWindow();
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, rect.left, rect.bottom, this);
	m_wndPrincipal->SetButtonStyle(0, m_wndPrincipal->GetButtonStyle (0)&~TBBS_INDETERMINATE);
}

void CCuentasPorView::OnCuentasPorPagar() {
	
	CCuentaPorDlg dlg(m_pConector, m_pUsuario3,this, false);
	if(dlg.DoModal()==IDOK)
		OnColumnClick( NULL, NULL);
}

void CCuentasPorView::OnCuentasPorCobrar() {

	CCuentaPorDlg dlg(m_pConector, m_pUsuario3, this);
	if(dlg.DoModal()==IDOK)
		OnColumnClick( NULL, NULL);
}

void CCuentasPorView::OnEnChangeBuscar() {

	OnColumnClick( NULL, NULL);
}

void CCuentasPorView::OnCancelar() {

	m_EBuscar.Text="";
}

void CCuentasPorView::OnUpdateCancelar(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_EBuscar.GetWindowTextLength());
}

void CCuentasPorView::OnVerMenu() {

	CNewMenu menu;
	menu.CreatePopupMenu();

	int estilo= AfxGetApp()->GetProfileInt("cuentas", "ver", 2)==0 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4100, "CxC");
	estilo= AfxGetApp()->GetProfileInt("cuentas", "ver", 2)==1 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4101, "CxP");
	estilo= AfxGetApp()->GetProfileInt("cuentas", "ver", 2)==2 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4102, "Todas");

	CRect rect;

	m_wndToolBar.GetItemRect(0, rect);
	m_wndToolBar.ClientToScreen( rect);

	m_wndToolBar.SetButtonStyle (0, m_wndToolBar.GetButtonStyle (0)|TBBS_INDETERMINATE);
	m_wndToolBar.UpdateWindow();
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, rect.left, rect.bottom, this);
	m_wndToolBar.SetButtonStyle(0, m_wndToolBar.GetButtonStyle (0)&~TBBS_INDETERMINATE);
}

void CCuentasPorView::OnVerChange(UINT id) {

	AfxGetApp()->WriteProfileInt("cuentas", "ver", id-4100);
	OnColumnClick( NULL, NULL);
}

HTREELISTITEM CCuentasPorView::GetGrupo(const CString &texto) {

	HTREELISTITEM item=m_TLResultados.GetRootItem();
	while(item) {
		if(texto.CompareNoCase(m_TLResultados.GetItemText(item))==0) 
			return item;
		item= m_TLResultados.GetNextSiblingItem(item);
	}
	item= m_TLResultados.InsertItem(texto);
	m_TLResultados.SetItemBold(item);
	m_TLResultados.SetItemColor(item,::GetSysColor(COLOR_HIGHLIGHT));
	m_TLResultados.Expand(item,TLE_EXPAND);
	return item;
}

HTREELISTITEM CCuentasPorView::GetGrupo(const CMyTime &tiempo) {

	CString temp;
	CMyTime actual(true);
	COleDateTimeSpan span(actual.GetDayOfWeek()-1, 0,0,0);
	COleDateTime primero= actual-span;
	primero.SetDate(primero.GetYear(), primero.GetMonth(), primero.GetDay());

	if(tiempo>actual) {
		// TODO: cuadrar fechas mañana
		// los dias de la semana
		// la proxima semana
		// proximamente
		temp= "Fecha: Proximamente";
	} else if(primero<=tiempo) { // es de la semana
		if(actual.GetDay()==tiempo.GetDay()) { // es el mismo
			temp= "Fecha: Hoy";
		} else if(actual.GetDay()-1==tiempo.GetDay()) {
			temp= "Fecha: Ayer";
		} else {
			temp= "Fecha: " + tiempo.GetCustomFormat("dddd");
		}
	} else {
		span.SetDateTimeSpan(7, 0,0,0);
		primero-=span;
		if(primero<=tiempo) { // la semana pasada
			temp= "Fecha: La semana pasada";
		} else {
			primero-=span;
			if(primero<=tiempo) {
				temp="Fecha: Hace dos semanas";
			} else {
				primero-=span;
				if(primero<=tiempo) {
					temp="Fecha: Hace tres semanas";
				} else {
					span.SetDateTimeSpan(30,0,0,0);
					primero-=span;
					if(primero<=tiempo) {
						temp="Fecha: El mes pasado";
					} else {
						temp="Fecha: Antiguo";
					}
				}
			}
		}
	}
	return GetGrupo(temp);
}

void CCuentasPorView::OnEliminar() {

	if(!m_pUsuario3->CanDelete(this)){
		MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
		return;
	}
	HTREELISTITEM item= m_TLResultados.GetSelectedItem();
	if(!item)
		return;
	CString temp;
	if(m_TLResultados.GetSelectedCount()==1) 
		temp.Format("¿Esta seguro de eliminar '%s'?", m_TLResultados.GetItemText(item, 1));
	else temp.Format("¿Esta seguro de eliminar estos '%d' Elementos?", m_TLResultados.GetSelectedCount());

	if(MessageBox(temp, NULL, MB_YESNOCANCEL | MB_ICONQUESTION)!=IDYES)
		return;
	while(item) {
		temp.Format("UPDATE cuenta SET estado=-1 WHERE id='%d'", m_TLResultados.GetItemData(item));
		m_TLResultados.DeleteItem(item);
		item= m_TLResultados.GetSelectedItem();
	}
}

void CCuentasPorView::OnVer() {

	HTREELISTITEM item= m_TLResultados.GetSelectedItem();
	if(!item)
		return;
	CString temp;
	temp.Format("%d", m_TLResultados.GetItemData(item));

	bool cobrar=true;
	switch(AfxGetApp()->GetProfileInt("cuentas", "ver", 2)) {
		case 0:
			cobrar=true;
			break;
		case 1:
			cobrar=false;
			break;
		default:
			{
				CString szEnviada= m_TLResultados.GetItemText(item, 0);
				cobrar= szEnviada=="CxC";
			}
			break;
	}

	CCuentaPorDlg dlg(m_pConector, m_pUsuario3, this, cobrar, temp);
	if(dlg.DoModal()==IDOK)
		OnColumnClick( NULL, NULL);
}

void CCuentasPorView::OnSize(UINT nType, int cx, int cy)
{
	CConectorFormView::OnSize(nType, cx, cy);
	if(::IsWindow(m_TLResultados)) {
		m_TLResultados.MoveWindow(5,5,cx-10,cy-10);
	}
}

void CCuentasPorView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	m_wndToolBar.ShowWindow(bActivate ? SW_NORMAL : SW_HIDE);
	CConectorFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}
