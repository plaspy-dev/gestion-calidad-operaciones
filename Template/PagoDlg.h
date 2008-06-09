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
	CString			m_szCheque;
	COleDateTime	m_dtFecha;


// Dialog Data
	enum { IDD = IDD_PAGODLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CDateTimeCtrl	m_DTFecha;
	CComboBoxXP		m_ECuenta;
	CEditXP			m_ECheque;
	CEditFloat		m_EValor;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
