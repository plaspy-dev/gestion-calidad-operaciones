#pragma once
#include "afxcmn.h"
#include "afxwin.h"
# include "../comun/comun.h"


// Vista de formulario de CGruposCorrespondenciaView

class CGruposCorrespondenciaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CGruposCorrespondenciaView)

	CString	m_szTabla;
	CString	m_szTitulo;
	DWORD	m_dwCurrentID;
	DWORD	m_dwContrato;
protected:
	CGruposCorrespondenciaView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CGruposCorrespondenciaView();

public:
	enum { IDD = IDD_GRUPOSCORRESPONDENCIAVIEW };
	enum {
		query_elementos=1,
		query_insertar,
		query_contratos
	};
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	CListCtrlXP m_LCContrato;
	CListCtrlXP m_LCGrupos;
	CEditXP m_ENombre;
	CEditXP m_EDescripcion;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	virtual void OnInitialUpdate();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBaceptar();
	afx_msg void OnBnClickedBcancelar();
	void OnEliminar();
	void OnEditar();
	void OnClickTipo();
	afx_msg void OnNMDblclkLelementos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLelementos(NMHDR *pNMHDR, LRESULT *pResult);

	afx_msg void OnNMDblclkLcontrato(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLcontrato(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLelementos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg LPARAM OnUpdateContratos(WPARAM wParam, LPARAM lParam);
};


class CGruposActasView : public CGruposCorrespondenciaView {
	DECLARE_DYNCREATE(CGruposActasView)
public:
	CGruposActasView(){
		m_szTabla= "grupo_actas";
		m_szTitulo="Grupos Actas";
	}
	~CGruposActasView(){}
};