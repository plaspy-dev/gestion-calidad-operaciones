#pragma once
#include "afxcmn.h"
#include "afxwin.h"
# include <componentes/componentes.h>

// CFiltroFichaTecnicaDlg dialog

class CFiltroFichaTecnicaDlg : public CResizableDialog 
{
	DECLARE_DYNAMIC(CFiltroFichaTecnicaDlg)
	CConector *m_pConector;
	CString		m_szCondiciones;
public:
	CFiltroFichaTecnicaDlg(CConector *conector,const CString &condiciones,CWnd* pParent = NULL);   // standard constructor
	virtual ~CFiltroFichaTecnicaDlg();
	CString	m_szSeleccion;

// Dialog Data
	enum { IDD = IDD_FILTROFICHATECNICADLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	DECLARE_MESSAGE_MAP()
public:
	CMyListCtrl m_LCContratos;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnNMDblclkLcontrato(NMHDR *pNMHDR, LRESULT *pResult);
};
