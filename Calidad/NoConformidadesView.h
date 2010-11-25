#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"
// CNoConformidadesView form view

class CNoConformidadesView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CNoConformidadesView)
	CTreeListCtrl	m_TLResultados;
protected:
	CNoConformidadesView();           // protected constructor used by dynamic creation
	virtual ~CNoConformidadesView();
	CString	m_szCurrentID;
	CString	m_szOldNumero;

public:
	enum { IDD = IDD_NOCONFORMIDADESVIEW };
	enum {
		query_noconformidades,
		query_noconformidad,
		query_insertar,
		query_acciones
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
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	void OnRClickArbol( NMHDR* pNMHDR, LRESULT* pResult);
	void OnAbrir();
};


