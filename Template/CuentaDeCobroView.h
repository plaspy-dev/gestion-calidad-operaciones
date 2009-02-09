#pragma once



// CCuentaDeCobroView form view

class CCuentaDeCobroView : public CConectorFormView
{
	DECLARE_DYNCREATE(CCuentaDeCobroView)

protected:
	CCuentaDeCobroView();           // protected constructor used by dynamic creation
	virtual ~CCuentaDeCobroView();
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
public:
	enum { IDD = IDD_CUENTADECOBROVIEW };
	enum {
		query_numero=1,
		query_cuenta,
		query_conceptos,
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
	CEditXP m_EEntidad;
	CListCtrlXP m_LCConcepto;
	CEditXP m_EObservaciones;
	CEditFloat m_ESubtotal;
	CEditFloat m_EIVA;
	CEditFloat m_ETotal;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CButtonXP m_BMenos;
	CButtonXP m_BMas;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLconcepto(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	void OnEditar();
	void OnEliminar();
	LRESULT OnListaNotificacion(WPARAM wParam, LPARAM lParam);
};


