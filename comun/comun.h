// comun.h : main header file for the comun DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
# include <Conector/Conector.h>
# include "FiltroDlg.h"
# include "ArchivosID.h"
#include "FichaTecnicaDocumentoDlg.h"
# include "FormViewOrganizationExample17.h"
# include "CalidadPrint.h"

# define WM_CHANGECONTRATOS				WM_USER+1500
# define WM_CHANGEFACTURAS				WM_USER+1501
# define WM_ACCIONESCORRECTIVAS			WM_USER+1502

# define ID_FILE_SAVE_AS_EXCEL			32781
# define ID_FILE_SAVE_AS_PDF			32782
# define ID_FILE_SEND_MAIL_PDF			32783
# define ID_FILE_SEND_MAIL_EXCEL		32784

__declspec(dllexport) CFiltroDlg *GetDlgFiltro(CConector *conector, const CString &query, const CString &titulo);
__declspec(dllexport) CFichaTecnicaDocumentoDlg *GetDlgDocumento(CConector *conector,const CArchivosID *archivo=NULL, bool fichatecnica=true);
__declspec(dllexport) bool SaveToExcel(CFormView *view, const CString &archivo, bool show=true, CPtrArray *omitir=NULL);
__declspec(dllexport) bool SaveToPDF(CFormView *view, const CString &archivo, bool show=true, bool horizontal=false, CPtrArray *omitir=NULL);
__declspec(dllexport) BOOL SendEmailEx(HWND    hWnd,			// parent window, must not be NULL
									   LPCTSTR lpszTo,			// must NOT be NULL or empty
									   LPCTSTR lpszToName,		// may be NULL
									   LPCTSTR lpszSubject,		// may be NULL
									   LPCTSTR lpszMessage,		// may be NULL
									   LPCTSTR lpszAttachment);	// may be NULL
__declspec(dllexport) HBITMAP GetFlechaIr();
__declspec(dllexport) HBITMAP GetIconoFiltro();
__declspec(dllexport) DWORD GetUploadDlg(CQuery *query,CArchivosID *archivo, const CString titulo,const CString szIndice="id",const CString szId="", bool silent=false);
// CcomunApp
// See comun.cpp for the implementation of this class
//

class CcomunApp : public CWinApp
{
public:
	CcomunApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
