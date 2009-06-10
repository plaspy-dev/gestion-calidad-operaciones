// comun.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "comun.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CcomunApp

BEGIN_MESSAGE_MAP(CcomunApp, CWinApp)
END_MESSAGE_MAP()


// CcomunApp construction

CcomunApp::CcomunApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CcomunApp object

CcomunApp theApp;


// CcomunApp initialization

BOOL CcomunApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	return TRUE;
}

CFiltroDlg *GetDlgFiltro(CConector *conector, const CString &query, const CString &titulo) {

	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CFiltroDlg *dlg= new CFiltroDlg(conector, query, titulo);
	if(dlg->DoModal()==IDOK)
		return dlg;
	delete dlg;
	return NULL;
}

CFichaTecnicaDocumentoDlg *GetDlgDocumento(CConector *conector,const CArchivosID *archivo/*=NULL*/, bool fichatecnica/*=true*/) {

	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CFichaTecnicaDocumentoDlg *dlg= new CFichaTecnicaDocumentoDlg(conector, archivo, fichatecnica);
	if(dlg->DoModal()==IDOK)
		return dlg;
	delete dlg;
	return NULL;
}