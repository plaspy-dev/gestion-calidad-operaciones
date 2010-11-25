#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// CProgramaDeAuditoriaView form view

class CProgramaDeAuditoriaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CProgramaDeAuditoriaView)
	CCalidadPrint	*m_pFormViewPrint;
protected:
	CProgramaDeAuditoriaView();           // protected constructor used by dynamic creation
	virtual ~CProgramaDeAuditoriaView();
	CString	m_szOldNumero;
	CString	m_szCurrentID;

public:
	enum { IDD = IDD_PROGRAMADEAUDITORIAVIEW };
	enum {
		query_programa=1,
		query_numero,
		query_programas,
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
	CMultilineList m_LCProgramas;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnDestroy();
	virtual void OnInitialUpdate();
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMDblclkLprogramas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLprogramas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBadd();
	afx_msg void OnBnClickedBdel();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	afx_msg void OnLvnKeydownLprogramas(NMHDR *pNMHDR, LRESULT *pResult);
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
	CEditXP m_EObjetivo;
	CEditXP m_EAlcance;
};


