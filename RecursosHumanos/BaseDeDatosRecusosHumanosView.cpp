// BaseDeDatosRecusosHumanosView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "BaseDeDatosRecusosHumanosView.h"
# include "../comun/comun.h"

// CBaseDeDatosRecusosHumanosView

IMPLEMENT_DYNCREATE(CBaseDeDatosRecusosHumanosView, CFormViewOrganizationExample17)

CBaseDeDatosRecusosHumanosView::CBaseDeDatosRecusosHumanosView()
	: CFormViewOrganizationExample17(CBaseDeDatosRecusosHumanosView::IDD)
{
	m_dwCurrentID=0;
	SetParametros("RG-EB-MA-216","3","03/03/2010");
}

CBaseDeDatosRecusosHumanosView::~CBaseDeDatosRecusosHumanosView()
{
}

void CBaseDeDatosRecusosHumanosView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_DNACIMIENTO, m_DTNacimiento);
	DDX_Control(pDX, IDC_CSEXO, m_CBSexo);
	DDX_Control(pDX, IDC_ECORREO, m_ECorreo);
	DDX_Control(pDX, IDC_ETELEFONO, m_ETelefono);
	DDX_Control(pDX, IDC_EPREGRADO, m_EPregrado);
	DDX_Control(pDX, IDC_EUNIVERSIDAD, m_EUniversidad);
	DDX_Control(pDX, IDC_EPOSTGRADO1, m_EPostgrado1);
	DDX_Control(pDX, IDC_EEXPERIENCIALABORAL, m_EExperiencia);
	DDX_Control(pDX, IDC_EANOSEXPERIENCIA, m_EAnos);
	DDX_Control(pDX, IDC_ECARPETA, m_ECarpeta);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LLISTADO, m_LCListado);
	DDX_Control(pDX, IDC_EMOVIL, m_EMovil);
	DDX_Control(pDX, IDC_SEDAD, m_SEdad);
	DDX_Control(pDX, IDC_ETARJETAPROFESIONAL, m_ETarjetaProfesional);
	DDX_Control(pDX, IDC_DEXPEDICION, m_DTFechaExpedición);
	DDX_Control(pDX, IDC_CACTIVO, m_CActivo);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
}

BEGIN_MESSAGE_MAP(CBaseDeDatosRecusosHumanosView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDOK, &CBaseDeDatosRecusosHumanosView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CBaseDeDatosRecusosHumanosView::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LLISTADO, &CBaseDeDatosRecusosHumanosView::OnNMDblclkLlistado)
	ON_NOTIFY(NM_RCLICK, IDC_LLISTADO, &CBaseDeDatosRecusosHumanosView::OnNMRClickLlistado)
	ON_WM_SIZE()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DNACIMIENTO, &CBaseDeDatosRecusosHumanosView::OnDtnDatetimechangeDnacimiento)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LLISTADO, &CBaseDeDatosRecusosHumanosView::OnLvnKeydownLlistado)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS_EXCEL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS_PDF, OnUpdateFileSave)
	ON_COMMAND_RANGE(ID_FILE_SAVE_AS_EXCEL, ID_FILE_SAVE_AS_PDF, OnFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL_EXCEL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL_PDF, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_COMMAND_RANGE(ID_FILE_SEND_MAIL_PDF, ID_FILE_SEND_MAIL_EXCEL, OnFileSendMailRange)
END_MESSAGE_MAP()


// CBaseDeDatosRecusosHumanosView diagnostics

#ifdef _DEBUG
void CBaseDeDatosRecusosHumanosView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CBaseDeDatosRecusosHumanosView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CBaseDeDatosRecusosHumanosView message handlers

void CBaseDeDatosRecusosHumanosView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Base de datos de prestación de servicios");
	m_LCListado.AddColumn("Cargo");
	m_LCListado.AddColumn("Nombre");
	m_LCListado.AddColumn("Nacimiento", CListCtrlXP::tipocol_fechahora);
	m_LCListado.AddColumn("Sexo");
	m_LCListado.AddColumn("Movil");
	m_LCListado.AddColumn("Correo electrónico");
	m_LCListado.AddColumn("Teléfono");
	m_LCListado.AddColumn("Tipo");
	m_LCListado.AddColumn("Título");
	m_LCListado.AddColumn("Institución");
	m_LCListado.AddColumn("Tarjeta profesional");
	m_LCListado.AddColumn("Expedición tarjeta");
	m_LCListado.AddColumn("Postgrados");
	m_LCListado.AddColumn("Mayor experiencia laboral");
	m_LCListado.AddColumn("Años de experiencia");
	m_LCListado.AddColumn("Carpeta de H.V.");
	m_LCListado.AddColumn("Activo");

	m_LCListado.Mensaje="Cargando recursos humanos";
	m_LCListado.SetOrdenable();

	m_LCListado.AutoSizeColumns();
	m_CBSexo.SetItemData(m_CBSexo.AddString("Masculino"), 1);
	m_CBSexo.SetItemData(m_CBSexo.AddString("Femenino"), 2);

	OnBnClickedCancel();

	CQuery shared("shared");
	shared+="id";
	shared+="nombre";
	m_pConector->Query(shared.GetSelect("nReservado=26 AND (szReservado IS NULL OR szReservado!=-1)"), query_tipos, this);
	
	CQuery query("recurso_humano");

	query+="id";
	query+="cargo";
	query+="nombre";
	query+="nacimiento";
	query+="sexo";
	query+="movil";
	query+="email";
	query+="telefono";
	query+="pregrado";
	query+="universidad";
	query+="postgrado";
	query+="tipo";
	query+="mayorexperiencialaboral";
	query+="anosexpespecifica";
	query+="carpeta";
	query+="tarjeta";
	query+="expedicion";
	query+="activo";

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query(query.GetSelect(), query_recusoshumanos, this);
}

