// FiltroDlg.cpp : implementation file
//

#include "stdafx.h"
#include "comun.h"
#include "FiltroDlg.h"


// CFiltroDlg dialog

IMPLEMENT_DYNAMIC(CFiltroDlg, CResizableDialog)

CFiltroDlg::CFiltroDlg(CConector *conector, const CString &query, const CString &titulo, CWnd* pParent /*=NULL*/)
	: CResizableDialog(CFiltroDlg::IDD, pParent)
{
	m_pConector= conector;
	m_szQuery = query;
	m_szTitulo= titulo;
}

CFiltroDlg::~CFiltroDlg()
{
}

void CFiltroDlg::DoDataExchange(CDataExchange* pDX)
{
	CResizableDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LLISTADO, m_LCListado);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}


BEGIN_MESSAGE_MAP(CFiltroDlg, CResizableDialog)
	ON_BN_CLICKED(IDOK, &CFiltroDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFiltroDlg::OnBnClickedCancel)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_LLISTADO, &CFiltroDlg::OnNMDblclkLlistado)
END_MESSAGE_MAP()

CString CFiltroDlg::GetSeleccion(int columna/*=0*/) const {

	return m_saResultados[columna];
}

BOOL CFiltroDlg::OnInitDialog()
{
	AddAnchor(IDC_LLISTADO, TOP_LEFT, BOTTOM_RIGHT);
	AddAnchor(IDOK, BOTTOM_RIGHT);
	AddAnchor(IDCANCEL, BOTTOM_RIGHT);

	CResizableDialog::OnInitDialog();
	m_LCListado.Mensaje="Cargando elementos";
	m_LCListado.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	SetWindowText(m_szTitulo);
	m_pConector->Query(m_szQuery, 1, this);
	m_szTitulo.Empty();
	m_BAceptar.EnableWindow(false);
	return TRUE;
}

void CFiltroDlg::OnBnClickedOk()
{
	if(m_LCListado.SelectedIndex==-1) {
		SetErrorEx(&m_LCListado, "Por favor seleccione una opción", 2, "seleccion");
		return;
	}
	m_szTitulo= m_LCListado.GetItemText(m_LCListado.SelectedIndex, 0);
	for(int i=0; i<m_LCListado.GetColumnCount(); i++) 
		m_saResultados.Add(m_LCListado.GetItemText(m_LCListado.SelectedIndex, i));
	OnOK();
}

void CFiltroDlg::OnBnClickedCancel()
{
	OnCancel();
}

void CFiltroDlg::OnDestroy()
{
	m_pConector->KillQuery(-1, this);
	CResizableDialog::OnDestroy();
}

LRESULT CFiltroDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_TITLE:
			for(int i=0; i<query.GetColumnCount(); i++) {
				m_LCListado.AddColumn(query.GetColumna(i));
			}
			break;
		case QUERY_RESULT:
			{
				int pos= m_LCListado.AddItem("");
				for(int i=0; i<query.GetColumnCount(); i++) {
					m_LCListado.SetItemText(pos, i, query[i]);
				}
			}
			break;
		case QUERY_END:
			m_LCListado.Mensaje="No se encontraron elementos";
			m_LCListado.AutoSizeColumns();
			m_BAceptar.EnableWindow(m_LCListado.GetItemCount()>0);
			if(m_LCListado.GetItemCount()>0)
				m_LCListado.SelectedIndex=0;
			break;
	}
	return 0;
}

void CFiltroDlg::OnNMDblclkLlistado(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(m_LCListado.SelectedIndex==-1) 
		return;
	OnBnClickedOk();
	*pResult = 0;
}
