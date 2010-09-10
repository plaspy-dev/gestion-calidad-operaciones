// RealizacionDeProducto.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
# include "CorrespondenciaRecibidaView.h"
# include "FichaTecnicaView.h"
# include "PlanDeProyectoView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE RealizacionDeProductoDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;
// CRealizacionDeProductoApp

BEGIN_MESSAGE_MAP(CRealizacionDeProductoApp, CWinApp)
END_MESSAGE_MAP()


// CRealizacionDeProductoApp construction

CRealizacionDeProductoApp::CRealizacionDeProductoApp()
{
}


// The one and only CRealizacionDeProductoApp object

CRealizacionDeProductoApp theApp;


// CRealizacionDeProductoApp initialization

BOOL CRealizacionDeProductoApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(RealizacionDeProductoDLL, m_hInstance))
		return false;
	return TRUE;
}


STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\10Realizacion de producto"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Realizacion de producto"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo de Realizacion de producto"))!= ERROR_SUCCESS)
			return result;
		TCHAR szEXEPath[MAX_PATH];
		ASSERT(g_hInstance);
		GetModuleFileName(g_hInstance, szEXEPath, MAX_PATH);
		if( (result= key.SetStringValue( "FullPath", szEXEPath))!= ERROR_SUCCESS)
			return result;
		key.Close();
		return S_OK;
	}
	return result;
}

/////////////////////////////////////////////////////////////////////////////
// DllUnregisterServer - Removes entries from the system registry
STDAPI DllUnregisterServer(void)
{
	CRegKey key;
	HRESULT result;
	if( (result= key.Open( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\addins\\"))==ERROR_SUCCESS) {

		if( (result= key.DeleteSubKey("10Realizacion de producto"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("10Realizacion de producto"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}

__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(RealizacionDeProductoDLL);
	(*funciones).Add("PlanDeProyectoView");
	(*funciones).Add("FichaTecnicaView");
	return 1;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCorrespondenciaRecibidaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCorrespondenciaRecibidaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Correspondencia";
	*parent= "";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *FichaTecnicaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CFichaTecnicaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CFichaTecnicaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Ficha técnica contratos";
	*parent= "Contratos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewPYL(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCorrespondenciaRecibidaViewPYL")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCorrespondenciaRecibidaViewPYL));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Correspondencia";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewCYS(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCorrespondenciaRecibidaViewCYS")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCorrespondenciaRecibidaViewCYS));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Correspondencia";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewF(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCorrespondenciaRecibidaViewF")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCorrespondenciaRecibidaViewF));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Correspondencia";
	*parent= "Financiero";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewGRH(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCorrespondenciaRecibidaViewGRH")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCorrespondenciaRecibidaViewGRH));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Correspondencia";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewG(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCorrespondenciaRecibidaViewG")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCorrespondenciaRecibidaViewG));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Correspondencia";
	*parent= "Planeación Estratégica";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *PlanDeProyectoView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CPlanDeProyectoView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CPlanDeProyectoView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Plan de proyecto";
	*parent= "Realización de producto";
	return pDocTemplate;
}