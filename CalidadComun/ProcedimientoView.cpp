// ProcedimientoView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "CalidadComun.h"
#include "ProcedimientoView.h"
# include "../comun/comun.h"

// CProcedimientoView

IMPLEMENT_DYNCREATE(CProcedimientoView, CFormViewOrganizationExample17)

CProcedimientoView::CProcedimientoView()
	: CFormViewOrganizationExample17(CProcedimientoView::IDD)
{
	m_bModificado=false;
}

CProcedimientoView::~CProcedimientoView()
{
}

void CProcedimientoView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMAS, m_BAdd);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_SEDITAR, m_SEditar);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_EDescripcion);
	DDX_Control(pDX, IDC_BEXAMINAR, m_BArchivo);
	DDX_Control(pDX, IDC_SARCHIVO, m_LCArchivo);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}

BEGIN_MESSAGE_MAP(CProcedimientoView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDC_BMAS, &CProcedimientoView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CProcedimientoView::OnBnClickedBmenos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CProcedimientoView::OnNMDblclkLdocumentos)
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CProcedimientoView::OnNMRClickLdocumentos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LDOCUMENTOS, &CProcedimientoView::OnLvnKeydownLdocumentos)
	ON_BN_CLICKED(IDOK, &CProcedimientoView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CProcedimientoView::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BEXAMINAR, &CProcedimientoView::OnBnClickedBexaminar)
	ON_COMMAND(3001, &CProcedimientoView::OnBnClickedBmenos)
	ON_COMMAND(3000, OnEditar)
	ON_COMMAND(3002, OnVer)
	ON_WM_DESTROY()
	ON_STN_CLICKED(IDC_SARCHIVO, &CProcedimientoView::OnStnClickedSarchivo)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// Diagnósticos de CProcedimientoView

#ifdef _DEBUG
void CProcedimientoView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CProcedimientoView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CProcedimientoView

void CProcedimientoView::OnInitialUpdate()
{
	AddAnchor(IDC_LDOCUMENTOS, TOP_LEFT, BOTTOM_RIGHT);
	AddAnchor(IDC_BMAS, BOTTOM_RIGHT);
	AddAnchor(IDC_BMENOS, BOTTOM_RIGHT);
	AddAnchor(IDC_SEDITAR, BOTTOM_LEFT);
	AddAnchor(IDC_SNOMBRE, BOTTOM_LEFT);
	AddAnchor(IDC_ENOMBRE, BOTTOM_LEFT);
	AddAnchor(IDC_SDESCRIPCION, BOTTOM_LEFT);
	AddAnchor(IDC_EDESCRIPCION, BOTTOM_LEFT);
	AddAnchor(IDC_SARCHIVOLABEL, BOTTOM_LEFT);
	AddAnchor(IDC_BEXAMINAR, BOTTOM_LEFT);
	AddAnchor(IDOK, BOTTOM_RIGHT);
	AddAnchor(IDCANCEL, BOTTOM_RIGHT);
	AddAnchor(IDC_SFIN, BOTTOM_RIGHT);
	AddAnchor(IDC_SARCHIVO, BOTTOM_LEFT);

	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Procedimientos");

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCDocumentos.SetImageList(&m_imageList2, LVSIL_SMALL);

	m_LCDocumentos.AddColumn("Nombre");
	m_LCDocumentos.AddColumn("Descripción");
	m_LCDocumentos.AutoSizeColumns();

	m_LCArchivo.m_bDefaultClickProcess=true;
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_BAdd.EnableWindow(m_pUsuario3->CanInsert(this));
	m_BMenos.EnableWindow(m_pUsuario3->CanDelete(this));
	m_SEditar.SetNextSectionId(IDC_SFIN);
	m_SEditar.SetResizeParent(false);

	if(m_pUsuario3->CanInsert(this) || m_pUsuario3->CanUpdate(this)) {
	} else {
		m_SEditar.Collapse();
		m_SEditar.EnableWindow(false);
	}

	OnBnClickedCancel();
	m_LCDocumentos.Mensaje="Cargando procedimientos";

	CQuery query("procedimientos");

	query+="id";
	query+="nombre";
	query+="nombre_archivo";
	query+="descripcion";

	m_pConector->Query(query.GetSelect("proceso='" + m_szProceso + "'"), query_archivos, this);
}

void CProcedimientoView::OnBnClickedBmas()
{
	m_SEditar.Uncollapse();
	OnBnClickedCancel();
	SetError("Listo", &m_ENombre);
}

