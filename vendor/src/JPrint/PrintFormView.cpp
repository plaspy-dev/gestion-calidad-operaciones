# include "stdafx.h"
#include "PrintFormView.h"
# include <IOFile/IOFile.h>
# include <math.h>

CPrintFormView::CPrintFormView(void)
{
	m_pFormView=NULL;
	m_pSort=NULL;
	m_nHorizontales=0;
	m_nCurrent=-2;
	m_nInicial=0;
	m_bTest=false;
	m_pTamanos=NULL;
	m_nOldPos=-1;
	m_nInitialString=-1;
}

CPrintFormView::~CPrintFormView(void)
{
	if(m_pSort) {
		for(int p=0; p<m_pSort->GetCount(); p++) {
			CPtrArray *pWindows= (CPtrArray *)m_pSort->GetAt(p);
			delete pWindows;
		}
		delete m_pSort;
	}
	if(m_pTamanos)
		delete m_pTamanos;
}

BOOL CPrintFormView::OnPreparePrinting(CPrintInfo* pInfo, bool first)
{

	CPrintTemplate::OnPreparePrinting(pInfo, first);
	
	if(!pInfo->m_bPreview && first) {

		CPrintDialog dlg(false);
		if(dlg.GetDefaults()) {
			HDC hDC= dlg.GetPrinterDC();
			if( hDC) {
				CDC dc;
				dc.Attach(hDC);
				pInfo->SetMinPage(1);
				OnBeginPrinting(&dc, pInfo);
				dc.Detach();
				OnPreparePrinting(pInfo, false);
			}
		}
	}
	return TRUE;
}

void CPrintFormView::OmitirCWnd(CWnd *ventana) {

	m_pOmitir.Add(ventana);
}

void CPrintFormView::SetFormView(CFormView *view) {

	m_pOmitir.RemoveAll();
	m_pFormView= view;
}

int CPrintFormView::GetPageCount(CDC *pDC) {

	ASSERT(m_pFormView);
	m_bTest=true;
	CPrintInfo info;
	info.m_nCurPage=0;
	while(m_bTest) {

		info.m_nCurPage++;
		PrintBody(pDC, &info);
	}
	return info.m_nCurPage;
}

