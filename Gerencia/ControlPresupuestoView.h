#pragma once
#include "afxwin.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// Vista de formulario de CControlPresupuestoView

class CControlPresupuestoView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CControlPresupuestoView)
	HTREELISTITEM m_hIngresoRow;
	HTREELISTITEM m_hEgresosRow;
	int m_nTotalContratos;
	HTREELISTITEM m_hPrestacionDeServicios;
	HTREELISTITEM m_hEgresosRowOficinaCentral;
	HTREELISTITEM m_hEgresosRowOficinaCentralContrato;
	HTREELISTITEM m_hDesviacion;
	int m_nFaltantes;
	int m_nCurrentCol;
	double m_dTotalPrestadores;
	double m_dTotalContratoPrestadores;
protected:
	CControlPresupuestoView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CControlPresupuestoView();

public:
	enum { IDD = IDD_CONTROLPRESUPUESTOVIEW };
	enum {
		query_contratos=1,
		query_movimientos,
		query_contratoscount,
		query_oficinacentral,
		query_prestadores,
		query_ingresos,
		query_factibilidad,
		query_recursoshumanos,
		query_costosvarios,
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
	CComboBoxXP m_CBContrato;
	CButtonXP m_BRealizar;
	virtual void OnInitialUpdate();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBrealizar();
	int AddFecha(const CString &fecha);
	void Resumen();
	CTreeListCtrl	m_TLResultados;
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


