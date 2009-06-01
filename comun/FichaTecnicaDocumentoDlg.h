#pragma once
# include "Archivosid.h"
#include "afxwin.h"
#include "afxdtctl.h"

// CFichaTecnicaDocumentoDlg dialog

class __declspec(dllexport) CFichaTecnicaDocumentoDlg : public CDialog
{
	DECLARE_DYNAMIC(CFichaTecnicaDocumentoDlg)
	CConector	*m_pConector;
	bool		m_bFichaTecnica;
public:
	CFichaTecnicaDocumentoDlg(CConector *conector,const CArchivosID *archivo=NULL, bool fichatecnica=true,CWnd* pParent = NULL);   // standard constructor
	virtual ~CFichaTecnicaDocumentoDlg();
	CArchivosID m_pArchivo;
// Dialog Data
	enum { IDD = IDD_FICHATECNICADOCUMENTODLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CEditXP m_EDocumento;
	CHyperLink m_SArchivo;
	CButtonXP m_BBuscar;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EUbicacion;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedOk();
	afx_msg void OnStnClickedSarchivo();
	afx_msg void OnBnClickedBbuscar();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBeliminararchivo();
	CButtonXP m_BEliminar;
};
