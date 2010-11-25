#pragma once
#include "afxwin.h"
#include "afxcmn.h"
# include <Conector/Conector.h>
# include "resource.h"
# include <JPrint/JPrint.h>
# include "../comun/comun.h"
// CIndicadoresDeGestionView form view

class CIndicadoresDeGestionView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CIndicadoresDeGestionView)

protected:
	CCalidadPrint	*m_pFormViewPrint;
	CIndicadoresDeGestionView();           // protected constructor used by dynamic creation
	virtual ~CIndicadoresDeGestionView();
	CString		m_szCurrentID;
	CString		m_szOldContrato;
	CString		m_szOldProceso;
	CString		m_szOldNumero;
	DWORD_PTR	m_dwCurrentID;
	CString		m_szProceso;

public:
	enum { IDD = IDD_INDICADORESDEGESTIONVIEW };
	enum {
		query_contratos=1,
		query_indicadores,
		query_objetivos,
		query_documentos,
		query_file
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
	CComboBoxXP m_CBContrato;
	CEditXP m_EResponsable;
	CEditXP m_ECodigo;
	CEditXP m_ETR;
	CEditXP m_EObjetivo;
	CEditXP m_EMeta;
	CEditXP m_EIndicador;
	CEditXP m_ENombre;
	CEditXP m_EFormula;
	CEditXP m_EUnidad;
	CEditXP m_EFrecuencia;
	CEditXP m_EProducto;
	CEditXP m_EEstrategia;
	CEditXP m_EResponsableEjecucion;
	CEditXP m_EResponsableSupervision;
	CButtonXP m_BAgregar;
	CListCtrlSize m_LCDefiniciones;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBagregar();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMDblclkLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult);
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void OnEliminar();
	void Clean();
	afx_msg void OnDestroy();
	CButtonXP m_BCancelarObjetivo;
	afx_msg void OnBnClickedBcancelar();
	CComboBoxXP m_CBProceso;
	CButtonXP m_BFiltrar;
	afx_msg void OnBnClickedBfiltrar();
	afx_msg void OnCbnKillfocusCcontrato();
	afx_msg void OnCbnKillfocusCproceso();
	afx_msg void OnLvnKeydownLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult);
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

	CListCtrlXP m_LCDocumentos;
	CButtonXP m_BMasDocumentos;
	CButtonXP m_BMenosDocumentos;
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmasdocumentos();
	afx_msg void OnBnClickedBmenosdocumentos();
	void OnVerDocumento();
	void OnEditarDocumento();
};


