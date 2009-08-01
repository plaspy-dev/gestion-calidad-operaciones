#pragma once
#include "afxwin.h"
#include "afxdtctl.h"


// CEditarAgendaDlg dialog

class CEditarAgendaDlg : public CDialog
{
	DECLARE_DYNAMIC(CEditarAgendaDlg)

public:
	CEditarAgendaDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEditarAgendaDlg();
	CString		m_szActividades;
	CMyTime		m_dtInicio;
	CMyTime		m_dtTerminacion;

// Dialog Data
	enum { IDD = IDD_EDITARAGENDADLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_EActividades;
	CDateTimeCtrl m_DTInicio;
	CDateTimeCtrl m_DTTerminacion;
	CButton m_BAceptar;
	CButton m_BCancelar;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnDtnDatetimechangeDinicion(NMHDR *pNMHDR, LRESULT *pResult);
};
