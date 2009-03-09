// CorrespondenciaRecibidaView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "CorrespondenciaRecibidaView.h"
# include "correspondenciadlg.h"

# define IDC_TREERECIBIDOS			1001

// CCorrespondenciaRecibidaView

IMPLEMENT_DYNCREATE(CCorrespondenciaRecibidaView, CConectorFormView)

CCorrespondenciaRecibidaView::CCorrespondenciaRecibidaView() : CConectorFormView(CCorrespondenciaRecibidaView::IDD)
{
	m_dwSelectedItem=0;
}

CCorrespondenciaRecibidaView::~CCorrespondenciaRecibidaView()
{
}

void CCorrespondenciaRecibidaView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCorrespondenciaRecibidaView, CConectorFormView)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_TREERECIBIDOS, OnDbClickedArbol)
	ON_NOTIFY(NM_RCLICK, IDC_TREERECIBIDOS, OnRClickArbol)
	ON_NOTIFY(TLN_ITEMEXPANDING, IDC_TREERECIBIDOS, OnExpand)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_TREERECIBIDOS, OnColumnClick)
	ON_COMMAND(2000, OnVer)
	ON_COMMAND(2001, OnEliminar)
	ON_COMMAND(2002, OnResponder)
	ON_COMMAND(ID_BVER, OnVerMenu)
	ON_COMMAND_RANGE(4100, 4102, OnVerChange)
	ON_COMMAND_RANGE(4200, 4201, OnNuevaCorrespondencia)
	ON_EN_CHANGE(ID_BESPACIO,OnEnChangeBuscar)
	ON_UPDATE_COMMAND_UI(ID_BCANCELAR, OnUpdateCancelar)
	ON_COMMAND(ID_BCANCELAR, OnCancelar)
	ON_COMMAND(ID_FILE_NEW, &CCorrespondenciaRecibidaView::OnFileNew)
	ON_WM_SIZE()
	ON_WM_DESTROY()
	// combo box usuarios
	ON_CBN_KILLFOCUS(ID_BCUSUARIOS, OnCbUsuarioKillFocus)
	ON_COMMAND(ID_BSELECCIONAR, OnCbUsuarioKillFocus)
	ON_UPDATE_COMMAND_UI(ID_BSELECCIONAR, OnUpdateSeleccionar)
END_MESSAGE_MAP()


// CCorrespondenciaRecibidaView diagnostics

#ifdef _DEBUG
void CCorrespondenciaRecibidaView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCorrespondenciaRecibidaView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCorrespondenciaRecibidaView message handlers

