#include "StdAfx.h"
#include "SavePDF.h"
# include "FormViewOrganizationExample17.h"
# include <IOFile/IOFile.h>

void error_handler  (HPDF_STATUS   error_no,
					 HPDF_STATUS   detail_no,
					 void         *user_data)
{
	TRACE("ERROR: error_no=%04X, detail_no=%u\n", (HPDF_UINT)error_no,(HPDF_UINT)detail_no);
}

# define DELTA	14.3
# define TOP	60

CSavePDF::CSavePDF(CFormView *view, bool horizontal/*= false*/, CPtrArray *omitir/*=NULL*/)
{
	m_pdf=NULL;
	m_pView=view;
	m_pDefaultFont=NULL;
	m_pBoldFont=NULL;
	m_bHorizontal=horizontal;
	m_pPage=NULL;
	m_pOmitir= omitir;
	m_nPaginas=0;
	m_nMargenH=20;
	m_nMargenV=20;
}

CSavePDF::~CSavePDF(void)
{
	/* clean up */
	HPDF_Free (m_pdf);
	m_pdf=NULL;
}

HPDF_Page CSavePDF::AddPage() {
	
	HPDF_REAL height;
	HPDF_REAL width;
	HPDF_REAL tw;

	/* Add a new page object. */
	m_pPage = HPDF_AddPage (m_pdf);
	HPDF_SetPageMode (m_pdf, HPDF_PAGE_MODE_USE_NONE);
	AfxGetApp()->WriteProfileInt("pdf", "horizontal", m_bHorizontal);
	HPDF_Page_SetSize (m_pPage, HPDF_PAGE_SIZE_LETTER, m_bHorizontal ?  HPDF_PAGE_LANDSCAPE : HPDF_PAGE_PORTRAIT);

	height = HPDF_Page_GetHeight (m_pPage);
	width = HPDF_Page_GetWidth (m_pPage);

	/* Print the lines of the page. */
	HPDF_Page_SetLineWidth (m_pPage, 1);
	bool estandar=true;
	if(m_pView->IsKindOf(RUNTIME_CLASS(CFormViewOrganizationExample17))) {
		CFormViewOrganizationExample17 *formOrganizationExample17= (CFormViewOrganizationExample17 *)m_pView;
		if(!formOrganizationExample17->GetCodigo().IsEmpty()) {

			estandar=false;
			// izquierdo
			HPDF_Page_Rectangle (m_pPage, m_nMargenH,  height - 60, 80, 54);
			// grande
			HPDF_Page_Rectangle (m_pPage, m_nMargenH,  height - 60, width - m_nMargenH*2, 54);
			// superior pequeno
			HPDF_Page_Rectangle (m_pPage, 80+m_nMargenH,  height - 24, width-80-m_nMargenH*2, 18);
			// derecho
			HPDF_Page_Rectangle (m_pPage, width - m_nMargenH - 70,  height - 60, 70, 18);
			HPDF_Page_Rectangle (m_pPage, width - m_nMargenH - 70,  height - 42, 70, 18);
			HPDF_Page_Rectangle (m_pPage, width - m_nMargenH - 70,  height - 24, 70, 18);

			// margen total
			HPDF_Page_Rectangle (m_pPage, m_nMargenH, m_nMargenV, width - m_nMargenH*2, height - 60 - m_nMargenV);
			HPDF_Page_Stroke (m_pPage);

			HPDF_Page_SetFontAndSize (m_pPage, m_pBoldFont, 16);

			tw = HPDF_Page_TextWidth (m_pPage, m_pView->GetDocument()->GetTitle());
			HPDF_Page_BeginText (m_pPage);
			HPDF_Page_TextOut (m_pPage, (width - tw) / 2, height - 45, m_pView->GetDocument()->GetTitle());
			HPDF_Page_EndText (m_pPage);

			HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 10);

			tw = HPDF_Page_TextWidth (m_pPage, formOrganizationExample17->GetCodigo());
			HPDF_Page_BeginText (m_pPage);
			HPDF_Page_TextOut (m_pPage, (width - tw) / 2, height - 20, formOrganizationExample17->GetCodigo());
			HPDF_Page_EndText (m_pPage);

			CString temp;
			m_nPaginas++;
			temp.Format("Página %d", m_nPaginas);

			tw = HPDF_Page_TextWidth (m_pPage, temp);
			HPDF_Page_BeginText (m_pPage);
			HPDF_Page_TextOut (m_pPage, width - tw -m_nMargenH -2, height - 20, temp);
			HPDF_Page_EndText (m_pPage);

			tw = HPDF_Page_TextWidth (m_pPage, "Versión " + formOrganizationExample17->GetVersion());
			HPDF_Page_BeginText (m_pPage);
			HPDF_Page_TextOut (m_pPage, width - tw -m_nMargenH-2, height - 38, "Versión " + formOrganizationExample17->GetVersion());
			HPDF_Page_EndText (m_pPage);

			tw = HPDF_Page_TextWidth (m_pPage, formOrganizationExample17->GetFecha());
			HPDF_Page_BeginText (m_pPage);
			HPDF_Page_TextOut (m_pPage, width - tw-m_nMargenH-2, height - 56, formOrganizationExample17->GetFecha());
			HPDF_Page_EndText (m_pPage);

			HPDF_Image image= HPDF_LoadJpegImageFromFile (m_pdf, CApplicacion::GetAppPath("impresion/logo.jpg"));
			if(image) 
				HPDF_Page_DrawImage (m_pPage, image, m_nMargenH+1,  height - 59, 78, 52);
		}
	} 

	if(estandar) {

		HPDF_Page_Rectangle (m_pPage, m_nMargenH, m_nMargenV, width - m_nMargenH*2, height - 60 - m_nMargenV);
		HPDF_Page_Stroke (m_pPage);

		/* Print the title of the page (with positioning center). */
		HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 24);

		tw = HPDF_Page_TextWidth (m_pPage, m_pView->GetDocument()->GetTitle());
		HPDF_Page_BeginText (m_pPage);
		HPDF_Page_TextOut (m_pPage, (width - tw) / 2, height - 50, m_pView->GetDocument()->GetTitle());
		HPDF_Page_EndText (m_pPage);
	}

	HPDF_Page_BeginText (m_pPage);
	HPDF_Page_MoveTextPos (m_pPage, 60, height - 105);
	HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 12);

	return m_pPage;
}

