#pragma once
# include "edittoolbar.h"
# include "StaticToolBar.h"
# include "ProgressComboBox.h"
// CCorrespondenciaRecibidaView form view

class CCorrespondenciaRecibidaView : public CConectorFormView
{
	DECLARE_DYNCREATE(CCorrespondenciaRecibidaView)

protected:
	CCorrespondenciaRecibidaView();           // protected constructor used by dynamic creation
	virtual ~CCorrespondenciaRecibidaView();
	enum {
		query_correspondencia=1,
		query_usuarios,
	};
	CToolBarXP	m_wndToolBar;
	CToolBarXP	*m_wndPrincipal;
	DWORD		m_dwSelectedItem;
	CEditToolBar m_EBuscar;
	CStaticToolBar	m_SUsuario;
	CProgressComboBox	m_CBUsuarios;

public:
	enum { IDD = IDD_CORRESPONDENCIARECIBIDAVIEW };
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
	CTreeListCtrl	m_TLResultados;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	HTREELISTITEM GetGrupo(const CMyTime &tiempo);
	HTREELISTITEM GetGrupo(const CString &texto);
	void OnDbClickedArbol( NMHDR* pNMHDR, LRESULT* pResult);
	void OnRClickArbol( NMHDR* pNMHDR, LRESULT* pResult);
	void OnExpand( NMHDR* pNMHDR, LRESULT* pResult);
	void OnColumnClick( NMHDR* pNMHDR, LRESULT* pResult);
	void OnVer();
	void OnEliminar();
	afx_msg void OnFileNew();
	void OnVerMenu();
	void OnVerChange(UINT id);
	void OnEnChangeBuscar();
	afx_msg void OnUpdateCancelar(CCmdUI *pCmdUI);
	afx_msg void OnCancelar();
	void OnNuevaCorrespondencia(UINT id);
	void OnResponder();
	afx_msg void OnSize(UINT nType, int cx, int cy);
protected:
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
public:
	afx_msg void OnDestroy();
	afx_msg void OnCbUsuarioKillFocus();
	afx_msg void OnUpdateSeleccionar(CCmdUI *pCmdUI);
};
