#pragma once
#include "afxwin.h"
#include "afxcmn.h"



// CIndicadoresDeGestionView form view

class CIndicadoresDeGestionView : public CConectorFormView
{
	DECLARE_DYNCREATE(CIndicadoresDeGestionView)

protected:
	CIndicadoresDeGestionView();           // protected constructor used by dynamic creation
	virtual ~CIndicadoresDeGestionView();
	CString		m_szCurrentID;
	CString		m_szOldNumero;
	DWORD_PTR	m_dwCurrentID;

public:
	enum { IDD = IDD_INDICADORESDEGESTIONVIEW };
	enum {
		query_numero=1,
		query_contratos,
		query_indicadores,
		query_objetivos,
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
	CComboBoxXP m_CBContrato;
	CEditXP m_EResponsable;
	CEditXP m_ECodigo;
	CEditXP m_ETR;
	CEditXP m_EObjetivo;
	CEditXP m_EMeta;
	CEditXP m_EIndicador;
	CEditXP m_ENombre;
	CEditXP m_EFormula;
	CEditXP m_EUnidad;
	CEditXP m_EFrecuencia;
	CEditXP m_EProducto;
	CEditXP m_EEstrategia;
	CEditXP m_EResponsableEjecucion;
	CEditXP m_EResponsableSupervision;
	CButtonXP m_BAgregar;
	CListCtrlXP m_LCDefiniciones;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBagregar();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMDblclkLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult);
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void OnEliminar();
	void Clean();
	afx_msg void OnDestroy();
	CButtonXP m_BCancelarObjetivo;
	afx_msg void OnBnClickedBcancelar();
};


