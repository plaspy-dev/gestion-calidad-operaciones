// GraficarDlg.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "GraficarDlg.h"


// Cuadro de diálogo de CGraficarDlg

IMPLEMENT_DYNAMIC(CGraficarDlg, CDialog)

CGraficarDlg::CGraficarDlg(CListCtrlXP *lista, int ingresos, int egresos, CWnd* pParent /*=NULL*/)
	: CDialog(CGraficarDlg::IDD, pParent)
{
	m_pLista= lista;
	m_nIngresos= ingresos;
	m_nEgresos= egresos;

	Create(CGraficarDlg::IDD, pParent);
	ShowWindow(SW_NORMAL);
	CRect rect, prect;
	GetWindowRect(rect);
	pParent->GetWindowRect(prect);
	int ancho= rect.Width();
	int alto= rect.Height();
	rect.right= prect.right-10;
	rect.left= rect.right-ancho;
	rect.bottom= prect.bottom-10;
	rect.top= rect.bottom-alto;
	MoveWindow(rect);
}

CGraficarDlg::~CGraficarDlg()
{
}

void CGraficarDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}


BEGIN_MESSAGE_MAP(CGraficarDlg, CDialog)
	ON_WM_SIZE()
	ON_CBN_SELCHANGE(IDC_CTIPO, &CGraficarDlg::OnCbnSelchangeCtipo)
	ON_CBN_SELCHANGE(IDC_CCONTRATO, &CGraficarDlg::OnCbnSelchangeCcontrato)
END_MESSAGE_MAP()


// Controladores de mensajes de CGraficarDlg

BOOL CGraficarDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rcClient;
	GetClientRect(&rcClient);

	if (!m_SGrafica.Create(CRect(10, 50, rcClient.Width()-10, rcClient.Height() - 50), this, 1050 ))
	{
		if (!m_SGrafica.GetSafeHwnd())
		{
			AfxMessageBox("Unable to create the chart control");
			return false;
		}
	}

	m_SGrafica.ShowTooltip(false);
	m_SGrafica.SetTitle("Valores en millones");
	m_SGrafica.SetBKColor(::GetSysColor(COLOR_3DFACE));
	m_SGrafica.ShowTooltip(TRUE);

	m_CBTipo.SetItemData(m_CBTipo.AddString("Global"), 1);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Por contrato"), 2);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Saldo mensual"), 3);
	m_CBTipo.SetItemData(m_CBTipo.AddString("IVA"), 4);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Retención"), 5);
	m_CBTipo.SetItemData(m_CBTipo.AddString("ICA"), 6);

	// ingresos
	CString temp;
	for(int i=1; i<m_nIngresos; i++) {

		temp= m_pLista->GetItemText(i, 0);
		if(!temp.IsEmpty()) {
			temp= GetLeftString(temp, " (");
			if(m_CBContrato.FindStringExact(-1, temp)==-1)
				m_CBContrato.AddString(temp);
		}
	}

	//egresos 
	for(int i=m_nIngresos+4; i<m_nEgresos; i++) {

		temp= m_pLista->GetItemText(i, 0);
		if(!temp.IsEmpty()) {
			temp= GetLeftString(temp, " (");
			if(m_CBContrato.FindStringExact(-1, temp)==-1)
				m_CBContrato.AddString(temp);
		}
	}

	m_CBTipo.SelectedData= AfxGetApp()->GetProfileInt("graficar", "tipo", 1);
	m_CBContrato.SelectedIndex = AfxGetApp()->GetProfileInt("graficar", "contrato", 0);

	return TRUE;
}

void CGraficarDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	if(::IsWindow(m_SGrafica)) {

		m_SGrafica.MoveWindow(CRect(5, 50, cx-10, cy - 50));
		CRect rect;
		m_BCancelar.GetWindowRect(rect);
		ScreenToClient(rect);
		int ancho=rect.Width();
		rect.right= cx-10;
		rect.left= rect.right-ancho;
		m_BCancelar.MoveWindow(rect);
	}
}

void CGraficarDlg::Reset() {

	m_SGrafica.Reset();
	m_SGrafica.SetAutoScale(FALSE);
	m_SGrafica.ShowTooltip(false);
}

void CGraficarDlg::Ajustar() {
	
	// falta centrar
	CRect rcClient;
	CRect rect= m_SGrafica.GetRect();
	GetWindowRect(rcClient);
	rcClient.right= rcClient.left+ 	rect.Width() +22;
	MoveWindow(rcClient);
}

