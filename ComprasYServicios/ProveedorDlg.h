#pragma once
#include "afxwin.h"


// CProveedorDlg dialog

class CProveedorDlg : public CDialog
{
	DECLARE_DYNAMIC(CProveedorDlg)
	CString m_szNombre;
	CConector *m_pConector;
public:
	CProveedorDlg(const CString &nombre, CConector *conector,CWnd* pParent = NULL);   // standard constructor
	virtual ~CProveedorDlg();

// Dialog Data
	enum { IDD = IDD_PROVEEDORDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CEditXP m_ENombre;
	CEditXP m_ENIT;
	CEditXP m_EDireccion;
	CEditXP m_ETelefono;
	CComboBoxXP m_CBProveedor;
	CEditXP m_EServicios;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
};