LRESULT CProcedimientoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_archivos) {
				
				int pos= m_LCDocumentos.AddItem(query["nombre"]);
				m_LCDocumentos.SetItemText(pos, 1, query["descripcion"]);
				CArchivosID *archivos= new CArchivosID(atoi(query["id"]));
				archivos->m_szUbicacion= query["nombre"];
				archivos->m_szArchivo= query["nombre_archivo"];
				archivos->m_szDocumento= query["descripcion"];
				m_LCDocumentos.SetItemData(pos, (DWORD_PTR)archivos);
			} else if(query.GetID()==query_archivo) {
				m_pArchivos.SetFile(query.GetBinaryData());
				AfxGetApp()->EndWaitCursor();
				if(m_pArchivos.HasFile())
					OnStnClickedSarchivo();
			} else if(query.GetID()==query_file) {
				CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
				ASSERT(info);
				if(info) {
					info->SetFile(query.GetBinaryData());
					AfxGetApp()->EndWaitCursor();
					if(info->HasFile())
						OnVer();
				} else {
					AfxGetApp()->EndWaitCursor();
				}
			} else if(query.GetID()==query_insertar) {
				
				m_pConector->Query(InsertModification(query[0]));
				for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
					CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
					if(info->GetID()==0) {
						info->SetID(atoi(query[0]));
						break;
					}
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_archivos) {
				m_LCDocumentos.Mensaje="No se encontraron procedimientos";
				m_LCDocumentos.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CProcedimientoView::OnBnClickedBmenos()
{
	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	if(!m_pUsuario3->CanDelete(this)){
		MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
		return;
	}
	if(MessageBox("¿Esta seguro de eliminar '" + m_LCDocumentos.GetItemText(m_LCDocumentos.SelectedIndex, 0) + "'?", NULL, MB_YESNO | MB_ICONQUESTION)!=IDYES) {
		return;
	}
	if(m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex)) {

		CString temp;
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
		temp.Format("DELETE FROM procedimientos WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		temp.Format("%d", info->GetID());
		m_pConector->Query(InsertModification(temp));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CProcedimientoView::OnVer() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM procedimientos WHERE id='%d'", info->GetID());
		m_pConector->QueryBinary(temp, query_file, this);
		return;
	}
	if(!info->HasFile())
		return;
	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(info->m_szArchivo);
	if(info->SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);
}

void CProcedimientoView::Clean() {

	m_bModificado=false;
	m_pArchivos.Clean();
	m_LCArchivo.SetWindowText("");
	m_LCArchivo.SetURL("");
	m_ENombre.Text="";
	m_EDescripcion.Text="";
}

void CProcedimientoView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	OnVer();
	*pResult = 0;
}

void CProcedimientoView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 3002, "&Ver");
		if(m_pUsuario3->CanUpdate(this) || m_pUsuario3->CanDelete(this))
			menu.AppendMenu(MF_SEPARATOR);
		if(m_pUsuario3->CanUpdate(this))
			menu.AppendMenu(MF_STRING, 3000, "&Editar");
		if(m_pUsuario3->CanDelete(this))
			menu.AppendMenu(MF_STRING, 3001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CProcedimientoView::OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}


