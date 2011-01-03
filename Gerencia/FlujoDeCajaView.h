#pragma once
#include "afxdtctl.h"
#include "afxwin.h"
#include "afxcmn.h"

# include "../comun/comun.h"
# include "../comun/Formulacion.h"
# include "../comun/ColorListCtrl.h"
# include "GraficarDlg.h"
# include "../comun/MFCRibbonDateTimerPicker.h"
# include "../comun/MFCRibbonEditFloat.h"

# define ID_FLUJODECAJA_TOOLBAR	1501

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
	int			m_nTotalSaldo;
	int			m_nAcumulados;

	bool		m_bEnabledSave;
	int			m_nGuardando;
	int			m_nTotalGuardando;
	enum {
		query_ingresos=1,
		query_egresos,
		query_factibilidad,
		query_varios,
		query_recursoshumanos,
		query_cuentas,
		query_guardado,
		query_guardadoitems,
		query_guardando,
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
	CMFCRibbonDateTimerPicker *m_DTDesde;
	CMFCRibbonDateTimerPicker *m_DTHasta;
	CMFCRibbonProgressBar		*m_pProgreso;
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
	void Clean();
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CMFCRibbonEditFloat *m_EOficinaCentral;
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
	afx_msg void OnBnClickedBgraficar();
	afx_msg void OnBnClickedBhistorial();
	afx_msg void OnBnClickedBguardar();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
protected:
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	void OnVacio();
	void OnUpdateFileSaveToolBar(CCmdUI *pCmdUI);
	void OnAgregarIngreso();
	void OnAgregarEgreso();
	void OnEliminar();
	void UpdateAll();
};
