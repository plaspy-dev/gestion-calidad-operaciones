#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// CRevisionPorLaDireccionView form view

class CRevisionPorLaDireccionView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CRevisionPorLaDireccionView)

protected:
	CRevisionPorLaDireccionView();           // protected constructor used by dynamic creation
	virtual ~CRevisionPorLaDireccionView();
	CString		m_szOldNumero;
	CString		m_szCurrentID;
	CCalidadPrint	*m_pFormViewPrint;

public:
	enum { IDD = IDD_REVISIONPORLADIRECCIONVIEW };
	enum {
		query_revision=1,
		query_numero,
		query_acciones,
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
	CDateTimeCtrl m_EFecha;
	CEditXP m_EProceso;
	CEditXP m_EResponsable;
	CEditXP m_EResultados;
	CEditXP m_EDocumentos;
	CEditXP m_ENoConformidades;
	CEditXP m_ERetroalimentacion;
	CEditXP m_EIndicadores;
	CEditXP m_ECorrectivas;
	CEditXP m_EPreventivas;
	CMultilineList m_LCAcciones;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CEditXP m_EFortalezas;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLacciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBadd();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedBaceptar();
	afx_msg void OnBnClickedBcancelar();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	void OnEditar();
	afx_msg void OnLvnKeydownLacciones(NMHDR *pNMHDR, LRESULT *pResult);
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


