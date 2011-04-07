#pragma once
# include "../comun/FormViewOrganizationExample17.h"
#include "afxwin.h"


// Vista de formulario de CVerificacionDePresupuestoView

class CVerificacionDePresupuestoView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CVerificacionDePresupuestoView)

	CTreeListPrint	*m_pFormViewPrint;
	int m_nTotalIngresos;
	int m_nTotalEgresos;
	int m_nTotalSaldo;
	int m_nAcumulados;
	int m_nCuentas;
	bool	m_bCanSave;
protected:
	CVerificacionDePresupuestoView();           // Constructor protegido utilizado por la creación dinámica
	virtual ~CVerificacionDePresupuestoView();
	CMiscelaneosEx	m_pFlujos;
	HTREELISTITEM m_HTLIEgresos;
	HTREELISTITEM m_HTLIIVA;
	HTREELISTITEM m_HTLIRetencion;
	HTREELISTITEM m_HTLIICA;
	CUIntArray		m_uaLimpios;

public:
	enum { IDD = IDD_VERIFICACIONDEPRESUPUESTOVIEW };
	enum {
		query_flujos=1,
		query_guardado,
		query_guardadoitems,
		query_movimientos,
		query_cuentas,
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
	CComboBoxXP m_CBFlujo;
	CButtonXP m_BOK;
	CTreeListCtrl	m_TLResultados;
	afx_msg void OnBnClickedOk();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	HTREELISTITEM GetFila(const int fila);
	int AddFecha(const CString &fecha);	
	HTREELISTITEM GetContrato(const CString &contrato, HTREELISTITEM desde=NULL);
	inline void SetValor(HTREELISTITEM item, int col, double valor, bool ingreso);
	void Resumen(HTREELISTITEM padre, int col, bool ingreso);
	void CalcularTotalIngresosBrutos();
	void AgregarTotales(HTREELISTITEM fila, HTREELISTITEM desde, bool ingreso=true);
	void AgregarPromedios(HTREELISTITEM fila, HTREELISTITEM desde, bool ingreso);
	void AgregarAcumulados(HTREELISTITEM total, HTREELISTITEM acumulados, bool ingreso=true);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs();
	void OnFileSendMail();
	void OnFileSendMailRange();
	bool Guardar(const CString &archivo, bool showfile);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	bool CanChilds(int indice);
};


