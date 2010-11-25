#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
# include "../comun/comun.h"


// CCajaMenorView form view

class CCajaMenorView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CCajaMenorView)

protected:
	CCajaMenorView();           // protected constructor used by dynamic creation
	virtual ~CCajaMenorView();
	DWORD_PTR	m_dwCurrentCaja;
	CMiscelaneosEx	m_pIDS;
	CHtmlPrint		m_pHtmlPrint;
	enum {
		query_cajamenor=1,
		query_insertar,
	};

public:
	enum { IDD = IDD_CAJAMENORVIEW };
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
	CEditXP m_ECodigo;
	CEditFloat m_EValor;
	CEditXP m_EConcepto;
	CDateTimeCtrl m_DTFecha;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CListCtrlXP m_LCCaja;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual void OnInitialUpdate();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnNMDblclkLcajamenor(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLcajamenor(NMHDR *pNMHDR, LRESULT *pResult);
	void OnEditar();
	void OnEliminar();
	CComboBoxXP m_CBTipo;
	CButton m_CAprobado;
	afx_msg void OnNMClickLcajamenor(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLcajamenor(NMHDR *pNMHDR, LRESULT *pResult);
	void UpdateAutorizacion(int index);
	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnFilePrintPreview();
	void OnPrepareToPrint();
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	CEditXP m_EBeneficiario;
	void FillLista();
};


