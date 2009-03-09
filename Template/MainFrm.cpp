// MainFrm.cpp : implementación de la clase CMainFrame
//

#include "stdafx.h"
#include "Template.h"
# include "TemplateView.h"
# include "fichatecnicaview.h"
#include "CorrespondenciaRecibidaView.h"
#include "EvaluacionProveedoresView.h"
#include "OrdenDeCompraView.h"
#include "CajaMenorView.h"
#include "AdquisicionesDeBienesYServicios.h"
#include "NominaView.h"
#include "ControlFotocopiasView.h"
#include "MovimientoBancos.h"
#include "CuentasPorView.h"
#include "RequisicionView.h"
#include "NoConformidadesView.h"
#include "EvaluacionDesempeno.h"
#include "RevisionPorLaDireccionView.h"
#include "AuditoriaInternaView.h"
#include "ProgramaDeAuditoriaView.h"
#include "ListaVerificacionAuditoriaView.h"
#include "InformeAuditoriaCalidad.h"
#include "EncuentaSatisfaccionAuditadoView.h"
#include "BaseDeDatosRecusosHumanosView.h"
#include "NovedadesPersonalView.h"
# include "HojaDeVidaView.h"
#include "ControlyEficaciaCapacitacionesView.h"
#include "ManualDeFuncionesView.h"
#include "PerfilDeCargoView.h"
#include "VerificacionDeCompetenciasView.h"
#include "RelacionDePropuestasView.h"
#include "VerificacionDeOpcionesDeContratacionView.h"
#include "FactibilidadYRevisionView.h"
#include "AuditoriaDeLaPropuestaView.h"
#include "FacturaView.h"

// acciones preventivas
#include "AccionesPreventivasPropuestasYLicitacionesView.h"
#include "AccionesPreventivasRealizacionDeProductoView.h"
#include "AccionesPreventivasComprasYServiciosView.h"
#include "AccionesPreventivasFinanciero.h"
#include "AccionesPreventivasRecursosHumanosView.h"
#include "AccionesPreventivasGerenciaView.h"

// actas de comite
#include "ActaComitePropuestasView.h"
#include "ActaComiteRealizacionView.h"
#include "ActaComiteComprasView.h"
#include "ActaComiteFinancieroView.h"
#include "ActaComiteRecursosHumanosView.h"
#include "ActaComiteGerenciaView.h"

// indicadores de gestion
#include "IndicadoresDeGestionPropuestasView.h"
#include "IndicadoresDeGestionRealizacionView.h"
#include "IndicadoresDeGestionComprasView.h"
#include "IndicadoresDeGestionFinancieroView.h"
#include "IndicadoresDeGestionRecursosHumanosView.h"
#include "IndicadoresDeGestionGerenciaView.h"

#include "CuentaDeCobroView.h"
#include "RecibosDeCajaView.h"


#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

# define	ANIMATION_TIMER			300
# define	TIMER_EVENT				32000


// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWndXP)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWndXP)
	ON_WM_CREATE()
	ON_UPDATE_COMMAND_UI(ID_VER_NAVEGADOR, OnUpdateVerNavegador)
	ON_COMMAND(ID_CONFIGURACION_SERVIDORES, OnConfiguracionServidores)
	ON_WM_TIMER()
	ON_UPDATE_COMMAND_UI(ID_FILE_NEW, OnUpdateFileNew)
	ON_MESSAGE(WM_QUERYCONECTOR,OnQueryConector)
	ON_MESSAGE(WM_QUERYUSUARIO,OnQueryUsuario) 
	ON_MESSAGE(WM_MYSQL,OnMySQL)
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,
	ID_INDICATOR_EXT,
	ID_INDICATOR_EXT,
	ID_INDICATOR_EXT,
	ID_INDICATOR_EXT,
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
};


// Construcción y destrucción de CMainFrame

CMainFrame::CMainFrame()
{
	m_pUsuario= NULL;
	m_nAnimation=0;
}

CMainFrame::~CMainFrame()
{
	if(m_pUsuario)
		delete m_pUsuario;
}


