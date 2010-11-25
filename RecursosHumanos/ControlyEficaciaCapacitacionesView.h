#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"

// CControlyEficaciaCapacitacionesView form view

class CControlyEficaciaCapacitacionesView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CControlyEficaciaCapacitacionesView)

protected:
	CCalidadPrint	*m_pFormViewPrint;
	CControlyEficaciaCapacitacionesView();           // protected constructor used by dynamic creation
	virtual ~CControlyEficaciaCapacitacionesView();
	CString m_szCurrentID;
	CString m_szOldNumero;
public:
	enum { IDD = IDD_CONTROLYEFICACIACAPACITACIONESVIEW };
	enum {
		query_capacitacion=1,
		query_numero,
		query_asistentes,
		query_archivo,
		query_documentacion,
	};
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EObjetivo;
	CEditXP m_EPersonal;
	CEditXP m_EEficacia;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedAceptar();
	afx_msg void OnBnClickedCancelar();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	CListCtrlSize m_LCAsistentes;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnEditar();
	afx_msg void OnNMRClickLasistentes(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLasistentes(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CButton m_BIr;

	CListCtrlXP m_LCDocumentos;
	CButtonXP m_BMasDocumentos;
	CButtonXP m_BMenosDocumentos;
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmasdocumentos();
	afx_msg void OnBnClickedBmenosdocumentos();
	void OnVerDocumento();
	void OnEditarDocumento();
};


