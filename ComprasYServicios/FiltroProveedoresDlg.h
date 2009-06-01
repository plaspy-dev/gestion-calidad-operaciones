#pragma once
#include "afxcmn.h"
#include "afxwin.h"


// CFiltroProveedoresDlg dialog

class CFiltroProveedoresDlg : public CResizableDialog
{
	DECLARE_DYNAMIC(CFiltroProveedoresDlg)
	CConector *m_pConector;
public:
	CFiltroProveedoresDlg(CConector *conector, DWORD_PTR proveedor, CWnd* pParent = NULL);   // standard constructor
	virtual ~CFiltroProveedoresDlg();
	CString	m_szSeleccion;
	DWORD_PTR m_dwProveedor;

// Dialog Data
	enum { IDD = IDD_FILTROPROVEEDORESDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CListCtrlXP m_LCProveedores;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnNMDblclkLcontrato(NMHDR *pNMHDR, LRESULT *pResult);
};
