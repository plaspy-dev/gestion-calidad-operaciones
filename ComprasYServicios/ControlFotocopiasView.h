#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
# include "../comun/comun.h"


// CControlFotocopiasView form view

class CControlFotocopiasView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CControlFotocopiasView)

protected:
	CControlFotocopiasView();           // protected constructor used by dynamic creation
	virtual ~CControlFotocopiasView();
	DWORD_PTR	m_dwCurrentID;

public:
	enum {
		query_fotocopias=1, 
		query_nueva,
		query_contratos,
		query_solicitante,
	};
	enum { IDD = IDD_CONTROLFOTOCOPIASVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CDateTimeCtrl m_DTFecha;
	CComboBoxXP m_CBContrato;
	CEditXP m_EPorDocumento;
	CEditXP m_ETotal;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CListCtrlXP m_LCFotocopiar;
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnNMDblclkLfotocopias(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLfotocopias(NMHDR *pNMHDR, LRESULT *pResult);
	void OnEliminar();
	void OnEditar();
	CComboBoxXP m_CBSolicitante;
	afx_msg void OnCbnSelchangeCsolicitante();
	afx_msg void OnLvnKeydownLfotocopias(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
};


