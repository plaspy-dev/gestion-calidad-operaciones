#pragma once
#include "afxwin.h"
#include "afxcmn.h"



// Vista de formulario de CControlPresupuestoView

class CControlPresupuestoView : public CConectorFormView
{
	DECLARE_DYNCREATE(CControlPresupuestoView)
	int m_nIngresoRow;
	int m_nEgresosRow;
	int	m_nTotalContratos;
	int m_nEgresosRowOficinaCentral;
	int m_nEgresosRowOficinaCentralContrato;
	int	m_nDesviacion;
	int m_nFaltantes;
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
	CListCtrlXP m_LCResultados;
	CButtonXP m_BRealizar;
	virtual void OnInitialUpdate();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBrealizar();
	int AddFecha(const CString &fecha);
	void Resumen();
};


