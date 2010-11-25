#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
# include "../comun/ArchivosID.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"
// COrdenDeCompraView form view

class COrdenDeCompraView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(COrdenDeCompraView)

protected:
	COrdenDeCompraView();           // protected constructor used by dynamic creation
	virtual ~COrdenDeCompraView();
	CString			m_szCurrentNumero;
	CString			m_szCurrentID;
	CHtmlPrint		m_pHtmlPrint;
	CString			m_szDireccion;
	CString			m_szTelefono;
	int				m_nAprobado;
	enum {
		query_proveedores=1,
		query_orden,
		query_proveedor,
		query_numero,
		query_descripcion,
		query_nombrearchivo,
		query_archivo,
		query_aprobador,
	};
public:
	enum { IDD = IDD_ORDENDECOMPRAVIEW };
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
	CComboBoxXP m_CBProveedor;
	CEditXP m_EDireccion;
	CEditXP m_ENoCotizacion;
	CMultilineList m_LCCompra;
	CEditXP m_EObservaciones;
	CEditFloat m_ESubTotal;
	CEditFloat m_EDescuento;
	CEditFloat m_EIVA;
	CEditFloat m_ETotal;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnCbnSelchangeCproveedor();
	virtual void OnInitialUpdate();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	void Clean();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnListaNotificacion(WPARAM wParam, LPARAM lParam);
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnEnChangeEdescuento();
	afx_msg void OnEnChangeEiva();
	CEditXP m_EGarantia;
	CDateTimeCtrl m_DTEntrega;
	CButton m_CAprobado;
	afx_msg void OnPrepareToPrint();
	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnFilePrintPreview();
	afx_msg void OnLvnKeydownLcompra(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLCompra(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	CHyperLink m_SArchivo;
	CButtonXP m_BExplorar;
	CButtonXP m_BQuitarArchivo;
	CArchivosID	m_pArchivos;
	void OnBnClickedBcancelar();
	void OnBnClickedBexplorar();
	void OnStnClickedSarchivo();
	afx_msg void OnBnClickedCaprobado();
	CButton m_BIr;
};


