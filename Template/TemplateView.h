// TemplateView.h: interfaz de la clase CTemplateView
//


#pragma once
#include "afxwin.h"
#include "afxdtctl.h"


class CTemplateView : public CConectorFormView
{
protected: // Crear sólo a partir de serialización
	CTemplateView();
	DECLARE_DYNCREATE(CTemplateView)
	CString m_szNumero;
	CString m_szID;

	enum {
		query_contrato=1,
		query_maxcontrato,
		query_tipos, 
		query_sectores,
	};
public:
	enum{ IDD = IDD_TEMPLATE_FORM };

// Operaciones
public:

// Reemplazos
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV
	virtual void OnInitialUpdate(); // Se llama la primera vez después de la construcción

// Implementación
public:
	virtual ~CTemplateView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Funciones de asignación de mensajes generadas
protected:
	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_ENumero;
	CComboBoxXP m_CBTipo;
	CComboBoxXP m_CBSector;
	CEditXP m_EAno;
	CEditXP m_EContrato;
	CEditXP m_EVTL;
	CEditXP m_EParticipacion;
	CComboBoxXP m_CBEntidad;
	CEditXP m_EArea;
	CDateTimeCtrl m_DTInicial;
	CDateTimeCtrl m_DTFinal;
	CEditXP m_EValor;
	CEditXP m_ESMMLV;
	CEditXP m_ECertificacion;
	CEditXP m_EObjeto;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBaceptar();
	afx_msg void OnBnClickedBcancelar();

	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void Clean();
};


