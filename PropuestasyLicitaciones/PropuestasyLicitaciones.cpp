// PropuestasyLicitaciones.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "PropuestasyLicitaciones.h"
# include "AuditoriaDeLaPropuestaView.h"
# include "FactibilidadYRevisionView.h"
# include "RelacionDePropuestasView.h"
# include "VerificacionDeOpcionesDeContratacionView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE PropuestasYLicitacionesDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CPropuestasyLicitacionesApp

BEGIN_MESSAGE_MAP(CPropuestasyLicitacionesApp, CWinApp)
END_MESSAGE_MAP()


// CPropuestasyLicitacionesApp construction
CPropuestasyLicitacionesApp::CPropuestasyLicitacionesApp()
{
}


// The one and only CPropuestasyLicitacionesApp object
CPropuestasyLicitacionesApp theApp;


// CPropuestasyLicitacionesApp initialization
BOOL CPropuestasyLicitacionesApp::InitInstance()
{
	CWinApp::InitInstance();
	if (!AfxSocketInit())
	{
		AfxMessageBox(104);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(PropuestasYLicitacionesDLL, m_hInstance))
		return false;
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// DllRegisterServer - Adds entries to the system registry

STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\00Propuestas y licitaciones"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Propuestas y licitaciones"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo de Propuestas y licitaciones"))!= ERROR_SUCCESS)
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

		if( (result= key.DeleteSubKey("00Propuestas y licitaciones"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("00Propuestas y licitaciones"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}

__declspec(dllexport) CMultiDocTemplateXP *RelacionDePropuestasView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CRelacionDePropuestasView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CRelacionDePropuestasView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Relación de propuestas";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *VerificacionDeOpcionesDeContratacionView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CVerificacionDeOpcionesDeContratacionView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CVerificacionDeOpcionesDeContratacionView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Verificación de opciones de contratación";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *FactibilidadYRevisionView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CFactibilidadYRevisionView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CFactibilidadYRevisionView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Factibilidad";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AuditoriaDeLaPropuestaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAuditoriaDeLaPropuestaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAuditoriaDeLaPropuestaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Auditoría de la propuesta";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}
__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewPYL(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent) {

	// cargamos mas documentos desde dll
	HINSTANCE hDLL;
	// cargamos todos los nombres de las funciones
	hDLL = LoadLibrary("RealizacionDeProducto.dll");
	LPDLLFUNC3 lpfnDllFunc;
	lpfnDllFunc = (LPDLLFUNC3)::GetProcAddress(hDLL,__FUNCTION__);
	if (lpfnDllFunc) 
		return lpfnDllFunc(strLabel, permisos, dwGrupo, parent);
	return NULL;
}

__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(PropuestasYLicitacionesDLL);
	(*funciones).Add("RelacionDePropuestasView");
	(*funciones).Add("VerificacionDeOpcionesDeContratacionView");
	(*funciones).Add("FactibilidadYRevisionView");
	(*funciones).Add("AuditoriaDeLaPropuestaView");
	(*funciones).Add("CorrespondenciaRecibidaViewPYL");	
	return 1;
}