void CCorrespondenciaRecibidaView::OnInitialUpdate()
{
	GetDocument()->SetTitle("Correspondencia");

	DWORD style= 0x50810000 | WS_VISIBLE;
	style&=~WS_BORDER;
	CRect rect;
	GetClientRect(rect);
	m_TLResultados.Create(style, rect, this,IDC_TREERECIBIDOS);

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

	// AddAnchor(IDC_TREERECIBIDOS, TOP_LEFT, BOTTOM_RIGHT);
	CConectorFormView::OnInitialUpdate();

	if(!m_wndToolBar.CreateEx(AfxGetMainWnd(), TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
			| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_HIDE_INPLACE | CBRS_SIZE_DYNAMIC, 
			CRect(0,0,0,0), IDR_TCORRESPONDENCIA) ||
			!m_wndToolBar.LoadToolBar(IDR_TCORRESPONDENCIA)) {
				TRACE0("No se pudo crear la barra de herramientas de correspondencia\n");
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
	// comenzamos a construir los controles de la barra de herramientas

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
	
	m_wndToolBar.GetItemRect(5, &rect);
	rect.right= rect.left+ 50;
	if(!m_SUsuario.Create("Usuario", WS_VISIBLE | SS_CENTERIMAGE /*| WS_CHILD*/, rect, &m_wndToolBar, ID_BUSUARIO))
		return ;
	m_wndToolBar.SetButtonInfo(5, ID_BUSUARIO, TBBS_SEPARATOR, rect.Width());
	m_SUsuario.SetFont(CFont::FromHandle ((HFONT)::GetStockObject (DEFAULT_GUI_FONT)));

	// combobox
	m_wndToolBar.GetItemRect(6, &rect);
	rect.right= rect.left+ 120;
	if(!m_CBUsuarios.Create(CBS_DROPDOWN|WS_VISIBLE|WS_TABSTOP|WS_VSCROLL,rect, &m_wndToolBar, ID_BCUSUARIOS))
		return;
	m_CBUsuarios.SetWindowText("Cargando...");
	m_CBUsuarios.EnableWindow(false);
	m_wndToolBar.SetButtonInfo(6, ID_BCUSUARIOS, TBBS_SEPARATOR, rect.Width());


	m_TLResultados.InsertColumn("De/Para", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Asunto", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Contrato", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Recibido/Enviado", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Repuesta", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Recibida", TLF_DEFAULT_LEFT, 100);

	m_TLResultados.AutosizeColumns();
	m_TLResultados.SetMessageLista("Cargando correspondencia");
	m_TLResultados.SetCustomSort();
	m_TLResultados.SetSortColumn(3, false);

	m_pConector->Query("SELECT id,nombre FROM usuario WHERE estado IS NULL OR estado!=-1", query_usuarios, this);

	OnColumnClick( NULL, NULL);
}

void CCorrespondenciaRecibidaView::OnVerChange(UINT id) {

	AfxGetApp()->WriteProfileInt("correspondencia", "ver", id-4100);
	OnColumnClick( NULL, NULL);
}

void CCorrespondenciaRecibidaView::OnEnChangeBuscar() {

	OnColumnClick( NULL, NULL);
}

void CCorrespondenciaRecibidaView::OnCancelar() {
	
	m_EBuscar.Text="";
}

void CCorrespondenciaRecibidaView::OnUpdateCancelar(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_EBuscar.GetWindowTextLength());
}

void CCorrespondenciaRecibidaView::OnVerMenu() {

	CNewMenu menu;
	menu.CreatePopupMenu();

	int estilo= AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)==0 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4100, "Recibida");
	estilo= AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)==1 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4101, "Enviada");
	estilo= AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)==2 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4102, "Toda");

	CRect rect;
	
	m_wndToolBar.GetItemRect(0, rect);
	m_wndToolBar.ClientToScreen( rect);

	m_wndToolBar.SetButtonStyle (0, m_wndToolBar.GetButtonStyle (0)|TBBS_INDETERMINATE);
	m_wndToolBar.UpdateWindow();
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, rect.left, rect.bottom, this);
	m_wndToolBar.SetButtonStyle(0, m_wndToolBar.GetButtonStyle (0)&~TBBS_INDETERMINATE);
}

HTREELISTITEM CCorrespondenciaRecibidaView::GetGrupo(const CString &texto) {

	HTREELISTITEM item=m_TLResultados.GetRootItem();
	while(item) {
		if(texto.Compare(m_TLResultados.GetItemText(item))==0) 
			return item;
		item= m_TLResultados.GetNextSiblingItem(item);
	}
	item= m_TLResultados.InsertItem(texto);
	m_TLResultados.SetItemBold(item);
	m_TLResultados.SetItemColor(item,::GetSysColor(COLOR_HIGHLIGHT));
	m_TLResultados.Expand(item,TLE_EXPAND);
	return item;
}

