// CorrespondenciaRecibidaView.cpp : implementation file
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
#include "CorrespondenciaRecibidaView.h"
# include "correspondenciadlg.h"

# define IDC_TREERECIBIDOS			1001

# define ID_BVER		2451
# define ID_BESPACIO	2452
# define ID_BCANCELAR	2453
# define ID_BCUSUARIOS	2454
# define ID_BSELECCIONAR	2455
# define ID_BBUSCAR			2456
# define ID_BCCONTRATOS		2457
# define ID_BCCONTRATOSGRUPO	2458
# define ID_BLIMITADOR		2459

// CCorrespondenciaRecibidaView

IMPLEMENT_DYNCREATE(CCorrespondenciaRecibidaViewPYL, CCorrespondenciaRecibidaView)
IMPLEMENT_DYNCREATE(CCorrespondenciaRecibidaViewCYS, CCorrespondenciaRecibidaView)
IMPLEMENT_DYNCREATE(CCorrespondenciaRecibidaViewF, CCorrespondenciaRecibidaView)
IMPLEMENT_DYNCREATE(CCorrespondenciaRecibidaViewGRH, CCorrespondenciaRecibidaView)
IMPLEMENT_DYNCREATE(CCorrespondenciaRecibidaViewG, CCorrespondenciaRecibidaView)

IMPLEMENT_DYNCREATE(CCorrespondenciaRecibidaView, CFormViewOrganizationExample17)

CCorrespondenciaRecibidaView::CCorrespondenciaRecibidaView() : CFormViewOrganizationExample17(CCorrespondenciaRecibidaView::IDD)
{
	m_nToolBarID= ID_CORRESPONDENCIA_TOOLBAR;
	m_dwSelectedItem=0;
	m_CBUsuarios=NULL;
	m_CBContratosGrupo=NULL;
	m_CBContratos=NULL;
	m_bLimitador=true;
}

CCorrespondenciaRecibidaView::~CCorrespondenciaRecibidaView()
{
}

void CCorrespondenciaRecibidaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCorrespondenciaRecibidaView, CFormViewOrganizationExample17)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_TREERECIBIDOS, OnDbClickedArbol)
	ON_NOTIFY(NM_RCLICK, IDC_TREERECIBIDOS, OnRClickArbol)
	ON_NOTIFY(TLN_ITEMEXPANDING, IDC_TREERECIBIDOS, OnExpand)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_TREERECIBIDOS, OnColumnClick)
	ON_COMMAND(2000, OnVer)
	ON_COMMAND(2001, OnEliminar)
	ON_COMMAND(2002, OnResponder)
	ON_UPDATE_COMMAND_UI(ID_BVER, OnUpdateVer)
	ON_COMMAND_RANGE(4100, 4102, OnVerChange)
	ON_UPDATE_COMMAND_UI_RANGE(4100, 4102, OnUpdateVerRange)
	ON_COMMAND_RANGE(4200, 4201, OnNuevaCorrespondencia)
	ON_EN_CHANGE(ID_BESPACIO,OnEnChangeBuscar)
	ON_COMMAND(ID_BBUSCAR, OnEnChangeBuscar)
	ON_COMMAND(ID_BESPACIO, OnEnChangeBuscar)
	ON_UPDATE_COMMAND_UI(ID_BCANCELAR, OnUpdateCancelar)
	ON_COMMAND(ID_BCANCELAR, OnCancelar)
	ON_COMMAND(ID_BLIMITADOR, OnLimitador)
	ON_UPDATE_COMMAND_UI(ID_BLIMITADOR, OnUpdateLimitador)
	ON_WM_SIZE()
	ON_WM_DESTROY()
	// combo box usuarios
	ON_CBN_KILLFOCUS(ID_BCUSUARIOS, OnCbUsuarioKillFocus)
	ON_COMMAND(ID_BCUSUARIOS, OnCbUsuarioKillFocus)
	ON_CBN_KILLFOCUS(ID_BCCONTRATOS, OnCbContratosKillFocus)
	ON_COMMAND(ID_BCCONTRATOS, OnCbContratosKillFocus)
	ON_COMMAND(ID_BSELECCIONAR, OnCbUsuarioKillFocus)
	ON_UPDATE_COMMAND_UI(ID_BSELECCIONAR, OnUpdateSeleccionar)
	ON_UPDATE_COMMAND_UI(ID_BCCONTRATOSGRUPO, OnUpdateGrupo)
	ON_CBN_KILLFOCUS(ID_BCCONTRATOSGRUPO, OnCbContratosGrupoKillFocus)
	ON_COMMAND(ID_BCCONTRATOSGRUPO, OnCbContratosGrupoKillFocus)
	ON_COMMAND(ID_FILE_NEW, OnArchivoNuevo)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CCorrespondenciaRecibidaView diagnostics

