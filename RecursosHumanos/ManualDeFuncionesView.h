#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// CManualDeFuncionesView form view

class CManualDeFuncionesView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CManualDeFuncionesView)

protected:
	CManualDeFuncionesView();
	virtual ~CManualDeFuncionesView();
	CCalidadPrint	*m_pFormViewPrint;

	CString m_szCurrentID;
	CString m_szOldNumero;
public:
	enum { IDD = IDD_MANUALDEFUNCIONESVIEW };
	enum {
		query_funciones=1,
		query_numero,
		query_contratos,
		query_actividades
	};
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	CDateTimeCtrl m_DTFecha;
	CEditXP m_ENombre;
	CEditXP m_EUnidad;
	CEditXP m_EResponsable;
	CEditXP m_ESubordinados;
	CEditXP m_EElaborador;
	CEditXP m_EPropositos;
	CEditXP m_EFunciones;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedBfiltro();
	CComboBoxXP m_CBContrato;
	CListCtrlSize m_LCActividades;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnLvnKeydownLactividades(NMHDR *pNMHDR, LRESULT *pResult);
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
};


