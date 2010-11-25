#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"

# include "../comun/comun.h"

// CEncuentaSatisfaccionAuditadoView form view

class CEncuentaSatisfaccionAuditadoView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CEncuentaSatisfaccionAuditadoView)

	CString m_szCurrentID;
	CString m_szOldNumero;
	CStringArray m_saPreguntas;
	CCalidadPrint	*m_pFormViewPrint;
protected:
	CEncuentaSatisfaccionAuditadoView();           // protected constructor used by dynamic creation
	virtual ~CEncuentaSatisfaccionAuditadoView();

public:
	enum { IDD = IDD_ENCUENTASATISFACCIONAUDITADOVIEW };
	enum {
		query_encuesta=1,
		query_numero,
		query_preguntas,
		query_sharedpreguntas,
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
	afx_msg void OnDestroy();
	virtual void OnInitialUpdate();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EAuditado;
	CListCtrlSize m_LCPreguntas;
	CButtonXP m_BMAs;
	CButtonXP m_BMenos;
	CEditXP m_EDebilidades;
	CEditXP m_EFortalezas;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLpreguntas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void Clean();
	afx_msg void OnLvnKeydownLpreguntas(NMHDR *pNMHDR, LRESULT *pResult);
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
};


