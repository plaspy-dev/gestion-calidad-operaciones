#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
#include "afxcmn.h"



// Vista de formulario de CPrestacionDeServiciosView

class CPrestacionDeServiciosView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CPrestacionDeServiciosView)
	CString		m_szOldTime;
	CString		m_szCurrentID;
	CCalidadPrint	*m_pFormViewPrint;
	CMiscelaneosEx	m_pContratos;
	CMapPtrToPtr	m_pFactibilidad;
	enum {
		query_nomina=1,
		query_empleados,
		query_antigua,
		query_contratos,
		query_factibilidad,
	};
protected:
	CPrestacionDeServiciosView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CPrestacionDeServiciosView();

public:
	enum { IDD = IDD_PRESTACIONDESERVICIOSVIEW };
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
	CDateTimeCtrl m_DTFecha;
	CButtonXP m_BIr;
	CButtonXP m_BFiltrar;
	CListCtrlSize m_LCPrestadores;
	CButtonXP m_BMas;
	CButtonXP m_BMenos;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;
	afx_msg void OnNMKillfocusDfecha(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBfiltro();
	afx_msg void OnNMRClickLprestacion(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBmas();
	afx_msg void OnBnClickedBmenos();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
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
	afx_msg void OnLvnKeydownLprestacion(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBnueva();
	void OnEditar();
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnLvnBeginlabeleditLprestacion(NMHDR *pNMHDR, LRESULT *pResult);
	bool FillFactiblidad(int fila);
};


