// ComprasYServicios.cpp : Defines the initialization routines for the DLL.
//

# include "stdafx.h"
# include "ComprasYServicios.h"
# include "EvaluacionProveedoresView.h"
# include "OrdenDeCompraView.h"
# include "CajaMenorView.h"
# include "AdquisicionesDeBienesYServicios.h"
# include "ControlFotocopiasView.h"
# include "RequisicionView.h"
#include "AprobacionViajesView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE ComprasYServiciosDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CComprasYServiciosApp

BEGIN_MESSAGE_MAP(CComprasYServiciosApp, CWinApp)
END_MESSAGE_MAP()


// CComprasYServiciosApp construction

CComprasYServiciosApp::CComprasYServiciosApp()
{
}


// The one and only CComprasYServiciosApp object
CComprasYServiciosApp theApp;

BOOL CComprasYServiciosApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(ComprasYServiciosDLL, m_hInstance))
		return false;
	return TRUE;
}

STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\20Compras y servicios"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Compras y servicios"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo de Compras y servicios"))!= ERROR_SUCCESS)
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

		if( (result= key.DeleteSubKey("20Compras y servicios"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("20Compras y servicios"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(ComprasYServiciosDLL);
	(*funciones).Add("EvaluacionProveedoresView");
	(*funciones).Add("OrdenDeCompraView");
	(*funciones).Add("CajaMenorView");
	// (*funciones).Add("AdquisicionesDeBienesYServicios");
	(*funciones).Add("ControlFotocopiasView");
	(*funciones).Add("RequisicionView");
	(*funciones).Add("AprobacionViajesView");
	(*funciones).Add("CorrespondenciaRecibidaViewCYS");
	return 1;
}

__declspec(dllexport) CMultiDocTemplateXP *EvaluacionProveedoresView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CEvaluacionProveedoresView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CEvaluacionProveedoresView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Evaluación proveedores";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *OrdenDeCompraView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "COrdenDeCompraView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(COrdenDeCompraView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Orden de compra";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CajaMenorView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCajaMenorView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCajaMenorView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Caja Menor";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AdquisicionesDeBienesYServicios(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAdquisicionesDeBienesYServicios")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAdquisicionesDeBienesYServicios));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Adquisición de bienes";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ControlFotocopiasView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CControlFotocopiasView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CControlFotocopiasView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Control de fotocopias";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *RequisicionView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CRequisicionView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CRequisicionView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Requisición";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AprobacionViajesView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAprobacionViajesView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAprobacionViajesView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Aprobación de viajes";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewCYS(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent) {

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