#ifdef _DEBUG
void CCorrespondenciaRecibidaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CCorrespondenciaRecibidaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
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
	CFormViewOrganizationExample17::OnInitialUpdate();
	CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();

	CMFCRibbonCategory* pCategory = main->m_wndRibbonBar.AddContextCategory("Correspondencia", "Correspondencia", m_nToolBarID, AFX_CategoryColor_Green, IDB_BPEQUENO, IDB_BGRANDE);
	CMFCRibbonPanel* pPanelAlmacen;
	
	pPanelAlmacen= pCategory->AddPanel(_T("Nueva"));
	m_BNuevo= new CMFCRibbonButton(ID_FILE_NEW, "Nueva", 0, 0);
	
	if(4201==AfxGetApp()->GetProfileInt("correspondencia", "nueva", 4200))
		m_BNuevo->SetText("Enviada");
	else m_BNuevo->SetText("Recibida");

	CMenu menu;
	menu.CreatePopupMenu();
	menu.AppendMenu(MF_STRING, 4200, "Recibida");
	menu.AppendMenu(MF_STRING, 4201, "Enviada");
	m_BNuevo->SetMenu(menu, TRUE);
	pPanelAlmacen->Add(m_BNuevo);


	pPanelAlmacen= pCategory->AddPanel(_T("Ver"));
	m_BVer= new CMFCRibbonButton(ID_BVER, "Ver", 10, 10);

	switch(AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)) {
		case 0:
			m_BVer->SetText("Recibida");
			break;
		case 1:
			m_BVer->SetText("Enviada");
			break;
		default:
			m_BVer->SetText("Toda");
	}

	CMenu menu1;
	menu1.CreatePopupMenu();
	menu1.AppendMenu(MF_STRING, 4100, "Recibida");
	menu1.AppendMenu(MF_STRING, 4101, "Enviada");
	menu1.AppendMenu(MF_STRING, 4102, "Toda");
	m_BVer->SetMenu(menu1);
	pPanelAlmacen->Add(m_BVer);

	pPanelAlmacen= pCategory->AddPanel(_T("Buscar"));
	m_EBuscar= new CMFCRibbonEdit(ID_BESPACIO, 100);
	pPanelAlmacen->Add(m_EBuscar);
	pPanelAlmacen->Add(new CMFCRibbonButton(ID_BBUSCAR, "Buscar", 8));
	pPanelAlmacen->Add(new CMFCRibbonButton(ID_BCANCELAR, "Cancelar", 15));
	
	if(m_pUsuario3->IsAdmin(this)) {
		pPanelAlmacen= pCategory->AddPanel(_T("Usuario"));
		pPanelAlmacen->Add(new CMFCRibbonLabel("Usuario"));
		m_CBUsuarios= new CMFCRibbonComboBox(ID_BCUSUARIOS, true);
		pPanelAlmacen->Add(m_CBUsuarios);
	}

	pPanelAlmacen= pCategory->AddPanel("Contrato");
	pPanelAlmacen->Add(new CMFCRibbonLabel("Contrato"));
	m_CBContratos= new CMFCRibbonComboBox(ID_BCCONTRATOS, true);
	pPanelAlmacen->Add(m_CBContratos);
	m_CBContratosGrupo= new CMFCRibbonComboBox(ID_BCCONTRATOSGRUPO, true);
	pPanelAlmacen->Add(m_CBContratosGrupo);

	pPanelAlmacen = pCategory->AddPanel("Resultados");
	pPanelAlmacen->Add(new CMFCRibbonButton(ID_BLIMITADOR, "Limitar"));

	m_TLResultados.InsertColumn("De/Para", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Asunto", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Contrato", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Recibido/Enviado", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Repuesta", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Recibida", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Consecutivo", TLF_DEFAULT_LEFT, 100);

	m_TLResultados.AutosizeColumns();
	m_TLResultados.SetMessageLista("Cargando correspondencia");
	m_TLResultados.SetCustomSort();
	m_TLResultados.SetSortColumn(3, false);

	if(m_pUsuario3->IsAdmin(this))
		m_pConector->Query("SELECT id,nombre FROM usuario WHERE estado IS NULL OR estado!=-1 ORDER BY nombre", query_usuarios, this);

	OnUpdateContratos(0,0);

	// OnColumnClick( NULL, NULL);
}