void CGraficarDlg::OnCbnSelchangeCtipo()
{
	if(m_CBTipo.SelectedIndex!=-1) {
		
		m_CBContrato.EnableWindow(m_CBTipo.SelectedData==2);
		AfxGetApp()->WriteProfileInt("graficar", "tipo", m_CBTipo.SelectedData);
		switch(m_CBTipo.SelectedData) {
			
			case 1:
				OnGlobal();
				break;
			case 2:
				OnCbnSelchangeCcontrato();
				break;
			case 3:
				OnSaldoMensual();
				break;
			case 4:
				OnIVA();
				break;
			case 5:
				OnRetencion();
				break;
			case 6:
				OnICA();
				break;
		}
	}
}

void CGraficarDlg::OnCbnSelchangeCcontrato()
{
	if(m_CBTipo.SelectedIndex!=-1 && m_CBTipo.SelectedData==2) {
		if(m_CBContrato.SelectedIndex!=-1) {
			AfxGetApp()->WriteProfileInt("graficar", "contrato", m_CBContrato.SelectedIndex);
			OnContrato();
		}
	}
}

void CGraficarDlg::OnGlobal() {

	Reset();
	AddBarras(m_nIngresos, m_nEgresos);
	Ajustar();
}

void CGraficarDlg::AddBarras(int fila, COLORREF color/*=RGB(255,0,0)*/) {

	CString temp;
	for(int i=4; i<m_pLista->GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		char texto[1024];
		LVCOLUMN col;

		col.pszText= texto;
		col.mask= LVCF_TEXT;
		col.cchTextMax= 1024;
		m_pLista->GetColumn(i-1, &col);
		temp= col.pszText;
		temp.SetAt(0, (char )toupper(texto[0]));

		m_SGrafica.AddBar(
			atof(CEditFloat::GetNormal(m_pLista->GetItemText(fila, i)))/1000000,
			temp.Left(3), color,true);
	}
}

void CGraficarDlg::AddBarras(int ingresos, int egresos) {

	CString temp;
	for(int i=4; i<m_pLista->GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		char texto[1024];
		LVCOLUMN col;

		col.pszText= texto;
		col.mask= LVCF_TEXT;
		col.cchTextMax= 1024;
		m_pLista->GetColumn(i-1, &col);
		temp= col.pszText;
		temp.SetAt(0, (char )toupper(texto[0]));

		if(ingresos==-1)
			m_SGrafica.AddBar(0,temp.Left(3), RGB(255,0,0), TRUE);
		else 
			m_SGrafica.AddBar(
				atof(CEditFloat::GetNormal(m_pLista->GetItemText(ingresos, i)))/1000000,
				temp.Left(3), RGB(0,0,255));

		if(egresos==-1) 
			m_SGrafica.AddBar(0,GetRightString(temp, "/"), RGB(255,0,0), TRUE);
		else 
			m_SGrafica.AddBar(
				atof(CEditFloat::GetNormal(m_pLista->GetItemText(egresos, i)))/1000000,
				GetRightString(temp, "/"), RGB(255,0,0), TRUE);

	}
}

void CGraficarDlg::OnContrato() {

	Reset();
	CString contrato;
	CString temp;
	m_CBContrato.GetLBText(m_CBContrato.SelectedIndex, contrato);
	int ingresos=-1;
	int egresos=-1;
	
	// ingresos
	for(int i=0; i<m_nIngresos; i++) {

		temp= m_pLista->GetItemText(i, 0);
		if(!temp.IsEmpty()) {
			temp= GetLeftString(temp, " (");
			if(temp==contrato) {
				ingresos=i;
				break;
			}
		}
	}

	//egresos 
	for(int i=m_nIngresos+4; i<m_nEgresos; i++) {

		temp= m_pLista->GetItemText(i, 0);
		if(!temp.IsEmpty()) {
			temp= GetLeftString(temp, " (");
			if(temp==contrato) {
				egresos= i;
				break;
			}
		}
	}

	AddBarras(ingresos, egresos);

	Ajustar();
}

void CGraficarDlg::OnSaldoMensual() {

	Reset();
	AddBarras(m_nEgresos+3,RGB(0,255,0));
	Ajustar();
}

void CGraficarDlg::OnIVA() {

	Reset();
	AddBarras(m_nEgresos-5);
	Ajustar();
}

void CGraficarDlg::OnRetencion() {

	Reset();
	AddBarras(m_nEgresos-4);
	Ajustar();
}

void CGraficarDlg::OnICA() {

	Reset();
	AddBarras(m_nEgresos-3);
	Ajustar();
}
