#pragma once
#include "afxcmn.h"
#include "afxwin.h"
# include <conector/Conector.h>
# include "../comun/ArchivosID.h"
# include "resource.h"
# include "../comun/comun.h"
// Vista de formulario de CProcedimientoView

class CProcedimientoView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CProcedimientoView)

protected:
	CProcedimientoView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CProcedimientoView();
	CArchivosID	m_pArchivos;
	CString		m_szProceso;
	bool		m_bModificado;

public:
	enum { IDD = IDD_PROCEDIMIENTOVIEW };
	enum {
		query_archivos=1,
		query_archivo,
		query_file,
		query_insertar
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
	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult);
	CListCtrlXP m_LCDocumentos;
	CButtonXP m_BAdd;
	CButtonXP m_BMenos;
	CSectionSeparator m_SEditar;
	CEditXP m_ENombre;
	CEditXP m_EDescripcion;
	CButtonXP m_BArchivo;
	CHyperLink m_LCArchivo;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedBexaminar();
	void OnEditar();
	void Clean();
	void OnVer();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	afx_msg void OnStnClickedSarchivo();
};