LRESULT CCorrespondenciaRecibidaView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContratos->RemoveAllItems();
	m_CBContratos->AddItem("Oficina Central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL ORDER BY contratos.id", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente)"), query_contratos, this);
	return 0;
}

void CCorrespondenciaRecibidaView::UpdateCorrespondencia() {

	CWaitCursor wait;
	m_TLResultados.SetMessageLista("Cargando correspondencia");
	HTREELISTITEM item=m_TLResultados.GetSelectedItem();
	m_dwSelectedItem=0;
	if(item)
		m_dwSelectedItem= m_TLResultados.GetItemData(item);
	if(m_CBUsuarios && m_CBUsuarios->GetCurSel()==-1)
		return;

	m_pConector->KillQuery(query_correspondencia, this);
	m_pConector->KillQuery(query_updatecorrespondencia, this);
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
			columna="correspondencia.registrocr";
			break;
		case 7:
			columna="correspondencia.estado";
			break;
	}
	if(!m_TLResultados.GetAscendentSort())
		ordenar= "DESC";
	CString toda;
	switch(AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)) {
		case 0:
			toda=" AND correspondencia.enviada IS NULL ";
			break;
		case 1:
			toda=" AND correspondencia.enviada IS NOT NULL ";
			break;
	}
	CString buscar= m_EBuscar->GetEditText();
	if(!buscar.IsEmpty()) {
		toda+=" AND (correspondencia.titulo LIKE '%" + buscar + "%' ";
		toda+=" OR correspondencia.asunto LIKE '%" + buscar + "%'";
		toda+=" OR correspondencia.destinatario LIKE '%" + buscar + "%'";
		toda+=" OR correspondencia.registrocr LIKE '%" + buscar + "%'";
		toda+=") ";
	}
	if(!m_CBUsuarios || m_CBUsuarios->GetItemData(m_CBUsuarios->GetCurSel())!=0) {
		CString temp;
		temp.Format(" AND (correspondencia.responsable='%d' OR correspondencia.responsable='%s')", m_CBUsuarios ? m_CBUsuarios->GetItemData(m_CBUsuarios->GetCurSel()) : m_pUsuario3->GetID(), m_CBUsuarios ? m_CBUsuarios->GetItem(m_CBUsuarios->GetCurSel()) : m_pUsuario3->GetNombreCompleto());
		toda+=temp;
	}
	if(!m_CBContratos || m_CBContratos->GetItemData(m_CBContratos->GetCurSel())!=-1) {

		CString temp;
		temp.Format(" AND correspondencia.contrato='%d'", m_CBContratos ? m_CBContratos->GetItemData(m_CBContratos->GetCurSel()) : 0);
		toda+=temp;
	}
	if(!m_CBContratosGrupo || m_CBContratosGrupo->GetItemData(m_CBContratosGrupo->GetCurSel())!=0) {

		CString temp;
		temp.Format(" AND correspondencia.grupo='%d'", m_CBContratosGrupo ? m_CBContratosGrupo->GetItemData(m_CBContratosGrupo->GetCurSel()): 0);
		toda+=temp;
	}
	if(m_dtModificacion.EsValido()) {
		CString temp;
		temp.Format(" AND correspondencia.modificacion>'%s'", m_dtModificacion.GetFormatoMysql(true, true));
		toda+=temp;
	}
	query= "SELECT correspondencia.id,correspondencia.fecha,IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central') AS contrato \
		   ,correspondencia.titulo,correspondencia.destinatario,correspondencia.estado,correspondencia.enviada,respuesta.fecha AS repuesta,correspondencia.modificacion AS modificacion,correspondencia.registrocr AS consecutivo FROM correspondencia \
		   LEFT JOIN contratos ON (contratos.id=correspondencia.contrato) \
		   LEFT JOIN shared ON (shared.id=contratos.unidad) \
		   LEFT JOIN entidades ON (entidades.id=contratos.cliente) \
		   LEFT JOIN correspondencia AS respuesta ON (respuesta.respuesta=correspondencia.id) \
		   WHERE (correspondencia.estado IS NULL OR correspondencia.estado!=-1) " + toda + " ORDER BY " + columna + " " + ordenar + " LIMIT " + AfxGetApp()->GetProfileString("correspondencia", "limite", "2000");
	m_pConector->Query(query, query_updatecorrespondencia, this);
}

