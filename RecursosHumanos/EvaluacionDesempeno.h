#pragma once
#include "afxwin.h"
#include "afxcmn.h"
# include "../comun/comun.h"

// CEvaluacionDesempeno form view

class CEvaluacionDesempeno : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CEvaluacionDesempeno)

protected:
	CCalidadPrint	*m_pFormViewPrint;
	CEvaluacionDesempeno();           // protected constructor used by dynamic creation
	virtual ~CEvaluacionDesempeno();
	CString		m_szCurrentID;
	CString		m_szOldNumero;
	CStringArray	m_saAspectos;
	CStringArray	m_saPesos;

public:
	enum { IDD = IDD_EVALUACIONDESEMPENO };
	enum {
		query_numero=1,
		query_evaluacion,
		query_aspectos,
		query_aspectosevaluacion,
		query_nombres,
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
	CEditXP m_ECargo;
	CEditXP m_EArea;
	CEditXP m_EEvaluador;
	CEditXP m_EPeriodo;
	CButton m_CPrueba;
	CEditXP m_EProyecto;
	CListCtrlSize m_LCEvaluacion;
	CEditXP m_EFortalezas;
	CEditXP m_EOportunidades;
	CEditXP m_ECapacitacion;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	CComboBoxXP m_CBNombre;
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedButton1();
	CButton m_CAprobado;
	afx_msg void OnLvnEndEditLabelLEvaluacion(NMHDR *pNMHDR, LRESULT *pResult);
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