HTREELISTITEM CCorrespondenciaRecibidaView::GetGrupo(const CMyTime &tiempo) {

	CString temp;
	CMyTime actual(true);
	COleDateTimeSpan span(actual.GetDayOfWeek()-1, 0,0,0);
	COleDateTime primero= actual-span;
	primero.SetDate(primero.GetYear(), primero.GetMonth(), primero.GetDay());
	if(primero<=tiempo) { // es de la semana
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

LRESULT CCorrespondenciaRecibidaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_correspondencia) {
				
				CMyTime fecha(query["fecha"]);
				CMyTime respuesta(query["repuesta"]);
				HTREELISTITEM item= NULL;
				switch(m_TLResultados.GetSortedColumn()) {
					case 0:
						{
							CString temp;
							temp= m_TLResultados.GetColumnText(0);
							item= GetGrupo( temp + ": " + query["destinatario"]);
						}
						break;
					case 1:
						item= GetGrupo("Asunto: " + query["titulo"]);
						break;
					case 2:
						item= GetGrupo("Contrato: " + query["contrato"]);
						break;
					case 3:
						item= GetGrupo(fecha);
						break;
					case 4:
						item= GetGrupo(respuesta);
						break;
					case 5:
						{
							CString temp= query["estado"]=="1" ? "Si" : "No";
							item= GetGrupo(temp);
						}
						break;
					case 6:
						{
							CString temp= query["enviada"].IsEmpty() ? "Recibida" : "Enviada";
							item= GetGrupo(temp);
						}
						break;
				}
				item= m_TLResultados.InsertItem(query["destinatario"], item);
				m_TLResultados.SetItemData(item, atoi(query["id"]));
				m_TLResultados.SetItemText(item, query["titulo"], 1);
				m_TLResultados.SetItemText(item, query["contrato"], 2);
				m_TLResultados.SetItemText(item, fecha.GetFecha(true), 3);
				m_TLResultados.SetItemText(item, respuesta.GetFecha(), 4);
				m_TLResultados.SetItemText(item, query["estado"]=="1" ? "Si" : "No", 5);
				m_TLResultados.SetItemText(item, query["enviada"].IsEmpty() ? "Recibida" : "Enviada", 6);
				m_TLResultados.SetItemBold(item, query["estado"].IsEmpty());
				if(m_dwSelectedItem==m_TLResultados.GetItemData(item)) 
					m_TLResultados.SelectItem(item);
			} else if(query.GetID()==query_usuarios) {
				m_CBUsuarios.SetItemData(m_CBUsuarios.AddString(query["nombre"]), atoi(query["id"]));
			}
			break;
		case THREAD_END:
			if(query.GetID()==query_correspondencia) {
				m_TLResultados.SetMessageLista("No se encontro correspondencia.");
				m_TLResultados.AutosizeColumns();
			} else if(query.GetID()==query_usuarios) {

				m_CBUsuarios.SelectedData= m_pUsuario3->GetID();
				if(m_pUsuario3->IsAdmin(this)) {
					m_CBUsuarios.AddString("(Todos)");
					m_CBUsuarios.SelectedData= AfxGetApp()->GetProfileInt("correspondencia", "usuario", m_pUsuario3->GetID());
				}
				m_CBUsuarios.EnableWindow(m_pUsuario3->IsAdmin(this));
				OnColumnClick( NULL, NULL);
			}
			break;
	}
	return 0;
}

void CCorrespondenciaRecibidaView::OnEliminar() {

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
		temp.Format("UPDATE correspondencia SET estado=-1 WHERE id='%d'", m_TLResultados.GetItemData(item));
		m_TLResultados.DeleteItem(item);
		item= m_TLResultados.GetSelectedItem();
	}
}

void CCorrespondenciaRecibidaView::OnVer() {

	HTREELISTITEM item= m_TLResultados.GetSelectedItem();
	if(!item)
		return;
	CString temp;
	temp.Format("%d", m_TLResultados.GetItemData(item));
	
	bool enviada=true;
	switch(AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)) {
		case 0:
			enviada=true;
			break;
		case 1:
			enviada=false;
			break;
		default:
			{
				CString szEnviada= m_TLResultados.GetItemText(item, 4);
				enviada=  szEnviada=="Enviada";
			}
			break;
	}

	CCorrespondenciaDlg dlg(m_pConector,m_pUsuario3, temp, enviada);
	if(dlg.DoModal()==IDOK || enviada)
		OnColumnClick( NULL, NULL);
}

