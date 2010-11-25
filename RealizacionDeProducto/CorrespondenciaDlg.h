#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
# include "../comun/comun.h"
#include "afxcmn.h"

// CCorrespondenciaDlg dialog

class CCorrespondenciaDlg : public CDialog
{
	DECLARE_DYNAMIC(CCorrespondenciaDlg)
	CConector *m_pConector;
	CString		m_szID;
	CString		m_szIDRespuesta;
	CString		m_szLinkRespuesta;
	bool		m_bEnviada;
	CUsuario3	*m_pUsuario3;
	bool		m_bEstado;
	CString		m_szConsecutivo;
	CFormViewOrganizationExample17	*m_pParent;
	bool		m_bFecha;
	CRect		m_pRect;
	CMiscelaneosEx	m_pGruposCorrespondencia;
	DWORD		m_dwContrato;
	DWORD		m_dwGrupo;

public:
	CCorrespondenciaDlg(CConector *conector,CUsuario3 *usuario, CWnd* pParent, const CString &id="", bool enviada=true, const CString  &respuesta="", CRect rect=CRect(0,0,0,0));   // standard constructor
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
		query_respondido,
		query_respuestainsertada,
		query_grupos,
		query_grupo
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
	afx_msg void OnCbnSelchangeCcontrato();
	CHyperLink m_SRespuesta;
	afx_msg void OnStnClickedSrespuesta();
	afx_msg void OnNMKillfocusDfecharespuesta(NMHDR *pNMHDR, LRESULT *pResult);
	CListCtrlXP m_LCArchivos;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	afx_msg void OnBnClickedBMas();
	afx_msg void OnBnClickedBMenos();
	afx_msg void OnLvnKeydownLarchivos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkLarchivos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLarchivos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDestroy();
	void OnEditarDocumento();
	void OnVerDocumento();
	CComboBoxXP m_CBGrupo;
	afx_msg void OnCbnSelchangeCgrupo();
	CEditXP m_EReferencia;
	CString GetQueryConsecutivo();
};
