#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"

# include "../comun/comun.h"

// CAdquisicionesDeBienesYServicios form view

class CAdquisicionesDeBienesYServicios : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CAdquisicionesDeBienesYServicios)

	CString m_szCurrentNumero;
	CString m_szCurrentID;
protected:
	CAdquisicionesDeBienesYServicios();           // protected constructor used by dynamic creation
	virtual ~CAdquisicionesDeBienesYServicios();

	enum {
		query_proveedores=1,
		query_numero,
		query_adquisicion,
		query_descripcion,
		query_proveedor,
		query_caracteristicas,
		query_file,
		query_documentos,
	};
public:
	enum { IDD = IDD_ADQUISICIONESDEBIENESYSERVICIOS };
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
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBagregarproveedor();
	afx_msg void OnBnClickedBagregarbien();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CComboBoxXP m_CBProveedor;
	CButtonXP m_BAgregarProveedor;
	CEditXP m_EBien;
	CButtonXP m_BAgregarBien;
	CListCtrlSize m_LCElementos;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	afx_msg void OnCbnSelchangeCproveedor();
	int GetProveedor(int proveedor);
	CComboBoxXP m_CBProveedorContrato;
	CListCtrlXP m_LCDocumentos;
	CButtonXP m_BMenos;
	CButtonXP m_BMas;
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	void OnVerDocumento();
	void OnEditarDocumento();
	afx_msg void OnDestroy();
	CButtonXP m_BFiltrar;
	afx_msg void OnBnClickedBfiltrar();
	afx_msg void OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
};