void CCorrespondenciaRecibidaView::OnResponder() {
	HTREELISTITEM item= m_TLResultados.GetSelectedItem();
	if(!item)
		return;
	CString temp;
	temp.Format("%d", m_TLResultados.GetItemData(item));

	bool enviada=true;
	switch(AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)) {
		case 0:
			enviada=true;
			break;
		case 1:
			enviada=false;
			break;
		default:
			{
				CString enviada= m_TLResultados.GetItemText(item, 4);
				enviada=="Enviada";
			}
			break;
	}

	CCorrespondenciaDlg dlg(m_pConector, m_pUsuario3, "",enviada, temp);
	if(dlg.DoModal()==IDOK || enviada)
		OnColumnClick( NULL, NULL);
}

void CCorrespondenciaRecibidaView::OnDbClickedArbol( NMHDR* pNMHDR, LRESULT* pResult) {
	LPNMTREELIST lpnmtl = ( LPNMTREELIST )pNMHDR;
	HTREELISTITEM  item = 	lpnmtl->pItem;
	if(!item)
		return;
	OnVer();
	*pResult=0;
}

void CCorrespondenciaRecibidaView::OnRClickArbol( NMHDR* pNMHDR, LRESULT* pResult) {
	LPNMTREELIST lpnmtl = ( LPNMTREELIST )pNMHDR;
	HTREELISTITEM  item = 	lpnmtl->pItem;
	
	CNewMenu menu;
	menu.CreatePopupMenu();
	if(m_TLResultados.GetParentItem(item)) {
		menu.AppendMenu(MF_STRING, 2000, "&Abrir");
		menu.AppendMenu(MF_STRING, 2002, "&Responder");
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

void CCorrespondenciaRecibidaView::OnExpand( NMHDR* pNMHDR, LRESULT* pResult) {
	LPNMTREELIST lpnmtl = ( LPNMTREELIST )pNMHDR;
	HTREELISTITEM  item = 	lpnmtl->pItem;
	if(!item)
		return;
	*pResult=0;
}

void CCorrespondenciaRecibidaView::OnColumnClick( NMHDR* pNMHDR, LRESULT* pResult) {

	CWaitCursor wait;
	m_TLResultados.SetMessageLista("Cargando correspondencia");
	HTREELISTITEM item=m_TLResultados.GetSelectedItem();
	m_dwSelectedItem=0;
	if(item)
		m_dwSelectedItem= m_TLResultados.GetItemData(item);
	if(m_CBUsuarios.SelectedIndex==-1)
		return;

	m_TLResultados.DeleteAllItems();
	m_TLResultados.DeleteColumn(6);
	// columna que se ordeno
	CString query,columna,ordenar;
	switch(m_TLResultados.GetSortedColumn()) {
		case 0:
			columna="correspondencia.destinatario";
			break;
		case 1:
			columna= "correspondencia.titulo";
			break;
		case 2:
			columna="correspondencia.contrato";
			break;
		case 3:
			columna="correspondencia.fecha";
			break;
		case 4:
			columna="respuesta.fecha";
			break;
		case 5:
			columna="correspondencia.enviada";
			break;
		case 6:
			columna="correspondencia.estado";
			break;
	}
	if(!m_TLResultados.GetAscendentSort())
		ordenar= "DESC";
	CString toda;
	switch(AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)) {
		case 0:
			toda=" AND correspondencia.enviada IS NULL ";
			m_TLResultados.SetColumnText(0, "De");
			m_TLResultados.SetColumnText(3, "Recibido");
			break;
		case 1:
			toda=" AND correspondencia.enviada IS NOT NULL ";
			m_TLResultados.SetColumnText(0, "Para");
			m_TLResultados.SetColumnText(3, "Enviado");
			break;
		default:
			m_TLResultados.SetColumnText(0, "De/Para");
			m_TLResultados.SetColumnText(3, "Recibido/Enviado");
			m_TLResultados.InsertColumn("Tipo",TLF_DEFAULT_LEFT, 100);
			break;
	}
	if(!m_EBuscar.Text.IsEmpty()) {
		toda+=" AND (correspondencia.titulo LIKE '%" + m_EBuscar.Text + "%' ";
		toda+=" OR correspondencia.asunto LIKE '%" + m_EBuscar.Text + "%'";
		toda+=" OR correspondencia.destinatario LIKE '%" + m_EBuscar.Text + "%'";
		toda+=") ";
	}
	if(m_CBUsuarios.SelectedData!=0) {
		
		CString temp;
		temp.Format(" AND correspondencia.responsable='%d' ", m_CBUsuarios.SelectedData);
		toda+=temp;
	}
	query= "SELECT correspondencia.id,correspondencia.fecha,IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central') AS contrato \
		   ,correspondencia.titulo,correspondencia.destinatario,correspondencia.estado,correspondencia.enviada,respuesta.fecha AS repuesta FROM correspondencia \
		   LEFT JOIN contratos ON (contratos.id=correspondencia.contrato) \
		   LEFT JOIN shared ON (shared.id=contratos.unidad) \
		   LEFT JOIN entidades ON (entidades.id=contratos.cliente) \
		   LEFT JOIN correspondencia AS respuesta ON (respuesta.id=correspondencia.respuesta) \
		   WHERE (correspondencia.estado IS NULL OR correspondencia.estado!=-1) " + toda + " ORDER BY " + columna + " " + ordenar;
	m_pConector->Query(query, query_correspondencia, this);
	if(pResult)
		*pResult=0;
}

void CCorrespondenciaRecibidaView::OnFileNew()
{
	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 4200, "Recibida");
	menu.AppendMenu(MF_STRING, 4201, "Enviada");

	CRect rect;
	
	m_wndPrincipal->GetItemRect(0, rect);
	m_wndPrincipal->ClientToScreen(rect);

	m_wndPrincipal->SetButtonStyle (0, m_wndPrincipal->GetButtonStyle (0)|TBBS_INDETERMINATE);
	m_wndPrincipal->UpdateWindow();
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, rect.left, rect.bottom, this);
	m_wndPrincipal->SetButtonStyle(0, m_wndPrincipal->GetButtonStyle (0)&~TBBS_INDETERMINATE);
}

