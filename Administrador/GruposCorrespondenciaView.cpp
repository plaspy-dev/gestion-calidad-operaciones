// GruposCorrespondenciaView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Administrador.h"
#include "GruposCorrespondenciaView.h"
# include "../comun/comun.h"

// CGruposCorrespondenciaView

IMPLEMENT_DYNCREATE(CGruposCorrespondenciaView, CFormViewOrganizationExample17)

IMPLEMENT_DYNCREATE(CGruposActasView, CGruposCorrespondenciaView)

CGruposCorrespondenciaView::CGruposCorrespondenciaView()
	: CFormViewOrganizationExample17(CGruposCorrespondenciaView::IDD)
{
	m_szTabla= "grupo_correspondencia";
	m_szTitulo= "Grupos Correspondencia";
	m_dwCurrentID=0;
	m_dwContrato=-1;
}

CGruposCorrespondenciaView::~CGruposCorrespondenciaView()
{
}

void CGruposCorrespondenciaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LCONTRATO, m_LCContrato);
	DDX_Control(pDX, IDC_LELEMENTOS, m_LCGrupos);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_EDescripcion);
	DDX_Control(pDX, IDC_BACEPTAR, m_BAceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelar);
}

BEGIN_MESSAGE_MAP(CGruposCorrespondenciaView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDC_BACEPTAR, &CGruposCorrespondenciaView::OnBnClickedBaceptar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CGruposCorrespondenciaView::OnBnClickedBcancelar)
	ON_NOTIFY(NM_DBLCLK, IDC_LELEMENTOS, &CGruposCorrespondenciaView::OnNMDblclkLelementos)
	ON_NOTIFY(NM_RCLICK, IDC_LELEMENTOS, &CGruposCorrespondenciaView::OnNMRClickLelementos)
	ON_COMMAND(2000, OnClickTipo)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(3000, OnEditar)
	ON_COMMAND(3001, OnEliminar)
	ON_NOTIFY(NM_DBLCLK, IDC_LCONTRATO, &CGruposCorrespondenciaView::OnNMDblclkLcontrato)
	ON_NOTIFY(NM_RCLICK, IDC_LCONTRATO, &CGruposCorrespondenciaView::OnNMRClickLcontrato)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LELEMENTOS, &CGruposCorrespondenciaView::OnLvnKeydownLelementos)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
END_MESSAGE_MAP()


// Diagnósticos de CGruposCorrespondenciaView

#ifdef _DEBUG
void CGruposCorrespondenciaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CGruposCorrespondenciaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CGruposCorrespondenciaView

void CGruposCorrespondenciaView::OnInitialUpdate()
{
	AddAnchor(IDC_LCONTRATO,TOP_LEFT,CSize(-1, 100));
	AddAnchor(IDC_LELEMENTOS,TOP_LEFT, CSize(100,100));
	AddAnchor(IDC_ENOMBRE, BOTTOM_LEFT);
	AddAnchor(IDC_EDESCRIPCION, BOTTOM_LEFT);
	AddAnchor(IDC_SNOMBRE, BOTTOM_LEFT);
	AddAnchor(IDC_SDESCRIPCION, BOTTOM_LEFT);
	AddAnchor(IDC_BCANCELAR, BOTTOM_RIGHT);
	AddAnchor(IDC_BACEPTAR, BOTTOM_RIGHT);

	CFormViewOrganizationExample17::OnInitialUpdate();

	GetDocument()->SetTitle(m_szTitulo);
	
	m_LCContrato.AddColumn("Contrato");
	
	m_LCGrupos.AddColumn("Nombre");
	m_LCGrupos.AddColumn("Descripción");
	m_LCGrupos.AutoSizeColumns();
	m_LCGrupos.SetOrdenable(true);

	OnUpdateContratos(0,0);
}

LRESULT CGruposCorrespondenciaView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_LCContrato.DeleteAllItems();
	m_LCContrato.AddItem("Oficina Central");
	m_LCContrato.SelectedIndex=0;

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);

	OnClickTipo();
	return 0;
}

void CGruposCorrespondenciaView::OnBnClickedBaceptar()
{
	CQuery query(m_szTabla);
	if(m_ENombre.Text.IsEmpty()) {
		SetError("El nombre no puede estar en blanco",&m_ENombre, 2);
		return;
	}
	query["nombre"]= m_ENombre.Text;
	query["descripcion"]= m_EDescripcion.Text;
	CString temp;
	temp.Format("%d", m_dwContrato);
	query["contrato"]=temp;
	int pos;
	if(m_dwCurrentID) {
		for(int i=0; i<m_LCGrupos.GetItemCount(); i++) {
			if(m_LCGrupos.GetItemData(i)==m_dwCurrentID) {
				pos=i;
				break;
			}
		}
		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		temp.Format("%d", m_dwCurrentID);
		m_pConector->Query(InsertModification(temp));
	} else {
		pos= m_LCGrupos.AddItem("");
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	}
	m_LCGrupos.SetItemText(pos, 0, m_ENombre.Text);
	m_LCGrupos.SetItemText(pos, 1, m_EDescripcion.Text);
	OnBnClickedBcancelar();
}