int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWndXP::OnCreate(lpCreateStruct) == -1)
		return -1;
	// barra de herramientas principal
	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_HIDE_INPLACE | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("No se pudo crear la barra de herramientas\n");
		return -1;      // No se pudo crear
	}
	// barra de estado
	if (!m_wndStatusBar.CreateStatusBar(this, indicators, sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("No se pudo crear la barra de estado\n");
		return -1;      // Fehler beim Erzeugen
	}
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	CREATE_JDOCK(this);

	// barras de herramientas
	if (!m_pNavBar.Create(_T("Navegador"),WS_CHILD, this, 200))
	{
		TRACE0("Failed to create my bar2\n");
		return -1;
	}

	m_pNavBar.SetBarStyle(m_pNavBar.GetBarStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);
	m_pNavBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_pNavBar, AFX_IDW_DOCKBAR_RIGHT);


	// los tabs
	DWORD style = MT_TOP | MT_IMAGES;
	style|= AfxGetApp()->GetProfileInt("control", "showtab", 1)==2 ? MT_HIDEWLT2VIEWS : 0;
	m_mdiTabs.Create(this, style);

	// el conector
	m_pConector.SetMainFrame(this);
	m_pConector.Cargar();

	// barra de estado
	m_wndStatusBar.SetMode(1, XSB_PROGRESS | XSB_SMOOTH);
	m_wndStatusBar.SetRange(1, 0, 100);
	m_wndStatusBar.SetWidth(1, 100);
	m_wndStatusBar.GetProgressCtrl(1)->SetShowText(false);
	m_wndStatusBar.SetMode(2, XSB_TEXT | DT_CENTER);
	m_wndStatusBar.SetText(2, " ");
	m_wndStatusBar.SetWidth( 2, 100);

	if( AfxGetApp()->GetProfileInt("control", "animation", 1)) {
		m_wndStatusBar.SetMode(4, XSB_BITMAP | DT_CENTER);
		CString temp;
		temp.Format("%d", IDB_BLOADING1);
		m_nAnimation=IDB_BLOADING1;
		m_wndStatusBar.SetBitmap(4, temp, temp);
		SetTimer(ANIMATION_TIMER, AfxGetApp()->GetProfileInt("control", "animationtimer", 200), NULL);
	} else {
		m_wndStatusBar.SetMode(4, XSB_TEXT | DT_CENTER);
		m_wndStatusBar.SetNumber(4, 0, 0);
	}

	m_wndStatusBar.SetMode(3, XSB_TEXT | DT_CENTER);
	m_wndStatusBar.SetText(3, " ", " ");
	m_wndStatusBar.SetWidth(3, 100);

	m_DefaultNewMenu.LoadToolBar(IDR_MAINFRAME, NULL);

	m_LogoMdiClientWnd.SetFlash(CApplicacion::GetAppPath( AfxGetApp()->GetProfileString("swfop", "archivo", "logo.swf")), 
		AfxGetApp()->GetProfileInt("swfop", "ancho", 456),
		AfxGetApp()->GetProfileInt("swfop", "alto", 238),
		AfxGetApp()->GetProfileInt("swfop", "bkcolor", -1)
		);

	// Preserve the installation-path update from the archived Componentes DLL.
#if defined(ENABLE_ARCHIVED_INSTALL_REGISTRATION)
	TCHAR executablePath[MAX_PATH];
	const DWORD pathLength = GetModuleFileName(NULL, executablePath, MAX_PATH);
	if (pathLength && pathLength < MAX_PATH) {
		CString installPath(executablePath);
		installPath.MakeLower();
		CMyRegKey registration(HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey());
		registration.WriteString("", "InstallPath", installPath.Left(installPath.ReverseFind('\\') + 1));
	}
#endif
	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CMDIFrameWndXP::PreCreateWindow(cs) )
		return FALSE;
	return TRUE;
}


// Diagnósticos de CMainFrame

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWnd::Dump(dc);
}

#endif //_DEBUG


// Controladores de mensajes de CMainFrame