void CCorrespondenciaRecibidaView::OnArchivoNuevo() {

	CCorrespondenciaDlg dlg(m_pConector, m_pUsuario3,this,"", AfxGetApp()->GetProfileInt("correspondencia", "nueva", 4200)==4201);
	if(dlg.DoModal()==IDOK) {
		UpdateCorrespondencia();
	}
}

void CCorrespondenciaRecibidaView::OnUpdateVer(CCmdUI *pCmdUI) {

	pCmdUI->Enable(true);
}

void CCorrespondenciaRecibidaView::OnUpdateVerRange(CCmdUI *pCmdUI) {

	if(AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)==pCmdUI->m_nID-4100)
		pCmdUI->SetRadio(true);
}

void CCorrespondenciaRecibidaView::OnVerChange(UINT id) {

	AfxGetApp()->WriteProfileInt("correspondencia", "ver", id-4100);
	OnColumnClick( NULL, NULL);
	switch(id-4100) {
		case 0:
			m_BVer->SetText("Recibida");
			break;
		case 1:
			m_BVer->SetText("Enviada");
			break;
		default:
			m_BVer->SetText("Toda");
	}
}

void CCorrespondenciaRecibidaView::OnEnChangeBuscar() {

	OnColumnClick( NULL, NULL);
}

void CCorrespondenciaRecibidaView::OnCancelar() {
	
	if(!m_EBuscar->GetEditText().IsEmpty()) {
		m_EBuscar->SetEditText("");
		OnColumnClick( NULL, NULL);
	}
}

