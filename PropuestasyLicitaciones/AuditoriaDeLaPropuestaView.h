#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include <JPrint/JPrint.h>
# include "../comun/comun.h"
// CAuditoriaDeLaPropuestaView form view

class CAuditoriaDeLaPropuestaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CAuditoriaDeLaPropuestaView)
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CString		m_szCurrentIDAutitoria;
	CStringArray	m_saRequisitos;
	CCalidadPrint	*m_pFormViewPrint;

	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
protected:
	CAuditoriaDeLaPropuestaView();           // protected constructor used by dynamic creation
	virtual ~CAuditoriaDeLaPropuestaView();
	enum {
		query_numero=1,
		query_clases,
		query_auditoria,
		query_verificacion,
		query_requisitos,
		query_sharedrequisitos,
	};
public:
	enum { IDD = IDD_AUDITORIADELAPROPUESTAVIEW };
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
	CEditXP m_EAuditores;
	CEditXP m_EEntidad;
	CEditFloat m_EPresupuesto;
	CEditXP m_EMedio;
	CComboBoxXP m_CBClase;
	CEditXP m_EObjeto;
	CDateTimeCtrl m_DTEAuditoria;
	CDateTimeCtrl m_DTEPropuesta;
	CListCtrlXP m_LCRequisitos;
	CButtonXP m_BAgregar;
	CButtonXP m_BMenos;
	CEditXP m_EObservaciones;
	CEditXP m_EObservacionesAdicionales;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLrequisitos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBadd();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnEditar();
	afx_msg void OnLvnKeydownLrequisitos(NMHDR *pNMHDR, LRESULT *pResult);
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


