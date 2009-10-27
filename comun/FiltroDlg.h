#pragma once
#include "afxcmn.h"
#include "afxwin.h"


// CFiltroDlg dialog

class __declspec(dllexport) CFiltroDlg : public CResizableDialog
{
	DECLARE_DYNAMIC(CFiltroDlg)
	CConector	*m_pConector;
	CString		m_szQuery;
	CString		m_szTitulo;
	CStringArray m_saResultados;

public:
	CFiltroDlg(CConector *conector, const CString &query, const CString &titulo, CWnd* pParent = NULL);   // standard constructor
	virtual ~CFiltroDlg();

// Dialog Data
	enum { IDD = IDD_DLISTADO };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnDestroy();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	CListCtrlXP m_LCListado;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CString GetSeleccion(int columna=0) const;
	afx_msg void OnNMDblclkLlistado(NMHDR *pNMHDR, LRESULT *pResult);
};
