#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include <Conector/Conector.h>
# include <JPrint/JPrint.h>
# include "resource.h"
# include "../comun/comun.h"
// CAccionesCorrectivasPreventivasView form view

class CAccionesCorrectivasPreventivasView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CAccionesCorrectivasPreventivasView)
	CString		m_szProceso;

protected:
	CCalidadPrint	*m_pFormViewPrint;
	CAccionesCorrectivasPreventivasView();           // protected constructor used by dynamic creation
	virtual ~CAccionesCorrectivasPreventivasView();
	CString		m_szCurrentID;
	CString		m_szOldNumero;

public:
	enum { IDD = IDD_ACCIONESCORRECTIVASPREVENTIVASVIEW };
	enum {
		query_numero=1,
		query_tipo, 
		query_fuente,
		query_accion,
		query_acciones,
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
	afx_msg void OnDestroy();
	virtual void OnInitialUpdate();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CComboBoxXP m_CBTipo;
	CComboBoxXP m_CBFuente;
	CEditXP m_EDescripcion;
	CEditXP m_EAnalisis;
	CEditXP m_ERealizadoPor;
	CListCtrlSize m_LCPlanes;
	CEditXP m_EPropuestoPor;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMRClickLplanes(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedBdel();
	afx_msg void OnBnClickedBadd();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	void OnEditar();
	CComboBoxXP m_CBProceso;
	CComboBoxXP m_CBEstado;
	CEditXP m_ECierre;
	afx_msg void OnLvnKeydownLplanes(NMHDR *pNMHDR, LRESULT *pResult);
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
	LRESULT OnAccionCorrectiva(WPARAM wParam, LPARAM lParam);
	CCheckBoxSeparator m_CBAccionEficaz;
	CEditXP m_ENuevaAccion;
	CEditXP m_EPlazo;
	CDateTimeCtrl m_DTCumplimiento;
	CEditXP m_EVerificadoPor;
	afx_msg void OnBnClickedCaccioneficaz();
	CEditXP m_ESeguimiento;
};