void CGruposCorrespondenciaView::OnBnClickedBcancelar()
{
	m_dwCurrentID=0;
	m_ENombre.Text="";
	m_EDescripcion.Text="";
	m_BAceptar.SetWindowText("Nuevo");
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_ENombre.SetFocus();
}

void CGruposCorrespondenciaView::OnEliminar() {

	if(!m_pUsuario3->CanDelete(this)) 
		return;
	if(m_LCGrupos.SelectedIndex==-1)
		return;
	CString temp;
	if(m_LCGrupos.GetSelectedCount()==1) 
		temp= "¿Esta seguro de eliminar '"  +  m_LCGrupos.GetItemText(m_LCGrupos.SelectedIndex, 0) + "'?"; 
	else temp.Format("¿Esta seguro de eliminar los %d elementos seleccionados?",m_LCGrupos.GetSelectedCount());
	if(MessageBox(temp, NULL, MB_ICONQUESTION | MB_YESNO)==IDYES) {
		CWaitCursor wait;
		while(m_LCGrupos.SelectedIndex!=-1) {
			temp.Format("UPDATE "+ m_szTabla + " SET estado=-1 WHERE id='%d'", m_LCGrupos.GetItemData(m_LCGrupos.SelectedIndex));
			m_pConector->Query(temp);
			temp.Format("%d", m_LCGrupos.GetItemData(m_LCGrupos.SelectedIndex));
			m_pConector->Query(InsertModification(temp));
			m_LCGrupos.DeleteItem(m_LCGrupos.SelectedIndex);
		}
	}
}

void CGruposCorrespondenciaView::OnEditar() {

	if(m_LCGrupos.SelectedIndex==-1)
		return;
	int index=m_LCGrupos.SelectedIndex;
	m_dwCurrentID= m_LCGrupos.GetItemData(index);
	m_ENombre.Text= m_LCGrupos.GetItemText(index, 0);
	m_EDescripcion.Text= m_LCGrupos.GetItemText(index, 1);
	m_BAceptar.SetWindowText("Editar");
	m_ENombre.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
	CString temp;
	temp.Format("%d", m_dwCurrentID);
	SetModificacion(temp);
}

void CGruposCorrespondenciaView::OnNMDblclkLelementos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CGruposCorrespondenciaView::OnNMRClickLelementos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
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

LRESULT CGruposCorrespondenciaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_elementos) {
				int pos= m_LCGrupos.AddItem(query["nombre"]);
				m_LCGrupos.SetItemText(pos, 1, query["descripcion"]);
				m_LCGrupos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_insertar) {
				m_pConector->Query(InsertModification(query[0]));
				for(int i=0; i<m_LCGrupos.GetItemCount(); i++) {
					if(m_LCGrupos.GetItemData(i)==0) {
						m_LCGrupos.SetItemData(i, atoi(query[0]));
						break;
					}
				}
			} else if(query.GetID()==query_contratos) {
				m_LCContrato.SetItemData(m_LCContrato.AddItem(query["codigo"]), atoi(query["id"]));
			} 
			break;
		case THREAD_END:
			if(query.GetID()==query_elementos) {
				for(int i=0; i<m_LCContrato.GetItemCount(); i++) {
					if(m_LCContrato.GetItemData(i)==m_dwContrato) {
						m_LCGrupos.Mensaje="No se encontraron grupos de '" + m_LCContrato.GetItemText(i,0) + "'";
						m_LCGrupos.AutoSizeColumns();
						break;
					}
				}
			} else if(query.GetID()==query_contratos) {
				m_LCContrato.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CGruposCorrespondenciaView::OnClickTipo() {

	if(m_LCContrato.SelectedIndex==-1)
		return;
	DWORD_PTR tipo=m_LCContrato.GetItemData(m_LCContrato.SelectedIndex);
	if(tipo==m_dwContrato)
		return;
	m_dwContrato= tipo;
	OnBnClickedBcancelar();
	m_LCGrupos.DeleteAllItems();

	GetDocument()->SetTitle(m_szTitulo + " - " + m_LCContrato.GetItemText(m_LCContrato.SelectedIndex,0));
	m_LCGrupos.Mensaje="Cargando '" + m_LCContrato.GetItemText(m_LCContrato.SelectedIndex,0) + "'";

	CQuery query(m_szTabla);
	query+="id";
	query+="nombre";
	query+="descripcion";

	CString temp;
	temp.Format("contrato='%d' AND (estado IS NULL OR estado!=-1)", m_dwContrato);
	m_pConector->Query(query.GetSelect(temp), query_elementos, this);
}
void CGruposCorrespondenciaView::OnNMDblclkLcontrato(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	OnClickTipo();
	*pResult = 0;
}

void CGruposCorrespondenciaView::OnNMRClickLcontrato(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem==-1)
		return;
	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 2000, "Abrir");
	menu.SetDefaultItem(2000, FALSE);

	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu( TPM_LEFTALIGN|TPM_RIGHTBUTTON, point.x, point.y, this);
	*pResult = 0;
}

void CGruposCorrespondenciaView::OnLvnKeydownLelementos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE)
		OnEliminar();
	*pResult = 0;
}