void CCorrespondenciaRecibidaView::OnNuevaCorrespondencia(UINT id) {

	CCorrespondenciaDlg dlg(m_pConector, m_pUsuario3,"", id==4201);
	if(dlg.DoModal()==IDOK)
		OnColumnClick( NULL, NULL);	
}

void CCorrespondenciaRecibidaView::OnSize(UINT nType, int cx, int cy)
{
	CConectorFormView::OnSize(nType, cx, cy);
	if(::IsWindow(m_TLResultados)) {
		m_TLResultados.MoveWindow(5,5,cx-10,cy-10);
	}
}

void CCorrespondenciaRecibidaView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	m_wndToolBar.ShowWindow(bActivate ? SW_NORMAL : SW_HIDE);
	CConectorFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

void CCorrespondenciaRecibidaView::OnDestroy()
{
	AfxGetApp()->WriteProfileInt("correspondencia", "usuario", m_CBUsuarios.SelectedData);
	CConectorFormView::OnDestroy();
}

void CCorrespondenciaRecibidaView::OnCbUsuarioKillFocus() {

	if(m_CBUsuarios.SelectedIndex==-1) {
		SetErrorEx(&m_CBUsuarios, "Por favor seleccione un usuario valido.", 2, "Correspondencia");
	} else {
		OnColumnClick(NULL, NULL);
	}
}

void CCorrespondenciaRecibidaView::OnUpdateSeleccionar(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->IsAdmin(this));
}
