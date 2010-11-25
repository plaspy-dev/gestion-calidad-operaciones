#pragma once
#include "afxcmn.h"
#include "afxwin.h"
# include "../comun/comun.h"


// CEntidadesView form view

class CEntidadesView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CEntidadesView)
	DWORD m_dwCurrentID;

protected:
	CEntidadesView();           // protected constructor used by dynamic creation
	virtual ~CEntidadesView();
	enum {
		query_entidades=1,
		query_insertar
	};

public:
	enum { IDD = IDD_ENTIDADESVIEW };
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
	CMyListCtrl m_LCEntidades;
	CEditXP m_ENombre;
	CEditXP m_EDireccion;
	CEditXP m_ETelefono;
	CEditXP m_EFax;
	CEditXP m_ENit;
	CEditXP m_EContacto;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnNMDblclkLentidades(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLentidades(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void OnEliminar();
};