void CCorrespondenciaRecibidaView::OnUpdateCancelar(CCmdUI *pCmdUI) {

	pCmdUI->Enable(!m_EBuscar->GetEditText().IsEmpty());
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
			if(query.GetID()==query_contratos) {
				m_CBContratos->AddItem(query["codigo"], atoi(query["id"]));
			} else if(query.GetID()==query_correspondencia || query.GetID()==query_updatecorrespondencia) {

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
						item= TLI_ROOT;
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
						item= TLI_ROOT;
						break;
					case 7:
						{
							CString temp= query["enviada"].IsEmpty() ? "Recibida" : "Enviada";
							item= GetGrupo(temp);
						}
						break;
				}
				if(query.GetID()==query_updatecorrespondencia) {
					// toca buscarlo
					HTREELISTITEM padre= item;
					HTREELISTITEM parent=m_TLResultados.GetRootItem();
					int id= atoi(query["id"]);

					while(parent) {

						item= m_TLResultados.GetChildItem(parent);
						while(item) {
							if(m_TLResultados.GetItemData(item)==id) {
								m_TLResultados.DeleteItem(item);
								break;
							}
							item= m_TLResultados.GetNextSiblingItem(item);
						}
						if(item)
							break;
						parent= m_TLResultados.GetNextSiblingItem(parent);
					}
					item= m_TLResultados.InsertItem(query["destinatario"], padre, TLI_FIRST); // lo ponemos de primera
				} else {
					item= m_TLResultados.InsertItem(query["destinatario"], item);
				}
				m_TLResultados.SetItemData(item, atoi(query["id"]));
				m_TLResultados.SetItemText(item, query["titulo"], 1);
				m_TLResultados.SetItemText(item, query["contrato"], 2);
				m_TLResultados.SetItemText(item, fecha.GetFecha(true), 3);
				m_TLResultados.SetItemText(item, respuesta.GetFecha(), 4);
				m_TLResultados.SetItemText(item, query["estado"]=="1" ? "Si" : "No", 5);
				m_TLResultados.SetItemText(item, query["consecutivo"], 6);
				m_TLResultados.SetItemText(item, query["enviada"].IsEmpty() ? "Recibida" : "Enviada", 7);
				m_TLResultados.SetItemBold(item, query["estado"].IsEmpty());

				if(m_dtModificacion.EsValido()) { // actualizamos la fecha de la ultima modificacion
					CMyTime tiempo(query["modificacion"]);
					if(tiempo.EsValido() && tiempo>m_dtModificacion)
						m_dtModificacion= tiempo;
				} else {
					m_dtModificacion.SetStringDateTime(query["modificacion"]);
				}

				if(m_dwSelectedItem==m_TLResultados.GetItemData(item)) 
					m_TLResultados.SelectItem(item);
			} else if(query.GetID()==query_usuarios) {
				m_CBUsuarios->AddItem(query["nombre"], atoi(query["id"]));
			} else if(query.GetID()==query_grupos) {
				m_CBContratosGrupo->AddItem(query["nombre"], atoi(query["id"]));
			}
			break;
		case THREAD_END:
			if(query.GetID()==query_correspondencia) {
				m_TLResultados.SetMessageLista("No se encontro correspondencia.");
				m_TLResultados.AutosizeColumns();
				if(m_TLResultados.GetColumnWidth(0)>200) {
					m_TLResultados.SetColumnWidth(0, 200);
				} 
				if(m_TLResultados.GetColumnWidth(1)>300) {
					m_TLResultados.SetColumnWidth(1, 300);
				}
				if(m_TLResultados.GetColumnWidth(2)>150) {
					m_TLResultados.SetColumnWidth(2, 150);
				}
			} else if(query.GetID()==query_usuarios) {

				m_CBUsuarios->SelectItem(m_pUsuario3->GetID());
				if(m_pUsuario3->IsAdmin(this)) {
					m_CBUsuarios->AddItem("(Todos)");
					m_CBUsuarios->SelectItem((DWORD_PTR)AfxGetApp()->GetProfileInt("correspondencia", "usuario", m_pUsuario3->GetID()));
				}
			} else if(query.GetID()==query_contratos) {
				m_CBContratos->AddItem("(Todos)", -1);
				m_CBContratos->SelectItem((DWORD_PTR)AfxGetApp()->GetProfileInt("correspondencia", "contrato", -1));
				UpdateGrupos();
				m_szOldQuery="";
				OnColumnClick( NULL, NULL);
			} else if(query.GetID()==query_grupos) {
				if(m_CBContratosGrupo->GetCount()) {
					m_CBContratosGrupo->SelectItem(m_CBContratosGrupo->AddItem("(Todos)"));
				}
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
		temp.Format("UPDATE correspondencia SET estado=-1,modificacion=SYSDATE() WHERE id='%d'", m_TLResultados.GetItemData(item));
		m_pConector->Query(temp);
		temp.Format("%d", m_TLResultados.GetItemData(item));
		m_pConector->Query(InsertModification(temp));
		m_TLResultados.DeleteItem(item);
		item= m_TLResultados.GetSelectedItem();
	}
}

