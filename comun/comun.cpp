// comun.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
# include <iofile/IOFile.h>
#include <mapi.h>
# include <math.h>

#include "comun.h"
# include "include/hpdf.h"
#import "libid:2DF8D04C-5BFA-101B-BDE5-00AA0044DE52" rename_namespace("Office"), named_guids
// #import "C:\Archivos de programa\Microsoft Office\Office\mso9.dll" rename_namespace("Office"), named_guids
using namespace Office;

#import "C:\\Program Files (x86)\\Common Files\\microsoft shared\\VBA\\VBA6\\VBE6EXT.OLB"
using namespace VBIDE;

#import "C:\\Program Files (x86)\\Microsoft Office\\OFFICE12\\EXCEL.EXE" \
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

void error_handler  (HPDF_STATUS   error_no,
				HPDF_STATUS   detail_no,
				void         *user_data)
{
	TRACE("ERROR: error_no=%04X, detail_no=%u\n", (HPDF_UINT)error_no,(HPDF_UINT)detail_no);
}

# define DELTA	14
# define TOP	100

void DrawText(HPDF_Doc doc, HPDF_Font def_font, HPDF_Page &page, CRect &rect, CUIntArray *tamanos, const CString &text,int pos=0, HPDF_TextAlignment align= HPDF_TALIGN_LEFT) {
	
	if(!pos) { // es el primero de la lista
		rect.top= rect.bottom;
		rect.bottom= rect.top-DELTA;

		if(rect.bottom<50) { // nueva pagina

			HPDF_Page_EndText (page);

			page = HPDF_AddPage (doc);
			HPDF_Page_SetSize (page, HPDF_PAGE_SIZE_LETTER, AfxGetApp()->GetProfileInt("pdf", "horizontal", 0) ? HPDF_PAGE_LANDSCAPE : HPDF_PAGE_PORTRAIT);

			HPDF_REAL height = HPDF_Page_GetHeight (page);
			HPDF_REAL width = HPDF_Page_GetWidth (page);

			/* Print the lines of the page. */
			HPDF_Page_SetLineWidth (page, 1);
			HPDF_Page_Rectangle (page, 50, 50, width - 100, height - 110);
			HPDF_Page_Stroke (page);

			HPDF_Page_BeginText (page);
			HPDF_Page_SetFontAndSize (page, def_font, 12);

			rect.top= height-TOP;
			rect.bottom= rect.top-DELTA;
		}
	}

	CRect final= rect;
	for(int i=0; i<tamanos->GetCount(); i++) {
		if(i==pos) 
			break;
		final.left+= tamanos->GetAt(i);
	}
	final.right= final.left+tamanos->GetAt(pos);
	HPDF_REAL tamano= HPDF_Page_TextWidth (page, text);
	if(tamano>final.Width()) {
		int cantidad=0;
		if(final.Width()>0)
			cantidad= (int)ceil(tamano/final.Width());
		cantidad++;
		// ASSERT(cantidad>1);
		final.bottom= rect.bottom= rect.top-DELTA*cantidad;
	}
	HPDF_Page_SetFontAndSize (page, def_font, 12);
	HPDF_Page_TextRect (page, final.left, final.top, final.right, final.bottom, text, align, NULL);
}

