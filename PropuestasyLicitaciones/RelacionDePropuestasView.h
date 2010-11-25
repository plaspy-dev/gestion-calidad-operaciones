#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// CRelacionDePropuestasView form view

class CRelacionDePropuestasView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CRelacionDePropuestasView)

protected:
	CRelacionDePropuestasView();           // protected constructor used by dynamic creation
	virtual ~CRelacionDePropuestasView();
	CString		m_szCurrentNumero;
	DWORD		m_dwCurrentID;

public:
	enum { IDD = IDD_RELACIONDEPROPUESTASVIEW };
	enum {
		query_propuestas=1,
		query_tipo,
		query_UG,
		query_producto,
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
	CDateTimeCtrl m_DTFecha;
	CDateTimeCtrl m_DTPublicacion;
	CEditXP m_ELugar;
	CComboBoxXP m_CBTipo;
	CComboBoxXP m_CBUG;
	CEditXP m_ECodigo;
	CComboBoxXP m_CBProducto;
	CEditXP m_ECiudad;
	CEditXP m_EEntidad;
	CEditXP m_EProceso;
	CEditXP m_EObjeto;
	CEditFloat m_EValorPliego;
	CEditFloat m_EValorAproximado;
	CEditFloat m_EEjecucion;
	CEditXP m_ELugarCierre;
	CDateTimeCtrl m_DTFechaCierre;
	CDateTimeCtrl m_DTAperturaReal;
	CDateTimeCtrl m_DTCierreReal;
	CEditXP m_EObservaciones;
	CButtonXP m_BAgregar;
	CButtonXP m_BCancelar;
	CListCtrlSize m_LCPropuestas;
	afx_msg void OnNMKillfocusDfecha(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBagregar();
	afx_msg void OnBnClickedBcancelar();
	afx_msg void OnNMRClickLpropuestas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLpropuestas(NMHDR *pNMHDR, LRESULT *pResult);
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void OnEliminar();
	CDateTimeCtrl m_DTExpresionInteres;
	CDateTimeCtrl m_DTListaCorta;
	afx_msg void OnLvnKeydownLpropuestas(NMHDR *pNMHDR, LRESULT *pResult);
};


