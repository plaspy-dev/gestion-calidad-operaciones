// ProveedorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "ProveedorDlg.h"


// CProveedorDlg dialog

IMPLEMENT_DYNAMIC(CProveedorDlg, CDialog)

CProveedorDlg::CProveedorDlg(const CString &nombre, CConector *conector,CWnd* pParent /*=NULL*/)
	: CDialog(CProveedorDlg::IDD, pParent)
{
	m_szNombre= nombre;
	m_pConector= conector;
}

CProveedorDlg::~CProveedorDlg()
{
}

void CProveedorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_ENIT, m_ENIT);
	DDX_Control(pDX, IDC_EDIRECCION, m_EDireccion);
	DDX_Control(pDX, IDC_ETELEFONO, m_ETelefono);
	DDX_Control(pDX, IDC_CPROVEEDORDE, m_CBProveedor);
	DDX_Control(pDX, IDC_ESERVICIOS, m_EServicios);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}


BEGIN_MESSAGE_MAP(CProveedorDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CProveedorDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CProveedorDlg message handlers

BOOL CProveedorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_CBProveedor.SetItemData(m_CBProveedor.AddString("Servicios"),1);
	m_CBProveedor.SetItemData(m_CBProveedor.AddString("Bienes"),2);
	m_CBProveedor.SetItemData(m_CBProveedor.AddString("Bienes y servicios"),3);

	m_ENombre.Text= m_szNombre;
	return TRUE;
}

void CProveedorDlg::OnBnClickedOk()
{
	CString temp;
	CQuery query("proveedores");

	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "El nombre no puede estar en blanco", 2, "miscelaneos");
		return;
	}
	if(m_CBProveedor.SelectedIndex==-1) {
		SetErrorEx(&m_CBProveedor, "Debe seleccionar un tipo de proveedor.", 2, "miscelaneos");
		return;
	}

	query["nombre"]= m_ENombre.Text;
	query["servicios"]=m_EServicios.Text;
	query["nit"]=m_ENIT.Text;
	query["telefono"]=m_ETelefono.Text;
	query["direccion"]=m_EDireccion.Text;
	temp.Format("%d", m_CBProveedor.SelectedData);
	query["tipo"]= temp;

	m_pConector->Query(query.GetInsert());
	OnOK();
}
