#pragma once
#include "afxwin.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// CCuentaDeCobroView form view

class CCuentaDeCobroView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CCuentaDeCobroView)

protected:
	CCuentaDeCobroView();           // protected constructor used by dynamic creation
	virtual ~CCuentaDeCobroView();
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CString		m_szOldTipo;
	CHtmlPrint		m_pHtmlPrint;
	CString		m_szNIT;
	CString		m_szNombreCliente;
	DWORD		m_dwOldContrato;

	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
public:
	enum { IDD = IDD_CUENTADECOBROVIEW };
	enum {
		query_numero=1,
		query_cuenta,
		query_conceptos,
		query_contratos,
		query_cliente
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
	CDateTimeCtrl m_DTFecha;
	CMultilineList m_LCConcepto;
	CEditXP m_EObservaciones;
	CEditFloat m_ESubtotal;
	CEditFloat m_ETotal;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CButtonXP m_BMenos;
	CButtonXP m_BMas;
	CEditXP m_ETipo;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLconcepto(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	void OnEditar();
	void OnEliminar();
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedBfiltro();
	CComboBoxXP m_CBContrato;
	afx_msg void OnLvnKeydownLconcepto(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnFilePrintPreview();
	void OnPrepareToPrint();
	afx_msg void OnLvnEndEditLabelLConcepto(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbnKillfocusCcontrato();
	afx_msg void OnEnKillfocusEtipo();
	CButton m_BIr;
};


