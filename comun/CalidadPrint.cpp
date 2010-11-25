#include "StdAfx.h"
#include "CalidadPrint.h"
# include "FormViewOrganizationExample17.h"

CCalidadPrint::CCalidadPrint(void)
{
	m_bitmap = NULL;
}

CCalidadPrint::~CCalidadPrint(void)
{
	if( m_bitmap )
	{
		GlobalUnlock( m_bitmap );
		GlobalFree( m_bitmap );
	}
}

BOOL CCalidadPrint::OnPreparePrinting(CPrintInfo* pInfo, bool first/*=true*/) {

	CPrintFormView::OnPreparePrinting(pInfo, first);
	m_headerLines= 3;
	return TRUE;
}

void CCalidadPrint::PrintHeader(CDC* pDC, CPrintInfo* pInfo) {
	
	CString szVersion;
	CString szFecha;
	CString szCodigo;
	CString szTitulo;

	if(m_pFormView->IsKindOf(RUNTIME_CLASS(CFormViewOrganizationExample17))) {
		CFormViewOrganizationExample17 *formOrganizationExample17= (CFormViewOrganizationExample17 *)m_pFormView;
		szCodigo= formOrganizationExample17->GetCodigo();
		szFecha= formOrganizationExample17->GetFecha();
		szVersion= "Versión " + formOrganizationExample17->GetVersion();
		szTitulo= formOrganizationExample17->GetDocument()->GetTitle();
	}

	if(!szCodigo.IsEmpty()) {

		CFont *pOldFont = pDC->SelectObject(m_pFontHeader);
		CSize tamano= pDC->GetTextExtent(szFecha);
		if(!m_bitmap) {
			SetBmpHeader(CApplicacion::GetAppPath("impresion/logo.jpg"));
		}

		if(m_bitmap) {

			BITMAPINFOHEADER* bmi = ( BITMAPINFOHEADER* ) GlobalLock( m_bitmap );
			int colors = 0;
			if( bmi->biBitCount <= 8 )
				colors = ( 1 << bmi->biBitCount );

			::StretchDIBits(pDC->m_hDC,
				m_rectHeader.left+2, 
				m_rectHeader.top+2, 
				tamano.cx, 
				m_rectHeader.Height(),
				0, 
				0, 
				bmi->biWidth,
				bmi->biHeight,
				( LPBYTE ) bmi + ( bmi->biSize + colors * sizeof( RGBQUAD ) ),
				( BITMAPINFO* ) bmi,
				DIB_RGB_COLORS, 
				SRCCOPY );
		}

		CBrush *oldBrush= (CBrush *)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen(PS_SOLID, AfxGetApp()->GetProfileInt("calidad", "linea", 2), RGB(0,0,0));
		CPen *oldPen= pDC->SelectObject(&pen);
		pDC->Rectangle(m_rectHeader);
		pDC->MoveTo(m_rectHeader.left+tamano.cx, m_rectHeader.top);
		pDC->LineTo(m_rectHeader.left+tamano.cx, m_rectHeader.bottom);
		pDC->MoveTo(m_rectHeader.right-tamano.cx, m_rectHeader.top);
		pDC->LineTo(m_rectHeader.right-tamano.cx, m_rectHeader.bottom);


		CPen pen1(PS_SOLID, 1, RGB(0,0,0));
		pDC->SelectObject(&pen1);
		pDC->MoveTo(m_rectHeader.left+tamano.cx, m_rectHeader.top+m_CharSizeHeader.cy);
		pDC->LineTo(m_rectHeader.right, m_rectHeader.top+m_CharSizeHeader.cy);

		pDC->MoveTo(m_rectHeader.right-tamano.cx, m_rectHeader.top+2*m_CharSizeHeader.cy);
		pDC->LineTo(m_rectHeader.right, m_rectHeader.top+2*m_CharSizeHeader.cy);


		CRect rectHeader = m_rectHeader;
		int delta=2;

		rectHeader.bottom = rectHeader.top + m_CharSizeHeader.cy;
		rectHeader.top+=delta;
		pDC->SetBkMode(TRANSPARENT);
		pDC->DrawText(szCodigo, rectHeader, DT_CENTER | DT_VCENTER);
		
		CFont fuente;
		LOGFONT logfont;
		m_pFontHeader->GetLogFont(&logfont);
		logfont.lfWeight= FW_NORMAL;
		logfont.lfHeight+=20;
		fuente.CreateFontIndirect(&logfont);
		pDC->SelectObject(&fuente);

		CString temp;
		temp.Format(_T("Página %d de %d"),pInfo->m_nCurPage, m_nPageCount);
		m_rectHeader.top+=delta;
		pDC->DrawText(temp, m_rectHeader, DT_RIGHT | DT_VCENTER);
		m_rectHeader.top-=delta;

		pDC->SelectObject(m_pFontHeader);
		float multilinea=1;
		if(szTitulo.Find("\\r")==-1)
			multilinea=1.5;

		rectHeader.top+= multilinea*m_CharSizeHeader.cy+2;
		rectHeader.bottom += 2*m_CharSizeHeader.cy;
		szTitulo.Replace("\\r", "\r");
		szTitulo.Replace("\\n", "\n");
		pDC->DrawText(szTitulo, rectHeader, DT_CENTER | DT_VCENTER);
		
		pDC->SelectObject(&fuente);
		rectHeader = m_rectHeader;
		rectHeader.top+= m_CharSizeHeader.cy+2;
		rectHeader.bottom= rectHeader.top+m_CharSizeHeader.cy;
		pDC->DrawText(szVersion, rectHeader, DT_RIGHT | DT_VCENTER);
		rectHeader.top+= m_CharSizeHeader.cy+2;
		rectHeader.bottom= rectHeader.top+m_CharSizeHeader.cy;
		pDC->DrawText(szFecha, rectHeader, DT_RIGHT | DT_BOTTOM);

		pDC->SelectObject(oldBrush);
		pDC->SelectObject(pOldFont);
		pDC->SelectObject(oldPen);
	} else {
		CPrintFormView::PrintHeader(pDC, pInfo);
	}
}

