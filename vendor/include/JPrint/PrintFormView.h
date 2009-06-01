#pragma once
# include "printtemplate.h"

class __JPRINT_EXPORT__ CPrintFormView :	public CPrintTemplate
{
protected:
	CFormView	*m_pFormView;
	CPtrArray	*m_pSort;
	CPtrArray	m_pOmitir;
	CUIntArray	*m_pTamanos;
	int			m_nHorizontales;
	int			m_nCurrent;
	bool		m_bTest;
	int			m_nInicial;
	int			m_nOldPos;
	int			m_nInitialString;
public:
	CPrintFormView(void);
	~CPrintFormView(void);
public:
	void SetFormView(CFormView *view);
	void OmitirCWnd(CWnd *ventana);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo, bool first=true);
protected:
	virtual void PrintBody(CDC* pDC, CPrintInfo* pInfo);
	virtual int GetPageCount(CDC *pDC);
	CUIntArray *CalculateList(CDC *pDC, CListCtrl *lista, int maximo);
	int GetAncho(CDC *pDC, const CString &texto, CFont *fuente);
	CUIntArray *CalculateTamano(CDC *pDC, CPtrArray *lista, int maximo);
	bool DrawText(CDC *pDC, CFont *fuente, CRect &rect, CUIntArray *tamanos, const CString &text,int pos=0, DWORD align= DT_LEFT);
	bool DrawText(CDC *pDC, CFont *fuente, CRect &rect, int countmax, const CString &text,int count, int pos=0, int align= DT_LEFT);
};
