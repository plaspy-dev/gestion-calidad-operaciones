#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// CInformeAuditoriaCalidad form view

class CInformeAuditoriaCalidad : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CInformeAuditoriaCalidad)
	CCalidadPrint	*m_pFormViewPrint;
protected:
	CInformeAuditoriaCalidad();           // protected constructor used by dynamic creation
	virtual ~CInformeAuditoriaCalidad();
	CString m_szOldNumero;
	CString	m_szCurrentID;

public:
	enum { IDD = IDD_INFORMEAUDITORIACALIDAD };
	enum {
		query_informe=1,
		query_numero,
		query_auditores,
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
	CDateTimeCtrl m_DTFecha;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLauditores(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnDestroy();
	virtual void OnInitialUpdate();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void Clean();
	afx_msg void OnLvnKeydownLauditores(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CButton m_BIr;
	CEditXP m_EProceso;
	CEditXP m_EAuditor;
	CEditXP m_EAuditado;
	CEditXP m_EObjetivo;
	CEditXP m_ERequisitos;
	CEditXP m_EHallazgos;
	CEditXP m_ENoConformidades;
	CEditXP m_EObservaciones;
	CEditXP m_EConclusiones;
	CMultilineList m_LCNoConformidades;
};


