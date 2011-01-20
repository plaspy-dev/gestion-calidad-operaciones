#pragma once
# include "../comun/comun.h"
#include "afxwin.h"
#include "afxcmn.h"
# include "../comun/ColorListCtrl.h"
# include "../comun/Formulacion.h"

// Vista de formulario de CControlCostosView

class CControlCostosView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CControlCostosView)

protected:
	CControlCostosView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CControlCostosView();
	int m_nVarios;
public:
	enum { IDD = IDD_CONTROLCOSTOSVIEW };
	enum {
		query_contratos=1,
		query_costosprevios,
		query_recursoshumanos,
		query_varios,
		query_cuentas,
		query_actual,
		query_anterior,
		query_duracion,
		query_empleados,
		query_empleadosanterior,
		query_mes,
		query_empleadosmes,
	};
	CFormulacion *m_pFormulacion;
	CSplitterControl m_SCVertical;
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
	virtual void OnInitialUpdate();
	CComboBoxXP m_CBContrato;
	CButtonXP m_BRealizar;
	CColorListCtrl m_LCFactibilidad;
	CColorListCtrl m_LCCostos;
	afx_msg void OnBnClickedBrealizar();
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	int AddFila(const CString &texto, bool color=true);
	void AddAnterior(const CString &afectacion, const CString &valor);
	void AddActual(const CString &afectacion, const CString &valor);
	void AddMes(const CString &afectacion, const CString &valor);
	int FindAfectacion(const CString &afectacion);
	void AddTotal();
	afx_msg void OnLvnEndlabeleditLcostos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);
protected:
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
public:
	afx_msg void OnLvnEndScrollLcostos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndScrollLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnItemchangedLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnItemchangedLcostos(NMHDR *pNMHDR, LRESULT *pResult);
	void UpdateScrollLCostos();
	void UpdateScrollLFactibilidad();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


