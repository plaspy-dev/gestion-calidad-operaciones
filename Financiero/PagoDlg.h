#pragma once
#include "afxdtctl.h"
#include "afxwin.h"


// CPagoDlg dialog

class CPagoDlg : public CDialog
{
	DECLARE_DYNAMIC(CPagoDlg)

	CConector	*m_pConector;
public:
	CPagoDlg(CConector *conector, CWnd* pParent = NULL);   // standard constructor
	virtual ~CPagoDlg();
	CString			m_szConsecutivo;
	CString			m_szCheque;
	CMyTime			m_dtFecha;
	double			m_dValor;
	DWORD_PTR		m_dwCuenta;
	CString			m_szCuenta;
	CHtmlPrint		m_pHtmlPrint;
	CString			m_szBeneficiario;
	CString			m_szCurrentID;
	CString			m_szConcepto;
	CString			m_szCodigoPUC;
	CString			m_szConsorcio;
	double			m_dAmortizacion;
	bool			m_bCobrar;
	CUsuario3		*m_pUsuario3;

	// solo para calcular el iva,etc
	CString			m_szValorTotal;
	CString			m_szIVATotal;
	CString			m_szRetencionTotal;
	CString			m_szReteICATotal;
	CString			m_szReteIVATotal;
	
	// para imprimir valores 
	DWORD_PTR		m_dwContrato;
	CString			m_szContrato;

// Dialog Data
	enum { IDD = IDD_PAGODLG };
	enum {
		query_numero=1,
		query_cuentas,
	};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CDateTimeCtrl	m_DTFecha;
	CComboBoxXP		m_CBCuenta;
	CEditXP			m_ECheque;
	CEditFloat		m_EValor;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBimprimir();
	CButtonXP m_BImprimir;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	void OnPrepareToPrint();
	CEditXP m_EConsecutivo;
	afx_msg void OnDtnDatetimechangeDfecha(NMHDR *pNMHDR, LRESULT *pResult);
	CEditXP m_ECodigoPUC;
};
