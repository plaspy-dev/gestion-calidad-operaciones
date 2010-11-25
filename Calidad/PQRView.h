#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// Vista de formulario de CPQRView

class CPQRView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CPQRView)
	CCalidadPrint	*m_pFormViewPrint;
	CString		m_szCurrentID;
	CString		m_szOldNumero;
protected:
	CPQRView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CPQRView();
	enum {
		query_numero=1,
		query_tipo,
		query_via,
		query_pqr,
		query_documentos,
		query_file,
	};
public:
	enum { IDD = IDD_PQRVIEW };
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
	virtual void OnInitialUpdate();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CComboBoxXP m_CBTipo;
	CEditXP m_EArea;
	CEditXP m_ERecibe;
	CEditXP m_ECargo;
	CComboBoxXP m_CBVia;
	CEditXP m_ENombre;
	CEditXP m_EDireccion;
	CEditXP m_ERazonSocial;
	CEditXP m_ETelefono;
	CEditXP m_ENit;
	CEditXP m_ECiudad;
	CEditXP m_EDescripcion;
	CEditXP m_ETratamiento;
	CEditXP m_ESeguimiento;
	CListCtrlXP m_LCDocumentos;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CDateTimeCtrl m_DTRespuesta;
	CEditXP m_EAccionesTomadas;
	CDateTimeCtrl m_DTCerrada;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmasdocumentos();
	afx_msg void OnBnClickedBmenosdocumentos();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnDestroy();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	CButtonXP m_BIr;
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
	void OnVerDocumento();
	void OnEditarDocumento();
};


