#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"

# include "../comun/comun.h"

// Vista de formulario de CNovedadesAsalariales

class CNovedadesAsalariales : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CNovedadesAsalariales)
	CCalidadPrint	*m_pFormViewPrint;
	CString m_szCurrentID;
	CString m_szOldNumero;
	CString	m_szAprobado;
	CMiscelaneosEx	m_pPersonal;
protected:
	CNovedadesAsalariales();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CNovedadesAsalariales();

public:
	enum { IDD = IDD_NOVEDADESASALARIALES };
	enum {
		query_novedades=1,
		query_numero,
		query_nombres,
		query_insertar,
		query_resumen,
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
	afx_msg void OnDestroy();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CComboBoxXP m_CBNombre;
	CEditXP m_ECargo;
	CEditXP m_EProyecto;
	CComboBoxXP m_CBTipo;
	CDateTimeCtrl m_DTDesde;
	CEditXP m_EObservaciones;
	CButton m_BAprobado;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	CButtonXP m_BFiltrar;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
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
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBfiltro();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMDblclkLnovedades(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLnovedades(NMHDR *pNMHDR, LRESULT *pResult);
	CEditFloat m_ESalario;
	afx_msg void OnBnClickedCaprobado();
	CListCtrlSize m_LCNovedades;
	void OnEditar();
	afx_msg void OnCbnSelchangeCnombre();
	CButton m_BIr;
};