void CProcedimientoView::OnBnClickedOk()
{
	CString temp;

	CQuery archivo("procedimientos");

	if(m_ENombre.Text.IsEmpty()) {
		SetError("Por favor ingrese un nombre.", &m_ENombre, 2);
		return;
	}
	if(m_EDescripcion.Text.IsEmpty()) {
		SetError("Por favor ingrese una descripción", &m_EDescripcion, 2);
		return;
	}
	if(!m_pArchivos.HasFile() && !m_pArchivos.GetID()) {

		OnBnClickedBexaminar();
		if(!m_pArchivos.HasFile()) {
			SetError("Por favor seleccione un archivo", NULL, 2);
			return;
		}
	}

	archivo["nombre_archivo"]= m_pArchivos.m_szArchivo;
	archivo["nombre"]= m_ENombre.Text;
	archivo["descripcion"]= m_EDescripcion.Text;
	if(!m_bModificado) {
		m_pArchivos.GetArchivo()->RemoveAll();
	}

	int pos=-1;
	if(m_pArchivos.HasFile()) {
		if(!m_pArchivos.GetID()) {
			archivo["proceso"]=m_szProceso;
			pos= -1;
		} else {
			for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
				CArchivosID *info=(CArchivosID *)m_LCDocumentos.GetItemData(i);
				if(info->GetID()== m_pArchivos.GetID()) {
					pos=i;
					break;
				}
			}
		}
		GetUploadDlg(&archivo, &m_pArchivos, "Subiendo " + m_pArchivos.m_szArchivo);
		temp.Format("%d", m_pArchivos.GetID());
		m_pConector->Query(InsertModification(temp));
	} else {
		if(m_pArchivos.GetID()) {
			temp.Format("id='%d'", m_pArchivos.GetID());
			m_pConector->Query(archivo.GetUpdate(temp));
			for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
				CArchivosID *info=(CArchivosID *)m_LCDocumentos.GetItemData(i);
				if(info->GetID()== m_pArchivos.GetID()) {
					pos=i;
					break;
				}
			}
		}
	}

	CArchivosID *archivos=NULL;
	if(pos==-1) {
		archivos= new CArchivosID();
		pos= m_LCDocumentos.AddItem(m_ENombre.Text);
	} else {
		archivos= (CArchivosID *) m_LCDocumentos.GetItemData(pos);
		m_LCDocumentos.SetItemText(pos, 0, m_ENombre.Text);
	}
	m_LCDocumentos.SetItemText(pos, 1, m_EDescripcion.Text);

	archivos->m_szUbicacion= m_ENombre.Text;
	archivos->m_szArchivo= m_pArchivos.m_szArchivo;
	archivos->m_szDocumento= m_EDescripcion.Text;
	if(m_pArchivos.HasFile())
		archivos->SetFile(m_pArchivos.GetArchivo());
	archivos->SetID(m_pArchivos.GetID());
	m_LCDocumentos.SetItemData(pos, (DWORD_PTR)archivos);

	OnBnClickedCancel();
}

void CProcedimientoView::OnBnClickedCancel()
{
	Clean();
	m_ENombre.SetFocus();
	m_BAceptar.Text="Agregar";
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

void CProcedimientoView::OnBnClickedBexaminar()
{
	CFileDialog dlg(true);
	TCHAR nombrearchivo[MAX_PATH];
	dlg.GetOFN().lpstrFileTitle= nombrearchivo;
	dlg.GetOFN().nMaxFileTitle= MAX_PATH;

	if(dlg.DoModal()==IDOK) {
		if(!m_pArchivos.SetFile(dlg.GetPathName())) {
			AfxMessageBox("No se puede tener acceso al archivo '" + dlg.GetPathName() + "'.\nCompruebe que el archivo no este siendo usado por otra aplicación.", MB_ICONERROR);
			return;
		}
		m_pArchivos.m_szArchivo= dlg.GetFileName();
		m_LCArchivo.SetWindowText(m_pArchivos.m_szArchivo);
		m_LCArchivo.SizeToContent();
		m_LCArchivo.SetURL("");
		m_bModificado=true;
	}
}


void CProcedimientoView::OnDestroy()
{
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	CFormViewOrganizationExample17::OnDestroy();
}

void CProcedimientoView::OnEditar() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;

	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	m_pArchivos.Clean();

	m_ENombre.Text= m_pArchivos.m_szUbicacion= info->m_szUbicacion;
	m_EDescripcion.Text= m_pArchivos.m_szDocumento= info->m_szDocumento;
	m_pArchivos.m_szArchivo= info->m_szArchivo;
	m_pArchivos.SetFile(info->GetArchivo());
	m_pArchivos.SetID(info->GetID());

	m_LCArchivo.SetWindowText(m_pArchivos.m_szArchivo);
	m_LCArchivo.SizeToContent();
	m_LCArchivo.SetURL("");

	m_bModificado=false;

	m_ENombre.SetFocus();
	m_BAceptar.Text="Editar";
	m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
}

void CProcedimientoView::OnStnClickedSarchivo()
{
	if(m_pArchivos.GetID() && !m_pArchivos.m_szArchivo.IsEmpty() && !m_pArchivos.HasFile() ) { // cargamos el archivo de la base de datos

		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM procedimientos WHERE id='%d'", m_pArchivos.GetID());
		m_pConector->QueryBinary(temp, query_archivo, this);
		return;
	}
	if(!m_pArchivos.HasFile())
		return;

	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(m_pArchivos.m_szArchivo);
	if(m_pArchivos.SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);		
}