CUIntArray *CPrintFormView::CalculateList(CDC *pDC, CListCtrl *lista, int maximo) {

	CUIntArray temporales;
	UINT temp;
	CHeaderCtrl *header=lista->GetHeaderCtrl();
	CFont *oldfont=pDC->SelectObject(m_pFontColumn);

	for(int i=0; i<header->GetItemCount(); i++) {

		char cadena[MAX_PATH];
		CRect rect;
		HDITEMA itemheader;
		itemheader.cchTextMax= MAX_PATH;
		itemheader.mask= HDI_TEXT;
		itemheader.pszText= cadena;
		header->GetItem(i, &itemheader);
		CRect rc(0,0,0,0);
		pDC->DrawText(itemheader.pszText, &rc, DT_SINGLELINE|DT_CALCRECT);
		temp= rc.Width();
		temporales.Add((UINT)temp);
	}

	pDC->SelectObject(m_pFontBody);
	for(int i=0; i<lista->GetItemCount() ;i++) {
		for(int j=0; j<header->GetItemCount(); j++) {

			CRect rc(0,0,0,0);
			pDC->DrawText(lista->GetItemText(i, j), &rc, DT_SINGLELINE|DT_CALCRECT);
			temp= rc.Width();
			if(temp>temporales.GetAt(j)) {
				temporales.SetAt(j, (UINT)temp);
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
	pDC->SelectObject(oldfont);
	for(int i=0; i<tamanos->GetCount(); i++) { // verificamos que no quede ninguno en 0
		if(!tamanos->GetAt(i))
			tamanos->SetAt(i, m_rectBody.Width()/tamanos->GetCount());
	}
	return tamanos;
}


bool CPrintFormView::DrawText(CDC *pDC, CFont *fuente, CRect &rect, CUIntArray *tamanos, const CString &text,int pos/*=0*/, DWORD align/*= DT_LEFT*/) {

	CFont *old= pDC->SelectObject(fuente);
	CRect rc(0,0,0,0);
	pDC->DrawText(text, &rc, DT_SINGLELINE|DT_CALCRECT);

	if(!pos) { // es el primero de la lista
		rect.top= rect.bottom;
		rect.bottom= rect.top+rc.Height();

		if(rect.bottom>m_rectBody.bottom) { // nueva pagina
			
			pDC->SelectObject(old);
			return false;
		}
	}

	CRect final= rect;
	for(int i=0; i<tamanos->GetCount(); i++) {
		if(i==pos) 
			break;
		final.left+= tamanos->GetAt(i);
	}
	final.right= final.left+tamanos->GetAt(pos);
	
	if(rc.Width()>final.Width()) {

		rc= CRect(0,0,final.Width(),0);
		pDC->DrawText(text, -1, &rc, DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER | DT_CALCRECT);
		final.bottom= rect.top+rc.Height();
		if(rect.bottom<final.bottom)
			rect.bottom=final.bottom;
	}
	if(!m_bTest) {
		pDC->DrawText(text, final, DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER | align);
	}
	pDC->SelectObject(old);
	return true;
}


bool CPrintFormView::DrawText(CDC *pDC, CFont *fuente, CRect &rect, int countmax, const CString &text,
			  int count, int pos/*=0*/, int align/*= DT_LEFT*/) {

	  CString texto;
	  if(pos==m_nOldPos) {
		  texto= text.Mid(m_nInitialString);
	  } else texto=text;

	  CFont *old= pDC->SelectObject(fuente);
	  CRect rc(0,0,0,0);
	  pDC->DrawText(texto, &rc, DT_SINGLELINE|DT_CALCRECT);

	  if(!pos) { // es el primero de la lista
		  rect.top= rect.bottom;
		  rect.bottom= rect.top+rc.Height();

		  if(rect.bottom>m_rectBody.bottom) { // nueva pagina

			  pDC->SelectObject(old);
			  return false;
		  }
	  }

	  CRect final= rect;
	  for(int i=0; i<m_pTamanos->GetCount(); i++) {
		  if(i==pos) 
			  break;
		  final.left+= m_pTamanos->GetAt(i);
	  }
	  final.right= final.left+m_pTamanos->GetAt(pos);
	  if(count==pos+1) {
		  for(int i=pos+1; i<m_pTamanos->GetCount(); i++) 
			  final.right+=m_pTamanos->GetAt(i);
	  }
	  
	  if(rc.Width()>final.Width()) {

		  rc= CRect(0,0,final.Width(),0);
		  pDC->DrawText(texto, -1, &rc, DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER | DT_CALCRECT);
		  final.bottom= rect.top+rc.Height();
		  if(rect.bottom<final.bottom)
			  rect.bottom=final.bottom;
	  }

	  if(rect.bottom>m_rectBody.bottom) { // nueva pagina
		  
		  m_nOldPos=pos;

		  if(m_nInitialString==-1) 
			  m_nInitialString=0;
		  int inicial= m_nInitialString;

		  int cantidad=(int)ceil((double)rc.Width()/final.Width())+1;
		  final.bottom=rect.top;
		  int letrasporlinea= final.Width()/pDC->GetTextExtent("A").cx;
		  int altoletras=pDC->GetTextExtent("A").cy;
		  m_nInitialString=0;

		  for(int i=0; i<cantidad; i++) {
			  final.bottom+=rc.Height();
			  m_nInitialString+=letrasporlinea;
			  if(final.bottom>m_rectBody.bottom)
				  break;
		  }
		  CRect rctemp= final;
		  rctemp.left=0;
		  rctemp.top=0;
		  for(int i=inicial+m_nInitialString; i<text.GetLength(); i++) {
			  
			  for(int j=i; j<text.GetLength(); j++) {
				  i++;
				  if(text[j]==' ' || text[j]==10 || text[j]==13) {
					  break;
				  }
			  }
			  rctemp.bottom=0;
			  rctemp.right= final.Width();
			  pDC->DrawText(text.Mid(inicial, i-inicial), rctemp, DT_CALCRECT | DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER | align);
			  if(final.top+rctemp.Height()>m_rectBody.bottom) {
				  break;
			  }
			  final.bottom= final.top+rctemp.Height();
			  m_nInitialString=i-inicial;
			  if(final.top+rctemp.Height()<m_rectBody.bottom) {
				  int contador=1;
				  while(final.bottom+(altoletras*contador)<m_rectBody.bottom) {
					  i+=letrasporlinea; // aumentamos una linea
					  contador++;
				  }
			  }
		  }
		  texto= text.Mid(inicial, m_nInitialString);
		  m_nInitialString+=inicial;

		  if(!m_bTest) {
			  pDC->DrawText(texto, final, DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER | align);
		  }
		  pDC->SelectObject(old);
		  return false;
	  }
	  if(pos==m_nOldPos) { // reseteamos los valores
		  m_nInitialString= m_nOldPos=-1;
	  }
	  if(!m_bTest) {
		  pDC->DrawText(texto, final, DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER | align);
	  }
	  pDC->SelectObject(old);
	  return true;
}

int CPrintFormView::GetAncho(CDC *pDC, const CString &texto, CFont *fuente) {

	pDC->SelectObject(fuente);
	CRect rc(0,0,0,0);
	pDC->DrawText(texto, &rc, DT_SINGLELINE|DT_CALCRECT);
	return rc.Width();
}

CUIntArray *CPrintFormView::CalculateTamano(CDC *pDC, CPtrArray *lista, int maximo) {

	CUIntArray temporales;
	UINT temp;
	CString text;
	CFont *oldfont=pDC->SelectObject(m_pFontColumn);

	for(int i=0; i<m_nHorizontales; i++) 
		temporales.Add(0);

	for(int p=0; p<lista->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)lista->GetAt(p);

		for(int l=0; l<pWindows->GetCount(); l++) {

			CWnd *item= (CWnd *)pWindows->GetAt(l);

			bool found=false;
			for(int i=0; i<m_pOmitir.GetCount(); i++) {
				if((CWnd *)m_pOmitir[i]==(CWnd *)pWindows->GetAt(l)) {
					found=true;
					break;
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
						
						temp= GetAncho(pDC, ((CEditFloat *)item)->Text, m_pFontBody);
						if(temp>temporales.GetAt(l)) {
							temporales.SetAt(l, (UINT)temp);
						}
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						temp= GetAncho(pDC, text, m_pFontBody);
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
							temp= GetAncho(pDC, text, m_pFontBody);
							if(temp>temporales.GetAt(l)) {
								temporales.SetAt(l, (UINT)temp);
							}
						}
					} else {
						TCHAR clase[MAX_PATH];
						if(GetClassName(*item, clase, MAX_PATH)) {
							CString szClase= clase;
							if(szClase=="Static") {
								temp= GetAncho(pDC, text, m_pFontColumn);
								if(temp>temporales.GetAt(l)) {
									temporales.SetAt(l, (UINT)temp);
								}
							} else {
								temp= GetAncho(pDC, text, m_pFontBody);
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
	pDC->SelectObject(oldfont);
	for(int i=0; i<tamanos->GetCount(); i++) { // verificamos que no quede ninguno en 0
		if(!tamanos->GetAt(i))
			tamanos->SetAt(i, m_rectBody.Width()/tamanos->GetCount());
	}
	return tamanos;
}

void CPrintFormView::PrintBody(CDC* pDC, CPrintInfo* pInfo)
{
	CPrintTemplate::PrintBody(pDC, pInfo);

	int height = m_rectBody.Height();
	int width = m_rectBody.Width();

	CWnd *item;
	CRect rect= m_rectBody;
	rect.bottom= rect.top+50;

	int align= DT_LEFT;
	CBrush *oldBrush= (CBrush *)pDC->SelectStockObject(NULL_BRUSH);

	CString text;
	bool salir=false;

	if(m_pSort) { // siempre lo ordenamos
		for(int p=0; p<m_pSort->GetCount(); p++) {
			CPtrArray *pWindows= (CPtrArray *)m_pSort->GetAt(p);
			delete pWindows;
		}
		delete m_pSort;
	}
	m_pSort= SortComponentes(m_pFormView, m_nHorizontales);
	if(pInfo->m_nCurPage==1) { // nueva
		m_nInicial=0;
		if(m_pTamanos)
			delete m_pTamanos;
		m_pTamanos= CalculateTamano(pDC, m_pSort, m_rectBody.Width()/m_nHorizontales);
	}

	for(int p=m_nInicial; p<m_pSort->GetCount(); p++) {

		CPtrArray *pWindows= (CPtrArray *)m_pSort->GetAt(p);

		for(int l=0; l<pWindows->GetCount(); l++) {

			item= (CWnd *)pWindows->GetAt(l);

			bool found=false;
			for(int i=0; i<m_pOmitir.GetCount(); i++) {
				if((CWnd *)m_pOmitir[i]==(CWnd *)pWindows->GetAt(l)) {
					found=true;
					break;
				}
			}
			if(found)
				continue;

			if(item->IsKindOf(RUNTIME_CLASS(CListCtrl))) {

				CListCtrl *lista= (CListCtrl *)item;
				CHeaderCtrl *header=lista->GetHeaderCtrl();
				CUIntArray *tamanos= CalculateList(pDC, lista, rect.Width()/header->GetItemCount());
				if(m_nCurrent==-2)
					m_nCurrent=-1;

				if(m_nCurrent==-1) {
					pDC->SelectObject(m_pFontColumn);
					if(!DrawText(pDC, m_pFontColumn, rect, tamanos, " ", 0)) {
						salir=true;
						break;
					}

					for(int i=0; i<header->GetItemCount(); i++) {

						char cadena[MAX_PATH];
						HDITEMA itemheader;
						itemheader.cchTextMax= MAX_PATH;
						itemheader.mask= HDI_TEXT;
						itemheader.pszText= cadena;
						header->GetItem(i, &itemheader);
						if(!DrawText(pDC, m_pFontColumn, rect, tamanos, itemheader.pszText, i)) {
							salir=true;
							break;
						}
					}
					if(salir)
						break;

					if(!m_bTest) {
						pDC->Rectangle(rect);
						int ancho=0;
						for( int i=0; i<tamanos->GetCount()-1; i++) {
							ancho+=tamanos->GetAt(i);
							pDC->Rectangle(rect.left, rect.top, rect.left+ancho, rect.bottom);
						}
					}
					m_nCurrent=0;
				}
				for(int i=0; i<lista->GetItemCount() ;i++) {

					if(m_nCurrent!=i)
						continue;
					for(int j=0; j<header->GetItemCount(); j++) {

						align= DT_LEFT;
						LVCOLUMN columna;
						columna.mask= LVCF_FMT;
						((CListCtrl *)item)->GetColumn(j, &columna);
						if(columna.fmt&LVCFMT_RIGHT)
							align= DT_RIGHT;
						else if(columna.fmt&LVCFMT_CENTER)
							align= DT_CENTER;
						if(!DrawText(pDC, m_pFontBody, rect, tamanos, lista->GetItemText(i, j), j, align)) {
							salir=true;
							break;
						}
					}
					if(salir)
						break;
	
					if(!m_bTest) {
						pDC->Rectangle(rect);
						int ancho=0;
						for( int j=0; j<tamanos->GetCount()-1; j++) {
							ancho+=tamanos->GetAt(j);
							pDC->Rectangle(rect.left, rect.top, rect.left+ancho, rect.bottom);
						}
					}
					m_nCurrent=i+1;
				}

				if(!DrawText(pDC, m_pFontBody, rect, tamanos, " ", 0)) {
					salir=true;
					break;
				}
				delete tamanos;
				m_nCurrent=-2;
			} else {
				int tipo=0;
				if(item->IsKindOf(RUNTIME_CLASS(CEdit))) { // buscamos si es numerico
					if(item->GetRuntimeClass()==RUNTIME_CLASS(CEditFloat)) {
						if(!DrawText(pDC, m_pFontBody, rect, m_nHorizontales, ((CEditFloat *)item)->Text, pWindows->GetCount(), l)) {
							salir=true;
							break;
						}
						tipo= 2;
					} else if(item->GetStyle()&ES_NUMBER) { // es un entero
						item->GetWindowText(text);
						if(!DrawText(pDC, m_pFontBody, rect, m_nHorizontales,text, pWindows->GetCount(), l)) {
							salir=true;
							break;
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
							if(!DrawText(pDC, m_pFontBody, rect, m_nHorizontales,text, pWindows->GetCount(), l)) {
								salir=true;
								break;
							}
						}
					} else {
						TCHAR clase[MAX_PATH];
						if(GetClassName(*item, clase, MAX_PATH)) {
							CString szClase= clase;
							if(szClase=="Static") {
								if(!DrawText(pDC, m_pFontColumn, rect, m_nHorizontales,text, pWindows->GetCount(), l)) {
									salir=true;
									break;
								}
							} else {
								if(!DrawText(pDC, m_pFontBody, rect, m_nHorizontales,text, pWindows->GetCount(), l)) {
									salir=true;
									break;
								}
							}
						}
					}
				}
			}
			if(salir)
				break;
		}
		m_nInicial= p;
		if(salir)
			break;
	}
	if(!salir) {
		m_bTest=false;
		m_nInicial=0;
	}
	pDC->SelectObject(oldBrush);
}
