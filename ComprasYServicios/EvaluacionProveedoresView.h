#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// CEvaluacionProveedoresView form view

class CEvaluacionProveedoresView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CEvaluacionProveedoresView)

protected:
	CCalidadPrint	*m_pFormViewPrint;
	CEvaluacionProveedoresView();           // protected constructor used by dynamic creation
	CString			m_szNumero;
	CString			m_szCurrentNumero;
	CString			m_szCurrentID;
	CStringArray	m_saServicios;
	CStringArray	m_saBienes;

	virtual ~CEvaluacionProveedoresView();
	enum {
		query_numero=1,
		query_proveedor,
		query_evaluacion,
		query_objetos,
		query_proveedores,
		query_bienes,
		query_servicios,
	};

public:
	enum { IDD = IDD_EVALUACIONPROVEEDORESVIEW };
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
	CComboBoxXP m_CBProveedor;
	CButtonXP m_BFiltrar;
	CEditXP m_EServicios;
	CDateTimeCtrl m_DTDesde;
	CDateTimeCtrl m_DTHasta;
	CMultilineList m_LCEvaluacion;
	CEditFloat m_ETotal;
	CEditXP m_EDe;
	CButtonXP m_BMas;
	CButtonXP m_EMenos;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnCbnSelchangeCproveedor();
	afx_msg void OnBnClickedBfiltrar();
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	afx_msg void OnDestroy();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnLvnKeydownLevaluacion(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLEvaluacion(NMHDR *pNMHDR, LRESULT *pResult);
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


