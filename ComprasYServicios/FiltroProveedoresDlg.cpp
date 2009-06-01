// FiltroProveedoresDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "FiltroProveedoresDlg.h"


// CFiltroProveedoresDlg dialog

IMPLEMENT_DYNAMIC(CFiltroProveedoresDlg, CResizableDialog)

CFiltroProveedoresDlg::CFiltroProveedoresDlg(CConector *conector,DWORD_PTR proveedor,CWnd* pParent /*=NULL*/)
	: CResizableDialog(CFiltroProveedoresDlg::IDD, pParent)
{
	m_pConector= conector;
	m_dwProveedor=proveedor;
}

CFiltroProveedoresDlg::~CFiltroProveedoresDlg()
{
}

void CFiltroProveedoresDlg::DoDataExchange(CDataExchange* pDX)
{
	CResizableDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LPROVEEDORES, m_LCProveedores);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}


BEGIN_MESSAGE_MAP(CFiltroProveedoresDlg, CResizableDialog)
	ON_BN_CLICKED(IDOK, &CFiltroProveedoresDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFiltroProveedoresDlg::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_LPROVEEDORES, &CFiltroProveedoresDlg::OnNMDblclkLcontrato)
END_MESSAGE_MAP()


// CFiltroProveedoresDlg message handlers

BOOL CFiltroProveedoresDlg::OnInitDialog()
{
	AddAnchor(IDC_LPROVEEDORES, TOP_LEFT, BOTTOM_RIGHT);
	AddAnchor(IDOK, BOTTOM_RIGHT);
	AddAnchor(IDCANCEL, BOTTOM_RIGHT);
	CResizableDialog::OnInitDialog();
	
	m_LCProveedores.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCProveedores.AddColumn("Número");
	m_LCProveedores.AddColumn("Proveedor");
	m_LCProveedores.AddColumn("Desde");
	m_LCProveedores.AddColumn("Hasta");
	m_LCProveedores.Mensaje="Cargando evaluaciones";
	m_LCProveedores.AutoSizeColumns();

	CString temp;
	temp.Format("proveedor='%d'", m_dwProveedor);

	CQuery query("evaluacion_proveedor");
	
	query["id"]="evaluacion_proveedor.id";
	query["proveedor"]="proveedores.nombre";
	query+="desde";
	query+="hasta";
	
	m_pConector->Query(query.GetSelect(temp, "LEFT JOIN proveedores ON (proveedores.id=evaluacion_proveedor.proveedor)"), 1, this);

	m_BAceptar.EnableWindow(false);

	return TRUE;
}

void CFiltroProveedoresDlg::OnBnClickedOk()
{
	if(m_LCProveedores.SelectedIndex==-1) {
		SetErrorEx(&m_LCProveedores, "Debe seleccionar una evaluación", 2, "dlgfiltroevaluacionproveedores");
		return;
	}
	m_szSeleccion=m_LCProveedores.Text[m_LCProveedores.SelectedIndex][0];
	OnOK();
}

void CFiltroProveedoresDlg::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}

LRESULT CFiltroProveedoresDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==1) {
				CMyTime tiempo;

				int pos= m_LCProveedores.AddItem(query["id"]);
				m_LCProveedores.SetItemText(pos, 1, query["proveedor"]);
				tiempo.SetStringDateTime(query["desde"]);
				m_LCProveedores.SetItemText(pos, 2, tiempo.GetFecha());
				tiempo.SetStringDateTime(query["hasta"]);
				m_LCProveedores.SetItemText(pos, 3, tiempo.GetFecha());
			}
			break;
		case THREAD_END:
			if(query.GetID()==1) {
				m_LCProveedores.Mensaje="No se encontraron evaluaciones";
				m_LCProveedores.AutoSizeColumns();
				m_BAceptar.EnableWindow(m_LCProveedores.GetItemCount()>0);
				if(m_LCProveedores.GetItemCount()>0)
					m_LCProveedores.SelectedIndex=0;
			}
			break;
	}
	return 0;
}

void CFiltroProveedoresDlg::OnNMDblclkLcontrato(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1)
		OnBnClickedOk();
	*pResult = 0;
}