void CCorrespondenciaRecibidaView::OnVer() {

	HTREELISTITEM item= m_TLResultados.GetSelectedItem();
	if(!item || !m_TLResultados.GetItemData(item))
		return;
	CString temp;
	temp.Format("%d", m_TLResultados.GetItemData(item));
	
	bool enviada=true;
	switch(AfxGetApp()->GetProfileInt("correspondencia", "ver", 0)) {
		case 0:
			enviada=false;
			break;
		case 1:
			enviada=true;
			break;
		default:
			{
				CString szEnviada= m_TLResultados.GetItemText(item, 4);
				enviada=  szEnviada=="Enviada";
			}
			break;
	}

	CCorrespondenciaDlg dlg(m_pConector,m_pUsuario3, this, temp, enviada);
	dlg.m_bEstado=strcmp(m_TLResultados.GetItemText(item, 5),"Si")==0;
	if(dlg.DoModal()==IDOK || !dlg.m_bEstado) {
		// m_TLResultados.DeleteItem(m_TLResultados.GetSelectedItem());
		UpdateCorrespondencia();
	}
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
				CString szEnviada= m_TLResultados.GetItemText(item, 4);
				enviada= szEnviada=="Enviada";
			}
			break;
	}

	CCorrespondenciaDlg dlg(m_pConector, m_pUsuario3,this, "",enviada, temp);
	if(dlg.DoModal()==IDOK) {
		UpdateCorrespondencia();
	}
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

		menu.SetDefaultItem(2000);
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

	m_pConector->KillQuery(query_correspondencia, this);
	m_pConector->KillQuery(query_updatecorrespondencia, this);

	m_dtModificacion.m_status= COleDateTime::error; // reset al tiempo
	m_TLResultados.SetMessageLista("Cargando correspondencia");
	HTREELISTITEM item=m_TLResultados.GetSelectedItem();
	m_dwSelectedItem=0;
	if(item)
		m_dwSelectedItem= m_TLResultados.GetItemData(item);
	if(m_CBUsuarios && m_CBUsuarios->GetCurSel()==-1)
		return;

	m_TLResultados.DeleteAllItems();
	m_TLResultados.DeleteColumn(7);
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
			columna="correspondencia.registrocr";
			break;
		case 7:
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
	CString buscar= m_EBuscar->GetEditText();
	if(!buscar.IsEmpty()) {
		toda+=" AND (correspondencia.titulo LIKE '%" + buscar + "%' ";
		toda+=" OR correspondencia.asunto LIKE '%" + buscar + "%'";
		toda+=" OR correspondencia.destinatario LIKE '%" + buscar + "%'";
		toda+=" OR correspondencia.registrocr LIKE '%" + buscar + "%'";
		toda+=") ";
	}
	if(!m_CBUsuarios || m_CBUsuarios->GetItemData(m_CBUsuarios->GetCurSel())!=0) {
		CString temp;
		temp.Format(" AND (correspondencia.responsable='%d' OR correspondencia.responsable='%s')", m_CBUsuarios ? m_CBUsuarios->GetItemData(m_CBUsuarios->GetCurSel()) : m_pUsuario3->GetID(), m_CBUsuarios ? m_CBUsuarios->GetItem(m_CBUsuarios->GetCurSel()) : m_pUsuario3->GetNombreCompleto());
		toda+=temp;
	}
	if(!m_CBContratos || m_CBContratos->GetItemData(m_CBContratos->GetCurSel())!=-1) {

		CString temp;
		temp.Format(" AND correspondencia.contrato='%d'", m_CBContratos ? m_CBContratos->GetItemData(m_CBContratos->GetCurSel()) : 0);
		toda+=temp;
	}
	if(!m_CBContratosGrupo || m_CBContratosGrupo->GetItemData(m_CBContratosGrupo->GetCurSel())!=0) {

		CString temp;
		temp.Format(" AND correspondencia.grupo='%d'", m_CBContratosGrupo ? m_CBContratosGrupo->GetItemData(m_CBContratosGrupo->GetCurSel()): 0);
		toda+=temp;
	}
	query= "SELECT correspondencia.id,correspondencia.fecha,IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central') AS contrato \
		   ,correspondencia.titulo,correspondencia.destinatario,correspondencia.estado,correspondencia.enviada,correspondencia.fechar AS repuesta,correspondencia.modificacion AS modificacion,correspondencia.registrocr AS consecutivo FROM correspondencia \
		   LEFT JOIN contratos ON (contratos.id=correspondencia.contrato) \
		   LEFT JOIN shared ON (shared.id=contratos.unidad) \
		   LEFT JOIN entidades ON (entidades.id=contratos.cliente) \
		   WHERE (correspondencia.estado IS NULL OR correspondencia.estado!=-1) " + toda + " ORDER BY " + columna + " " + ordenar;
	if(m_bLimitador)
		query+= " LIMIT " + AfxGetApp()->GetProfileString("correspondencia", "limite", "2000");
	// if(query!=m_szOldQuery) {
	// m_szOldQuery= query;
	m_pConector->Query(query, query_correspondencia, this);
	// }
	if(pResult)
		*pResult=0;
}

void CCorrespondenciaRecibidaView::OnNuevaCorrespondencia(UINT id) {

	AfxGetApp()->WriteProfileInt("correspondencia", "nueva", id/*id==4201*/);
	if(id==4201)
		m_BNuevo->SetText("Enviada");
	else m_BNuevo->SetText("Recibida");
	OnArchivoNuevo();
}

