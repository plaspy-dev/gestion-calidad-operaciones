// CuentasPorView.cpp : implementation file
//

#include "stdafx.h"
#include "financiero.h"
#include "CuentasPorView.h"
# include "CuentaPorDlg.h"
# include "../comun/comun.h"

# define IDC_TCUENTASPOR			1001
# define ID_CUENTASPORPAGAR_TOOLBAR	3245
# define ID_BBUSCAR					3001
# define ID_BCANCELAR				3002
# define ID_BESPACIO				3003
# define ID_BVER					3004
# define ID_BCCONTRATOS				3005
// CCuentasPorView

IMPLEMENT_DYNCREATE(CCuentasPorView, CFormViewOrganizationExample17)

CCuentasPorView::CCuentasPorView()
	: CFormViewOrganizationExample17(CCuentasPorView::IDD)
{
	m_dwSelectedItem=0;
	m_CBContratos=NULL;
	SetParametros("RG-EB-MA-204","3","03/02/2010");
}

CCuentasPorView::~CCuentasPorView()
{
}

void CCuentasPorView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCuentasPorView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_TCUENTASPOR, OnDbClickedArbol)
	ON_NOTIFY(NM_RCLICK, IDC_TCUENTASPOR, OnRClickArbol)
	ON_NOTIFY(TLN_ITEMEXPANDING, IDC_TCUENTASPOR, OnExpand)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_TCUENTASPOR, OnColumnClick)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_COMMAND(4200, OnCuentasPorPagar)
	ON_COMMAND(4201, OnCuentasPorCobrar)
	ON_COMMAND(ID_BESPACIO, OnEnChangeBuscar)
	ON_COMMAND(ID_BBUSCAR, OnEnChangeBuscar)
	ON_COMMAND(ID_BCANCELAR, OnCancelar)
	ON_UPDATE_COMMAND_UI(ID_BCANCELAR, OnUpdateCancelar)
	ON_COMMAND(ID_BVER, OnVerMenu)
	ON_COMMAND_RANGE(4100, 4102, OnVerChange)
	ON_UPDATE_COMMAND_UI_RANGE(4100, 4102, OnUpdateVer)
	ON_COMMAND(2001, OnEliminar)
	ON_COMMAND(2000, OnVer)
	ON_WM_SIZE()
	ON_MESSAGE(WM_CHANGEFACTURAS, OnChangeFacturas)
	ON_WM_TIMER()
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_CBN_KILLFOCUS(ID_BCCONTRATOS, OnCbContratosKillFocus)
	ON_COMMAND(ID_BCCONTRATOS, OnCbContratosKillFocus)
END_MESSAGE_MAP()


// CCuentasPorView diagnostics

#ifdef _DEBUG
void CCuentasPorView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CCuentasPorView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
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
	CFormViewOrganizationExample17::OnInitialUpdate();

	CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();

	CMFCRibbonCategory* pCategory = main->m_wndRibbonBar.AddContextCategory("CxC", "CxC", ID_CUENTASPORPAGAR_TOOLBAR, AFX_CategoryColor_Orange, IDB_BPEQUENO, IDB_BGRANDE);
	CMFCRibbonPanel* pPanelAlmacen;

	pPanelAlmacen= pCategory->AddPanel(_T("Nueva"));
	m_BNuevo= new CMFCRibbonButton(ID_FILE_NEW, "Nueva", 0, 0);

	if(4201==AfxGetApp()->GetProfileInt("cuentaspor", "nueva", 4200))
		m_BNuevo->SetText("CxC");
	else m_BNuevo->SetText("CxP");

	CMenu menu;
	menu.CreatePopupMenu();
	menu.AppendMenu(MF_STRING, 4200, "Cuenta por pagar");
	menu.AppendMenu(MF_STRING, 4201, "Cuenta por cobrar");
	m_BNuevo->SetMenu(menu, TRUE);
	pPanelAlmacen->Add(m_BNuevo);

	pPanelAlmacen= pCategory->AddPanel(_T("Ver"));
	m_BVer= new CMFCRibbonButton(ID_BVER, "Ver", 10, 10);

	switch(AfxGetApp()->GetProfileInt("cuentaspor", "ver", 0)) {
		case 0:
			m_BVer->SetText("CxC");
			break;
		case 1:
			m_BVer->SetText("CxP");
			break;
		default:
			m_BVer->SetText("Todas");
	}

	CMenu menu1;
	menu1.CreatePopupMenu();
	menu1.AppendMenu(MF_STRING, 4100, "Cuentas por cobrar");
	menu1.AppendMenu(MF_STRING, 4101, "Cuentas por pagar");
	menu1.AppendMenu(MF_STRING, 4102, "Todas");
	m_BVer->SetMenu(menu1);
	pPanelAlmacen->Add(m_BVer);

	pPanelAlmacen= pCategory->AddPanel(_T("Buscar"));
	m_EBuscar= new CMFCRibbonEdit(ID_BESPACIO, 100);
	pPanelAlmacen->Add(m_EBuscar);
	pPanelAlmacen->Add(new CMFCRibbonButton(ID_BBUSCAR, "Buscar", 8));
	pPanelAlmacen->Add(new CMFCRibbonButton(ID_BCANCELAR, "Cancelar", 15));

	pPanelAlmacen= pCategory->AddPanel("Contrato");
	pPanelAlmacen->Add(new CMFCRibbonLabel("Contrato"));
	m_CBContratos= new CMFCRibbonComboBox(ID_BCCONTRATOS, true);
	pPanelAlmacen->Add(m_CBContratos);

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

	OnUpdateContratos(0,0);
	// OnColumnClick( NULL, NULL);
}

