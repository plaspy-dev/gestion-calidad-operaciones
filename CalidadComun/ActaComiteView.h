#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include <Conector/Conector.h>
# include "resource.h"
# include <JPrint/JPrint.h>
# include "../comun/ArchivosID.h"
# include "../comun/multilinelist.h"
# include "../comun/comun.h"
// CActaComiteView form view

class CActaComiteView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CActaComiteView)
	CString		m_szCurrentID;
	CString		m_szOldNumero;
	DWORD		m_dwOldContrato;
	DWORD		m_dwOldGrupo;
	CCalidadPrint	*m_pFormViewPrint;
protected:
	CString		m_szProceso;
protected:
	CActaComiteView();           // protected constructor used by dynamic creation
	virtual ~CActaComiteView();

public:
	enum {
		query_contratos=1,
		query_numero,
		query_acta,
		query_participantes,
		query_agenda,
		query_desarrollo,
		query_archivo,
		query_documentacion,
		query_grupos
	};
	enum { IDD = IDD_ACTACOMITEVIEW };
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
	CComboBoxXP m_CBContrato;
	CEditXP m_EObjeto;
	CListCtrlSize m_LCParticipante;
	CListCtrlSize m_LCAgenda;
	CMultilineList m_LCDesarrollo;
	// CMultilineList m_LCDesarrollo;
	CButtonXP m_BAddParticipante;
	CButtonXP m_BDelParticipante;
	CButtonXP m_BAddAgenda;
	CButtonXP m_BDelAgenda;
	CButtonXP m_BAddDesarrollo;
	CButtonXP m_BDelDesarrollo;
	CEditXP m_ECorrectivas;
	CEditXP m_EPreventivas;
	CDateTimeCtrl m_DTProxima;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnBnClickedBaddparticipante();
	afx_msg void OnBnClickedBdelparticipante();
	afx_msg void OnBnClickedBaddagenda();
	afx_msg void OnBnClickedBdelagenda();
	afx_msg void OnBnClickedBadddesarrollo();
	afx_msg void OnBnClickedBdeldesarrollo();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLparticipantes(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLagenda(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLagenda(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLDesarrollo(NMHDR *pNMHDR, LRESULT *pResult);
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	afx_msg void OnDestroy();
	afx_msg void OnEditarParticipante();
	afx_msg void OnEditarAgenda();
	afx_msg void OnEditarDesarrollo();
	afx_msg void OnLvnKeydownLagenda(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLdesarrollo(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLparticipantes(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbnKillfocusCcontrato();
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CButton m_BFiltrar;
	afx_msg void OnBnClickedBfiltrar();
	afx_msg void OnBnClickedSarchivo();
	afx_msg void OnBnClickedBexaminar();
	afx_msg void OnBnClickedBeliminar();
	CComboBoxXP m_CBGrupo;
	afx_msg void OnCbnSelchangeCgrupo();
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


