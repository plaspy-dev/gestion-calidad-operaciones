#pragma once
#include "afxwin.h"
#include "afxdtctl.h"


// CCuentaPorDlg dialog

class CCuentaPorDlg : public CDialog
{
	DECLARE_DYNAMIC(CCuentaPorDlg)
	CString m_szID;
	bool	m_bCobrar;

	enum {
		query_cuenta=1,
		query_contratos,
	};
public:
	CConector *m_pConector;
	CCuentaPorDlg(CConector *conector, bool cobrar=true,const CString &id="", CWnd* pParent = NULL);   // standard constructor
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
};
