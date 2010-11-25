#pragma once
#include "afxwin.h"
# include "../comun/comun.h"

// Vista de formulario de CAprobacionViajesView

class CAprobacionViajesView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CAprobacionViajesView)
	CCalidadPrint	*m_pFormViewPrint;
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	int			m_nAprobado;
protected:
	CAprobacionViajesView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CAprobacionViajesView();

public:
	enum { IDD = IDD_APROBACIONVIAJESVIEW };
	enum {
		query_viajes=1,
		query_contratos,
		query_transporte,
		query_numero,
		query_aprobador,
	};
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_ENumero;
	CComboBoxXP m_CBContrato;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EObjeto;
	CEditXP m_EDestino;
	CEditXP m_EViajero;
	CEditXP m_ECedula;
	CEditFloat m_EDuracion;
	CListCtrlSize m_LCTransporte;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CEditFloat m_EViaticoDiario;
	CEditFloat m_ETotalViaticos;
	CEditFloat m_ETotalViaje;
	CEditXP m_EObservaciones;
	CButton m_BAprobado;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	virtual void OnInitialUpdate();
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnLvnKeydownLtransporte(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLtransporte(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBadd();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnEnChangeEdiario();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnDestroy();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);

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
	afx_msg void OnLvnEndlabeleditLtransporte(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeEduracion();
	void OnEditar();
	CButton m_BFiltrar;
	afx_msg void OnBnClickedBfiltrar();
	afx_msg void OnBnClickedCaprobado();
	CButton m_BIr;
};


