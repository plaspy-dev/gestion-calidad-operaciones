#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"
# include "../comun/MultilineList.h"
// CContratoDeConsultoriaView form view

class CContratoDeConsultoriaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CContratoDeConsultoriaView)
	CString		m_szOldNumero;
	CCalidadPrint	*m_pFormViewPrint;
	CString		m_szCurrentID;
	CArchivosID	m_pArchivos;
	CMiscelaneosEx	m_pClausulas;
protected:
	CContratoDeConsultoriaView();           // protected constructor used by dynamic creation
	virtual ~CContratoDeConsultoriaView();

public:
	enum { IDD = IDD_CONTRATODECONSULTORIAVIEW };
	enum {
		query_contrato=1,
		query_numero,
		query_clausulas,
		query_nombrearchivo,
		query_archivo,
		query_clausulas_predeterminadas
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
	CEditXP m_ENumero;
	CEditXP m_EProyectos;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EContratante;
	CEditXP m_ECCContratante;
	CEditXP m_ECalidadContratante;
	CEditXP m_ENIT;
	CEditXP m_EConsultor;
	CButtonXP m_EBuscarConsultor;
	CEditXP m_ECCConsultor;
	CEditXP m_ECalidadConsultor;
	CMultilineList m_LCClausulas;
	CButtonXP m_BAddClausula;
	CButtonXP m_BMenosClausula;
	CHyperLink m_SArchivo;
	CButtonXP m_BExplorar;
	CButtonXP m_BQuitarArchivo;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBconsultor();
	afx_msg void OnBnClickedBaddclausula();
	afx_msg void OnBnClickedBdelclausula();
	afx_msg void OnBnClickedBcancelar();
	afx_msg void OnBnClickedBexplorar();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	void Clean();
	afx_msg void OnLvnKeydownLclausulas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnStnClickedSarchivo();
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
};


