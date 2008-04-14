#pragma once
# include <conector/conector.h>
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"

// CFichaTecnicaView form view

class CFichaTecnicaView : public CConectorFormView
{
	DECLARE_DYNCREATE(CFichaTecnicaView)
protected:
	CFichaTecnicaView();           // protected constructor used by dynamic creation
	virtual ~CFichaTecnicaView();
	CString m_szNumero;
	CString m_szID;
	CString m_szDetalleID;
	CString m_szTiemposID;

	enum {
		query_contrato=1,
		query_maxcontrato,
		query_unidades,
		query_clientes,
		query_detalle,
		query_tiempos,
		query_polizas,
		query_documentos,
		query_file
	};

public:
	enum { IDD = IDD_FICHATECNICAVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // Se llama la primera vez después de la construcción
	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_ENumero;
	CEditXP m_EObjeto;
	CComboBoxXP m_CBUnidad;
	CDateTimeCtrl m_DTInicio;
	CDateTimeCtrl m_DTFinal;
	CEditXP m_EPlazo;
	CEditXP m_EValor;
	CEditXP m_EAdicion;
	CEditXP m_EAdicion2;
	CEditXP m_ETotal;
	CEditXP m_ERepresentante;
	CEditXP m_EDirector;
	CEditXP m_EInterventor;
	CEditXP m_ETelefono;
	CEditXP m_EEmail;
	CEditXP m_ECelular;
	CEditXP m_EObservacionesGeneral;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	afx_msg void OnDestroy();
	afx_msg void OnEnKillfocusEcontrato();

	CEditXP m_ETiempoAdicion1;
	CEditXP m_ETiempoAdicion2;
	CDateTimeCtrl m_DTActaInicio;
	CDateTimeCtrl m_DTTerminacionInicial;
	CDateTimeCtrl m_DTReinicio;
	CDateTimeCtrl m_DTTerminacionFinal;
	CEditXP m_ETiemposObservaciones;

	CMyListCtrl m_LCPolizas;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedBmas();
	CComboBoxXP m_CBCliente;
	CEditXP m_EAno;
	CButtonXP m_BFiltrar;
	afx_msg void OnBnClickedBfiltrar();
	CMyListCtrl m_LCDocumentos;
	CButtonXP m_BMasDocumentos;
	CButtonXP m_BMenosDocumentos;
	afx_msg void OnBnClickedBmenosdocumentos();
	afx_msg void OnBnClickedBmasdocumentos();
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEditarDocumento();
	afx_msg void OnVerDocumento();
};


