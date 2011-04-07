// Gerencia.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "Gerencia.h"
# include "RevisionPorLaDireccionView.h"
#include "FlujoDeCajaView.h"
#include "NovedadesAsalariales.h"
#include "ControlPresupuestoView.h"
#include "ControlCostosView.h"
#include "VerificacionDePresupuestoView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


static AFX_EXTENSION_MODULE GerenciaDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;


// CGerenciaApp

BEGIN_MESSAGE_MAP(CGerenciaApp, CWinApp)
END_MESSAGE_MAP()


// CGerenciaApp construction

CGerenciaApp::CGerenciaApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CGerenciaApp object

CGerenciaApp theApp;


// CGerenciaApp initialization

BOOL CGerenciaApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(GerenciaDLL, m_hInstance))
		return false;
	return TRUE;
}


STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	DllUnregisterServer();

	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\005Gerencia"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Planeación Estratégica"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo de Gerencia"))!= ERROR_SUCCESS)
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

		if( (result= key.DeleteSubKey("50Gerencia"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("50Gerencia"))!=ERROR_SUCCESS) {
				// return result;
			}
		if( (result= key.DeleteSubKey("000Gerencia"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("000Gerencia"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(GerenciaDLL);
	(*funciones).Add("RevisionPorLaDireccionView");
	(*funciones).Add("FlujoDeCajaView");
	(*funciones).Add("FactibilidadYRevisionView");
	(*funciones).Add("NominaView");
	(*funciones).Add("ContratoDeConsultoriaView");
	(*funciones).Add("NovedadesAsalariales");
	(*funciones).Add("ControlPresupuestoView");
	(*funciones).Add("ControlCostosView");
	(*funciones).Add("VerificacionDePresupuestoView");
	return 1;
}

__declspec(dllexport) CMultiDocTemplateXP *ContratoDeConsultoriaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent) {

	// cargamos mas documentos desde dll
	HINSTANCE hDLL;
	// cargamos todos los nombres de las funciones
	hDLL = LoadLibrary("RecursosHumanos.dll");
	LPDLLFUNC3 lpfnDllFunc;
	lpfnDllFunc = (LPDLLFUNC3)::GetProcAddress(hDLL,__FUNCTION__);
	if (lpfnDllFunc) 
		return lpfnDllFunc(strLabel, permisos, dwGrupo, parent);
	return NULL;
}

__declspec(dllexport) CMultiDocTemplateXP *NominaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent) {

	// cargamos mas documentos desde dll
	HINSTANCE hDLL;
	// cargamos todos los nombres de las funciones
	hDLL = LoadLibrary("RecursosHumanos.dll");
	LPDLLFUNC3 lpfnDllFunc;
	lpfnDllFunc = (LPDLLFUNC3)::GetProcAddress(hDLL,__FUNCTION__);
	if (lpfnDllFunc) 
		return lpfnDllFunc(strLabel, permisos, dwGrupo, parent);
	return NULL;
}

__declspec(dllexport) CMultiDocTemplateXP *FactibilidadYRevisionView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent) {

	// cargamos mas documentos desde dll
	HINSTANCE hDLL;
	// cargamos todos los nombres de las funciones
	hDLL = LoadLibrary("PropuestasyLicitaciones.dll");
	LPDLLFUNC3 lpfnDllFunc;
	lpfnDllFunc = (LPDLLFUNC3)::GetProcAddress(hDLL,__FUNCTION__);
	if (lpfnDllFunc) 
		return lpfnDllFunc(strLabel, permisos, dwGrupo, parent);
	return NULL;
}

__declspec(dllexport) CMultiDocTemplateXP *RevisionPorLaDireccionView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CRevisionPorLaDireccionView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CRevisionPorLaDireccionView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Revisión por la dirección";
	*parent= "Planeación Estratégica";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *FlujoDeCajaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CFlujoDeCajaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CFlujoDeCajaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Flujo de caja";
	*parent= "Planeación Estratégica";
	return pDocTemplate;
}


__declspec(dllexport) CMultiDocTemplateXP *NovedadesAsalariales(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CNovedadesAsalariales")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CNovedadesAsalariales));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Novedades saláriales";
	*parent= "Planeación Estratégica";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ControlPresupuestoView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CControlPresupuestoView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CControlPresupuestoView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Control presupuesto";
	*parent= "Planeación Estratégica";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ControlCostosView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CControlCostosView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CControlCostosView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Control costos";
	*parent= "Planeación Estratégica";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *VerificacionDePresupuestoView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CVerificacionDePresupuestoView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CVerificacionDePresupuestoView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Verificación de presupuesto";
	*parent= "Planeación Estratégica";
	return pDocTemplate;
}

//__declspec(dllexport) CMultiDocTemplateXP *(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
//{
//	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "C")) 
//		return NULL;
//	CWinApp* pApp = AfxGetApp();
//	ASSERT(pApp != NULL);
//	CMultiDocTemplateXP *pDocTemplate;
//
//	pDocTemplate =  new CMultiDocTemplateXP(128,
//		RUNTIME_CLASS(CComponentesDoc),
//		RUNTIME_CLASS(CMDIChildWndXP),
//		RUNTIME_CLASS(C));
//	pApp->AddDocTemplate(pDocTemplate);
//	*strLabel = "";
//	*parent= "Planeación Estratégica";
//	return pDocTemplate;
//}