void DrawText(HPDF_Doc doc, HPDF_Font def_font, HPDF_Page &page, CRect &rect, int countmax, const CString &text,
			  int count, int pos=0, HPDF_TextAlignment align= HPDF_TALIGN_LEFT, CUIntArray *tamanos=NULL) {

  HPDF_REAL height = HPDF_Page_GetHeight (page);
  HPDF_REAL width = HPDF_Page_GetWidth (page);

	if(!pos) { // es el primero de la lista
		rect.top= rect.bottom;
		rect.bottom= rect.top-DELTA;

		if(rect.bottom<50) { // nueva pagina

			HPDF_Page_EndText (page);

			page = HPDF_AddPage (doc);
			HPDF_Page_SetSize (page, HPDF_PAGE_SIZE_LETTER, AfxGetApp()->GetProfileInt("pdf", "horizontal", 0) ? HPDF_PAGE_LANDSCAPE : HPDF_PAGE_PORTRAIT);

			height = HPDF_Page_GetHeight (page);
			width = HPDF_Page_GetWidth (page);

			/* Print the lines of the page. */
			HPDF_Page_SetLineWidth (page, 1);
			HPDF_Page_Rectangle (page, 50, 50, width - 100, height - 110);
			HPDF_Page_Stroke (page);

			HPDF_Page_BeginText (page);
			HPDF_Page_SetFontAndSize (page, def_font, 12);

			rect.top= height-TOP;
			rect.bottom= rect.top-DELTA;
		}
	}
	
	CRect final= rect;
	if(tamanos) {
		for(int i=0; i<tamanos->GetCount(); i++) {
			if(i==pos) 
				break;
			final.left+= tamanos->GetAt(i);
		}
		final.right= final.left+tamanos->GetAt(pos);
	} else {
		if(count==countmax) {
			int particion= rect.Width()/countmax;
			final.left+= particion*pos;
			final.right= final.left+particion;
		} else {
			int particion= rect.Width()/countmax;
			final.left+= particion*pos;
			if(count-1!=pos || align!=HPDF_TALIGN_LEFT) {
				final.right= final.left+particion;
			}
		}
	}

	HPDF_REAL tamano= HPDF_Page_TextWidth (page, text);
	if(tamano>final.Width()) {
		int cantidad=(int)ceil(tamano/final.Width())+1;
		ASSERT(cantidad>1);
		final.bottom= rect.bottom= rect.top-DELTA*cantidad;
	}

	if(rect.bottom<50) { // nueva pagina

		int cantidad=(int)ceil((double)tamano/final.Width())+1;
		final.bottom=rect.top;
		int letrasporlinea= final.Width()/HPDF_Page_TextWidth (page, "A");
		int nInitialString=0;

		for(int i=0; i<cantidad; i++) {
			final.bottom-=DELTA;
			nInitialString+=letrasporlinea;
			if(final.bottom<50)
				break;
		}
		CRect rctemp= final;
		for(int i=nInitialString; i<text.GetLength(); i++) {

			for(int j=i; j<text.GetLength(); j++) {
				i++;
				if(text[j]==' ' || text[j]==10 || text[j]==13) {
					break;
				}
			}
			rctemp.bottom=rctemp.top=0;
			tamano= HPDF_Page_TextWidth(page, text.Mid(0, i));
			
			cantidad=(int)ceil(tamano/final.Width())+1;
			ASSERT(cantidad>1);
			rctemp.bottom= rect.top-DELTA*cantidad;
			if(rctemp.bottom<50)
				break;
			final.bottom= rctemp.bottom;
			nInitialString=i;
			// if(final.bottom+rc.Height()<m_rectBody.bottom)
			//	i+=letrasporlinea; // aumentamos una linea
		}

		CString texto = text.Mid(0, nInitialString);

		HPDF_Page_SetFontAndSize (page, def_font, 12);
		HPDF_Page_TextRect (page, final.left, final.top, final.right, final.bottom, texto, align, NULL);

		HPDF_Page_EndText (page);

		page = HPDF_AddPage (doc);
		HPDF_Page_SetSize (page, HPDF_PAGE_SIZE_LETTER, AfxGetApp()->GetProfileInt("pdf", "horizontal", 0) ? HPDF_PAGE_LANDSCAPE : HPDF_PAGE_PORTRAIT);

		height = HPDF_Page_GetHeight (page);
		width = HPDF_Page_GetWidth (page);

		/* Print the lines of the page. */
		HPDF_Page_SetLineWidth (page, 1);
		HPDF_Page_Rectangle (page, 50, 50, width - 100, height - 110);
		HPDF_Page_Stroke (page);

		HPDF_Page_BeginText (page);
		HPDF_Page_SetFontAndSize (page, def_font, 12);

		rect.top= height-TOP;
		rect.bottom= rect.top-DELTA;

		DrawText(doc, def_font, page, rect, countmax, text.Mid(nInitialString),count, pos, align, tamanos);
		return ;
	}
	HPDF_Page_SetFontAndSize (page, def_font, 12);
	HPDF_Page_TextRect (page, final.left, final.top, final.right, final.bottom, text, align, NULL);
}

