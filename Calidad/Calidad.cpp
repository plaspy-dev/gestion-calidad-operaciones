// Calidad.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "Calidad.h"
# include "NoConformidadesView.h"
# include "AuditoriaInternaView.h"
# include "ProgramaDeAuditoriaView.h"
# include "ListaVerificacionAuditoriaView.h"
# include "InformeAuditoriaCalidad.h"
# include "EncuentaSatisfaccionAuditadoView.h"
#include "EncuestaDeSatisfaccionDelClienteView.h"
# include "PQRView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE CalidadDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CCalidadApp

BEGIN_MESSAGE_MAP(CCalidadApp, CWinApp)
END_MESSAGE_MAP()


// CCalidadApp construction

CCalidadApp::CCalidadApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CCalidadApp object

CCalidadApp theApp;


// CCalidadApp initialization

BOOL CCalidadApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(CalidadDLL, m_hInstance))
		return false;
	return TRUE;
}

STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\60Calidad"))==ERROR_SUCCESS) {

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

		if( (result= key.DeleteSubKey("60Calidad"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("60Calidad"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(CalidadDLL);
	(*funciones).Add("NoConformidadesView");
	(*funciones).Add("AuditoriaInternaView");
	(*funciones).Add("ProgramaDeAuditoriaView");
	(*funciones).Add("ListaVerificacionAuditoriaView");
	(*funciones).Add("InformeAuditoriaCalidad");
	(*funciones).Add("EncuentaSatisfaccionAuditadoView");
	(*funciones).Add("EncuestaDeSatisfaccionDelClienteView");
	(*funciones).Add("PQRView");
	return 1;
}


__declspec(dllexport) CMultiDocTemplateXP *NoConformidadesView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CNoConformidadesView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CNoConformidadesView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Consolidado de no conformidades";
	*parent= "Gestión de calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *AuditoriaInternaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CAuditoriaInternaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAuditoriaInternaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Plan de auditoría interna de calidad";
	*parent= "Gestión de calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ProgramaDeAuditoriaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CProgramaDeAuditoriaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CProgramaDeAuditoriaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Programa de auditorías internas de calidad";
	*parent= "Gestión de calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ListaVerificacionAuditoriaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CListaVerificacionAuditoriaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CListaVerificacionAuditoriaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Lista de verificación de auditoría interna";
	*parent= "Gestión de calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *InformeAuditoriaCalidad(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CInformeAuditoriaCalidad")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CInformeAuditoriaCalidad));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Informe de auditoría interna de calidad";
	*parent= "Gestión de calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *EncuentaSatisfaccionAuditadoView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CEncuentaSatisfaccionAuditadoView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CEncuentaSatisfaccionAuditadoView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Encuesta de satisfacción del auditado";
	*parent= "Gestión de calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *EncuestaDeSatisfaccionDelClienteView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CEncuestaDeSatisfaccionDelClienteView"))
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CEncuestaDeSatisfaccionDelClienteView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Encuesta de Satisfacción al cliente interno";
	*parent= "Gestión de calidad";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *PQRView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CPQRView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CPQRView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Peticiones, quejas y reclamos";
	*parent= "Gestión de calidad";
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
//	*parent= "Gestión de calidad";
//	return pDocTemplate;
//}
