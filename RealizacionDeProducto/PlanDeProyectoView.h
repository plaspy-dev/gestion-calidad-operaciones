#pragma once
#include "afxwin.h"
#include "afxdtctl.h"



// Vista de formulario de CPlanDeProyectoView

class CPlanDeProyectoView : public CConectorFormView
{
	DECLARE_DYNCREATE(CPlanDeProyectoView)

	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CPrintFormView	*m_pFormViewPrint;

	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
protected:
	CPlanDeProyectoView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CPlanDeProyectoView();

public:
	enum { IDD = IDD_PLANDEPROYECTOVIEW };
	enum {
		query_numero=1,
		query_plan,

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
	CEditXP m_ENumero;
	CButtonXP m_BIr;
	CEditXP m_ENombre;
	CButtonXP m_BFiltro;
	CDateTimeCtrl m_DTFEcha;
	CEditXP m_EContratante;
	CEditXP m_EGerente;
	CEditXP m_ECoordinador;
	CEditXP m_EJustificacion;
	CEditXP m_EDescripcion;
	CEditXP m_EProductos;
	CEditXP m_ECriterios;
	CEditXP m_ERiesgos;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnBnClickedBir();
	afx_msg void OnBnClickedBfiltro();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnEnKillfocusEnumero();
	virtual void OnInitialUpdate();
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
	afx_msg void OnDestroy();
};