void CBaseDeDatosRecusosHumanosView::OnDestroy()
{
	CFormViewOrganizationExample17::OnDestroy();
}

void CBaseDeDatosRecusosHumanosView::OnBnClickedOk()
{
	CQuery query("recurso_humano");

	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo.", 2, "recuros humanos");
		return;
	}
	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre.", 2, "recuros humanos");
		return;
	}
	if(m_CBSexo.SelectedIndex==-1) {
		SetErrorEx(&m_CBSexo, "Por favor seleccione tipo de sexo.", 2, "recuros humanos");
		return;
	}
	if(m_ETelefono.Text.IsEmpty()) {
		SetErrorEx(&m_ETelefono, "Por favor ingrese un teléfono.", 2, "recuros humanos");
		return;
	}
	if(m_CBTipo.SelectedIndex==-1) {
		SetError("Por favor seleccione un tipo", &m_CBTipo, 2);
		return;
	}

	query["cargo"]=m_ECargo.Text;
	query["nombre"]=m_ENombre.Text;
	CMyTime tiempo;
	m_DTNacimiento.GetTime(tiempo);
	query["nacimiento"]=tiempo.GetFormatoMysql();
	CString temp;
	temp.Format("%d", m_CBSexo.SelectedData);
	query["sexo"]=temp;
	query["movil"]=m_EMovil.Text;
	query["email"]=m_ECorreo.Text;
	query["telefono"]=m_ETelefono.Text;
	query["pregrado"]=m_EPregrado.Text;
	query["universidad"]=m_EUniversidad.Text;
	query["postgrado"]=m_EPostgrado1.Text;
	query["tipo"]= m_CBTipo.Text;
	query["mayorexperiencialaboral"]=m_EExperiencia.Text;
	query["anosexpespecifica"]=m_EAnos.Text;
	query["carpeta"]=m_ECarpeta.Text;
	query["tarjeta"]= m_ETarjetaProfesional.Text;
	m_DTFechaExpedición.GetTime(tiempo);
	query["expedicion"]= tiempo.GetFormatoMysql();
	temp.Format("%d", m_CActivo.GetCheck());
	query["activo"]= temp;

	int pos=-1;
	if(m_dwCurrentID) {
		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		for(int i=0; i<m_LCListado.GetItemCount(); i++) {
			if(m_LCListado.GetItemData(i)==m_dwCurrentID) {
				pos= i;
				break;
			}
		}
		temp.Format("%d", m_dwCurrentID);
		m_pConector->Query(InsertModification(temp));
	} else {
		pos= m_LCListado.AddItem("");
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	}

	m_LCListado.SetItemText(pos, 0,m_ECargo.Text);
	m_LCListado.SetItemText(pos, 1,m_ENombre.Text);
	m_DTNacimiento.GetTime(tiempo);
	m_LCListado.SetItemText(pos, 2, tiempo.GetFecha());
	m_LCListado.SetItemText(pos, 3, m_CBSexo.Text);
	m_LCListado.SetItemText(pos, 4, m_EMovil.Text);
	m_LCListado.SetItemText(pos, 5, m_ECorreo.Text);
	m_LCListado.SetItemText(pos, 6, m_ETelefono.Text);
	m_LCListado.SetItemText(pos, 7, m_CBTipo.Text);
	m_LCListado.SetItemText(pos, 8, m_EPregrado.Text);
	m_LCListado.SetItemText(pos, 9, m_EUniversidad.Text);
	m_LCListado.SetItemText(pos, 10, m_ETarjetaProfesional.Text);
	m_DTFechaExpedición.GetTime(tiempo);
	m_LCListado.SetItemText(pos, 11, tiempo.GetFecha());
	m_LCListado.SetItemText(pos, 12, m_EPostgrado1.Text);
	m_LCListado.SetItemText(pos, 13, m_EExperiencia.Text);
	m_LCListado.SetItemText(pos, 14, m_EAnos.Text);
	m_LCListado.SetItemText(pos, 15, m_ECarpeta.Text);
	m_LCListado.SetItemText(pos, 16, m_CActivo.GetCheck() ? "Si" : "No");

	OnBnClickedCancel();
}

