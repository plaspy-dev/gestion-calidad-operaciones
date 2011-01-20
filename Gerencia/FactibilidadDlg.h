#pragma once
#include "afxcmn.h"
#include "afxwin.h"


// Cuadro de diálogo de CFactibilidadDlg

class CFactibilidadDlg : public CDialog
{
	CConector *m_pConector;
	DECLARE_DYNAMIC(CFactibilidadDlg)

	bool		m_bGuardar;
	CString		m_szNombre;
	CString		m_szID;
	CUsuario3	*m_pUsuario;	
public:
	CFactibilidadDlg(bool guardar, CWnd* pParent = NULL);   // Constructor estándar
	virtual ~CFactibilidadDlg();

// Datos del cuadro de diálogo
	enum { IDD = IDD_FACTIBILIDADDLG };
	enum {
		query_flujos=1,
	};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CListCtrlXP m_LCFactiblidad;
	CEditXP m_ENombre;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnNMDblclkLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEliminar();
};
