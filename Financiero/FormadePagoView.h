#pragma once
#include "afxwin.h"
#include "afxcmn.h"

# include "../comun/comun.h"

// Vista de formulario de CFormadePagoView

class CFormadePagoView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CFormadePagoView)
	CCalidadPrint	*m_pFormViewPrint;
	CMiscelaneosEx	m_pContratos;
	CMiscelaneosEx	m_pFacturas;
	CMiscelaneosEx *m_pCurrentContrato;
protected:
	CFormadePagoView();
	virtual ~CFormadePagoView();
	DWORD_PTR	m_dwCurrentID;
	DWORD_PTR	m_dwOldID;
public:
	enum { IDD = IDD_FORMADEPAGOVIEW };
	enum {
		query_contratos=1,
		query_forma_de_pago,
		query_pagos,
		query_facturas,
	};
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	CComboBoxXP m_CBContrato;
	CListCtrlSize m_LCPagos;
	CEditXP m_EObservaciones;
	CEditFloat m_ETotalContrato;
	CEditFloat m_ETotalPagado;
	CEditFloat m_ETotalSinIVA;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	afx_msg void OnCbnKillfocusCcontrato();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	void Clean();
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLvnEndlabeleditLpagos(NMHDR *pNMHDR, LRESULT *pResult);
	CButton m_BAgregar;
	CButton m_BEliminar;
	afx_msg void OnNMRClickLpagos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLpagos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	void OnEditar();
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
};


