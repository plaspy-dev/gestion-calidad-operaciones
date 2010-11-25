#pragma once
# include "../comun/comun.h"

// CCuentasPorView form view

class CCuentasPorView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CCuentasPorView)
	DWORD_PTR m_dwSelectedItem;
protected:
	CCuentasPorView();           // protected constructor used by dynamic creation
	virtual ~CCuentasPorView();
	enum {
		query_cuentas=1,
		query_contratos,
	};

	CMFCRibbonEdit			*m_EBuscar;
	CMFCRibbonButton		*m_BVer;
	CMFCRibbonButton		*m_BNuevo;
	CMFCRibbonComboBox		*m_CBContratos;

public:
	enum { IDD = IDD_CUENTASPORVIEW };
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
	CTreeListCtrl	m_TLResultados;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnDbClickedArbol( NMHDR* pNMHDR, LRESULT* pResult);
	void OnRClickArbol( NMHDR* pNMHDR, LRESULT* pResult);
	void OnExpand( NMHDR* pNMHDR, LRESULT* pResult);
	void OnColumnClick( NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnFileNew();
	void OnCuentasPorPagar();
	void OnCuentasPorCobrar();
	void OnEnChangeBuscar();
	afx_msg void OnCancelar();
	afx_msg void OnUpdateCancelar(CCmdUI *pCmdUI);
	void OnVerMenu();
	void OnVerChange(UINT id);
	HTREELISTITEM GetGrupo(const CMyTime &tiempo);
	HTREELISTITEM GetGrupo(const CString &texto);
	void OnEliminar();
	void OnVer();
	void OnUpdateVer(CCmdUI *pCmdUI);
	afx_msg void OnSize(UINT nType, int cx, int cy);
protected:
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	LRESULT OnChangeFacturas(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbContratosKillFocus();
};


