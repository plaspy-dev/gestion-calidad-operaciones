#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// Vista de formulario de CEncuestaDeSatisfaccionDelClienteView

class CEncuestaDeSatisfaccionDelClienteView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CEncuestaDeSatisfaccionDelClienteView)
	CCalidadPrint	*m_pFormViewPrint;
	CString m_szOldNumero;
	CString m_szCurrentID;
	CStringArray m_saAspectos;
protected:
	CEncuestaDeSatisfaccionDelClienteView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CEncuestaDeSatisfaccionDelClienteView();
	enum {
		query_encuesta=1,
		query_numero,
		query_aspectos,
		query_aspectosevaluacion,
	};
public:
	enum { IDD = IDD_ENCUESTADESATISFACCIONDELCLIENTEVIEW };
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
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_EEncuestador;
	CEditXP m_EEntidad;
	CEditXP m_EFuncionario;
	CEditXP m_ECargo;
	CListCtrlSize m_LCAspectos;
	CButtonXP m_BMAs;
	CButtonXP m_BMenos;
	CEditXP m_EFortalezas;
	CEditXP m_EDebilidades;
	CEditXP m_ESugerencias;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnEnKillfocusEnumero();
	CButtonXP m_BFiltrar;
	afx_msg void OnBnClickedBfiltrar();
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
	afx_msg void OnLvnKeydownLaspectos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLaspectos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDestroy();
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	CButtonXP m_BIr;
	void OnEditar();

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
};


