#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"

# include "../comun/comun.h"

// CBaseDeDatosRecusosHumanosView form view

class CBaseDeDatosRecusosHumanosView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CBaseDeDatosRecusosHumanosView)
	DWORD	m_dwCurrentID;
	enum {
		query_recusoshumanos=1,
		query_insertar,
		query_tipos,
	};
protected:
	CBaseDeDatosRecusosHumanosView();
	virtual ~CBaseDeDatosRecusosHumanosView();

public:
	enum { IDD = IDD_BASEDEDATOSRECUSOSHUMANOSVIEW };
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
	afx_msg void OnDestroy();
	CEditXP m_ECargo;
	CEditXP m_ENombre;
	CDateTimeCtrl m_DTNacimiento;
	CComboBoxXP m_CBSexo;
	CEditXP m_ECorreo;
	CEditXP m_ETelefono;
	CEditXP m_EPregrado;
	CEditXP m_EUniversidad;
	CEditXP m_EPostgrado1;
	CEditXP m_EExperiencia;
	CEditXP m_EAnos;
	CEditXP m_ECarpeta;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CListCtrlXP m_LCListado;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMDblclkLlistado(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLlistado(NMHDR *pNMHDR, LRESULT *pResult);
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void OnEditar();
	void OnEliminar();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	CEditXP m_EMovil;
	CStatic m_SEdad;
	afx_msg void OnDtnDatetimechangeDnacimiento(NMHDR *pNMHDR, LRESULT *pResult);
	CEditXP m_ETarjetaProfesional;
	CDateTimeCtrl m_DTFechaExpedición;
	CButton m_CActivo;
	afx_msg void OnLvnKeydownLlistado(NMHDR *pNMHDR, LRESULT *pResult);
	CComboBoxXP m_CBTipo;
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
};