CUIntArray *CalculateTamano(HPDF_Page page, CPtrArray *lista, HPDF_Font def_font, HPDF_Font bold_font, int maximo, int horizontales, CPtrArray *omitir) {

	CUIntArray temporales;
	UINT temp;
	CString text;

	for(int i=0; i<horizontales; i++) 
		temporales.Add(0);

	for(int p=0; p<lista->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)lista->GetAt(p);

		for(int l=0; l<pWindows->GetCount(); l++) {

			CWnd *item= (CWnd *)pWindows->GetAt(l);

			bool found=false;
			if(omitir) {
				for(int i=0; i<omitir->GetCount(); i++) {
					if((CWnd *)omitir->GetAt(i)==(CWnd *)pWindows->GetAt(l)) {
						found=true;
						break;
					}
				}
			}
			if(found)
				continue;
			if(item->IsKindOf(RUNTIME_CLASS(CListCtrl))) {
				continue;
			} else {

				int tipo=0;
				if(item->IsKindOf(RUNTIME_CLASS(CEdit))) { // buscamos si es numerico
					if(item->GetRuntimeClass()==RUNTIME_CLASS(CEditFloat)) {

						HPDF_Page_SetFontAndSize (page, def_font, 12);
						temp= ceil(HPDF_Page_TextWidth(page, ((CEditFloat *)item)->Text));

						if(temp>temporales.GetAt(l)) {
							temporales.SetAt(l, (UINT)temp);
						}
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						HPDF_Page_SetFontAndSize (page, def_font, 12);
						temp= ceil(HPDF_Page_TextWidth(page, text));

						if(temp>temporales.GetAt(l)) {
							temporales.SetAt(l, (UINT)temp);
						}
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
							HPDF_Page_SetFontAndSize (page, def_font, 12);
							temp= ceil(HPDF_Page_TextWidth(page, text));
							if(temp>temporales.GetAt(l)) {
								temporales.SetAt(l, (UINT)temp);
							}
						}
					} else {
						TCHAR clase[MAX_PATH];
						if(GetClassName(*item, clase, MAX_PATH)) {
							CString szClase= clase;
							if(szClase=="Static") {
								HPDF_Page_SetFontAndSize (page, bold_font, 12);
								temp= ceil(HPDF_Page_TextWidth(page, text));
								if(temp>temporales.GetAt(l)) {
									temporales.SetAt(l, (UINT)temp);
								}
							} else {
								HPDF_Page_SetFontAndSize (page, def_font, 12);
								temp= ceil(HPDF_Page_TextWidth(page, text));
								if(temp>temporales.GetAt(l)) {
									temporales.SetAt(l, (UINT)temp);
								}
							}
						}
					}
				}
			}
		}
	}

	int sobrante=0;
	CUIntArray *tamanos= new CUIntArray();
	for(int i=0; i<temporales.GetCount(); i++) {
		tamanos->Add(maximo);
		if(temporales.GetAt(i)<maximo) {
			if(temporales.GetAt(i))
				sobrante+=maximo-temporales.GetAt(i);
			tamanos->SetAt(i, temporales.GetAt(i) ? temporales[i] : maximo);
		}
	}
	while(sobrante) { // nos quedaron sobrantes
		int faltantes=0;
		for(int i=0; i<tamanos->GetCount(); i++) { // buscamos los que no tienen tamaño fijo
			if(!tamanos->GetAt(i) && temporales[i]!=0)
				faltantes++;
		}
		if(!faltantes) {
			if(sobrante) 
				tamanos->SetAt(tamanos->GetCount()-1, tamanos->GetAt(tamanos->GetCount()-1)+sobrante);
			break;
		}
		maximo+= sobrante/faltantes;
		sobrante=0;
		for(int i=0; i<tamanos->GetCount(); i++) { // buscamos los que no tienen tamaño fijo
			if(!tamanos->GetAt(i)) {
				if(temporales.GetAt(i)<maximo) {
					if(temporales.GetAt(i))
						sobrante+=maximo-temporales.GetAt(i);
					tamanos->SetAt(i, temporales.GetAt(i) ? temporales[i] : maximo);
				}
			}
		}
		if(!sobrante) {
			for(int i=0; i<tamanos->GetCount(); i++) { // buscamos los que no tienen tamaño fijo
				if(!tamanos->GetAt(i))
					tamanos->SetAt(i, maximo);
			}
		}
	}

	for(int i=0; i<tamanos->GetCount(); i++) { // verificamos que no quede ninguno en 0
		if(!tamanos->GetAt(i))
			tamanos->SetAt(i, HPDF_Page_GetWidth (page)/tamanos->GetCount());
	}
	return tamanos;

}