void CCorrespondenciaRecibidaView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if(::IsWindow(m_TLResultados)) 
		m_TLResultados.MoveWindow(5,5,cx-10,cy-10);
}

void CCorrespondenciaRecibidaView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	SetTimer(1, 100, NULL);
	CFormViewOrganizationExample17::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

void CCorrespondenciaRecibidaView::OnDestroy()
{
	KillTimer(1);
	if(m_CBUsuarios)
		AfxGetApp()->WriteProfileInt("correspondencia", "usuario", m_CBUsuarios->GetItemData(m_CBUsuarios->GetCurSel()));
	if(m_CBContratos)
		AfxGetApp()->WriteProfileInt("correspondencia", "contrato", m_CBContratos->GetItemData(m_CBContratos->GetCurSel()));
	CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();
	if(::IsWindow(main->m_wndRibbonBar)) {
		for(int i=0; i<main->m_wndRibbonBar.GetCategoryCount(); i++) {

			CMFCRibbonCategory *cat= main->m_wndRibbonBar.GetCategory(i);
			if(cat->GetContextID()==m_nToolBarID) {
				main->m_wndRibbonBar.RemoveCategory(i);
				i--;
			}
		}
		main->m_wndRibbonBar.RecalcLayout();
		main->m_wndRibbonBar.RedrawWindow();
	}
	CFormViewOrganizationExample17::OnDestroy();
}

void CCorrespondenciaRecibidaView::OnCbContratosGrupoKillFocus() {
	
	if(m_CBContratosGrupo && m_CBContratosGrupo->GetCurSel()==-1) {
		SetErrorEx(NULL, "Por favor seleccione un grupo valido.", 2, "Correspondencia");
	} else {
		OnColumnClick(NULL, NULL);
	}
}

void CCorrespondenciaRecibidaView::OnCbContratosKillFocus() {
	
	if(m_CBContratos && m_CBContratos->GetCurSel()==-1) {
		SetErrorEx(NULL, "Por favor seleccione un contrato valido.", 2, "Correspondencia");
	} else {
		UpdateGrupos();
		OnColumnClick(NULL, NULL);
	}
}

void CCorrespondenciaRecibidaView::UpdateGrupos() {

	if(m_CBContratosGrupo) {

		m_pConector->KillQuery(query_grupos, this);
		m_CBContratosGrupo->RemoveAllItems();
		CQuery query("grupo_correspondencia");

		query+="id";
		query+="nombre";

		CString temp;
		temp.Format("contrato='%d' AND (estado IS NULL OR estado!=-1)", m_CBContratos->GetItemData(m_CBContratos->GetCurSel()));
		m_pConector->Query(query.GetSelect(temp), query_grupos, this);
	}
}

void CCorrespondenciaRecibidaView::OnCbUsuarioKillFocus() {
	
	if(m_CBUsuarios && m_CBUsuarios->GetCurSel()==-1) {
		SetErrorEx(NULL, "Por favor seleccione un usuario valido.", 2, "Correspondencia");
	} else {
		OnColumnClick(NULL, NULL);
	}
}

void CCorrespondenciaRecibidaView::OnUpdateSeleccionar(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->IsAdmin(this));
}

void CCorrespondenciaRecibidaView::OnUpdateGrupo(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_CBContratosGrupo && m_CBContratosGrupo->GetCount());
}

void CCorrespondenciaRecibidaView::OnTimer(UINT_PTR nIDEvent)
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
					main->m_wndRibbonBar.ShowContextCategories(m_nToolBarID);
					if(main->m_wndRibbonBar.GetHideFlags()==0)
						main->m_wndRibbonBar.ActivateContextCategory(m_nToolBarID);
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

void CCorrespondenciaRecibidaView::OnLimitador() {

	m_bLimitador=!m_bLimitador;
	OnColumnClick( NULL, NULL);
}

void CCorrespondenciaRecibidaView::OnUpdateLimitador(CCmdUI *pCmdUI) {

	pCmdUI->SetCheck(m_bLimitador);
	pCmdUI->Enable(m_TLResultados.GetItemCount()>=atoi(AfxGetApp()->GetProfileString("correspondencia", "limite", "2000")));
}
