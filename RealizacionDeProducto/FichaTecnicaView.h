#pragma once
# include <conector/conector.h>
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"

// CFichaTecnicaView form view

class CFichaTecnicaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CFichaTecnicaView)
protected:
	CCalidadPrint	*m_pFormViewPrint;
	CFichaTecnicaView();           // protected constructor used by dynamic creation
	virtual ~CFichaTecnicaView();
	CString m_szNumero;
	CString m_szID;
	CString m_szDetalleID;
	CString m_szTiemposID;
	CString	m_szOldFactibilidad;

	enum {
		query_contrato=1,
		query_maxcontrato,
		query_unidades,
		query_clientes,
		query_detalle,
		query_tiempos,
		query_polizas,
		query_documentos,
		query_adiciones,
		query_file,
		query_suspenciones,
		query_factibilidad,
		query_consorcios,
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
	CEditFloat m_EValor;
	CEditFloat m_ETotal;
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

	CDateTimeCtrl m_DTActaInicio;
	CDateTimeCtrl m_DTTerminacionInicial;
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
	CListCtrlSize m_LCAdiciones;
	CButtonXP m_BMasAdiciones;
	CButtonXP m_BMenosAdiciones;
	afx_msg void OnNMRClickLadiciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmasadiciones();
	afx_msg void OnBnClickedBmenosadiciones();
	CListCtrlSize m_LCSuspenciones;
	CButtonXP m_BAddSuspenciones;
	CButtonXP m_BMenosSuspenciones;
	afx_msg void OnBnClickedBmassuspenciones();
	afx_msg void OnBnClickedBmenossuspenciones();
	CEditXP m_EDirectorProyecto;
	CEditXP m_ENumeroContrato;
	afx_msg void OnLvnKeydownLadiciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLpolizas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLsuspenciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangePlazo();
	afx_msg	void OnDTNTimeChangeTerminacion(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	afx_msg void OnEnChangeEvalor();
	afx_msg void OnEnChangeEtotal();
	afx_msg void OnLvnEndlabeleditLadiciones(NMHDR *pNMHDR, LRESULT *pResult);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CEditXP m_EFactibilidad;
	CButtonXP m_BFiltrarFactibilidad;
	afx_msg void OnEnKillfocusEfactibilidad();
	afx_msg void OnBnClickedBfiltrarfactibiliada();
	CEditXP m_ECentroDeCosto;
	CComboBoxXP m_CBConsorcio;
	CButton m_BOcultar;
};