bool CSavePDF::Create() {

	m_pdf = HPDF_New (error_handler, NULL);
	if (!m_pdf) {
		return false;
	}

	m_pDefaultFont = HPDF_GetFont (m_pdf, "Helvetica", "WinAnsiEncoding");
	m_pBoldFont = HPDF_GetFont (m_pdf, "Helvetica-Bold", "WinAnsiEncoding");

	m_pPage= AddPage();

	HPDF_REAL height = HPDF_Page_GetHeight (m_pPage);
	HPDF_REAL width = HPDF_Page_GetWidth (m_pPage);

	CWnd *item;
	CRect rect;
	// guardamos las coordenadas de la página
	rect.top= height-TOP;
	rect.bottom= rect.top-DELTA;
	rect.left= m_nMargenH+10;
	rect.right= width-m_nMargenH-10;

	int horizontales;
	CPtrArray *pHorizontales= SortComponentes(m_pView, horizontales);
	CUIntArray *m_pTamanos= CalculateTamano(pHorizontales, rect.Width()/horizontales, horizontales);
	HPDF_TextAlignment align= HPDF_TALIGN_LEFT;
	CString text;

	for(int p=0; p<pHorizontales->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)pHorizontales->GetAt(p);
		for(int l=0; l<pWindows->GetCount(); l++) {

			item= (CWnd *)pWindows->GetAt(l);
			if(m_pOmitir) {
				bool found=false;
				for(int i=0; i<m_pOmitir->GetCount(); i++) {
					if((CWnd *)m_pOmitir->GetAt(i)==(CWnd *)item) {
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
				CUIntArray *tamanos= CalculateList(lista, rect.Width()/header->GetItemCount());

				DrawText(m_pBoldFont,rect, 1, "", 1, 0);

				for(int i=0; i<header->GetItemCount(); i++) {

					char cadena[MAX_PATH];
					HDITEMA itemheader;
					itemheader.cchTextMax= MAX_PATH;
					itemheader.mask= HDI_TEXT;
					itemheader.pszText= cadena;
					header->GetItem(i, &itemheader);
					DrawText(m_pBoldFont, rect, tamanos, itemheader.pszText, i);
				}

				HPDF_Page_EndText(m_pPage);
				HPDF_Page_SetLineWidth (m_pPage, 1);
				HPDF_Page_Rectangle (m_pPage, rect.left, rect.top, rect.Width(), rect.Height());
				int ancho=0;
				for( int i=0; i<tamanos->GetCount()-1; i++) {
					ancho+=tamanos->GetAt(i);
					HPDF_Page_Rectangle (m_pPage, rect.left, rect.top, ancho, rect.Height());
				}
				HPDF_Page_Stroke (m_pPage);
				HPDF_Page_BeginText (m_pPage);

				// HPDF_Page_MoveTextPos (page, 0, -18);
				for(int i=0; i<lista->GetItemCount() ;i++) {

					for(int j=0; j<header->GetItemCount(); j++) {

						align= HPDF_TALIGN_LEFT;
						if(item->IsKindOf(RUNTIME_CLASS(CListCtrlXP))) {
							CListCtrlXP *listxp= (CListCtrlXP*)lista;
							if(listxp->GetColumnType(j)==CListCtrlXP::tipocol_double || listxp->GetColumnType(j)==CListCtrlXP::tipocol_numero || listxp->GetColumnType(j)==CListCtrlXP::tipocol_fechahora) 
								align= HPDF_TALIGN_RIGHT;
						}
						DrawText(m_pDefaultFont, rect, tamanos, lista->GetItemText(i, j), j, align);
					}

					// estas son las lineas de la grilla
					HPDF_Page_EndText(m_pPage);
					HPDF_Page_SetLineWidth (m_pPage, 1);
					HPDF_Page_Rectangle (m_pPage, rect.left, rect.top, rect.Width(), rect.Height());
					ancho=0;
					for( int j=0; j<tamanos->GetCount()-1; j++) {
						ancho+=tamanos->GetAt(j);
						HPDF_Page_Rectangle (m_pPage, rect.left, rect.top, ancho, rect.Height());
					}
					HPDF_Page_Stroke (m_pPage);
					HPDF_Page_BeginText (m_pPage);
				}

				DrawText(m_pDefaultFont, rect, 1, "", 1, 0);
				delete tamanos;
			} else {
				int tipo=0;
				if(item->IsKindOf(RUNTIME_CLASS(CEdit))) { // buscamos si es numerico
					if(item->GetRuntimeClass()==RUNTIME_CLASS(CEditFloat)) {
						DrawText(m_pDefaultFont, rect, horizontales, ((CEditFloat *)item)->Text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT/*HPDF_TALIGN_RIGHT*/, m_pTamanos);
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						DrawText(m_pDefaultFont, rect, horizontales, text, pWindows->GetCount(), l,HPDF_TALIGN_LEFT/*HPDF_TALIGN_RIGHT*/,m_pTamanos);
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
							DrawText(m_pDefaultFont, rect, horizontales, text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT/*HPDF_TALIGN_RIGHT*/,m_pTamanos);
						}
					} else {
						TCHAR clase[MAX_PATH];
						if(GetClassName(*item, clase, MAX_PATH)) {
							CString szClase= clase;
							if(szClase=="Static") {
								DrawText(m_pBoldFont,  rect, horizontales, text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT,m_pTamanos);
							} else {
								DrawText(m_pDefaultFont, rect, horizontales, text, pWindows->GetCount(), l, HPDF_TALIGN_LEFT, m_pTamanos);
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

	HPDF_Page_EndText (m_pPage);
	return true;
}

bool CSavePDF::SaveAs(const CString &archivo) {

	return HPDF_SaveToFile (m_pdf, archivo)==HPDF_OK;
}

CUIntArray *CSavePDF::CalculateTamano(CPtrArray *lista, int maximo, int horizontales) {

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
			if(m_pOmitir) {
				for(int i=0; i<m_pOmitir->GetCount(); i++) {
					if((CWnd *)m_pOmitir->GetAt(i)==(CWnd *)pWindows->GetAt(l)) {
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

						HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 12);
						temp= ceil(HPDF_Page_TextWidth(m_pPage, ((CEditFloat *)item)->Text));

						if(temp>temporales.GetAt(l)) {
							temporales.SetAt(l, (UINT)temp);
						}
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 12);
						temp= ceil(HPDF_Page_TextWidth(m_pPage, text));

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
							HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 12);
							temp= ceil(HPDF_Page_TextWidth(m_pPage, text));
							if(temp>temporales.GetAt(l)) {
								temporales.SetAt(l, (UINT)temp);
							}
						}
					} else {
						TCHAR clase[MAX_PATH];
						if(GetClassName(*item, clase, MAX_PATH)) {
							CString szClase= clase;
							if(szClase=="Static") {
								HPDF_Page_SetFontAndSize (m_pPage, m_pBoldFont, 12);
								temp= ceil(HPDF_Page_TextWidth(m_pPage, text));
								if(temp>temporales.GetAt(l)) {
									temporales.SetAt(l, (UINT)temp);
								}
							} else {
								HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 12);
								temp= ceil(HPDF_Page_TextWidth(m_pPage, text));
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
			tamanos->SetAt(i, HPDF_Page_GetWidth (m_pPage)/tamanos->GetCount());
	}
	return tamanos;

}


CUIntArray *CSavePDF::CalculateList(CListCtrl *lista, int maximo) {

	CUIntArray temporales;
	HPDF_REAL temp;
	CHeaderCtrl *header=lista->GetHeaderCtrl();
	HPDF_Page_SetFontAndSize (m_pPage, m_pBoldFont, 12);

	for(int i=0; i<header->GetItemCount(); i++) {

		char cadena[MAX_PATH];
		HDITEMA itemheader;
		itemheader.cchTextMax= MAX_PATH;
		itemheader.mask= HDI_TEXT;
		itemheader.pszText= cadena;
		header->GetItem(i, &itemheader);
		temp= HPDF_Page_TextWidth(m_pPage, itemheader.pszText);
		temp= ceil(HPDF_Page_TextWidth(m_pPage, itemheader.pszText));
		temporales.Add((UINT)temp);
	}

	HPDF_Page_SetFontAndSize (m_pPage, m_pDefaultFont, 12);
	for(int i=0; i<lista->GetItemCount() ;i++) {
		for(int j=0; j<header->GetItemCount(); j++) {

			temp= ceil(HPDF_Page_TextWidth(m_pPage, lista->GetItemText(i, j)));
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


void CSavePDF::DrawText(HPDF_Font font, CRect &rect, CUIntArray *tamanos, const CString &text,int pos/*=0*/, HPDF_TextAlignment align/*= HPDF_TALIGN_LEFT*/) {

	if(!pos) { // es el primero de la lista
		rect.top= rect.bottom;
		rect.bottom= rect.top-DELTA;

		if(rect.bottom<m_nMargenV) { // nueva pagina

			HPDF_Page_EndText (m_pPage);

			m_pPage = AddPage();

			rect.top= HPDF_Page_GetHeight (m_pPage)-TOP;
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
	HPDF_REAL tamano= HPDF_Page_TextWidth (m_pPage, text);
	CString textofinal= text;
	if(tamano>final.Width()) {

		int ancho=final.Width();
		int cantidad= CalcularLineas(textofinal, ancho);
		final.bottom= rect.top-DELTA*cantidad;
		final.right= final.left+ancho;
		if(rect.bottom>final.bottom)
			rect.bottom=final.bottom;
	}
	HPDF_Page_SetFontAndSize (m_pPage, font, 12);
	HPDF_Page_TextRect (m_pPage, final.left, final.top, final.right, final.bottom, textofinal, align, NULL); // ==HPDF_PAGE_INSUFFICIENT_SPACE
}

void CSavePDF::DrawText(HPDF_Font font, CRect &rect, int countmax, const CString &text,int count, int pos/*=0*/, HPDF_TextAlignment align/*= HPDF_TALIGN_LEFT*/, CUIntArray *tamanos/*=NULL*/) {

	  HPDF_REAL height = HPDF_Page_GetHeight (m_pPage);
	  HPDF_REAL width = HPDF_Page_GetWidth (m_pPage);

	  if(!pos) { // es el primero de la lista
		  rect.top= rect.bottom;
		  rect.bottom= rect.top-DELTA;

		  if(rect.bottom<m_nMargenV) { // nueva pagina

			  HPDF_Page_EndText (m_pPage);

			  m_pPage = AddPage();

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
		  if(count==pos+1) {
			  for(int i=pos+1; i<tamanos->GetCount(); i++) 
				  final.right+=tamanos->GetAt(i);
		  }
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

	  HPDF_REAL tamano= HPDF_Page_TextWidth (m_pPage, text);
	  CString textofinal= text;
	  if(tamano>final.Width()) {
		  int ancho=final.Width();
		  int cantidad= CalcularLineas(textofinal, ancho);
		  final.bottom= rect.top-DELTA*cantidad;
		  final.right= final.left+ancho;
		  if(rect.bottom>final.bottom)
			  rect.bottom=final.bottom;
	  }

	  if(rect.bottom<m_nMargenV) { // nueva pagina

		  int cantidad=(int)ceil((double)tamano/final.Width())+1;
		  final.bottom=rect.top;
		  int letrasporlinea= final.Width()/HPDF_Page_TextWidth (m_pPage, "A");
		  int nInitialString=0;

		  for(int i=0; i<cantidad; i++) {
			  final.bottom-=DELTA;
			  nInitialString+=letrasporlinea;
			  if(final.bottom<m_nMargenV)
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
			  tamano= HPDF_Page_TextWidth(m_pPage, text.Mid(0, i));

			  cantidad=(int)ceil(tamano/final.Width())+1;
			  ASSERT(cantidad>1);
			  rctemp.bottom= rect.top-DELTA*cantidad;
			  if(rctemp.bottom<m_nMargenV)
				  break;
			  final.bottom= rctemp.bottom;
			  nInitialString=i;
		  }

		  CString texto = text.Mid(0, nInitialString);

		  HPDF_Page_SetFontAndSize (m_pPage, font, 12);
		  HPDF_Page_TextRect (m_pPage, final.left, final.top, final.right, final.bottom, texto, align, NULL);

		  HPDF_Page_EndText (m_pPage);

		  m_pPage = AddPage();

		  rect.top= height-TOP;
		  rect.bottom= rect.top-DELTA;

		  DrawText(font, rect, countmax, text.Mid(nInitialString),count, pos, align, tamanos);
		  return ;
	  }
	  HPDF_Page_SetFontAndSize (m_pPage, font, 12);
	  HPDF_Page_TextRect (m_pPage, final.left, final.top, final.right, final.bottom, textofinal, align, NULL);
}

int CSavePDF::CalcularLineas(CString &text, int &ancho) {

	CString final= text;
	const char *ptr= final;
	int lineas =0;
	int num_realizado= 0;
	for(;;) {
		HPDF_REAL rw=0;
		int tmp_len = HPDF_Page_MeasureText(m_pPage, ptr, ancho, HPDF_TRUE, &rw);
		if (tmp_len == 0) {
			tmp_len= HPDF_Page_MeasureText(m_pPage, ptr, ancho, HPDF_FALSE, &rw);
			text.Insert(num_realizado+tmp_len," ");
			num_realizado++;
		}
		lineas++;
		num_realizado+= tmp_len;
		if (num_realizado>=text.GetLength())
			break;
		ptr+= tmp_len;
	}
	return lineas;
}
