#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
#include "afxcmn.h"

# include "../comun/comun.h"
# include "../comun/Formulacion.h"
# include "../comun/ColorListCtrl.h"
# include "GraficarDlg.h"

// Vista de formulario de CFlujoDeCajaView

class CFlujoDeCajaView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CFlujoDeCajaView)
	CListDemoViewPrint	*m_pFormViewPrint;
	CFormulacion	*m_pFormulacion;
	CGraficarDlg	*m_pGraficar;

protected:
	CFlujoDeCajaView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CFlujoDeCajaView();
	CMiscelaneosEx		m_pTotales;
	CMiscelaneosEx		m_pFechas;
	CString		m_szCurrentContrato;
	int			m_nCurrentPos;
	int			m_nMeses;
	int			m_nTotalIngresos;
	int			m_nIngresosAcumulados;
	int			m_nTotalEgresos;
	int			m_nEgresosAcumulados;
	enum {
		query_ingresos=1,
		query_egresos,
		query_factibilidad,
		query_varios,
		query_recursoshumanos,
		query_cuentas
	};
public:
	enum { IDD = IDD_FLUJODECAJAVIEW };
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
	CDateTimeCtrl m_DTDesde;
	CDateTimeCtrl m_DTHasta;
	CButtonXP m_BGenerar;
	CColorListCtrl m_LCResultados;
	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedButton1();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	void BuildColumns(CMyTime desde, CMyTime hasta);
	void AddMonth(CMyTime fecha);
	int FindContrato(DWORD id);
	int FindContrato(const CString &contrato);
	void RestoreTittle();
	int FindColumna(CMyTime fecha);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs();
	void OnFileSendMail();
	void OnFileSendMailRange();
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CEditFloat m_EOficinaCentral;
	afx_msg void OnDestroy();
	void AddFila(int fila, double retencion, bool ingreso=true);
	void AgregarTotales(int fila, int desde, bool ingreso=true);
	void AgregarPromedios(int fila, int desde);
	void AgregarAcumulados(int total, int acumulados, bool ingreso=true);
	int AddContrato(const CString &contrato);
	void AddOficinaCentral();
	void AddEgreso(const CString &egreso, int columna);
	void SetItemText(int fila, int columna, const CString &texto);
	afx_msg void OnLvnEndlabeleditLresultado(NMHDR *pNMHDR, LRESULT *pResult);
	CButton m_BGraficar;
	afx_msg void OnBnClickedBgraficar();
};


