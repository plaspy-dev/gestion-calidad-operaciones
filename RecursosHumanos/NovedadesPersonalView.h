#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
# include "../comun/comun.h"


// CNovedadesPersonalView form view

class CNovedadesPersonalView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CNovedadesPersonalView)
	CCalidadPrint	*m_pFormViewPrint;
	CString m_szCurrentID;
	CString m_szOldNumero;
	CString	m_szAprobado;
protected:
	CNovedadesPersonalView();           // protected constructor used by dynamic creation
	virtual ~CNovedadesPersonalView();

public:
	enum { IDD = IDD_NOVEDADESPERSONALVIEW };
	enum {
		query_novedades=1,
		query_tipos,
		query_numero,
		query_nombres,
		query_insertar,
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
	afx_msg void OnDestroy();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_ECargo;
	CEditXP m_EProyecto;
	CComboBoxXP m_CBTipo;
	CDateTimeCtrl m_DTDesde;
	CDateTimeCtrl m_DTHasta;
	CEditXP m_EObservaciones;
	CEditXP m_EInformador;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CButton m_CAprobado;
	CComboBoxXP m_CBNombre;
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedBfiltro();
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
	void OnBnClickedCaprobado();
public:
	CButton m_BIr;
};


