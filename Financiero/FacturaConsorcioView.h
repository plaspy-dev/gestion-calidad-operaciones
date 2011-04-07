#pragma once
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// Vista de formulario de CFacturaConsorcioView

class CFacturaConsorcioView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CFacturaConsorcioView)
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CHtmlPrint	m_pHtmlPrint;
	bool		m_bEliminado;
	CMiscelaneosEx	m_pContratos;
	DWORD_PTR	m_dwContrato;
	bool		m_bCambiandoIVA;

	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	
protected:
	CFacturaConsorcioView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CFacturaConsorcioView();
	enum {
		query_numero=1,
		query_factura,
		query_conceptos,
		query_contratos,
		query_cliente,
	};
public:
	enum { IDD = IDD_FACTURAVIEW };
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
	CDateTimeCtrl m_DTFecha;
	CMultilineList m_LCConcepto;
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
	afx_msg void OnBnClickedBfiltro();
	CButtonXP m_BFiltro;
	CComboBoxXP m_CBContrato;
	CEditFloat m_ERetencion;
	CEditFloat m_ERenteIVA;
	CEditFloat m_EReteICA;
	afx_msg void OnEnChangeEretencion();
	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnFilePrintPreview();
	void OnPrepareToPrint();
	afx_msg void OnLvnKeydownLconcepto(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLConcepto(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	CComboBoxXP m_CBIVA;
	afx_msg void OnCbnSelchangeCiva();
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	CDateTimeCtrl m_DTVencimiento;
	LRESULT OnChangeFacturas(WPARAM wParam, LPARAM lParam);
	CButton m_BIr;
	CEditXP m_ENIT;
	CEditXP m_ECliente;
	afx_msg void OnCbnSelchangeCcontrato();
	bool EsConsorcio(DWORD_PTR valor=-1);
	CString GetFile();
	afx_msg void OnCbnKillfocusCcontrato();
	afx_msg void OnEnChangeEiva();
};


