#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"
# include "../comun/MultilineList.h"

// CVerificacionDeOpcionesDeContratacionView form view

class CVerificacionDeOpcionesDeContratacionView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CVerificacionDeOpcionesDeContratacionView)

	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CCalidadPrint	*m_pFormViewPrint;
	enum {
		query_numero=1,
		query_verificacion,
		query_clases,
		query_fechas,
		query_rup,
		query_indices,
		query_experiencia,
		query_personal,
		query_documentacion,
		query_file
	};
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
protected:
	CVerificacionDeOpcionesDeContratacionView();           // protected constructor used by dynamic creation
	virtual ~CVerificacionDeOpcionesDeContratacionView();

public:
	enum { IDD = IDD_VERIFICACIONDEOPCIONESDECONTRATACIONVIEW };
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
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EEntidad;
	CEditFloat m_EValor;
	CEditXP m_EMedio;
	CComboBoxXP m_CBClase;
	CEditXP m_EObjeto;
	CListCtrlSize m_LCFechas;
	CListCtrlXP m_LCRUP;
	CListCtrlXP m_LCIndices;
	CMultilineList m_LCExperiencia;
	CMultilineList m_LCPersonal;
	CEditFloat m_EKContratacion;
	CEditFloat m_EKARQ;
	CEditFloat m_EKResidual;
	CEditFloat m_EKResidualARQ;
	CButtonXP m_BMasFechas;
	CButtonXP m_BMasRUP;
	CButtonXP m_BMasIndices;
	CButtonXP m_BMasExperiencia;
	CButtonXP m_BMasPersonal;
	CButtonXP m_BMenosPersonal;
	CButtonXP m_BMenosExperiencia;
	CButtonXP m_BMenosIndices;
	CButtonXP m_BMenosRUP;
	CEditXP m_EObservaciones;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	CStaticSeparator m_SDatosBasicos;
	CStaticSeparator m_SVerificaciones;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLfechas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLinscripciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLindices(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLrequisitos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLpersonal(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmasfechas();
	afx_msg void OnBnClickedBmenosfechas();
	afx_msg void OnBnClickedBaddrup();
	afx_msg void OnBnClickedBmenosrup();
	afx_msg void OnBnClickedBmasindices();
	afx_msg void OnBnClickedBmenosindices();
	afx_msg void OnBnClickedBmasrequisitos();
	afx_msg void OnBnClickedBmenosrequisitos();
	afx_msg void OnBnClickedBmaspersonal();
	afx_msg void OnBnClickedBmenospersonal();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
	afx_msg void OnDestroy();
	afx_msg void OnEditarFechas();
	afx_msg void OnEditarRUP();
	afx_msg void OnEditarIndices();
	afx_msg void OnEditarExperiencia();
	afx_msg void OnEditarPersonal();
	CButtonXP m_BFiltrar;
	afx_msg void OnBnClickedBfiltrar();
	afx_msg void OnLvnKeydownLfechas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLindices(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLinscripciones(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLpersonal(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLrequisitos(NMHDR *pNMHDR, LRESULT *pResult);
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
	CButton m_BIr;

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