void CMainFrame::ResetToolbars() {

	DockControlBar(&m_wndToolBar,AFX_IDW_DOCKBAR_TOP);

	m_pNavBar.OnCerrar();

	DockControlBar(&m_pNavBar, AFX_IDW_DOCKBAR_RIGHT);

	m_pNavBar.LoadStateBar("Barras\\Barras");

	m_pNavBar.ShowWindow(SW_SHOW);

	RecalcLayout();
	AfxGetApp()->WriteProfileInt("control", "notstore", 1);
}

void CMainFrame::LoadState() {

	CWaitCursor wait;

	LoadBarState("barras\\Barras");
	m_pNavBar.LoadStateBar("Barras\\Barras");
	if( !AfxGetApp()->GetProfileInt("barras\\Barras", "store",0)) {
		m_pNavBar.ShowWindow(SW_SHOW);
	}
	CMDIFrameWndXP::LoadState();
}

void CMainFrame::SaveState() {

	if( !m_pUsuario || !m_pUsuario->GetID())

		return;

	CMDIFrameWndXP::SaveState();

	// m_PropBar.SaveBar("Barras\\Barras");
}

bool CMainFrame::Conectar() {

	FUNCTION_STACK_TRACE("AAAAAAAA");
	bool existe=false;
	if( m_pUsuario) 
		if( m_pUsuario->GetID())
			existe=true;	
	if( !m_pConector.GetDatabasesCount()) {

		// InitAsistente();
		m_pConector.SetMainFrame( this);
		m_pConector.Cargar();
		if(!m_pConector.GetDatabasesCount()) {
			OnConfiguracionServidores();
			if( !m_pConector.GetDatabasesCount())
				return false;
		}
	}

	KillTimer(50000);
	m_bConectando= true;
	m_pUsuario= new CUsuario3();

	if( GetDlgIngreso(existe, m_pUsuario)==IDOK) {

		if( !existe)
			m_pNavBar.m_Tree.DeleteAllItems();

		m_pConector.SetPasswd(m_pUsuario->GetContrasena());
		m_pConector.SetUser(m_pUsuario->GetCodificado());
		m_wndStatusBar.SetText(2, m_pUsuario->GetNombreCompleto());

		// registrarse en el chat
		SendMessage(WM_REGISTRARUSUARIO, 0, -2);
		if( !existe) {
			AfxGetApp()->WriteProfileInt("control", "loadstate", 1);
			LoadDocumentos();
			LoadState();
			m_pConector.Query("SELECT SYSDATE()", TIMER_EVENT, this);
		}
		SendMessageBroadCast(WM_QUERYUSUARIO, 0, (LPARAM)m_pUsuario);
		SendMessageBroadCast(WM_QUERYCONECTOR, 0, (LPARAM)&m_pConector);
		if( AfxGetApp()->GetProfileInt("control", "timeout", 300))
			SetTimer(50000, 1000, NULL);
		SAFE_DELETE(m_pFadeWnd);
		SendMessageBroadCast(WM_INACTIVIDAD, 0,1);
		AfxGetApp()->WriteProfileInt("control", "loadstate", 0);
		m_bConectando= false;
		return true;
	}
	delete m_pUsuario;
	m_pUsuario=NULL;
	return false;
}

