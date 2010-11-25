// EntidadesView.cpp : implementation file
//

#include "stdafx.h"
#include "Administrador.h"
#include "EntidadesView.h"

// CEntidadesView

IMPLEMENT_DYNCREATE(CEntidadesView, CFormViewOrganizationExample17)

CEntidadesView::CEntidadesView()
	: CFormViewOrganizationExample17(CEntidadesView::IDD)
{
	m_dwCurrentID=0;
}

CEntidadesView::~CEntidadesView()
{
}

void CEntidadesView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LENTIDADES, m_LCEntidades);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_EDIRECCIO, m_EDireccion);
	DDX_Control(pDX, IDC_ETELEFONO, m_ETelefono);
	DDX_Control(pDX, IDC_EFAX, m_EFax);
	DDX_Control(pDX, IDC_ECONTACTO, m_EContacto);
	DDX_Control(pDX, IDC_ENIT, m_ENit);
}

BEGIN_MESSAGE_MAP(CEntidadesView, CFormViewOrganizationExample17)
	ON_NOTIFY(NM_DBLCLK, IDC_LENTIDADES, &CEntidadesView::OnNMDblclkLentidades)
	ON_NOTIFY(NM_RCLICK, IDC_LENTIDADES, &CEntidadesView::OnNMRClickLentidades)
	ON_BN_CLICKED(IDOK, &CEntidadesView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CEntidadesView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(3000, OnEditar)
	ON_COMMAND(3001, OnEliminar)
END_MESSAGE_MAP()


// CEntidadesView diagnostics

#ifdef _DEBUG
void CEntidadesView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CEntidadesView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CEntidadesView message handlers

void CEntidadesView::OnInitialUpdate()
{
	AddAnchor(IDC_LENTIDADES,TOP_LEFT,CSize(100,100));
	AddAnchor(IDC_ENOMBRE, BOTTOM_LEFT);
	AddAnchor(IDC_SNOMBRE, BOTTOM_LEFT);
	AddAnchor(IDC_ENIT, BOTTOM_LEFT);
	AddAnchor(IDC_EDIRECCIO, BOTTOM_LEFT);
	AddAnchor(IDC_ETELEFONO, BOTTOM_LEFT);
	AddAnchor(IDC_EFAX, BOTTOM_LEFT);
	AddAnchor(IDC_ECONTACTO, BOTTOM_LEFT);
	AddAnchor(IDC_SNIT, BOTTOM_LEFT);
	AddAnchor(IDC_STELEFONO, BOTTOM_LEFT);
	AddAnchor(IDC_SDIRECCION, BOTTOM_LEFT);
	AddAnchor(IDC_SFAX, BOTTOM_LEFT);
	AddAnchor(IDC_SCONTACTO, BOTTOM_LEFT);

	AddAnchor(IDOK, BOTTOM_RIGHT);
	AddAnchor(IDCANCEL, BOTTOM_RIGHT);

	CFormViewOrganizationExample17::OnInitialUpdate();

	GetDocument()->SetTitle("Entidades");

	m_LCEntidades.AddColumn("Entidad");
	m_LCEntidades.AddColumn("NIT");
	m_LCEntidades.AddColumn("Dirección");
	m_LCEntidades.AddColumn("Teléfono");
	m_LCEntidades.AddColumn("Fax");
	m_LCEntidades.AddColumn("Contacto");

	m_LCEntidades.SetOrdenable(true);

	CQuery query("entidades");
	query+="id";
	query+="nombre";
	query+="nit";
	query+="direccion";
	query+="telefono";
	query+="fax";
	query+="contacto";
	m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_entidades, this);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

LRESULT CEntidadesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage mess(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(mess.GetID()==query_entidades) {
				int pos= m_LCEntidades.AddItem(mess["nombre"]);
				m_LCEntidades.SetItemData(pos, atoi(mess["id"]));
				m_LCEntidades.SetItemText(pos, 1, mess["nit"]);
				m_LCEntidades.SetItemText(pos, 2, mess["direccion"]);
				m_LCEntidades.SetItemText(pos, 3, mess["telefono"]);
				m_LCEntidades.SetItemText(pos, 4, mess["fax"]);
				m_LCEntidades.SetItemText(pos, 5, mess["contacto"]);
			} else if(mess.GetID()==query_insertar) {
				m_pConector->Query(InsertModification(mess[0]));
				for(int i=0; i<m_LCEntidades.GetItemCount(); i++) {
					if(m_LCEntidades.GetItemData(i)==0) {
						m_LCEntidades.SetItemData(i,atoi(mess[0]));
						break;
					}
				}
			}
			break;
		case THREAD_END:
			if(mess.GetID()==query_entidades) {
				m_LCEntidades.Mensaje="No se encontraron entidades";
				m_LCEntidades.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CEntidadesView::OnEditar() {

	if(m_LCEntidades.SelectedIndex==-1)
		return;
	int index=m_LCEntidades.SelectedIndex;
	m_dwCurrentID= m_LCEntidades.GetItemData(index);
	m_ENombre.Text= m_LCEntidades.GetItemText(index, 0);
	m_ENit.Text= m_LCEntidades.GetItemText(index, 1);
	m_EDireccion.Text= m_LCEntidades.GetItemText(index, 2);
	m_ETelefono.Text= m_LCEntidades.GetItemText(index, 3);
	m_EFax.Text= m_LCEntidades.GetItemText(index, 4);
	m_EContacto.Text= m_LCEntidades.GetItemText(index, 5);

	m_BAceptar.SetWindowText("Editar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
	m_ENombre.SetFocus();
	CString temp;
	temp.Format("%d", m_dwCurrentID);
	SetModificacion(temp);
}

void CEntidadesView::OnEliminar() {

	if(!m_pUsuario3->CanDelete(this)) 
		return;
	if(m_LCEntidades.SelectedIndex==-1)
		return;
	CString temp;
	if(m_LCEntidades.GetSelectedCount()==1) 
		temp= "¿Esta seguro de eliminar '"  +  m_LCEntidades.GetItemText(m_LCEntidades.SelectedIndex, 0) + "'?"; 
	else temp.Format("¿Esta seguro de eliminar los %d elementos seleccionados?",m_LCEntidades.GetSelectedCount());
	if(MessageBox(temp, NULL, MB_ICONQUESTION | MB_YESNO)==IDYES) {
		CWaitCursor wait;
		while(m_LCEntidades.SelectedIndex!=-1) {
			temp.Format("UPDATE entidades SET estado=-1 WHERE id='%d'", m_LCEntidades.GetItemData(m_LCEntidades.SelectedIndex));
			m_pConector->Query(temp);
			temp.Format("%d", m_LCEntidades.GetItemData(m_LCEntidades.SelectedIndex));
			m_pConector->Query(InsertModification(temp));
			m_LCEntidades.DeleteItem(m_LCEntidades.SelectedIndex);
		}
	}
}

void CEntidadesView::OnNMDblclkLentidades(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = (LPNMITEMACTIVATE)pNMHDR;
	OnEditar();
	*pResult = 0;
}

void CEntidadesView::OnNMRClickLentidades(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = (LPNMITEMACTIVATE)pNMHDR;
	if(pNMItemActivate->iItem==-1)
		return;
	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 3000, "Editar");
	menu.AppendMenu(MF_STRING, 3001, "Eliminar");
	menu.SetDefaultItem(3000, FALSE);

	POINT point;
    GetCursorPos( &point );
	menu.TrackPopupMenu( TPM_LEFTALIGN|TPM_RIGHTBUTTON, point.x, point.y, this);
	*pResult = 0;
}

void CEntidadesView::OnBnClickedOk()
{
	CString temp;
	CQuery query("entidades");

	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "El nombre no puede estar en blanco", 2, "miscelaneos");
		return;
	}

	query["nombre"]= m_ENombre.Text;
	query["nit"]= m_ENit.Text;
	query["telefono"]= m_ETelefono.Text;
	query["direccion"]= m_EDireccion.Text;
	query["fax"]= m_EFax.Text;
	query["contacto"]= m_EContacto.Text;
	
	int pos;
	if(m_dwCurrentID) {
		for(int i=0; i<m_LCEntidades.GetItemCount(); i++) {
			if(m_LCEntidades.GetItemData(i)==m_dwCurrentID) {
				pos=i;
				break;
			}
		}
		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		temp.Format("%d", m_dwCurrentID);
		m_pConector->Query(InsertModification(temp));
	} else {
		pos= m_LCEntidades.AddItem("");
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	}
	m_LCEntidades.SetItemText(pos, 0, m_ENombre.Text);
	m_LCEntidades.SetItemText(pos, 1, m_ENit.Text);
	m_LCEntidades.SetItemText(pos, 2, m_EDireccion.Text);
	m_LCEntidades.SetItemText(pos, 3, m_ETelefono.Text);
	m_LCEntidades.SetItemText(pos, 4, m_EFax.Text);
	m_LCEntidades.SetItemText(pos, 5, m_EContacto.Text);

	m_LCEntidades.AutoSizeColumns();
	OnBnClickedCancel();
}

void CEntidadesView::OnBnClickedCancel()
{
	m_dwCurrentID=0;
	m_ENombre.Text="";
	m_ENit.Text="";
	m_EContacto.Text="";
	m_ETelefono.Text="";
	m_EDireccion.Text="";
	m_EFax.Text="";
	m_BAceptar.SetWindowText("Nuevo");
	m_ENombre.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}
