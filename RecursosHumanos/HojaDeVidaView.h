#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// CHojaDeVidaView form view

class CHojaDeVidaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CHojaDeVidaView)

protected:
	CCalidadPrint	*m_pFormViewPrint;
	CHojaDeVidaView();
	virtual ~CHojaDeVidaView();
	CString m_szCurrentID;
	CString m_szOldNumero;
	DWORD	m_dwCurrentID;

public:
	enum { IDD = IDD_HOJADEVIDAVIEW };
	enum {
		query_hojadevida=1,
		query_estados,
		query_numero,
		query_experiencia,
		query_estudios,
		query_documentos,
		query_file,
	};
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	CEditXP m_ENumero;
	CEditXP m_ENombre;
	CEditXP m_EIdentificacion;
	CDateTimeCtrl m_DTNacimiento;
	CEditXP m_EDireccion;
	CEditXP m_ETelefono;
	CComboBoxXP m_CBEstadoCivil;
	CEditXP m_ECorreo;
	CEditXP m_ETitulo;
	CEditXP m_EMatricula;
	CEditXP m_EUniversidad;
	CDateTimeCtrl m_DTGrado;
	CEditXP m_EOtrosEstudios;
	CEditXP m_EIdiomas;
	CEditXP m_ESistemas;
	CEditXP m_EOtros;
	CEditXP m_EPerfil;
	CEditXP m_EContratante;
	CEditXP m_EObjeto;
	CEditXP m_ECargo;
	CEditXP m_EPeriodo;
	CEditXP m_EOtrosExperiencia;
	CButtonXP m_BAgregar;
	CButtonXP m_BCancelarExperiencia;
	CListCtrlSize m_LCExperiencia;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;

	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBagregar();
	afx_msg void OnBnClickedBcancelar();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnNMDblclkLexperiencia(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLexperiencia(NMHDR *pNMHDR, LRESULT *pResult);
	void OnEditar();
	void OnEliminar();
	CButtonXP m_BFiltrar;
	afx_msg void OnBnClickedBfiltro();
	CListCtrlSize m_LCDocumentos;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	void OnEditarDocumento();
	void OnVerDocumento();
	afx_msg void OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLexperiencia(NMHDR *pNMHDR, LRESULT *pResult);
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


