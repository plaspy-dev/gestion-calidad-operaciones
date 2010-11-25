#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// CMovimientoBancos form view

class CMovimientoBancos : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CMovimientoBancos)
	CListDemoViewPrint	*m_pListViewPrint;
	CHtmlPrint	m_pHtmlPrint;
	DWORD_PTR	m_dwCurrentID;
	bool		m_bChange;
	int			m_nOldSeleccion;
protected:
	CMovimientoBancos();           // protected constructor used by dynamic creation
	virtual ~CMovimientoBancos();

	enum {
		query_cuentas=1,
		query_cheques,
		query_nuevo,
		query_contratos,
	};
public:
	enum { IDD = IDD_MOVIMIENTOBANCOS };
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
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	CDateTimeCtrl m_DTFecha;
	CComboBoxXP m_CBCuenta;
	CEditXP m_ECheque;
	CEditXP m_EConcepto;
	CEditXP m_EBeneficiario;
	CEditFloat m_EValor;
	CComboBoxXP m_CBTipo;
	CListCtrlXP m_LCCheques;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMDblclkLcheques(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLcheques(NMHDR *pNMHDR, LRESULT *pResult);
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void OnEliminar();
	CComboBoxXP m_CBContrato;
	afx_msg void OnLvnKeydownLcheques(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	LRESULT OnChangeFacturas(WPARAM wParam, LPARAM lParam);
	void OnCbnSelChangeCuentas();
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CButtonXP m_BImprimir;
	afx_msg void OnBnClickedBimpresion();
	void OnPrepareToPrint();
};
