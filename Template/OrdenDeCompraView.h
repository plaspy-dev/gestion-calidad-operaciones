#pragma once
#include "afxwin.h"
#include "afxdtctl.h"



// COrdenDeCompraView form view

class COrdenDeCompraView : public CConectorFormView
{
	DECLARE_DYNCREATE(COrdenDeCompraView)

protected:
	COrdenDeCompraView();           // protected constructor used by dynamic creation
	virtual ~COrdenDeCompraView();

public:
	enum { IDD = IDD_ORDENDECOMPRAVIEW };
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
	CEdit m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CComboBox m_CBProveedor;
	CEdit m_EDireccion;
	CEdit m_ENoCotizacion;
	CListCtrl m_LCCompra;
	CEdit m_EObservaciones;
	CEdit m_ESubTotal;
	CEdit m_EDescuento;
	CEdit m_EIVA;
	CEdit m_ETotal;
	CButton m_BAceptar;
	CButton m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnCbnSelchangeCproveedor();
	afx_msg void OnEnKillfocusEdescuento();
	afx_msg void OnEnKillfocusEiva();
	afx_msg void OnEnKillfocusEtotal();
	virtual void OnInitialUpdate();
};


