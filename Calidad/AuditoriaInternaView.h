#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// CAuditoriaInternaView form view

class CAuditoriaInternaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CAuditoriaInternaView)
	CCalidadPrint	*m_pFormViewPrint;
protected:
	CAuditoriaInternaView();           // protected constructor used by dynamic creation
	virtual ~CAuditoriaInternaView();
	CString m_szOldNumero;
	CString m_szCurrentID;

public:
	enum { IDD = IDD_AUDITORIAINTERNAVIEW };
	enum {
		query_auditoria=1,
		query_numero,
		query_itinerario,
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
	CEditXP m_ECriterio;
	CEditXP m_EObjetivo;
	CEditXP m_EDocumento;
	CEditXP m_EAlcance;
	CMultilineList m_LCItinerario;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMDblclkLitinerario(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLitinerario(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
	afx_msg void OnDestroy();
	virtual void OnInitialUpdate();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedBfiltro();
	afx_msg void OnLvnKeydownLitinerario(NMHDR *pNMHDR, LRESULT *pResult);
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


