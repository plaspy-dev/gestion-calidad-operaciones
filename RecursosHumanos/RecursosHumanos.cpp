// RecursosHumanos.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "RecursosHumanos.h"
# include "NominaView.h"
# include "EvaluacionDesempeno.h"
# include "BaseDeDatosRecusosHumanosView.h"
# include "NovedadesPersonalView.h"
# include "HojaDeVidaView.h"
# include "ControlyEficaciaCapacitacionesView.h"
# include "ManualDeFuncionesView.h"
# include "PerfilDeCargoView.h"
# include "VerificacionDeCompetenciasView.h"
# include "ContratoDeConsultoriaView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE RecursosHumanosDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CRecursosHumanosApp

BEGIN_MESSAGE_MAP(CRecursosHumanosApp, CWinApp)
END_MESSAGE_MAP()


// CRecursosHumanosApp construction

CRecursosHumanosApp::CRecursosHumanosApp()
{	
}


// The one and only CRecursosHumanosApp object

CRecursosHumanosApp theApp;


// CRecursosHumanosApp initialization

BOOL CRecursosHumanosApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(RecursosHumanosDLL, m_hInstance))
		return false;
	return TRUE;
}

STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\40Recursos Humanos"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Recursos Humanos"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo de Recursos Humanos"))!= ERROR_SUCCESS)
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

		if( (result= key.DeleteSubKey("40Recursos Humanos"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("40Recursos Humanos"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(RecursosHumanosDLL);
	(*funciones).Add("NominaView");
	(*funciones).Add("EvaluacionDesempeno");
	(*funciones).Add("BaseDeDatosRecusosHumanosView");
	(*funciones).Add("NovedadesPersonalView");
	(*funciones).Add("HojaDeVidaView");
	(*funciones).Add("ContratoDeConsultoriaView");
	(*funciones).Add("ControlyEficaciaCapacitacionesView");
	(*funciones).Add("ManualDeFuncionesView");
	(*funciones).Add("PerfilDeCargoView");
	(*funciones).Add("VerificacionDeCompetenciasView");
	(*funciones).Add("CorrespondenciaRecibidaViewGRH");
	return 1;
}

__declspec(dllexport) CMultiDocTemplateXP *CorrespondenciaRecibidaViewGRH(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent) {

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

__declspec(dllexport) CMultiDocTemplateXP *NominaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CNominaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CNominaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Nómina";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *EvaluacionDesempeno(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CEvaluacionDesempeno")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CEvaluacionDesempeno));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Evaluación de desempeño";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *BaseDeDatosRecusosHumanosView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CBaseDeDatosRecusosHumanosView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CBaseDeDatosRecusosHumanosView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Base de datos de prestación de servicios";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *NovedadesPersonalView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CNovedadesPersonalView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CNovedadesPersonalView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Novedades de personal";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *HojaDeVidaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CHojaDeVidaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CHojaDeVidaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Hoja de vida";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ControlyEficaciaCapacitacionesView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CControlyEficaciaCapacitacionesView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CControlyEficaciaCapacitacionesView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Control y eficacia de capacitación";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ManualDeFuncionesView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CManualDeFuncionesView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CManualDeFuncionesView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Manual de funciones";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *PerfilDeCargoView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CPerfilDeCargoView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CPerfilDeCargoView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Perfil de cargo";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *VerificacionDeCompetenciasView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CVerificacionDeCompetenciasView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CVerificacionDeCompetenciasView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Verificación de competencias";
	*parent= "Gestión de recursos humanos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *ContratoDeConsultoriaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CContratoDeConsultoriaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CContratoDeConsultoriaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Contrato de consultoria";
	*parent= "Gestión de recursos humanos";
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
//	*parent= "Gestión de recursos humanos";
//	return pDocTemplate;
//}