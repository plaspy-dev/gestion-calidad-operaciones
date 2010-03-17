// CalidadComun.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "CalidadComun.h"
# include "AccionesPreventivasPropuestasYLicitacionesView.h"
# include "ActaComitePropuestasView.h"
# include "IndicadoresDeGestionPropuestasView.h"
# include "AccionesPreventivasRealizacionDeProductoView.h"
# include "ActaComiteRealizacionView.h"
# include "IndicadoresDeGestionRealizacionView.h"
# include "AccionesPreventivasComprasYServiciosView.h"
# include "ActaComiteComprasView.h"
# include "IndicadoresDeGestionComprasView.h"
# include "AccionesPreventivasFinanciero.h"
# include "ActaComiteFinancieroView.h"
# include "IndicadoresDeGestionFinancieroView.h"
# include "AccionesPreventivasRecursosHumanosView.h"
# include "ActaComiteRecursosHumanosView.h"
# include "IndicadoresDeGestionRecursosHumanosView.h"
# include "AccionesPreventivasGerenciaView.h"
# include "ActaComiteGerenciaView.h"
# include "IndicadoresDeGestionGerenciaView.h"
# include "AccionesPreventivasCalidadView.h"
# include "ActaComiteCalidadView.h"
# include "IndicadoresDeGestionCalidadView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


static AFX_EXTENSION_MODULE CalidadComunDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CCalidadComunApp

BEGIN_MESSAGE_MAP(CCalidadComunApp, CWinApp)
END_MESSAGE_MAP()


// CCalidadComunApp construction

CCalidadComunApp::CCalidadComunApp()
{	
}


// The one and only CCalidadComunApp object

CCalidadComunApp theApp;


// CCalidadComunApp initialization

BOOL CCalidadComunApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(CalidadComunDLL, m_hInstance))
		return false;
	return TRUE;
}


STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\70CalidadComun"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Calidad"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo de Calidad"))!= ERROR_SUCCESS)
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

		if( (result= key.DeleteSubKey("70CalidadComun"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("70CalidadComun"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(CalidadComunDLL);
	(*funciones).Add("AccionesPreventivasPropuestasYLicitacionesView");
	(*funciones).Add("ActaComitePropuestasView");
	(*funciones).Add("IndicadoresDeGestionPropuestasView");
	(*funciones).Add("AccionesPreventivasRealizacionDeProductoView");
	(*funciones).Add("ActaComiteRealizacionView");
	(*funciones).Add("IndicadoresDeGestionRealizacionView");
	(*funciones).Add("AccionesPreventivasComprasYServiciosView");
	(*funciones).Add("ActaComiteComprasView");
	(*funciones).Add("IndicadoresDeGestionComprasView");
	(*funciones).Add("AccionesPreventivasFinanciero");
	(*funciones).Add("ActaComiteFinancieroView");
	(*funciones).Add("IndicadoresDeGestionFinancieroView");
	(*funciones).Add("AccionesPreventivasRecursosHumanosView");
	(*funciones).Add("ActaComiteRecursosHumanosView");
	(*funciones).Add("IndicadoresDeGestionRecursosHumanosView");
	(*funciones).Add("AccionesPreventivasGerenciaView");
	(*funciones).Add("ActaComiteGerenciaView");
	(*funciones).Add("IndicadoresDeGestionGerenciaView");
	(*funciones).Add("AccionesPreventivasCalidadView");
	(*funciones).Add("ActaComiteCalidadView");
	(*funciones).Add("IndicadoresDeGestionCalidadView");
	return 1;
}


__declspec(dllexport) CMultiDocTemplateXP *AccionesPreventivasPropuestasYLicitacionesView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAccionesPreventivasPropuestasYLicitacionesView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAccionesPreventivasPropuestasYLicitacionesView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acciones preventivas y correctivas";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ActaComitePropuestasView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CActaComitePropuestasView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CActaComitePropuestasView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acta de comité";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *IndicadoresDeGestionPropuestasView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CIndicadoresDeGestionPropuestasView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CIndicadoresDeGestionPropuestasView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Indicadores de gestión";
	*parent= "Propuestas y licitaciones";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AccionesPreventivasRealizacionDeProductoView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAccionesPreventivasRealizacionDeProductoView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAccionesPreventivasRealizacionDeProductoView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acciones preventivas y correctivas";
	*parent= "Realización de producto";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ActaComiteRealizacionView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CActaComiteRealizacionView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CActaComiteRealizacionView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acta de comité";
	*parent= "Realización de producto";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *IndicadoresDeGestionRealizacionView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CIndicadoresDeGestionRealizacionView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CIndicadoresDeGestionRealizacionView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Indicadores de gestión";
	*parent= "Realización de producto";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AccionesPreventivasComprasYServiciosView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAccionesPreventivasComprasYServiciosView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAccionesPreventivasComprasYServiciosView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acciones preventivas y correctivas";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ActaComiteComprasView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CActaComiteComprasView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CActaComiteComprasView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acta de comité";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *IndicadoresDeGestionComprasView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CIndicadoresDeGestionComprasView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CIndicadoresDeGestionComprasView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Indicadores de gestión";
	*parent= "Compras y servicios";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AccionesPreventivasFinanciero(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAccionesPreventivasFinanciero")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAccionesPreventivasFinanciero));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acciones preventivas y correctivas";
	*parent= "Financiero";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ActaComiteFinancieroView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CActaComiteFinancieroView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CActaComiteFinancieroView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acta de comité";
	*parent= "Financiero";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *IndicadoresDeGestionFinancieroView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CIndicadoresDeGestionFinancieroView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CIndicadoresDeGestionFinancieroView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Indicadores de gestión";
	*parent= "Financiero";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AccionesPreventivasRecursosHumanosView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAccionesPreventivasRecursosHumanosView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAccionesPreventivasRecursosHumanosView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acciones preventivas y correctivas";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ActaComiteRecursosHumanosView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CActaComiteRecursosHumanosView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CActaComiteRecursosHumanosView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acta de comité";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *IndicadoresDeGestionRecursosHumanosView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CIndicadoresDeGestionRecursosHumanosView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CIndicadoresDeGestionRecursosHumanosView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Indicadores de gestión";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AccionesPreventivasGerenciaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAccionesPreventivasGerenciaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAccionesPreventivasGerenciaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acciones preventivas y correctivas";
	*parent= "Gerencia";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ActaComiteGerenciaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CActaComiteGerenciaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CActaComiteGerenciaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acta de comité";
	*parent= "Gerencia";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *IndicadoresDeGestionGerenciaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CIndicadoresDeGestionGerenciaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CIndicadoresDeGestionGerenciaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Indicadores de gestión";
	*parent= "Gerencia";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AccionesPreventivasCalidadView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAccionesPreventivasCalidadView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAccionesPreventivasCalidadView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acciones preventivas y correctivas";
	*parent= "Calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ActaComiteCalidadView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CActaComiteCalidadView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CActaComiteCalidadView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Acta de comité";
	*parent= "Calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *IndicadoresDeGestionCalidadView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CIndicadoresDeGestionCalidadView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CIndicadoresDeGestionCalidadView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Indicadores de gestión";
	*parent= "Calidad";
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
//	*parent= "";
//	return pDocTemplate;
//}
