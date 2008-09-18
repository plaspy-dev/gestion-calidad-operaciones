#pragma once
#include "afxwin.h"
#include "afxcmn.h"



// CFactibilidadYRevisionView form view

class CFactibilidadYRevisionView : public CConectorFormView
{
	DECLARE_DYNCREATE(CFactibilidadYRevisionView)

protected:
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CFactibilidadYRevisionView();           // protected constructor used by dynamic creation
	virtual ~CFactibilidadYRevisionView();

public:
	enum { IDD = IDD_FACTIBILIDADYREVISIONVIEW };
	enum {
		query_numero=1,
		query_factibilidad,
		query_presupuesto,
		query_costosprevios,
		query_recursoshumanos,
		query_varios,
	};
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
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
	CEditXP m_EMeses;
	CEditXP m_EObjeto;
	CEditXP m_EConsorciados;
	CEditXP m_EDatosConsorciados;
	CEditXP m_ENotasConsorcio;
	CEditXP m_ENotasAdicion;
	CEditXP m_ENotasValorARecibir;
	CListCtrlXP m_LCPresupuesto;
	CListCtrlXP m_LCCostosPrevios;
	CListCtrlXP m_LCRecursosHumanos;
	CListCtrlXP m_LCVarios;
	CCheckBoxSeparator m_CUnionTemporal;
	CButtonXP m_BMasPresupuesto;
	CButtonXP m_BMasCostosPrevios;
	CButtonXP m_BMasRecursosHumanos;
	CButtonXP m_BMasVarios;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	CButtonXP m_BMenosVarios;
	CButtonXP m_BMenosRecursosHumanos;
	CButtonXP m_BMenosCostosPrevios;
	CButtonXP m_BMenosPresupuesto;
	CStaticSeparator m_SPresupuesto;
	CStaticSeparator m_SCostosPrevios;
	CStaticSeparator m_SRecursosHumanos;
	CStaticSeparator m_SCostosVarios;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBaddpresupuesto();
	afx_msg void OnBnClickedBmenospresupuesto();
	afx_msg void OnBnClickedBmenoscostosprevios();
	afx_msg void OnBnClickedBmascostosprevios();
	afx_msg void OnBnClickedBmenospersonal();
	afx_msg void OnBnClickedBaddpersonal();
	afx_msg void OnBnClickedBmenosvarios();
	afx_msg void OnBnClickedBmasvarios();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMRClickLpresupuestooficial(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLcostosprevios(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLpersonal(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLvarios(NMHDR *pNMHDR, LRESULT *pResult);

	afx_msg void OnEditarPresupuesto();
	afx_msg void OnEditarCostosPrevios();
	afx_msg void OnEditarPersonal();
	afx_msg void OnEditarVarios();
};


