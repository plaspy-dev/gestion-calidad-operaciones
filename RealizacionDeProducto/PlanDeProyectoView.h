#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/MultilineList.h"
# include "../comun/comun.h"

// Vista de formulario de CPlanDeProyectoView

class CPlanDeProyectoView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CPlanDeProyectoView)

	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CCalidadPrint	*m_pFormViewPrint;
	CStringArray m_saObjetivos;
	CStringArray m_saHitos;
	CStringArray m_saPresupuesto;
	CStringArray m_saAutoridad;


	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
protected:
	CPlanDeProyectoView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CPlanDeProyectoView();

public:
	enum { IDD = IDD_PLANDEPROYECTOVIEW };
	enum {
		query_plan=1,
		query_sharedobjetivos,
		query_sharedpresupuesto,
		query_sharedhitos,
		query_sharedautoridad,
		query_objetivos,
		query_presupuesto,
		query_hitos,
		query_autoridad,
		query_documentos,
		query_file,
		query_contratos,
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
	CButtonXP m_BIr;
	CEditXP m_ENombre;
	CButtonXP m_BFiltro;
	CDateTimeCtrl m_DTFEcha;
	CEditXP m_EContratante;
	CEditXP m_EGerente;
	CEditXP m_ECoordinador;
	CEditXP m_EJustificacion;
	CEditXP m_EDescripcion;
	CEditXP m_EProductos;
	CEditXP m_ECriterios;
	CEditXP m_ERiesgos;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedBir();
	afx_msg void OnBnClickedBfiltro();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual void OnInitialUpdate();
	void Clean();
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
	afx_msg void OnDestroy();
	CMultilineList m_LCObjetivos;
	CListCtrlSize m_LCHitos;
	CListCtrlSize m_LCPresupuesto;
	CMultilineList m_LCAutoridad;
	CButtonXP m_BMasObjetivos;
	CButtonXP m_BMasHitos;
	CButtonXP m_BMasPresupuesto;
	CButtonXP m_BMasAutoridad;
	CButtonXP m_BMenosObjetivos;
	CButtonXP m_BMenosHitos;
	CButtonXP m_BMenosPresupuesto;
	CButtonXP m_BMenosAutoridad;
	afx_msg void OnLvnKeydownLobjetivos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLhitos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLpresupuesto(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLautoridad(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLobjetivos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLhitos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLpresupuesto(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLautoridad(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmasobjetivos();
	afx_msg void OnBnClickedBmashitos();
	afx_msg void OnBnClickedBmaspresupuesto();
	afx_msg void OnBnClickedBmasautoridad();
	afx_msg void OnBnClickedBmenosobjetivos();
	afx_msg void OnBnClickedBmenoshitos();
	afx_msg void OnBnClickedBmenospresupuesto();
	afx_msg void OnBnClickedBmenosautoridad();
	afx_msg void OnEditarObjetivos();
	afx_msg void OnEditarHitos();
	afx_msg void OnEditarPresupuesto();
	afx_msg void OnEditarAutoridad();

	CListCtrlXP m_LCDocumentos;
	CButtonXP m_BMasDocumentos;
	CButtonXP m_BMenosDocumentos;
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmasdocumentos();
	afx_msg void OnBnClickedBmenosdocumentos();
	void OnVerDocumento();
	void OnEditarDocumento();
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	CComboBoxXP m_CBContrato;
	afx_msg void OnCbnKillfocusCcontrato();
};


