#pragma once
# include <Conector/Conector.h>
// CCorrespondenciaRecibidaView form view
# define ID_CORRESPONDENCIA_TOOLBAR	501
# include "../comun/comun.h"

class CCorrespondenciaRecibidaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CCorrespondenciaRecibidaView)
	UINT		m_nToolBarID;
	CString		m_szOldQuery;
	bool		m_bLimitador;
protected:
	CCorrespondenciaRecibidaView();           // protected constructor used by dynamic creation
	virtual ~CCorrespondenciaRecibidaView();
	enum {
		query_correspondencia=1,
		query_updatecorrespondencia,
		query_usuarios,
		query_contratos,
		query_grupos,
	};
	DWORD		m_dwSelectedItem;
	CMFCRibbonEdit			*m_EBuscar;
	CMFCRibbonComboBox		*m_CBUsuarios;
	CMFCRibbonComboBox		*m_CBContratos;
	CMFCRibbonComboBox		*m_CBContratosGrupo;
	CMFCRibbonButton		*m_BVer;
	CMFCRibbonButton		*m_BNuevo;
	CMyTime					m_dtModificacion;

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
	void OnVerChange(UINT id);
	void OnEnChangeBuscar();
	afx_msg void OnUpdateCancelar(CCmdUI *pCmdUI);
	afx_msg void OnUpdateGrupo(CCmdUI *pCmdUI);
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
	afx_msg void OnUpdateVer(CCmdUI *pCmdUI);
	afx_msg void OnUpdateVerRange(CCmdUI *pCmdUI);
	void OnArchivoNuevo();
	void UpdateCorrespondencia();
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbContratosKillFocus();
	afx_msg void OnCbContratosGrupoKillFocus();
	void UpdateGrupos();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	void OnLimitador();
	afx_msg void OnUpdateLimitador(CCmdUI *pCmdUI);
};


class CCorrespondenciaRecibidaViewPYL : public CCorrespondenciaRecibidaView {
	DECLARE_DYNCREATE(CCorrespondenciaRecibidaViewPYL)
public:
	CCorrespondenciaRecibidaViewPYL(){
		m_nToolBarID= ID_CORRESPONDENCIA_TOOLBAR+1;
	}
	~CCorrespondenciaRecibidaViewPYL(){}
};

class CCorrespondenciaRecibidaViewCYS : public CCorrespondenciaRecibidaView {
	DECLARE_DYNCREATE(CCorrespondenciaRecibidaViewCYS)
public:
	CCorrespondenciaRecibidaViewCYS(){
		m_nToolBarID= ID_CORRESPONDENCIA_TOOLBAR+2;
	}
	~CCorrespondenciaRecibidaViewCYS(){}
};

class CCorrespondenciaRecibidaViewF : public CCorrespondenciaRecibidaView {
	DECLARE_DYNCREATE(CCorrespondenciaRecibidaViewF)
public:
	CCorrespondenciaRecibidaViewF(){
		m_nToolBarID= ID_CORRESPONDENCIA_TOOLBAR+3;
	}
	~CCorrespondenciaRecibidaViewF(){}
};

class CCorrespondenciaRecibidaViewGRH : public CCorrespondenciaRecibidaView {
	DECLARE_DYNCREATE(CCorrespondenciaRecibidaViewGRH)
public:
	CCorrespondenciaRecibidaViewGRH(){
		m_nToolBarID= ID_CORRESPONDENCIA_TOOLBAR+4;
	}
	~CCorrespondenciaRecibidaViewGRH(){}
};

class CCorrespondenciaRecibidaViewG : public CCorrespondenciaRecibidaView {
	DECLARE_DYNCREATE(CCorrespondenciaRecibidaViewG)
public:
	CCorrespondenciaRecibidaViewG(){
		m_nToolBarID= ID_CORRESPONDENCIA_TOOLBAR+5;
	}
	~CCorrespondenciaRecibidaViewG(){}
};