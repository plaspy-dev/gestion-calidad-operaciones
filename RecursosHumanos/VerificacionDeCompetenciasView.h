#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include "afxdtctl.h"
# include "../comun/comun.h"


// CVerificacionDeCompetenciasView form view

class CVerificacionDeCompetenciasView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CVerificacionDeCompetenciasView)

	CString m_szCurrentID;
	CString m_szOldNumero;
	CCalidadPrint	*m_pFormViewPrint;
protected:
	CVerificacionDeCompetenciasView();           // protected constructor used by dynamic creation
	virtual ~CVerificacionDeCompetenciasView();

public:
	enum { IDD = IDD_VERIFICACIONDECOMPETENCIASVIEW };
	enum {
		query_verficacion=1,
		query_numero,
		query_requisitos,
		query_contratos,
		query_documentacion,
		query_archivo,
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
	CEditXP m_ENumero;
	CEditXP m_ENombre;
	CEditXP m_ECargo;
	CEditXP m_EActividades;
	CListCtrlSize m_LCRequisitos;
	CEditXP m_EObservaciones;
	CEditXP m_EAutorizacion;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	CDateTimeCtrl m_DTFecha;
	CComboBoxXP m_CBContrato;
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedBfiltro();
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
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