LRESULT CCuentasPorView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContratos->RemoveAllItems();
	m_CBContratos->AddItem("Oficina Central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CCuentasPorView::OnDestroy()
{
	KillTimer(1);
	if(m_CBContratos)
		AfxGetApp()->WriteProfileInt("cuentaspor", "contrato", m_CBContratos->GetItemData(m_CBContratos->GetCurSel()));
	CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();
	if(::IsWindow(main->m_wndRibbonBar)) {
		for(int i=0; i<main->m_wndRibbonBar.GetCategoryCount(); i++) {

			CMFCRibbonCategory *cat= main->m_wndRibbonBar.GetCategory(i);
			if(cat->GetContextID()==ID_CUENTASPORPAGAR_TOOLBAR) {
				main->m_wndRibbonBar.RemoveCategory(i);
				i--;
			}
		}
		main->m_wndRibbonBar.RecalcLayout();
		main->m_wndRibbonBar.RedrawWindow();
	}
	CFormViewOrganizationExample17::OnDestroy();
}


LRESULT CCuentasPorView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contratos) {
				m_CBContratos->AddItem(query["codigo"], atoi(query["id"]));
			} else if(query.GetID()==query_cuentas) {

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
				if(m_TLResultados.GetColumnWidth(1)>200)
					m_TLResultados.SetColumnWidth(1, 200);
				if(m_TLResultados.GetColumnWidth(2)>200)
					m_TLResultados.SetColumnWidth(2, 200);
				if(m_TLResultados.GetColumnWidth(3)>200)
					m_TLResultados.SetColumnWidth(3, 200);
			} else if(query.GetID()==query_contratos) {
				m_CBContratos->AddItem("(Todos)", -1);
				m_CBContratos->SelectItem((DWORD_PTR)AfxGetApp()->GetProfileInt("cuentaspor", "contrato", -1));
				OnColumnClick( NULL, NULL);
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
	m_pConector->KillQuery(query_cuentas,this);
	m_TLResultados.SetMessageLista("Cargando cuentas");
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
	switch(AfxGetApp()->GetProfileInt("cuentaspor", "ver", 2)) {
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
	if(!m_CBContratos || m_CBContratos->GetItemData(m_CBContratos->GetCurSel())!=-1) {

		CString temp;
		temp.Format(" AND cuenta.contrato='%d'", m_CBContratos ? m_CBContratos->GetItemData(m_CBContratos->GetCurSel()) : 0);
		toda+=temp;
	}
	if(!m_EBuscar->GetEditText().IsEmpty()) {
		toda+=" AND (cuenta.concepto LIKE '%" + m_EBuscar->GetEditText() + "%' ";
		toda+=" OR cuenta.beneficiario LIKE '%" + m_EBuscar->GetEditText() + "%'";
		toda+=" OR entidades.nombre LIKE '%" + m_EBuscar->GetEditText() + "%'";
		toda+=" OR shared.nombre LIKE '%" + m_EBuscar->GetEditText() + "%'";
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

	CCuentaPorDlg dlg(m_pConector, m_pUsuario3,this, AfxGetApp()->GetProfileInt("cuentaspor", "nueva", 4200)==4200);
	if(dlg.DoModal()==IDOK) {
		OnColumnClick( NULL, NULL);
		((CMDIFrameWndXP *)AfxGetMainWnd())->SendMessageBroadCast(WM_CHANGEFACTURAS, NULL, (LPARAM)this);
	}
}

void CCuentasPorView::OnCuentasPorPagar() {
	
	AfxGetApp()->WriteProfileInt("cuentaspor", "nueva", 4201);
	m_BNuevo->SetText("CxP");
	OnFileNew();
}

void CCuentasPorView::OnCuentasPorCobrar() {

	AfxGetApp()->WriteProfileInt("cuentaspor", "nueva", 4200);
	m_BNuevo->SetText("CxC");
	OnFileNew();
}

void CCuentasPorView::OnEnChangeBuscar() {

	OnColumnClick( NULL, NULL);
}

void CCuentasPorView::OnCancelar() {

	m_EBuscar->SetEditText("");
	OnColumnClick( NULL, NULL);
}

void CCuentasPorView::OnUpdateCancelar(CCmdUI *pCmdUI) {

	pCmdUI->Enable(!m_EBuscar->GetEditText().IsEmpty());
}

void CCuentasPorView::OnVerMenu() {

}

void CCuentasPorView::OnUpdateVer(CCmdUI *pCmdUI) {

	pCmdUI->SetRadio(AfxGetApp()->GetProfileInt("cuentaspor", "ver", 0)==pCmdUI->m_nID-4100);
}

void CCuentasPorView::OnVerChange(UINT id) {

	AfxGetApp()->WriteProfileInt("cuentaspor", "ver", id-4100);
	switch(AfxGetApp()->GetProfileInt("cuentaspor", "ver", 0)) {
		case 0:
			m_BVer->SetText("CxC");
			break;
		case 1:
			m_BVer->SetText("CxP");
			break;
		default:
			m_BVer->SetText("Todas");
	}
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

	if(!tiempo.EsValido()) {

		temp="Fecha: Sin fecha";
	} else if(tiempo>actual) {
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

		m_pConector->Query("START TRANSACTION;");
		temp.Format("DELETE FROM cheque WHERE cuentaporpagar='%d'", m_TLResultados.GetItemData(item));
		m_pConector->Query(temp);
		temp.Format("UPDATE cuenta SET estado=-1 WHERE id='%d'", m_TLResultados.GetItemData(item));
		m_pConector->Query(temp);
		m_pConector->Query("COMMIT;");
		temp.Format("%d", m_TLResultados.GetItemData(item));
		m_pConector->Query(InsertModification(temp));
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
	switch(AfxGetApp()->GetProfileInt("cuentaspor", "ver", 2)) {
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
	if(dlg.DoModal()==IDOK) {
		((CMDIFrameWndXP *)AfxGetMainWnd())->SendMessageBroadCast(WM_CHANGEFACTURAS, NULL, (LPARAM)this);
		OnColumnClick( NULL, NULL);
	}
}

void CCuentasPorView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if(::IsWindow(m_TLResultados)) {
		m_TLResultados.MoveWindow(5,5,cx-10,cy-10);
	}
}

void CCuentasPorView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	SetTimer(1, 100, NULL);
	CFormViewOrganizationExample17::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

LRESULT CCuentasPorView::OnChangeFacturas(WPARAM wParam, LPARAM lParam) {

	if(lParam!=(LPARAM)this) {
		OnColumnClick( NULL, NULL);
	}
	return 0;
}

void CCuentasPorView::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent==1) {
		
		KillTimer(nIDEvent);
		CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();

		bool recal= main->m_wndRibbonBar.HideAllContextCategories();
		CWnd *mdi;
		for(mdi= AfxGetMainWnd()->GetTopWindow() ; mdi; mdi= mdi->GetNextWindow()) {
			char wndClass[32];
			::GetClassName(*mdi, wndClass, 32);
			if (strncmp(wndClass, "MDIClient", 32) == 0) 
				break;
		}
		if(mdi) {
			mdi= mdi->GetTopWindow();
			if( mdi&& mdi->IsKindOf(RUNTIME_CLASS(CMDIChildWnd))) {

				CView *view= ((CMDIChildWnd *) mdi)->GetActiveView();
				if(view==this) {
					main->m_wndRibbonBar.ShowContextCategories(ID_CUENTASPORPAGAR_TOOLBAR);
					if(main->m_wndRibbonBar.GetHideFlags()==0)
						main->m_wndRibbonBar.ActivateContextCategory(ID_CUENTASPORPAGAR_TOOLBAR);
					recal=true;
				}
			}
		}
		if(recal) {
			main->m_wndRibbonBar.RecalcLayout();
			main->m_wndRibbonBar.RedrawWindow();
		}
	}
	CFormViewOrganizationExample17::OnTimer(nIDEvent);
}

void CCuentasPorView::OnCbContratosKillFocus() {

	if(m_CBContratos && m_CBContratos->GetCurSel()==-1) {
		SetError("Por favor seleccione un contrato valido.", NULL, 2);
	} else {
		OnColumnClick(NULL, NULL);
	}
}
