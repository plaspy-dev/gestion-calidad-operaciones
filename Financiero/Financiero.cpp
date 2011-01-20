// Financiero.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "Financiero.h"
# include "MovimientoBancos.h"
# include "CuentasPorView.h"
# include "FacturaView.h"
# include "CuentaDeCobroView.h"
# include "RecibosDeCajaView.h"
# include "FormadePagoView.h"
# include "PrestacionDeServiciosView.h"
# include "FacturaConsorcioView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE FinancieroDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CFinancieroApp

BEGIN_MESSAGE_MAP(CFinancieroApp, CWinApp)
END_MESSAGE_MAP()


// CFinancieroApp construction

CFinancieroApp::CFinancieroApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CFinancieroApp object

CFinancieroApp theApp;


// CFinancieroApp initialization

BOOL CFinancieroApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(FinancieroDLL, m_hInstance))
		return false;
	return TRUE;
}


STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\30Financiero"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Financiero"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo Financiero"))!= ERROR_SUCCESS)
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

		if( (result= key.DeleteSubKey("30Financiero"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("30Financiero"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones3( CStringArray *funciones) {

	new CDynLinkLibrary(FinancieroDLL);
	(*funciones).Add("MovimientoBancos");
	(*funciones).Add("CuentasPorView");
	(*funciones).Add("FacturaView");
	(*funciones).Add("FacturaConsorcioView");
	(*funciones).Add("CuentaDeCobroView");
	(*funciones).Add("RecibosDeCajaView");
	(*funciones).Add("FormadePagoView");
	(*funciones).Add("PrestacionDeServiciosView");
	return 1;
}

__declspec(dllexport) CMultiDocTemplateXP *MovimientoBancos(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CMovimientoBancos")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CMovimientoBancos));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Movimiento bancos";
	*parent= "Pagos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CuentasPorView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCuentasPorView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCuentasPorView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Cuentas por pagar y cobrar";
	*parent= "Pagos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *FacturaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CFacturaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CFacturaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Facturación";
	*parent= "Pagos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *CuentaDeCobroView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CCuentaDeCobroView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CCuentaDeCobroView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Cuenta de cobro";
	*parent= "Pagos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *RecibosDeCajaView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CRecibosDeCajaView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CRecibosDeCajaView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Recibo de caja";
	*parent= "Pagos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *FormadePagoView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CFormadePagoView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CFormadePagoView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Forma de pago contratos";
	*parent= "Pagos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *PrestacionDeServiciosView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CPrestacionDeServiciosView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CPrestacionDeServiciosView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Prestación de servicios";
	*parent= "Pagos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *FacturaConsorcioView(CString *strLabel, const CMiscelaneosEx &permisos,DWORD dwGrupo, CString *parent)
{
	if(dwGrupo && !CUsuario3::GetPermiso(permisos, "CFacturaConsorcioView")) 
		return NULL;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;

	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CFacturaConsorcioView));
	pApp->AddDocTemplate(pDocTemplate);
	*strLabel = "Facturación consorcios";
	*parent= "Pagos";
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
//	*parent= "Pagos";
//	return pDocTemplate;
//}
