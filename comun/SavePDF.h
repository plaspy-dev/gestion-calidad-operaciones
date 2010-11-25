#pragma once
# include "include/hpdf.h"

class CSavePDF
{
	HPDF_Doc m_pdf;
	CFormView *m_pView;
	HPDF_Font m_pDefaultFont;
	HPDF_Font m_pBoldFont;
	bool m_bHorizontal;
	HPDF_Page m_pPage;
	CPtrArray *m_pOmitir;
	int		m_nPaginas;
	int		m_nMargenH;
	int		m_nMargenV;
protected:
	HPDF_Page AddPage();
	CUIntArray *CalculateTamano(CPtrArray *lista, int maximo, int horizontales);
	CUIntArray *CalculateList(CListCtrl *lista, int maximo);
	void DrawText(HPDF_Font font, CRect &rect, CUIntArray *tamanos, const CString &text,int pos=0, HPDF_TextAlignment align= HPDF_TALIGN_LEFT);
	void DrawText(HPDF_Font font, CRect &rect, int countmax, const CString &text,int count, int pos=0, HPDF_TextAlignment align= HPDF_TALIGN_LEFT, CUIntArray *tamanos=NULL);
	int CalcularLineas(CString &text, int &ancho);
public:
	CSavePDF(CFormView *view,bool horizontal= false, CPtrArray *omitir=NULL);
	~CSavePDF(void);
	bool Create();
	bool SaveAs(const CString &archivo);
};