void CBaseDeDatosRecusosHumanosView::Clean() {

	m_dwCurrentID=0;
	m_SEdad.SetWindowText("");
	m_EMovil.Text="";
	m_ECargo.Text="";
	m_ENombre.Text="";
	m_DTNacimiento.SetTime(CMyTime(true));
	m_CBSexo.Text="";
	m_ECorreo.Text="";
	m_ETelefono.Text="";
	m_EPregrado.Text="";
	m_EUniversidad.Text="";
	m_EPostgrado1.Text="";
	m_CBTipo.Text="";
	m_EExperiencia.Text="";
	m_EAnos.Text="";
	m_ECarpeta.Text="";
	m_ETarjetaProfesional.Text="";
	CMyTime tiempo;
	tiempo.m_status= COleDateTime::error;
	m_DTFechaExpedición.SetTime(tiempo);
	m_CActivo.SetCheck(0);

	m_BAceptar.SetWindowText("Agregar");
}

void CBaseDeDatosRecusosHumanosView::OnBnClickedCancel()
{
	Clean();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_ECargo.SetFocus();
}

void CBaseDeDatosRecusosHumanosView::OnNMDblclkLlistado(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CBaseDeDatosRecusosHumanosView::OnNMRClickLlistado(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 2000, "&Editar");
		menu.AppendMenu(MF_STRING, 2001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}


LRESULT CBaseDeDatosRecusosHumanosView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_recusoshumanos) {
				int pos=m_LCListado.AddItem(query["cargo"]);
				m_LCListado.SetItemData(pos, atoi(query["id"]));
				m_LCListado.SetItemText(pos, 1, query["nombre"]);
				m_LCListado.SetItemText(pos, 2, CMyTime(query["nacimiento"]).GetFecha());
				m_LCListado.SetItemText(pos, 3, query["sexo"]=="1" ? "Masculino" : "Femenino");
				m_LCListado.SetItemText(pos, 4, query["movil"]);
				m_LCListado.SetItemText(pos, 5, query["email"]);
				m_LCListado.SetItemText(pos, 6, query["telefono"]);
				m_LCListado.SetItemText(pos, 7, query["tipo"]);
				m_LCListado.SetItemText(pos, 8, query["pregrado"]);
				m_LCListado.SetItemText(pos, 9, query["universidad"]);
				m_LCListado.SetItemText(pos, 10, query["tarjeta"]);
				m_LCListado.SetItemText(pos, 11, CMyTime(query["expedicion"]).GetFecha());
				m_LCListado.SetItemText(pos, 12, query["postgrado"]);
				m_LCListado.SetItemText(pos, 13, query["mayorexperiencialaboral"]);
				m_LCListado.SetItemText(pos, 14, query["anosexpespecifica"]);
				m_LCListado.SetItemText(pos, 15, query["carpeta"]);
				m_LCListado.SetItemText(pos, 16, query["activo"]=="1" ? "Si" : "No");
			} else if(query.GetID()==query_insertar) {
				m_pConector->Query(InsertModification(query[0]));
				for(int i=0;i<m_LCListado.GetItemCount(); i++) {
					if(!m_LCListado.GetItemData(i)) {
						m_LCListado.SetItemData(i, atoi(query[0]));
						break;
					}
				}
			} else if(query.GetID()==query_tipos) {
				m_CBTipo.SetItemData(m_CBTipo.AddString(query["nombre"]), atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_recusoshumanos) {
				m_LCListado.Mensaje="No se encontraron recuros humanos";
				m_LCListado.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CBaseDeDatosRecusosHumanosView::OnEditar() {
	
	if(m_LCListado.SelectedIndex==-1)
		return;
	int pos= m_LCListado.SelectedIndex;
	m_dwCurrentID= m_LCListado.GetItemData(pos);

	m_ECargo.Text= m_LCListado.GetItemText(pos, 0);
	m_ENombre.Text= m_LCListado.GetItemText(pos, 1);
	CMyTime tiempo;
	tiempo.ParseDateTime(m_LCListado.GetItemText(pos, 2));
	m_DTNacimiento.SetTime(tiempo);
	m_CBSexo.Text= m_LCListado.GetItemText(pos, 3);
	m_EMovil.Text= m_LCListado.GetItemText(pos, 4);
	m_ECorreo.Text= m_LCListado.GetItemText(pos, 5);
	m_ETelefono.Text= m_LCListado.GetItemText(pos, 6);
	m_CBTipo.Text= m_LCListado.GetItemText(pos, 7);
	m_EPregrado.Text= m_LCListado.GetItemText(pos, 8);
	m_EUniversidad.Text= m_LCListado.GetItemText(pos, 9);
	m_ETarjetaProfesional.Text= m_LCListado.GetItemText(pos, 10);
	tiempo.ParseDateTime(m_LCListado.GetItemText(pos, 11));
	m_DTFechaExpedición.SetTime(tiempo);
	m_EPostgrado1.Text= m_LCListado.GetItemText(pos, 12);
	m_EExperiencia.Text= m_LCListado.GetItemText(pos, 13);
	m_EAnos.Text= m_LCListado.GetItemText(pos, 14);
	m_ECarpeta.Text= m_LCListado.GetItemText(pos, 15);
	m_CActivo.SetCheck(m_LCListado.GetItemText(pos, 16)=="Si");

	m_BAceptar.SetWindowText("Editar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
	CString temp;
	temp.Format("%d", m_dwCurrentID);
	SetModificacion(temp);
}

void CBaseDeDatosRecusosHumanosView::OnEliminar() {

	if(m_LCListado.SelectedIndex==-1)
		return;
	if(m_LCListado.GetItemData(m_LCListado.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM recurso_humano WHERE id='%d'", m_LCListado.GetItemData(m_LCListado.SelectedIndex));
		m_pConector->Query(temp);
		temp.Format("%d", m_LCListado.GetItemData(m_LCListado.SelectedIndex));
		m_pConector->Query(InsertModification(temp));
	}
	m_LCListado.DeleteItem(m_LCListado.SelectedIndex);
}

void CBaseDeDatosRecusosHumanosView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if(::IsWindow(m_LCListado)) {
		CRect rect;
		m_LCListado.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.bottom= cy-5;
		rect.right= cx-5;
		m_LCListado.MoveWindow(rect);
	}
}

void CBaseDeDatosRecusosHumanosView::OnDtnDatetimechangeDnacimiento(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	CMyTime actual(true), nuevo;
	m_DTNacimiento.GetTime(nuevo);
	COleDateTimeSpan span= actual-nuevo;
	CString temp;
	if(span.GetDays()/365!=0)
		temp.Format("%d Años", span.GetDays()/365);
	m_SEdad.SetWindowText(temp);
	*pResult = 0;
}

void CBaseDeDatosRecusosHumanosView::OnLvnKeydownLlistado(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnEliminar();
	*pResult = 0;
}

void CBaseDeDatosRecusosHumanosView::OnFileSaveAs(UINT id) {

	CPtrArray omitir;
	omitir.Add((CWnd *)&m_LCListado);
	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName(), true, &omitir);
	else 
		SaveToPDF(this, dlg.GetPathName(), true, false, &omitir);
}

void CBaseDeDatosRecusosHumanosView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CBaseDeDatosRecusosHumanosView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && m_dwCurrentID!=0);
}
void CBaseDeDatosRecusosHumanosView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CBaseDeDatosRecusosHumanosView::OnFileSendMailRange(UINT id) {

	CPtrArray omitir;
	omitir.Add(&m_LCListado);
	if(id==ID_FILE_SEND_MAIL_EXCEL) {
		if(SaveToExcel(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false, &omitir)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
		}
	} else {
		if(SaveToPDF(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"), false, false, &omitir)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"));
		}
	}
}

