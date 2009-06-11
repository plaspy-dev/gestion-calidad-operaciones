// comun.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <mapi.h>

#include "comun.h"
# include "include/hpdf.h"
#import "libid:2DF8D04C-5BFA-101B-BDE5-00AA0044DE52" rename_namespace("Office"), named_guids
// #import "C:\Archivos de programa\Microsoft Office\Office\mso9.dll" rename_namespace("Office"), named_guids
using namespace Office;

#import "C:\\Program Files\\Common Files\\Microsoft Shared\\VBA\\VBA6\\VBE6EXT.OLB"
using namespace VBIDE;

#import "C:\\Program Files\\Microsoft Office\\OFFICE12\\EXCEL.EXE" \
	rename( "DialogBox", "ExcelDialogBox" ) \
	rename( "RGB", "ExcelRGB" ) \
	rename( "CopyFile", "ExcelCopyFile" ) \
	rename( "ReplaceText", "ExcelReplaceText" )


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

inline CString GetRange(int row, int col) {

	CString rango;
	rango.Format("%c%d", 65+col, row+1);
	return rango;
}

CPtrArray *SortComponentes(CFormView *view) {

	CPtrArray *pHorizontales= new CPtrArray();
	CWnd *item= view->GetWindow(GW_CHILD);
	CRect rect;

	// organizamos los elementos
	while(item) {

		item->GetWindowRect(rect);
		TCHAR clase[MAX_PATH];
		if(GetClassName(*item, clase, MAX_PATH)) {
			CString szClase= clase;
			if(szClase=="Button") { // es un group box o boton
				item= item->GetWindow(GW_HWNDNEXT);
				continue;
			}
		}
		CPtrArray *ptr=NULL;
		for(int i=0; i<pHorizontales->GetCount(); i++) {
			CPtrArray *temp=(CPtrArray *)pHorizontales->GetAt(i);
			if(temp) {
				for(int j=0; j<temp->GetCount(); j++) {
					CRect rect1;
					CWnd *itemrect= (CWnd *)temp->GetAt(j);
					itemrect->GetWindowRect(rect1);
					if(rect1.top<rect.CenterPoint().y && rect1.bottom>rect.CenterPoint().y) { // esta en el punto
						ptr= temp;
						break;
					}
				}
			}
			if(ptr)
				break;
		}
		if(!ptr) {
			ptr= new CPtrArray();
			pHorizontales->Add(ptr);
		}
		ASSERT(ptr);
		int col=-1;
		for(int i=0; i<ptr->GetCount(); i++) {
			CRect rect1;
			CWnd *itemrect= (CWnd *)ptr->GetAt(i);
			itemrect->GetWindowRect(rect1);
			if(rect.CenterPoint().x<rect1.CenterPoint().x) { // es menor
				col= i;
				ptr->InsertAt(i, item);
				break;
			}
		}
		if(col==-1)
			ptr->Add(item);
		item= item->GetWindow(GW_HWNDNEXT);
	}
	return pHorizontales;
}

