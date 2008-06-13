#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"



// CNoConformidadesView form view

class CNoConformidadesView : public CConectorFormView
{
	DECLARE_DYNCREATE(CNoConformidadesView)

protected:
	CNoConformidadesView();           // protected constructor used by dynamic creation
	virtual ~CNoConformidadesView();
	CString	m_szCurrentID;
	CString	m_szOldNumero;

public:
	enum { IDD = IDD_NOCONFORMIDADESVIEW };
	enum {
		query_fuente=1,
		query_estado,
		query_numero,
		query_noconformidades,
		query_noconformidad,
		query_insertar,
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
	CEditXP m_ENumero;
	CComboBoxXP m_CBFuente;
	CDateTimeCtrl m_DTCumplimiento;
	CDateTimeCtrl m_DTEjecucion;
	CComboBoxXP m_CBEstado;
	CEditXP m_EResponsable;
	CEditXP m_EObservaciones;
	CEditXP m_ESeguimiento;
	CDateTimeCtrl m_DTFecha;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CListCtrlXP m_LCListado;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMDblclkListado(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickListado(NMHDR *pNMHDR, LRESULT *pResult);
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnDestroy();
	void OnEditar();
	void OnEliminar();
};