CUIntArray *CalculateList(HPDF_Page page, CListCtrl *lista, HPDF_Font def_font, HPDF_Font bold_font, int maximo) {

	CUIntArray temporales;
	HPDF_REAL temp;
	CHeaderCtrl *header=lista->GetHeaderCtrl();
	HPDF_Page_SetFontAndSize (page, bold_font, 12);

	for(int i=0; i<header->GetItemCount(); i++) {

		char cadena[MAX_PATH];
		HDITEMA itemheader;
		itemheader.cchTextMax= MAX_PATH;
		itemheader.mask= HDI_TEXT;
		itemheader.pszText= cadena;
		header->GetItem(i, &itemheader);
		temp= HPDF_Page_TextWidth(page, itemheader.pszText);
		temp= ceil(HPDF_Page_TextWidth(page, itemheader.pszText));
		temporales.Add((UINT)temp);
	}

	HPDF_Page_SetFontAndSize (page, def_font, 12);
	for(int i=0; i<lista->GetItemCount() ;i++) {
		for(int j=0; j<header->GetItemCount(); j++) {

			temp= ceil(HPDF_Page_TextWidth(page, lista->GetItemText(i, j)));
			if(temp>temporales.GetAt(j)) 
				temporales.SetAt(j, (UINT)temp);
		}
	}
	int sobrante=0;
	CUIntArray *tamanos= new CUIntArray();
	for(int i=0; i<temporales.GetCount(); i++) {
		tamanos->Add(maximo);
		if(temporales.GetAt(i)<maximo) {
			if(temporales.GetAt(i))
				sobrante+=maximo-temporales.GetAt(i);
			tamanos->SetAt(i, temporales.GetAt(i) ? temporales[i] : maximo);
		}
	}
	while(sobrante) { // nos quedaron sobrantes
		int faltantes=0;
		for(int i=0; i<tamanos->GetCount(); i++) { // buscamos los que no tienen tamaño fijo
			if(!tamanos->GetAt(i) && temporales[i]!=0)
				faltantes++;
		}
		if(!faltantes)
			break;
		maximo+= sobrante/faltantes;
		sobrante=0;
		for(int i=0; i<tamanos->GetCount(); i++) { // buscamos los que no tienen tamaño fijo
			if(!tamanos->GetAt(i)) {
				if(temporales.GetAt(i)<maximo) {
					if(temporales.GetAt(i))
						sobrante+=maximo-temporales.GetAt(i);
					tamanos->SetAt(i, temporales.GetAt(i) ? temporales[i] : maximo);
				}
			}
		}
		if(!sobrante) {
			for(int i=0; i<tamanos->GetCount(); i++) { // buscamos los que no tienen tamaño fijo
				if(!tamanos->GetAt(i))
					tamanos->SetAt(i, maximo);
			}
		}
	}
	return tamanos;
}