bool SaveToPDF(CFormView *view, const CString &archivo, bool show/*=true*/) {

	CWaitCursor wait;

	HPDF_Doc  pdf;
	HPDF_Page page;
	HPDF_Font def_font;
	HPDF_Font bold_font;
	HPDF_REAL tw;
	HPDF_REAL height;
	HPDF_REAL width;
	HPDF_UINT i;
	
	pdf = HPDF_New (NULL, NULL);
	if (!pdf) {
		AfxMessageBox("No se puede iniciar la libreria pdf", MB_ICONERROR);
		return false;
	}
	/* Add a new page object. */
	page = HPDF_AddPage (pdf);
	HPDF_Page_SetSize (page, HPDF_PAGE_SIZE_LETTER, HPDF_PAGE_PORTRAIT);

	height = HPDF_Page_GetHeight (page);
	width = HPDF_Page_GetWidth (page);

	/* Print the lines of the page. */
	HPDF_Page_SetLineWidth (page, 1);
	HPDF_Page_Rectangle (page, 50, 50, width - 100, height - 110);
	HPDF_Page_Stroke (page);

	/* Print the title of the page (with positioning center). */
	def_font = HPDF_GetFont (pdf, "Helvetica", "WinAnsiEncoding");
	bold_font = HPDF_GetFont (pdf, "Helvetica-Bold", "WinAnsiEncoding");
	HPDF_Page_SetFontAndSize (page, def_font, 24);

	tw = HPDF_Page_TextWidth (page, view->GetDocument()->GetTitle());
	HPDF_Page_BeginText (page);
	HPDF_Page_TextOut (page, (width - tw) / 2, height - 50, view->GetDocument()->GetTitle());
	HPDF_Page_EndText (page);

	HPDF_Page_BeginText (page);
	HPDF_Page_MoveTextPos (page, 60, height - 105);
	HPDF_Page_SetFontAndSize (page, def_font, 12);
	
	CWnd *item;
	CRect rect;
	CPtrArray *pHorizontales= SortComponentes(view);

	CString text;

	for(int p=0; p<pHorizontales->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)pHorizontales->GetAt(p);
		for(int l=0; l<pWindows->GetCount(); l++) {

			item= (CWnd *)pWindows->GetAt(l);
			if(item->IsKindOf(RUNTIME_CLASS(CListCtrl))) {

				CListCtrl *lista= (CListCtrl *)item;
				CHeaderCtrl *header=lista->GetHeaderCtrl();
				HPDF_Page_SetFontAndSize (page, bold_font, 12);
				for(int i=0; i<header->GetItemCount(); i++) {

					char cadena[MAX_PATH];
					HDITEMA itemheader;
					itemheader.cchTextMax= MAX_PATH;
					itemheader.mask= HDI_TEXT;
					itemheader.pszText= cadena;
					header->GetItem(i, &itemheader);
					HPDF_Page_ShowText (page, itemheader.pszText);
				}
				HPDF_Page_MoveTextPos (page, 0, -18);
				HPDF_Page_SetFontAndSize (page, def_font, 12);
				for(int i=0; i<lista->GetItemCount() ;i++) {
					for(int j=0; j<header->GetItemCount(); j++) {

						//if(item->IsKindOf(RUNTIME_CLASS(CListCtrlXP))) {
						//	CListCtrlXP *listxp= (CListCtrlXP*)lista;
						//	if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_double) {
						//		pSheet->Range[(const char *)GetRange(pos, j)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= atof(CEditFloat::GetNormal(lista->GetItemText(i, j)));
						//		continue;
						//	} else if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_numero) {
						//		pSheet->Range[(const char *)GetRange(pos, j)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= atoi(lista->GetItemText(i, j));
						//		continue;
						//	} else if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_fechahora) {
						//		CMyTime tiempo;
						//		if(tiempo.ParseDateTime(lista->GetItemText(i, j)) && tiempo.EsValido()) {
						//			pSheet->Range[(const char *)GetRange(pos, j)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= tiempo.m_dt;
						//			pSheet->Range[(const char *)GetRange(pos, j)]->NumberFormat ="dd/mm/yyyy";
						//			continue;
						//		}
						//	}
						//}
						HPDF_Page_ShowText (page, lista->GetItemText(i, j));
					}
					HPDF_Page_MoveTextPos (page, 0, -18);
				}
			} else {
				TCHAR clase[MAX_PATH];
				if(GetClassName(*item, clase, MAX_PATH)) {
					CString szClase= clase;
					if(szClase=="Static") 
						HPDF_Page_SetFontAndSize (page, bold_font, 12);
					else HPDF_Page_SetFontAndSize (page, def_font, 12);
				}
				int tipo=0;
				item->GetWindowRect(rect);
				if(item->IsKindOf(RUNTIME_CLASS(CEdit))) { // buscamos si es numerico
					if(item->GetRuntimeClass()==RUNTIME_CLASS(CEditFloat)) {
						HPDF_Page_ShowText (page, ((CEditFloat *)item)->Text);
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						HPDF_Page_ShowText (page, text);
						tipo= 1;
					}
				}
				if(!tipo) {
					item->GetWindowText(text);
					if(item->IsKindOf(RUNTIME_CLASS(CDateTimeCtrl))) { // validamos el datetime a ver si tiene una fecha valida
						CMyTime tiempo;
						item->GetWindowText(text);
						((CDateTimeCtrl *)item)->GetTime(tiempo);
						if(!tiempo.EsValido()) {
							text="";
						} else {
							HPDF_Page_ShowText (page, text);
						}
					} else {
						HPDF_Page_ShowText (page, text);
					}
				}
			}
		}
		HPDF_Page_MoveTextPos (page, 0, -18);
		if(pWindows)
			delete pWindows;
	}
	delete pHorizontales;

	HPDF_Page_EndText (page);
	if(HPDF_SaveToFile (pdf, archivo)!=HPDF_OK) {

		HPDF_Free (pdf);
		AfxMessageBox("No se puede crear el archivo '" + archivo + "'.", MB_ICONERROR);
		return false;
	}
	/* clean up */
	HPDF_Free (pdf);

	if(show && MyMessageBox("¿Desea ver el archivo '" + archivo + "'", MB_YESNOCANCEL | MB_ICONQUESTION, "verarchivo")==IDYES) 
		ShellExecute(NULL, "open", archivo, NULL, NULL, SW_NORMAL);
	return true;
}

