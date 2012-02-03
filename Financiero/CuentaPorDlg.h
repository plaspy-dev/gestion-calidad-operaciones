#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"

// CCuentaPorDlg dialog

class CCuentaPorDlg : public CDialog
{
	DECLARE_DYNAMIC(CCuentaPorDlg)
	CString m_szID;
	bool	m_bCobrar;
	CUsuario3 *m_pUsuario3;
	CStringArray	m_saBancos;
	CStringArray	m_saBancosID;
	CFormViewOrganizationExample17	*m_pParent;
	CHtmlPrint		m_pHtmlPrint;
	double			m_dAmortizacion;
	DWORD			m_dwContrato;
	CMiscelaneosEx	m_pContratos;

	enum {
		query_cuenta=1,
		query_contratos,
		query_bancos,
		query_cheques,
		query_factibilidad,
	};
public:
	CConector *m_pConector;
	CCuentaPorDlg(CConector *conector, CUsuario3 *usuario, CWnd* pParent, bool cobrar=true,const CString &id="");   // standard constructor
	virtual ~CCuentaPorDlg();

// Dialog Data
	enum { IDD = IDD_CUENTAPORDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CComboBoxXP m_CBContrato;
	CEditXP m_EConcepto;
	CEditXP m_EBeneficiario;
	CEditXP m_ENumero;
	CEditFloat m_ESaldo;
	CEditFloat m_EValor;
	CDateTimeCtrl m_DTFecha;
	CEditFloat m_EIVA;
	CDateTimeCtrl m_DTVencimiento;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnEnChangeEvalor();
	CEditFloat m_EReteIVA;
	CEditFloat m_EReteICA;
	CEditFloat m_ERetencion;
	afx_msg void OnEnChangeEreteiva();
	afx_msg void OnEnChangeEreteica();
	afx_msg void OnEnChangeEretencion();
	CListCtrlXP m_LCPagos;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnNMDblclkLpagos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLpagos(NMHDR *pNMHDR, LRESULT *pResult);
	void OnEditar();
	void OnImprimir();
	void UpdateImprimir(CCmdUI *pCmdUI);
	void OnPrepareToPrint(int pos);
	CComboBoxXP m_CBAfectacion;
	afx_msg void OnCbnSelchangeCafectacion();
	afx_msg void OnCbnSelchangeCcontrato();
	afx_msg void OnDestroy();
	static CString GetEgreso(int contrato);
};
