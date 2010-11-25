#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
# include "../comun/comun.h"


// CNominaView form view

class CNominaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CNominaView)

protected:
	CNominaView();           // protected constructor used by dynamic creation
	virtual ~CNominaView();
	CString		m_szOldTime;
	CString		m_szCurrentID;
	CHtmlPrint		m_pHtmlPrint;
	enum {
		query_nomina=1,
		query_empleados,
		query_antigua,
	};

public:
	enum { IDD = IDD_NOMINAVIEW };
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
	CDateTimeCtrl m_DTDesde;
	CDateTimeCtrl m_DTHasta;
	CListCtrlSize m_LCNomina;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	afx_msg void OnNMKillfocusDdesde(NMHDR *pNMHDR, LRESULT *pResult);
	CEditXP m_EObservaciones;
	CButtonXP m_BMenos;
	CButtonXP m_BMas;
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedBmas();
	CButtonXP m_BVerTodas;
	afx_msg void OnBnClickedBver();
	afx_msg void OnDestroy();
	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnFilePrintPreview();
	void OnPrepareToPrint();
	afx_msg void OnLvnKeydownLnomina(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLNomina(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
};