bool SaveToExcel(CFormView *view, const CString &archivo, bool show/*=true*/) {

	CWaitCursor wait;

	COleVariant
		covTrue((short)TRUE),
		covFalse((short)FALSE),
		covOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	Excel::_ApplicationPtr pApplication;
	Excel::WorkbooksPtr pWorkBooks=NULL;
	Excel::_WorkbookPtr pBook=NULL;
	Excel::_WorksheetPtr	pSheet=NULL;

	if ( FAILED( pApplication.CreateInstance( _T("Excel.Application") ) ) )
	{
		AfxMessageBox( "No se puede iniciar Microsoft Excel.", MB_ICONERROR);
		return false;
	}

	DeleteFile(archivo);

	pWorkBooks= pApplication->GetWorkbooks();
	pBook= pWorkBooks->Add(); // uno nuevo

	pSheet= pBook->Worksheets->Item[1]; // primera hoja
	
	CWnd *item;
	CRect rect;
	CPtrArray *pHorizontales= SortComponentes(view);

	CString text;
	int pos=0;
	for(int p=0; p<pHorizontales->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)pHorizontales->GetAt(p);
		for(int l=0; l<pWindows->GetCount(); l++) {

			item= (CWnd *)pWindows->GetAt(l);
			if(item->IsKindOf(RUNTIME_CLASS(CListCtrl))) {

				pos++;
				CListCtrl *lista= (CListCtrl *)item;
				CHeaderCtrl *header=lista->GetHeaderCtrl();
				for(int i=0; i<header->GetItemCount(); i++) {

					char cadena[MAX_PATH];
					HDITEMA itemheader;
					itemheader.cchTextMax= MAX_PATH;
					itemheader.mask= HDI_TEXT;
					itemheader.pszText= cadena;
					header->GetItem(i, &itemheader);
					pSheet->Range[(const char *)GetRange(pos, i)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= itemheader.pszText;
					pSheet->Range[(const char *)GetRange(pos, i)]->Font->Bold = VARIANT_TRUE;
				}
				pos++;
				for(int i=0; i<lista->GetItemCount() ;i++) {
					for(int j=0; j<header->GetItemCount(); j++) {

						if(item->IsKindOf(RUNTIME_CLASS(CListCtrlXP))) {

							CListCtrlXP *listxp= (CListCtrlXP*)lista;
							if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_double) {
								pSheet->Range[(const char *)GetRange(pos, j)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= atof(CEditFloat::GetNormal(lista->GetItemText(i, j)));
								continue;
							} else if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_numero) {
								pSheet->Range[(const char *)GetRange(pos, j)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= atoi(lista->GetItemText(i, j));
								continue;
							} else if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_fechahora) {

								CMyTime tiempo;
								if(tiempo.ParseDateTime(lista->GetItemText(i, j)) && tiempo.EsValido()) {

									pSheet->Range[(const char *)GetRange(pos, j)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= tiempo.m_dt;
									pSheet->Range[(const char *)GetRange(pos, j)]->NumberFormat ="dd/mm/yyyy";
									continue;
								}
							}
						}
						pSheet->Range[(const char *)GetRange(pos, j)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= lista->GetItemText(i, j).GetString();
					}
					pos++;
				}
			} else {
				int tipo=0;
				item->GetWindowRect(rect);
				if(item->IsKindOf(RUNTIME_CLASS(CEdit))) { // buscamos si es numerico
					if(item->GetRuntimeClass()==RUNTIME_CLASS(CEditFloat)) {
						text= ((CEditFloat *)item)->Number;
						pSheet->Range[(const char *)GetRange(pos, l)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault] = atof(text);
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						pSheet->Range[(const char *)GetRange(pos, l)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault] = (const char *)text;
						tipo= 1;
					}
				}
				if(!tipo) {
					item->GetWindowText(text);
					if(item->IsKindOf(RUNTIME_CLASS(CDateTimeCtrl))) { // validamos el datetime a ver si tiene una fecha valida
						CMyTime tiempo;
						((CDateTimeCtrl *)item)->GetTime(tiempo);
						if(!tiempo.EsValido()) {
							text="";
						} else {
							pSheet->Range[(const char *)GetRange(pos, l)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault] = tiempo.m_dt;
							pSheet->Range[(const char *)GetRange(pos, l)]->NumberFormat = "dd/mm/yyyy";
						}
					} else {
						pSheet->Range[(const char *)GetRange(pos, l)]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault] = (const char *)text;
					}
				}
				TCHAR clase[MAX_PATH];
				if(GetClassName(*item, clase, MAX_PATH)) {
					CString szClase= clase;
					if(szClase=="Static") 
						pSheet->Range[(const char *)GetRange(pos, l)]->Font->Bold = VARIANT_TRUE;
				}
			}
		}
		pos++;
		if(pWindows)
			delete pWindows;
	}
	delete pHorizontales;

	COleVariant varchivo(archivo);
	if(FAILED(pBook->SaveAs(varchivo, Excel::XlFileFormat::xlExcel8, covOptional, covOptional, covOptional, covOptional, Excel::XlSaveAsAccessMode::xlNoChange))) {

		pBook->Close( VARIANT_FALSE );
		pApplication->Quit( );
		AfxMessageBox("No se puede crear el archivo '" + archivo + "'.", MB_ICONERROR);
		return false;
	}
	pBook->Close( VARIANT_FALSE );
	pApplication->Quit();

	if(show && MyMessageBox("¿Desea ver el archivo '" + archivo + "'", MB_YESNOCANCEL | MB_ICONQUESTION, "verarchivo")==IDYES) {

		ShellExecute(NULL, "open", archivo, NULL, NULL, SW_NORMAL);
	}
	return true;
}



