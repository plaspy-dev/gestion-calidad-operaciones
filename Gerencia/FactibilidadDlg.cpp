// FactibilidadDlg.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "FactibilidadDlg.h"


// Cuadro de diálogo de CFactibilidadDlg

IMPLEMENT_DYNAMIC(CFactibilidadDlg, CDialog)

CFactibilidadDlg::CFactibilidadDlg(bool guardar, CWnd* pParent /*=NULL*/)
	: CDialog(CFactibilidadDlg::IDD, pParent)
{
	m_bGuardar=guardar;
}

CFactibilidadDlg::~CFactibilidadDlg()
{
}

void CFactibilidadDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LFACTIBILIDAD, m_LCFactiblidad);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}


BEGIN_MESSAGE_MAP(CFactibilidadDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CFactibilidadDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFactibilidadDlg::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LFACTIBILIDAD, &CFactibilidadDlg::OnNMDblclkLfactibilidad)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// Controladores de mensajes de CFactibilidadDlg

BOOL CFactibilidadDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	if(m_bGuardar) {
		SetWindowText("Guardar flujo de caja");
	}

	m_pConector= (CConector *)AfxGetMainWnd()->SendMessage(WM_QUERYCONECTOR);
	
	m_LCFactiblidad.AddColumn("Nombre");
	m_LCFactiblidad.AddColumn("Creación", CListCtrlXP::tipocol_fechahora);
	m_LCFactiblidad.AddColumn("Desde", CListCtrlXP::tipocol_fechahora);
	m_LCFactiblidad.AddColumn("Hasta", CListCtrlXP::tipocol_fechahora);
	m_LCFactiblidad.SetOrdenable(true);
	m_LCFactiblidad.Mensaje="Cargando flujos de caja";

	CQuery query("flujo_de_caja");
	query+="id";
	query+="nombre";
	query+="creacion";
	query+="desde";
	query+="hasta";
	m_pConector->Query(query.GetSelect(), query_flujos, this);

	m_ENombre.ShowWindow(m_bGuardar ? SW_NORMAL : SW_HIDE);
	if(m_bGuardar)
		m_ENombre.SetFocus();
	return TRUE;
}

void CFactibilidadDlg::OnBnClickedOk()
{
	if(m_bGuardar) {
		if(m_ENombre.Text.IsEmpty()) {
			MessageBox("Por favor ingrese un nombre para el flujo de caja");
			m_ENombre.SetFocus();
			return;
		}
		for(int i=0; i<m_LCFactiblidad.GetItemCount(); i++) {
			if(m_ENombre.Text==m_LCFactiblidad.GetItemText(i, 0)) {
				if(IDYES!=MessageBox("Ya existe un flujo de caja con ese nombre.\r¿Desea reemplazarlo?", NULL, MB_ICONQUESTION | MB_YESNOCANCEL)) {
					m_ENombre.SetFocus();
					return;
				}
				m_szID.Format("%d", m_LCFactiblidad.GetItemData(i));
			}
		}
		m_szNombre= m_ENombre.Text;
	} else {
		if(m_LCFactiblidad.SelectedIndex==-1) {
			MessageBox("Por favor seleccione un flujo de caja");
			return;
		}
		m_szID.Format("%d", m_LCFactiblidad.GetItemData(m_LCFactiblidad.SelectedIndex)); 
	}
	OnOK();
}

void CFactibilidadDlg::OnBnClickedCancel()
{
	OnCancel();
}

LRESULT CFactibilidadDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_flujos) {
				int pos= m_LCFactiblidad.AddItem(query["nombre"]);
				m_LCFactiblidad.SetItemText(pos, 1, CMyTime(query["creacion"]).GetFechaHora());
				m_LCFactiblidad.SetItemText(pos, 2, CMyTime(query["desde"]).GetFecha());
				m_LCFactiblidad.SetItemText(pos, 3, CMyTime(query["hasta"]).GetFecha());
				m_LCFactiblidad.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_flujos) {

				m_LCFactiblidad.Mensaje="No se encontraron flujos de caja";
				m_LCFactiblidad.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CFactibilidadDlg::OnNMDblclkLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(m_bGuardar) {
		m_ENombre.Text= m_LCFactiblidad.GetItemText(pNMItemActivate->iItem, 0);
	} else {
		OnBnClickedOk();
	}
	*pResult = 0;
}
