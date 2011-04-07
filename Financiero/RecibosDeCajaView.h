#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// CRecibosDeCajaView form view

class CRecibosDeCajaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CRecibosDeCajaView)

protected:
	CMiscelaneosEx m_pContratos;
	CHtmlPrint	m_pHtmlPrint;
	CRecibosDeCajaView();           // protected constructor used by dynamic creation
	virtual ~CRecibosDeCajaView();
	CString	m_szCurrentNumero;
	CString m_szCurrentID;
	CString	m_szOldTime;
	DWORD  m_dwOldContrato;

public:
	enum { IDD = IDD_RECIBOSDECAJAVIEW };
	enum {
		query_numero=1,
		query_contratos,
		query_recibo,
		query_cuentas,
		query_detalle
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
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_ERecibido;
	CEditXP m_ECheque;
	CEditXP m_EBanco;
	CEditXP m_EConcepto;
	CListCtrlSize m_LCDetalle;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CEditFloat m_ETotal;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedBadd();
	afx_msg void OnBnClickedBmenos();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnEnKillfocusEnumero();
	CComboBoxXP m_CBContrato;
	void Clean();
	afx_msg void OnLvnKeydownLdetalle(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLDetalle(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnDtnDatetimechangeDfecha(NMHDR *pNMHDR, LRESULT *pResult);
	CButton m_BIr;
	void OnFilePrint();
	void OnFilePrintPreview();
	void OnPrepareToPrint();
	CEditFloat m_ESubtotal;
	CEditFloat m_ERetefuente;
	CEditFloat m_EReteIVA;
	CEditFloat m_EReteICA;
	afx_msg void OnEnChangeEretefuente();
	afx_msg void OnCbnKillfocusCcontrato();
	CString GetFile();
	static CString GetFile(int contrato);
};


