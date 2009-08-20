#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
# include "../comun/comun.h"

// CCorrespondenciaDlg dialog

class CCorrespondenciaDlg : public CDialog
{
	DECLARE_DYNAMIC(CCorrespondenciaDlg)
	CConector *m_pConector;
	CString		m_szID;
	CString		m_szIDRespuesta;
	CString		m_szLinkRespuesta;
	bool		m_bEnviada;
	CArchivosID	m_pArchivos;
	CUsuario3	*m_pUsuario3;
	bool		m_bEstado;
	CString		m_szConsecutivo;
	CConectorFormView	*m_pParent;

public:
	CCorrespondenciaDlg(CConector *conector,CUsuario3 *usuario, CWnd* pParent, const CString &id="", bool enviada=true, const CString  &respuesta="");   // standard constructor
	virtual ~CCorrespondenciaDlg();

// Dialog Data
	enum { IDD = IDD_CORRESPONDENCIADLG };
	enum {
		query_correspondencia=1,
		query_contratos,
		query_responsables,
		query_respuesta,
		query_documentacion,
		query_archivo,
		query_destinatarios,
		query_consecutivo,
		query_respondido
	};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	CDateTimeCtrl m_DTFecha;
	CEditXP m_ERegistroCR;
	CEditXP m_EDepartamento;
	CEditXP m_EMunicipio;
	CComboBoxXP m_CBContrato;
	CComboBoxXP m_CBResponsable;
	CEditXP m_EAnexos;
	CEditXP m_EAsunto;
	CEditXP m_ETexto;
	CDateTimeCtrl m_DTFechaRespuesta;
	CEditXP m_EDestinatario;
	CEditXP m_ERegistroCE;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	CStatic m_SDestinatario;
	CStatic m_SRegistroCR;
	CStatic m_SRegistroCE;
	afx_msg void OnBnClickedBexaminar();
	afx_msg void OnBnClickedBeliminar();
	CHyperLink m_SArchivo;
	CButtonXP m_BExaminar;
	CButtonXP m_BEliminar;
	CCheckBoxSeparator m_BArchivado;
	CDateTimeCtrl m_DTFechaArchivo;
	CEditXP m_EUbicacion;
	afx_msg void OnStnClickedSarchivo();
	afx_msg void OnCbnSelchangeCcontrato();
	CHyperLink m_SRespuesta;
	afx_msg void OnStnClickedSrespuesta();
};
