#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// CRequisicionView form view

class CRequisicionView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CRequisicionView)

protected:
	CCalidadPrint	*m_pFormViewPrint;
	CRequisicionView();           // protected constructor used by dynamic creation
	virtual ~CRequisicionView();
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	int			m_nAprobado;

	enum {
		query_contratos=1,
		query_requisicion,
		query_numero,
		query_descripcion,
		query_estados,
		query_aprobador,
	};

public:
	enum { IDD = IDD_REQUISICIONVIEW };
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

	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_ESolicitante;
	CComboBoxXP m_CBContrato;
	CListCtrlSize m_LCSolicitudes;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedBmas();
	void Clean();
	CComboBoxXP m_CBEstado;
	afx_msg void OnLvnKeydownLsolicitudes(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	CEditXP m_EObjetivo;
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CButton m_BIr;
	CButton m_BAprobado;
	afx_msg void OnBnClickedCaprobadopor();
};