bool SaveToPDF(CFormView *view, const CString &archivo, bool show/*=true*/, bool horizontal/*= false*/, CPtrArray *omitir/*=NULL*/) {

	CWaitCursor wait;

	HPDF_Doc  pdf;
	HPDF_Page page;
	HPDF_Font def_font;
	HPDF_Font bold_font;
	HPDF_REAL tw;
	HPDF_REAL height;
	HPDF_REAL width;
	HPDF_UINT i;
	
	pdf = HPDF_New (error_handler, NULL);
	if (!pdf) {
		AfxMessageBox("No se puede iniciar la libreria pdf", MB_ICONERROR);
		return false;
	}
	/* Add a new page object. */
	page = HPDF_AddPage (pdf);
	HPDF_SetPageMode (pdf, HPDF_PAGE_MODE_USE_NONE);
	AfxGetApp()->WriteProfileInt("pdf", "horizontal", horizontal);
	HPDF_Page_SetSize (page, HPDF_PAGE_SIZE_LETTER, horizontal ?  HPDF_PAGE_LANDSCAPE : HPDF_PAGE_PORTRAIT);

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
	// guardamos las coordenadas de la página
	rect.top= height-TOP;
	rect.bottom= rect.top-DELTA;
	rect.left= 60;
	rect.right= width-60;

	int horizontales;
	CPtrArray *pHorizontales= SortComponentes(view, horizontales);
	CUIntArray *m_pTamanos= CalculateTamano(page, pHorizontales, def_font, bold_font, rect.Width()/horizontales, horizontales, omitir);
	HPDF_TextAlignment align= HPDF_TALIGN_LEFT;
	CString text;

	for(int p=0; p<pHorizontales->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)pHorizontales->GetAt(p);
		for(int l=0; l<pWindows->GetCount(); l++) {

			item= (CWnd *)pWindows->GetAt(l);
			if(omitir) {
				bool found=false;
				for(int i=0; i<omitir->GetCount(); i++) {
					if((CWnd *)omitir->GetAt(i)==(CWnd *)item) {
						found=true;
						break;
					}
				}
				if(found)
					continue;
			}
			if(item->IsKindOf(RUNTIME_CLASS(CListCtrl))) {

				CListCtrl *lista= (CListCtrl *)item;
				CHeaderCtrl *header=lista->GetHeaderCtrl();
				CUIntArray *tamanos= CalculateList(page, lista, def_font, bold_font, rect.Width()/header->GetItemCount());

				DrawText(pdf, bold_font,page, rect, 1, "", 1, 0);

				for(int i=0; i<header->GetItemCount(); i++) {

					char cadena[MAX_PATH];
					HDITEMA itemheader;
					itemheader.cchTextMax= MAX_PATH;
					itemheader.mask= HDI_TEXT;
					itemheader.pszText= cadena;
					header->GetItem(i, &itemheader);
					DrawText(pdf,bold_font, page, rect, tamanos, itemheader.pszText, i);
				}

				HPDF_Page_EndText(page);
				HPDF_Page_SetLineWidth (page, 1);
				HPDF_Page_Rectangle (page, rect.left, rect.top, rect.Width(), rect.Height());
				int ancho=0;
				for( int i=0; i<tamanos->GetCount()-1; i++) {
					ancho+=tamanos->GetAt(i);
					HPDF_Page_Rectangle (page, rect.left, rect.top, ancho, rect.Height());
				}
				HPDF_Page_Stroke (page);
				HPDF_Page_BeginText (page);

				// HPDF_Page_MoveTextPos (page, 0, -18);
				for(int i=0; i<lista->GetItemCount() ;i++) {

					for(int j=0; j<header->GetItemCount(); j++) {

						align= HPDF_TALIGN_LEFT;
						if(item->IsKindOf(RUNTIME_CLASS(CListCtrlXP))) {
							CListCtrlXP *listxp= (CListCtrlXP*)lista;
							if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_double || listxp->GetColumnType(j)==CListCtrlXP::tipocol_numero || listxp->GetColumnType(j)==CListCtrlXP::tipocol_fechahora) 
								align= HPDF_TALIGN_RIGHT;
						}
						DrawText(pdf,def_font, page, rect, tamanos, lista->GetItemText(i, j), j, align);
					}

					// estas son las lineas de la grilla
					HPDF_Page_EndText(page);
					HPDF_Page_SetLineWidth (page, 1);
					HPDF_Page_Rectangle (page, rect.left, rect.top, rect.Width(), rect.Height());
					ancho=0;
					for( int j=0; j<tamanos->GetCount()-1; j++) {
						ancho+=tamanos->GetAt(j);
						HPDF_Page_Rectangle (page, rect.left, rect.top, ancho, rect.Height());
					}
					HPDF_Page_Stroke (page);
					HPDF_Page_BeginText (page);
				}

				DrawText(pdf,page, def_font, rect, 1, "", 1, 0);
				delete tamanos;
			} else {
				int tipo=0;
				if(item->IsKindOf(RUNTIME_CLASS(CEdit))) { // buscamos si es numerico
					if(item->GetRuntimeClass()==RUNTIME_CLASS(CEditFloat)) {
						DrawText(pdf,def_font, page, rect, horizontales, ((CEditFloat *)item)->Text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT/*HPDF_TALIGN_RIGHT*/, m_pTamanos);
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						DrawText(pdf,def_font, page, rect, horizontales, text, pWindows->GetCount(), l,HPDF_TALIGN_LEFT/*HPDF_TALIGN_RIGHT*/,m_pTamanos);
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
							DrawText(pdf,def_font, page, rect, horizontales, text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT/*HPDF_TALIGN_RIGHT*/,m_pTamanos);
						}
					} else {
						TCHAR clase[MAX_PATH];
						if(GetClassName(*item, clase, MAX_PATH)) {
							CString szClase= clase;
							if(szClase=="Static") {
								DrawText(pdf,bold_font,  page, rect, horizontales, text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT,m_pTamanos);
							} else {
								DrawText(pdf,def_font, page, rect, horizontales, text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT, m_pTamanos);
							}
						}
					}
				}
			}
		}
		if(pWindows)
			delete pWindows;
	}
	delete pHorizontales;
	delete m_pTamanos;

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

