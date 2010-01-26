// FiltroFichaTecnicaDlg.cpp : implementation file
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
#include "FiltroFichaTecnicaDlg.h"


// CFiltroFichaTecnicaDlg dialog

IMPLEMENT_DYNAMIC(CFiltroFichaTecnicaDlg, CResizableDialog)

CFiltroFichaTecnicaDlg::CFiltroFichaTecnicaDlg(CConector *conector,const CString &condiciones,CWnd* pParent /*=NULL*/)
	: CResizableDialog(CFiltroFichaTecnicaDlg::IDD, pParent)
{
	m_pConector= conector;
	m_szCondiciones= condiciones;
}

CFiltroFichaTecnicaDlg::~CFiltroFichaTecnicaDlg()
{
}

void CFiltroFichaTecnicaDlg::DoDataExchange(CDataExchange* pDX)
{
	CResizableDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LCONTRATO, m_LCContratos);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}


BEGIN_MESSAGE_MAP(CFiltroFichaTecnicaDlg, CResizableDialog)
	ON_BN_CLICKED(IDOK, &CFiltroFichaTecnicaDlg::OnBnClickedOk)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_LCONTRATO, &CFiltroFichaTecnicaDlg::OnNMDblclkLcontrato)
END_MESSAGE_MAP()


// CFiltroFichaTecnicaDlg message handlers

void CFiltroFichaTecnicaDlg::OnBnClickedOk()
{
	if(m_LCContratos.SelectedIndex==-1) {
		SetErrorEx(&m_LCContratos, "Debe seleccionar un contrato", 2, "dlgfiltrofichatecnica");
		return;
	}
	m_szSeleccion=m_LCContratos.Text[m_LCContratos.SelectedIndex][0];
	OnOK();
}

BOOL CFiltroFichaTecnicaDlg::OnInitDialog()
{
	AddAnchor(IDC_LCONTRATO, TOP_LEFT, BOTTOM_RIGHT);
	AddAnchor(IDOK, BOTTOM_RIGHT);
	AddAnchor(IDCANCEL, BOTTOM_RIGHT);

	CResizableDialog::OnInitDialog();

	m_LCContratos.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	m_LCContratos.AddColumn("Consecutivo");
	m_LCContratos.AddColumn("Contrato");
	m_LCContratos.AddColumn("Objeto");
	m_LCContratos.Mensaje="Cargando contratos";
	m_LCContratos.AutoSizeColumns();

	
	CQuery query("contratos");
	query["consecutivo"]="contratos.id";
	query["codigo"]="CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	query+="objeto";
	m_pConector->Query(query.GetSelect(m_szCondiciones, "LEFT JOIN shared ON (shared.id=contratos.unidad) \
									 LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), 1, this);

	m_BAceptar.EnableWindow(false);
	return TRUE;
}

LRESULT CFiltroFichaTecnicaDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==1) {
				int pos= m_LCContratos.AddItem(query["consecutivo"]);
				m_LCContratos.SetItemText(pos, 1, query["codigo"]);
				m_LCContratos.SetItemText(pos, 2, query["objeto"]);
			}
			break;
		case THREAD_END:
			if(query.GetID()==1) {
				m_LCContratos.Mensaje="No se encontraron contratos";
				m_LCContratos.AutoSizeColumns();
				m_BAceptar.EnableWindow(m_LCContratos.GetItemCount()>0);
				if(m_LCContratos.GetItemCount()>0)
					m_LCContratos.SelectedIndex=0;
			}
			break;
	}
	return 0;
}

void CFiltroFichaTecnicaDlg::OnNMDblclkLcontrato(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1)
		OnBnClickedOk();
	*pResult = 0;
}