void CCalidadPrint::PrintFooter(CDC* pDC, CPrintInfo* pInfo) {

	/*if(m_bitmap) {

		ASSERT(m_pFontFooter != NULL && pInfo != NULL);
		CFont *pOldFont = pDC->SelectObject(m_pFontFooter);

#ifdef _DEBUG
		DrawRect(pDC, m_rectFooter,RGB(0,255,0));
#endif

		m_footerLines++;
		// Create black brush
		CBrush brush;
		brush.CreateSolidBrush(RGB(0,0,0));
		CBrush* pOldBrush = pDC->SelectObject(&brush);

		// Draw line
		CRect rectLine = m_rectFooter;
		rectLine.top = rectLine.top + m_CharSizeHeader.cy * 1 / 2;
		rectLine.bottom = rectLine.top + HEADER_LINE_SIZE;
		pDC->FillRect(&rectLine, &brush);
		pDC->SelectObject(pOldBrush);

		// Draw "Pages"
		CString strPages;
		strPages=m_szFechaReal;
		CRect rectPage = m_rectFooter;
		rectPage.top = rectPage.bottom - m_CharSizeFooter.cy;
		pDC->DrawText(strPages, rectPage, DT_RIGHT | DT_BOTTOM);
		pDC->DrawText(m_strFooterIzquierdo, rectPage, DT_LEFT | DT_BOTTOM);
		rectPage.top= rectLine.bottom+HEADER_LINE_SIZE;
		pDC->DrawText(m_strFooter, rectPage, DT_CENTER | DT_VCENTER);

		if( pInfo->m_nCurPage==m_nPageCount && !m_strFinal.IsEmpty()) {

			int final= 2;
			for( int i=0; i<m_strFinal.GetLength(); i++)
				if( m_strFinal[i]=='\n')
					final++;
			rectPage=GetBodyRect();
			rectPage.top= rectPage.bottom-final*m_CharSizeFooter.cy;
			pDC->DrawText(m_strFinal, rectPage, DT_CENTER | DT_VCENTER);
		}

		pDC->SelectObject(pOldFont);
	} else {*/
		CPrintFormView::PrintFooter(pDC, pInfo);
	// }
}

void CCalidadPrint::SetBmpHeader(const CString &szRuta) {

	if( m_bitmap )
	{
		GlobalUnlock( m_bitmap );
		GlobalFree( m_bitmap );
	}

	m_bitmap = NULL;
	HBITMAP bmp;
	if( szRuta.GetLength() )
	{
		bmp = ( HBITMAP ) CEnBitmap::LoadImageFile(szRuta);
		if( bmp )
			m_bitmap = DDBToDIB( bmp );
	}
}