#ifndef _countof
#define _countof(array) (sizeof(array)/sizeof(array[0]))
#endif


TCHAR * GetFilePart(LPCTSTR lpszFile)
{
	TCHAR *result =(TCHAR *) _tcsrchr(lpszFile, _T('\\'));
	if (result)
		result++;
	else
		result = (TCHAR *) lpszFile;
	return result;
}


BOOL SendEmailEx(HWND    hWnd,			// parent window, must not be NULL
				 LPCTSTR lpszTo,			// must NOT be NULL or empty
				 LPCTSTR lpszToName,		// may be NULL
				 LPCTSTR lpszSubject,		// may be NULL
				 LPCTSTR lpszMessage,		// may be NULL
				 LPCTSTR lpszAttachment)	// may be NULL
{
	TRACE(_T("in SendEmail\n"));

	/*_ASSERTE(lpszTo && lpszTo[0] != _T('\0'));
	if (lpszTo == NULL || lpszTo[0] == _T('\0'))
		return FALSE;*/

	// ===== LOAD MAPI DLL =====

	HMODULE hMapi = ::LoadLibraryA("MAPI32.DLL");

	_ASSERTE(hMapi);
	if (hMapi == NULL)
	{
		::MessageBox(NULL,
			_T("Failed to load MAPI32.DLL."), 
			_T("CrashRep"),
			MB_OK|MB_ICONSTOP);
		return FALSE;
	}

	// get proc address for MAPISendMail
	ULONG (PASCAL *lpfnSendMail)(ULONG, ULONG, MapiMessage*, FLAGS, ULONG);
	(FARPROC&)lpfnSendMail = GetProcAddress(hMapi, "MAPISendMail");
	_ASSERTE(lpfnSendMail);
	if (lpfnSendMail == NULL)
	{
		::MessageBox(NULL,
			_T("Invalid MAPI32.DLL, cannot find MAPISendMail."),
			NULL,
			MB_OK|MB_ICONSTOP);
		::FreeLibrary(hMapi);
		return FALSE;
	}

	// ===== SET UP MAPI STRUCTS =====

	// ===== file description (for the attachment) =====

	MapiFileDesc fileDesc;
	memset(&fileDesc, 0, sizeof(fileDesc));

	// ----- attachment path
	TCHAR szTempName[_MAX_PATH*2];
	memset(szTempName, 0, sizeof(szTempName));
	if (lpszAttachment && lpszAttachment[0] != _T('\0'))
		lstrcpyn(szTempName, lpszAttachment, _countof(szTempName)-2);

#ifdef _UNICODE
	char szTempNameA[_MAX_PATH*2];
	memset(szTempNameA, 0, sizeof(szTempNameA));
	_wcstombsz(szTempNameA, szTempName, _countof(szTempNameA)-2);
#endif

	// ----- attachment title
	TCHAR szTitle[_MAX_PATH*2];
	memset(szTitle, 0, sizeof(szTitle));
	if (lpszAttachment && lpszAttachment[0] != _T('\0'))
		lstrcpyn(szTitle, GetFilePart(lpszAttachment), _countof(szTitle)-2);

#ifdef _UNICODE
	char szTitleA[_MAX_PATH*2];
	memset(szTitleA, 0, sizeof(szTitleA));
	_wcstombsz(szTitleA, szTitle, _countof(szTitleA)-2);
#endif

	fileDesc.nPosition = (ULONG)-1;
#ifdef _UNICODE
	fileDesc.lpszPathName = szTempNameA;
	fileDesc.lpszFileName = szTitleA;
#else
	fileDesc.lpszPathName = szTempName;
	fileDesc.lpszFileName = szTitle;
#endif

	// ===== recipient =====

	MapiRecipDesc recip;
	memset(&recip, 0, sizeof(recip));

	// ----- name
	TCHAR szRecipName[_MAX_PATH*2];
	memset(szRecipName, 0, sizeof(szRecipName));
	if (lpszToName && lpszToName[0] != _T('\0'))
		lstrcpyn(szRecipName, lpszToName, _countof(szRecipName)-2);
#ifdef _UNICODE
	char szRecipNameA[_MAX_PATH*2];
	memset(szRecipNameA, 0, sizeof(szRecipNameA));
	_wcstombsz(szRecipNameA, szRecipName, _countof(szRecipNameA)-2);
#endif

	if (lpszToName && lpszToName[0] != _T('\0'))
	{
#ifdef _UNICODE
		recip.lpszName = szRecipNameA;
#else
		recip.lpszName = szRecipName;
#endif
	}

	// ----- address
	TCHAR szAddress[_MAX_PATH*2];
	memset(szAddress, 0, sizeof(szAddress));
	lstrcpyn(szAddress, lpszTo, _countof(szAddress)-2);
#ifdef _UNICODE
	char szAddressA[_MAX_PATH*2];
	memset(szAddressA, 0, sizeof(szAddressA));
	_wcstombsz(szAddressA, szAddress, _countof(szAddressA)-2);
#endif

#ifdef _UNICODE
	recip.lpszAddress = szAddressA;
#else
	recip.lpszAddress = szAddress;
#endif

	recip.ulRecipClass = MAPI_TO;

	// ===== message =====

	MapiMessage message;
	memset(&message, 0, sizeof(message));

	// ----- recipient
	message.nRecipCount = 0;
	message.lpRecips = &recip;

	// ----- attachment
	if (lpszAttachment && lpszAttachment[0] != _T('\0'))
	{
		message.nFileCount = 1;
		message.lpFiles = &fileDesc;
	}

	// ----- subject
	TCHAR szSubject[_MAX_PATH*2];
	memset(szSubject, 0, sizeof(szSubject));
	if (lpszSubject && lpszSubject[0] != _T('\0'))
		lstrcpyn(szSubject, lpszSubject, _countof(szSubject)-2);
#ifdef _UNICODE
	char szSubjectA[_MAX_PATH*2];
	memset(szSubjectA, 0, sizeof(szSubjectA));
	_wcstombsz(szSubjectA, szSubject, _countof(szSubjectA)-2);
#endif

	if (lpszSubject && lpszSubject[0] != _T('\0'))
	{
#ifdef _UNICODE
		message.lpszSubject = szSubjectA;
#else
		message.lpszSubject = szSubject;
#endif
	}

	// ----- message
	// message may be large, so allocate buffer
	TCHAR *pszMessage = NULL;
	int nMessageSize = 0;
	if (lpszMessage)
	{
		nMessageSize = lstrlen(lpszMessage);
		if (nMessageSize > 0)
		{
			pszMessage = new TCHAR [nMessageSize + 10];
			_ASSERTE(pszMessage);
			memset(pszMessage, 0, nMessageSize + 10);
			lstrcpy(pszMessage, lpszMessage);
		}
	}

	char *pszMessageA = NULL;
#ifdef _UNICODE
	if (nMessageSize > 0)
	{
		pszMessageA = new char [nMessageSize + 10];
		_ASSERTE(pszMessageA);
		memset(pszMessageA, 0, nMessageSize + 10);
	}
	_wcstombsz(pszMessageA, pszMessage, nMessageSize+2);
#endif

	if (nMessageSize > 0)
	{
#ifdef _UNICODE
		message.lpszNoteText = pszMessageA;
#else
		message.lpszNoteText = pszMessage;
#endif
	}


	// ===== SETUP FINISHED, READY TO SEND =====


	// some extra precautions are required to use MAPISendMail as it
	// tends to enable the parent window in between dialogs (after
	// the login dialog, but before the send note dialog).

	::SetCapture(hWnd);
	::SetFocus(NULL);
	::EnableWindow(hWnd, FALSE);

	ULONG nError = lpfnSendMail(0, 
		(ULONG)hWnd,
		&message, 
		MAPI_LOGON_UI | MAPI_DIALOG, 
		0);

#ifdef _DEBUG
	TCHAR *cp = NULL;
	switch (nError)
	{
	case SUCCESS_SUCCESS:                 cp = _T("SUCCESS_SUCCESS"); break;
	case MAPI_E_USER_ABORT:               cp = _T("MAPI_E_USER_ABORT"); break;
	case MAPI_E_FAILURE:                  cp = _T("MAPI_E_FAILURE"); break;
	case MAPI_E_LOGON_FAILURE:            cp = _T("MAPI_E_LOGON_FAILURE"); break;
	case MAPI_E_DISK_FULL:                cp = _T("MAPI_E_DISK_FULL"); break;
	case MAPI_E_INSUFFICIENT_MEMORY:      cp = _T("MAPI_E_INSUFFICIENT_MEMORY"); break;
	case MAPI_E_ACCESS_DENIED:            cp = _T("MAPI_E_ACCESS_DENIED"); break;
	case MAPI_E_TOO_MANY_SESSIONS:        cp = _T("MAPI_E_TOO_MANY_SESSIONS"); break;
	case MAPI_E_TOO_MANY_FILES:           cp = _T("MAPI_E_TOO_MANY_FILES"); break;
	case MAPI_E_TOO_MANY_RECIPIENTS:      cp = _T("MAPI_E_TOO_MANY_RECIPIENTS"); break;
	case MAPI_E_ATTACHMENT_NOT_FOUND:     cp = _T("MAPI_E_ATTACHMENT_NOT_FOUND"); break;
	case MAPI_E_ATTACHMENT_OPEN_FAILURE:  cp = _T("MAPI_E_ATTACHMENT_OPEN_FAILURE"); break;
	case MAPI_E_ATTACHMENT_WRITE_FAILURE: cp = _T("MAPI_E_ATTACHMENT_WRITE_FAILURE"); break;
	case MAPI_E_UNKNOWN_RECIPIENT:        cp = _T("MAPI_E_UNKNOWN_RECIPIENT"); break;
	case MAPI_E_BAD_RECIPTYPE:            cp = _T("MAPI_E_BAD_RECIPTYPE"); break;
	case MAPI_E_NO_MESSAGES:              cp = _T("MAPI_E_NO_MESSAGES"); break;
	case MAPI_E_INVALID_MESSAGE:          cp = _T("MAPI_E_INVALID_MESSAGE"); break;
	case MAPI_E_TEXT_TOO_LARGE:           cp = _T("MAPI_E_TEXT_TOO_LARGE"); break;
	case MAPI_E_INVALID_SESSION:          cp = _T("MAPI_E_INVALID_SESSION"); break;
	case MAPI_E_TYPE_NOT_SUPPORTED:       cp = _T("MAPI_E_TYPE_NOT_SUPPORTED"); break;
	case MAPI_E_AMBIGUOUS_RECIPIENT:      cp = _T("MAPI_E_AMBIGUOUS_RECIPIENT"); break;
	case MAPI_E_MESSAGE_IN_USE:           cp = _T("MAPI_E_MESSAGE_IN_USE"); break;
	case MAPI_E_NETWORK_FAILURE:          cp = _T("MAPI_E_NETWORK_FAILURE"); break;
	case MAPI_E_INVALID_EDITFIELDS:       cp = _T("MAPI_E_INVALID_EDITFIELDS"); break;
	case MAPI_E_INVALID_RECIPS:           cp = _T("MAPI_E_INVALID_RECIPS"); break;
	case MAPI_E_NOT_SUPPORTED:            cp = _T("MAPI_E_NOT_SUPPORTED"); break;
	default:                              cp = _T("unknown error"); break;
	}

	if (nError == SUCCESS_SUCCESS)
	{
		TRACE(_T("MAPISendMail ok\n"));
	}
	else
	{
		TRACE(_T("ERROR - MAPISendMail failed:  %s\n"), cp);
	}
#endif // _DEBUG


	// ===== SEND COMPLETE, CLEAN UP =====

	// after returning from the MAPISendMail call, the window must be
	// re-enabled and focus returned to the frame to undo the workaround
	// done before the MAPI call.

	::ReleaseCapture();
	::EnableWindow(hWnd, TRUE);
	::SetActiveWindow(NULL);
	::SetActiveWindow(hWnd);
	::SetFocus(hWnd);

	if (pszMessage)
		delete [] pszMessage;
	pszMessage = NULL;

	if (pszMessageA)
		delete [] pszMessageA;
	pszMessageA = NULL;

	if (hMapi)
		::FreeLibrary(hMapi);
	hMapi = NULL;

	BOOL bRet = TRUE;
	if (nError != SUCCESS_SUCCESS) // &&
		//nError != MAPI_USER_ABORT && 
		//nError != MAPI_E_LOGIN_FAILURE)
	{
		bRet = FALSE;
	}

	return bRet;
}
