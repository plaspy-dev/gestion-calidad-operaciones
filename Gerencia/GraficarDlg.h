#pragma once
#include "afxwin.h"
# include "../comun/BarChart.h"
# define COLUMNAS_MENSUALES	7

// Cuadro de diálogo de CGraficarDlg

class CGraficarDlg : public CDialog
{
	DECLARE_DYNAMIC(CGraficarDlg)
	CListCtrlXP *m_pLista;
	int m_nIngresos;
	int m_nEgresos;
public:
	CGraficarDlg(CListCtrlXP *lista, int ingresos, int egresos, CWnd* pParent = NULL);   // Constructor estándar
	virtual ~CGraficarDlg();

// Datos del cuadro de diálogo
	enum { IDD = IDD_GRAFICARDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	CBarChart m_SGrafica;
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	CComboBoxXP m_CBTipo;
	CComboBoxXP m_CBContrato;
	CButtonXP m_BCancelar;
	afx_msg void OnCbnSelchangeCtipo();
	afx_msg void OnCbnSelchangeCcontrato();
	void OnGlobal();
	void OnContrato();
	void OnSaldoMensual();
	void OnIVA();
	void OnRetencion();
	void OnICA();
	void Reset();
	void Ajustar();
	void AddBarras(int ingresos, int egresos);
	void AddBarras(int fila, COLORREF color=RGB(255,0,0));
};