bool SaveToExcel(CFormView *view, const CString &archivo, bool show/*=true*/, CPtrArray *omitir/*=NULL*/) {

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
	int horizontales;
	CPtrArray *pHorizontales= SortComponentes(view,horizontales);

	CString text;
	int pos=0;
	for(int p=0; p<pHorizontales->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)pHorizontales->GetAt(p);
		for(int l=0; l<pWindows->GetCount(); l++) {

			item= (CWnd *)pWindows->GetAt(l);
			if(omitir) {
				bool found=false;
				for(int i=0; i<omitir->GetCount(); i++) {
					if((CWnd *)omitir->GetAt(i)==(CWnd *)item) {
						found=true;
						break;
					}
				}
				if(found)
					continue;
			}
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

HBITMAP GetFlechaIr() {

	static HBITMAP hBmp=NULL;
	if(!hBmp) {
		AFX_MANAGE_STATE(AfxGetStaticModuleState());
		hBmp = (HBITMAP)::LoadImage(AfxGetInstanceHandle(), 
				MAKEINTRESOURCE(IDB_IR),
				IMAGE_BITMAP, 
				0,0,
				LR_LOADMAP3DCOLORS);
	}
	return hBmp;
}

HBITMAP GetIconoFiltro() {

	static HBITMAP hBmp=NULL;
	if(!hBmp) {
		AFX_MANAGE_STATE(AfxGetStaticModuleState());
		hBmp = (HBITMAP)::LoadImage(AfxGetInstanceHandle(), 
				MAKEINTRESOURCE(IDB_FILTRO),
				IMAGE_BITMAP, 
				0,0,
				LR_LOADMAP3DCOLORS);
	}
	return hBmp;
}