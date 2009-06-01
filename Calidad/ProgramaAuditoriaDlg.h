#pragma once
#include "afxwin.h"


// CProgramaAuditoriaDlg dialog

class CProgramaAuditoriaDlg : public CDialog
{
	DECLARE_DYNAMIC(CProgramaAuditoriaDlg)

public:
	CProgramaAuditoriaDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CProgramaAuditoriaDlg();

	CString m_szPrograma;
	CString m_szMacroproceso;
	CString m_szProceso;
	CString m_szNumerales;
	CString m_szAuditor;
	CString m_szAuditado;
	CString m_szProcedimiento;
// Dialog Data
	enum { IDD = IDD_PROGRAMAAUDITORIADLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_EPrograma;
	CEditXP m_EMacroproceso;
	CEditXP m_EProceso;
	CEditXP m_ENumerales;
	CEditXP m_EAuditor;
	CEditXP m_EAuditado;
	CEditXP m_EProcedimiento;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
};