bool CMainFrame::LoadDocumentos() {

	FUNCTION_STACK_TRACE("AAAAAAAB");

	HTREEITEM hRoot;
	CNewMenu *mimenu;

	hRoot= m_pNavBar.m_Tree.InsertItem("Propuestas y licitaciones");
	m_pNavBar.m_Tree.SetItemState(hRoot, TVIS_BOLD,TVIS_BOLD);
	mimenu= new CNewMenu();
	mimenu->CreateMenu();

	LoadDocument(mimenu, hRoot, "Relación de propuestas", IDR_TemplateTYPE ,RUNTIME_CLASS(CRelacionDePropuestasView),*m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Verificación de opciones de contratación", IDR_TemplateTYPE ,RUNTIME_CLASS(CVerificacionDeOpcionesDeContratacionView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Factibilidad y control de costos", IDR_TemplateTYPE ,RUNTIME_CLASS(CFactibilidadYRevisionView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Auditoria de la propuesta", IDR_TemplateTYPE ,RUNTIME_CLASS(CAuditoriaDeLaPropuestaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	LoadDocument(mimenu, hRoot, "Acciones preventivas y correctivas", IDR_TemplateTYPE ,RUNTIME_CLASS(CAccionesPreventivasPropuestasYLicitacionesView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Acta de comité", IDR_TemplateTYPE ,RUNTIME_CLASS(CActaComitePropuestasView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Indicadores de gestión", IDR_TemplateTYPE ,RUNTIME_CLASS(CIndicadoresDeGestionPropuestasView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	if(!m_pNavBar.m_Tree.GetChildItem(hRoot)) 
		m_pNavBar.m_Tree.DeleteItem(hRoot);

	hRoot= m_pNavBar.m_Tree.InsertItem("Realización de producto");
	m_pNavBar.m_Tree.SetItemState(hRoot, TVIS_BOLD,TVIS_BOLD);
	mimenu= new CNewMenu();
	mimenu->CreateMenu();

	LoadDocument(mimenu, hRoot, "Ficha técnica contratos", IDR_TemplateTYPE ,RUNTIME_CLASS(CFichaTecnicaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Correspondencia", IDR_TemplateTYPE ,RUNTIME_CLASS(CCorrespondenciaRecibidaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	LoadDocument(mimenu, hRoot, "Acciones preventivas y correctivas", IDR_TemplateTYPE ,RUNTIME_CLASS(CAccionesPreventivasRealizacionDeProductoView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Acta de comité", IDR_TemplateTYPE ,RUNTIME_CLASS(CActaComiteRealizacionView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Indicadores de gestión", IDR_TemplateTYPE ,RUNTIME_CLASS(CIndicadoresDeGestionRealizacionView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	if(!m_pNavBar.m_Tree.GetChildItem(hRoot)) 
		m_pNavBar.m_Tree.DeleteItem(hRoot);

	hRoot= m_pNavBar.m_Tree.InsertItem("Compras y servicios");
	m_pNavBar.m_Tree.SetItemState(hRoot, TVIS_BOLD,TVIS_BOLD);
	mimenu= new CNewMenu();
	mimenu->CreateMenu();

	LoadDocument(mimenu, hRoot, "Evaluación proveedores", IDR_TemplateTYPE ,RUNTIME_CLASS(CEvaluacionProveedoresView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Orden de compra", IDR_TemplateTYPE ,RUNTIME_CLASS(COrdenDeCompraView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Caja Menor", IDR_TemplateTYPE ,RUNTIME_CLASS(CCajaMenorView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Adquisición de bienes y servicios", IDR_TemplateTYPE ,RUNTIME_CLASS(CAdquisicionesDeBienesYServicios), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Control de fotocopias", IDR_TemplateTYPE ,RUNTIME_CLASS(CControlFotocopiasView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Requisición", IDR_TemplateTYPE ,RUNTIME_CLASS(CRequisicionView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	LoadDocument(mimenu, hRoot, "Acciones preventivas y correctivas", IDR_TemplateTYPE ,RUNTIME_CLASS(CAccionesPreventivasComprasYServiciosView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Acta de comité", IDR_TemplateTYPE ,RUNTIME_CLASS(CActaComiteComprasView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Indicadores de gestión", IDR_TemplateTYPE ,RUNTIME_CLASS(CIndicadoresDeGestionComprasView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	if(!m_pNavBar.m_Tree.GetChildItem(hRoot)) 
		m_pNavBar.m_Tree.DeleteItem(hRoot);

	hRoot= m_pNavBar.m_Tree.InsertItem("Financiero");
	m_pNavBar.m_Tree.SetItemState(hRoot, TVIS_BOLD,TVIS_BOLD);
	mimenu= new CNewMenu();
	mimenu->CreateMenu();

	LoadDocument(mimenu, hRoot, "Movimiento bancos", IDR_TemplateTYPE ,RUNTIME_CLASS(CMovimientoBancos), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Cuentas por pagar y cobrar", IDR_TemplateTYPE ,RUNTIME_CLASS(CCuentasPorView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Facturación", IDR_TemplateTYPE ,RUNTIME_CLASS(CFacturaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Cuenta de cobro", IDR_TemplateTYPE ,RUNTIME_CLASS(CCuentaDeCobroView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Recibo de caja", IDR_TemplateTYPE ,RUNTIME_CLASS(CRecibosDeCajaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	LoadDocument(mimenu, hRoot, "Acciones preventivas y correctivas", IDR_TemplateTYPE ,RUNTIME_CLASS(CAccionesPreventivasFinanciero), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Acta de comité", IDR_TemplateTYPE ,RUNTIME_CLASS(CActaComiteFinancieroView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Indicadores de gestión", IDR_TemplateTYPE ,RUNTIME_CLASS(CIndicadoresDeGestionFinancieroView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	if(!m_pNavBar.m_Tree.GetChildItem(hRoot)) 
		m_pNavBar.m_Tree.DeleteItem(hRoot);

	hRoot= m_pNavBar.m_Tree.InsertItem("Gestión de recursos humanos");
	m_pNavBar.m_Tree.SetItemState(hRoot, TVIS_BOLD,TVIS_BOLD);
	mimenu= new CNewMenu();
	mimenu->CreateMenu();

	LoadDocument(mimenu, hRoot, "Nómina", IDR_TemplateTYPE ,RUNTIME_CLASS(CNominaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Evaluación de desempeño", IDR_TemplateTYPE ,RUNTIME_CLASS(CEvaluacionDesempeno), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Base de datos de prestación de servicios", IDR_TemplateTYPE ,RUNTIME_CLASS(CBaseDeDatosRecusosHumanosView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Novedades de personal", IDR_TemplateTYPE ,RUNTIME_CLASS(CNovedadesPersonalView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Hoja de vida", IDR_TemplateTYPE ,RUNTIME_CLASS(CHojaDeVidaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Control y eficacia de capacitación", IDR_TemplateTYPE ,RUNTIME_CLASS(CControlyEficaciaCapacitacionesView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Manual de funciones", IDR_TemplateTYPE ,RUNTIME_CLASS(CManualDeFuncionesView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Perfil de cargo", IDR_TemplateTYPE ,RUNTIME_CLASS(CPerfilDeCargoView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Verificación de competencias", IDR_TemplateTYPE ,RUNTIME_CLASS(CVerificacionDeCompetenciasView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	LoadDocument(mimenu, hRoot, "Acciones preventivas y correctivas", IDR_TemplateTYPE ,RUNTIME_CLASS(CAccionesPreventivasRecursosHumanosView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Acta de comité", IDR_TemplateTYPE ,RUNTIME_CLASS(CActaComiteRecursosHumanosView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Indicadores de gestión", IDR_TemplateTYPE ,RUNTIME_CLASS(CIndicadoresDeGestionRecursosHumanosView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	if(!m_pNavBar.m_Tree.GetChildItem(hRoot)) 
		m_pNavBar.m_Tree.DeleteItem(hRoot);

	hRoot= m_pNavBar.m_Tree.InsertItem("Gerencia");
	m_pNavBar.m_Tree.SetItemState(hRoot, TVIS_BOLD,TVIS_BOLD);
	mimenu= new CNewMenu();
	mimenu->CreateMenu();

	LoadDocument(mimenu, hRoot, "Revisión por la dirección", IDR_TemplateTYPE ,RUNTIME_CLASS(CRevisionPorLaDireccionView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	LoadDocument(mimenu, hRoot, "Acciones preventivas y correctivas", IDR_TemplateTYPE ,RUNTIME_CLASS(CAccionesPreventivasGerenciaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Acta de comité", IDR_TemplateTYPE ,RUNTIME_CLASS(CActaComiteGerenciaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Indicadores de gestión", IDR_TemplateTYPE ,RUNTIME_CLASS(CIndicadoresDeGestionGerenciaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	if(!m_pNavBar.m_Tree.GetChildItem(hRoot)) 
		m_pNavBar.m_Tree.DeleteItem(hRoot);

	hRoot= m_pNavBar.m_Tree.InsertItem("Calidad");
	m_pNavBar.m_Tree.SetItemState(hRoot, TVIS_BOLD,TVIS_BOLD);
	mimenu= new CNewMenu();
	mimenu->CreateMenu();
	
	LoadDocument(mimenu, hRoot, "Consolidado de no conformidades", IDR_TemplateTYPE ,RUNTIME_CLASS(CNoConformidadesView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Plan de auditoria interna de calidad", IDR_TemplateTYPE ,RUNTIME_CLASS(CAuditoriaInternaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Programa de auditorias internas de calidad", IDR_TemplateTYPE ,RUNTIME_CLASS(CProgramaDeAuditoriaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Lista de verificación de auditoria interna", IDR_TemplateTYPE ,RUNTIME_CLASS(CListaVerificacionAuditoriaView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Informe de auditoria interna de calidad", IDR_TemplateTYPE ,RUNTIME_CLASS(CInformeAuditoriaCalidad), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
	LoadDocument(mimenu, hRoot, "Encuesta de satisfacción del auditado", IDR_TemplateTYPE ,RUNTIME_CLASS(CEncuentaSatisfaccionAuditadoView), *m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());

	if(!m_pNavBar.m_Tree.GetChildItem(hRoot)) 
		m_pNavBar.m_Tree.DeleteItem(hRoot);

	CMDIFrameWndXP::LoadDocumentos(m_pUsuario->GetGrupo());
	return CMDIFrameWndXP::LoadDocumentos(*m_pUsuario->GetPermisos(), m_pUsuario->GetGrupo());
}

// Diagnósticos de CMainFrame

LRESULT CMainFrame::OnQueryConector(WPARAM wParam, LPARAM lParam) {

	if(lParam) {
		CWnd *temp= (CWnd *) lParam;
		temp->SendMessage( WM_QUERYCONECTOR, 0, (LPARAM) &m_pConector);
	}
	return (LRESULT) &m_pConector;
}

LRESULT CMainFrame::OnQueryUsuario(WPARAM wParam, LPARAM lParam) {

	if(lParam) {
		CWnd *temp= (CWnd *) lParam;
		temp->SendMessage( WM_QUERYUSUARIO, 1, (LPARAM) m_pUsuario);
	}
	return (LRESULT) m_pUsuario;
} 

int CMainFrame::OnMySQLThreadEnd(MySQLMessage *hilo) {

	PostMessage(WM_STATUSBAR, 2);
	if( hilo->GetID()>49000 || TIMER_EVENT==hilo->GetID()) {
		return 0;
	} else if( hilo->GetID()>99) {
	} else DeleteHilos(hilo);
	return 0;
}

int CMainFrame::OnMySQLQueryResult(MySQLMessage *message) {

	switch( message->GetID()) {
		case TIMER_EVENT:
			{
				CMyTime tiempo(message->GetAt(0));
				m_pTServidor=tiempo;
				m_pTLocal= CTime::GetCurrentTime();
				m_psDiferencia= m_pTLocal-m_pTServidor;
				SetTimer(TIMER_EVENT, 1000, NULL);
				SendMessageBroadCast(WM_QUERYTIME, 0, (LPARAM)&m_pTServidor);
			}
		case 50001: // no se hace nada
			return 0;
	}
	if( message->GetID()>99) {
		PostMessage(WM_STATUSBAR, 1);
	} else Messages(message); // SOLO en el caso de NEW_XML
	return 0;
}

int CMainFrame::OnQueryEmpty(int owner) {

	switch( owner) {
		case TIMER_EVENT:
		case 50001: // no se hace nada
			return 0;
	}
	return 0;
}

int CMainFrame::OnQueryTitle(MySQLMessage *message) {

	switch( message->GetID()) {
		case TIMER_EVENT:
		case 50001: // no se hace nada
		case 50000: // chat
			return 0;
	}
	return 0;
}

LRESULT CMainFrame::OnMySQL(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage *mensaje= (CMySQLMessage *)lParam;
	switch( wParam) 
	{
	case THREAD_END:
		if(mensaje->GetParent()==this)
			OnMySQLThreadEnd(mensaje);
		else 
			PostMessage( WM_STATUSBAR, 2);
		break;
	case QUERY_COUNT2:
		PostMessage( WM_STATUSBAR, 0, mensaje->GetCount());
		break;
	case QUERY_RESULT:
		if(mensaje->GetParent()==this)
			OnMySQLQueryResult(mensaje);
		else 
			PostMessage( WM_STATUSBAR, 1);
		break;
	case QUERY_TITLE:
		if(mensaje->GetParent()==this)
			OnQueryTitle(mensaje);
		break;
	case QUERY_EMPTY:
		if(mensaje->GetParent()==this)
			OnQueryEmpty(mensaje->GetID());
		break;
	case QUERY_ERROR:
		SetErrorEx(NULL, mensaje->GetAt(0)+ " \r\nMientras se realizaba la consulta\r\n" + mensaje->GetAt(1), 3, "mysql");
		break;
	}
	return 0;
}

bool CMainFrame::DeleteHilos( MySQLMessage *hilo) {
	return true;
}

bool CMainFrame::Messages( MySQLMessage *contenido) {

	FUNCTION_STACK_TRACE("AAAAAAAE");
	PostMessage( WM_STATUSBAR, 1);
	return true;
}

void CMainFrame::OnUpdateVerNavegador(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pUsuario!=NULL);
	CMDIFrameWndXP::OnUpdateVerNavegador(pCmdUI);
}

void CMainFrame::OnConfiguracionServidores()
{
	if( GetDlgDataBases()==IDOK) {

		if( m_pUsuario) {
			SetErrorEx(NULL, "Debe Reiniciar " + CApplicacion::GetAppName() + " para realizar los cambios", 0, "conector");
		} else {
			m_pConector.SetMainFrame( this);
			m_pConector.Cargar();
		}
	}
}

void CMainFrame::OnTimer(UINT nIDEvent)
{
	if( nIDEvent==TIMER_EVENT) {
		CTime tiempo= CTime::GetCurrentTime();
		CTimeSpan span(0, 0, 1, 0);
		if( tiempo<m_pTLocal || span < tiempo-m_pTLocal) {
			KillTimer(TIMER_EVENT);
			m_pConector.Query("SELECT SYSDATE()", TIMER_EVENT, this);
		} else {
			m_pTLocal= tiempo;
			m_pTServidor= m_pTLocal-m_psDiferencia;
		}
	} else if( nIDEvent==ANIMATION_TIMER) {

		if( !m_nCurrentHilos) {
			if( m_nAnimation!= IDB_BLOADING1) {
				m_nAnimation=IDB_BLOADING1;
				CString temp;
				temp.Format("%d", m_nAnimation);
				m_wndStatusBar.SetBitmap(4, temp, temp);
			}
			return;
		}
		if( m_nAnimation==IDB_BLOADING10) 
			m_nAnimation=IDB_BLOADING1;
		m_nAnimation++;
		CString temp;
		temp.Format("%d", m_nAnimation);
		m_wndStatusBar.SetBitmap(4, temp, temp);
	} else if( nIDEvent==50000) {
		// inactividad
		KillTimer(nIDEvent);
		return;
		m_nInactivo++;
		if( m_bInactivo || m_nInactivo>=AfxGetApp()->GetProfileInt("control", "timeout", 300)) {
			KillTimer(50000);
			SendMessage(WM_REGISTRARUSUARIO, 0, -3);
			SendMessageBroadCast(WM_INACTIVIDAD, 0,0);
			m_bInactivo=true;
			SAFE_DELETE(m_pFadeWnd);
			if( m_bFocus) {
				if( AfxGetApp()->GetProfileInt("control", "efecto", 1) && IsWindowsNT())
					m_pFadeWnd= new CFadeWnd(this);
				while( Conectar()==false) {
					if( AfxMessageBox( "Esta acción Cerrara SDGFinger.\n¿Desea Cerrarlo?", MB_ICONQUESTION | MB_YESNO)==IDYES) {
						PostMessage(WM_CLOSE);
						return;
					}
				}
				m_bInactivo=false;
				m_nInactivo=0;
			}
		}
	}
	CMDIFrameWndXP::OnTimer(nIDEvent);
}

void CMainFrame::OnUpdateFileNew(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(!m_pUsuario || AfxGetApp()->GetProfileInt("control", "timeout", 1));
}



