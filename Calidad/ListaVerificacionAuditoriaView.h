#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// CListaVerificacionAuditoriaView form view

class CListaVerificacionAuditoriaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CListaVerificacionAuditoriaView)

protected:
	CListaVerificacionAuditoriaView();           // protected constructor used by dynamic creation
	virtual ~CListaVerificacionAuditoriaView();
	CString m_szOldNumero;
	CString m_szCurrentID;
	CCalidadPrint	*m_pFormViewPrint;

public:
	enum { IDD = IDD_LISTAVERIFICACIONAUDITORIAVIEW };
	enum {
		query_listaverificacion=1,
		query_numero,
		query_items,
		query_contratos,
	};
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
	CEditXP m_ENumero;
	CComboBoxXP m_CBContrato;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EProceso;
	CEditXP m_EAuditor;
	CEditXP m_EAuditado;
	CMultilineList m_LCLista;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLlista(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnDestroy();
	virtual void OnInitialUpdate();
	void Clean();
	void OnEditar();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedBfiltro();
	afx_msg void OnLvnKeydownLlista(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CButton m_BIr;
	CEditXP m_EObjetivo;
	CEditXP m_EAlcance;
	CEditXP m_ECriterios;
};


