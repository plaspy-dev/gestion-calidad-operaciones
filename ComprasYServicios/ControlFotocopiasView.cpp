// ControlFotocopiasView.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "ControlFotocopiasView.h"
# include "../comun/comun.h"

// CControlFotocopiasView

IMPLEMENT_DYNCREATE(CControlFotocopiasView, CFormViewOrganizationExample17)

CControlFotocopiasView::CControlFotocopiasView()
	: CFormViewOrganizationExample17(CControlFotocopiasView::IDD)
{
	m_dwCurrentID=0;
}

CControlFotocopiasView::~CControlFotocopiasView()
{
}

void CControlFotocopiasView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_EPORDOCUMENTO, m_EPorDocumento);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LFOTOCOPIAS, m_LCFotocopiar);
	DDX_Control(pDX, IDC_CSOLICITANTE, m_CBSolicitante);
}

BEGIN_MESSAGE_MAP(CControlFotocopiasView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDOK, &CControlFotocopiasView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CControlFotocopiasView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_LFOTOCOPIAS, &CControlFotocopiasView::OnNMDblclkLfotocopias)
	ON_NOTIFY(NM_RCLICK, IDC_LFOTOCOPIAS, &CControlFotocopiasView::OnNMRClickLfotocopias)
	ON_COMMAND(2000,OnEditar)
	ON_COMMAND(2001,OnEliminar)
	ON_CBN_SELCHANGE(IDC_CSOLICITANTE, &CControlFotocopiasView::OnCbnSelchangeCsolicitante)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LFOTOCOPIAS, &CControlFotocopiasView::OnLvnKeydownLfotocopias)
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
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
END_MESSAGE_MAP()


// CControlFotocopiasView diagnostics

#ifdef _DEBUG
void CControlFotocopiasView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CControlFotocopiasView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CControlFotocopiasView message handlers

void CControlFotocopiasView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();

	GetDocument()->SetTitle("Control de fotocopias");

	m_LCFotocopiar.AddColumn("Solicitante");
	m_LCFotocopiar.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
	m_LCFotocopiar.AddColumn("Contrato");
	m_LCFotocopiar.AddColumn("Fotocopias por documento", CListCtrlXP::tipocol_numero);
	m_LCFotocopiar.AddColumn("Fotocopias en total", CListCtrlXP::tipocol_numero);
	m_LCFotocopiar.AddColumn("Observaciones");

	m_LCFotocopiar.SetOrdenable();
	m_LCFotocopiar.AutoSizeColumns();

	m_LCFotocopiar.Mensaje="Cargando Fotocopias";
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	m_CBSolicitante.EnableWindow(m_pUsuario3->IsAdmin(this));

	OnUpdateContratos(0,0);
	
	CQuery solicitante("usuario");
	solicitante+="id";
	solicitante+="nombre";
	m_pConector->Query(solicitante.GetSelect("estado IS NULL OR estado!=-1"), query_solicitante, this);

	m_BAceptar.SetWindowText("&Agregar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

LRESULT CControlFotocopiasView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CControlFotocopiasView::OnDestroy()
{
	CFormViewOrganizationExample17::OnDestroy();
}

void CControlFotocopiasView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if( ::IsWindow(m_LCFotocopiar)) {
		CRect rect;
		m_LCFotocopiar.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.bottom= cy-5;
		rect.right= cx-5;
		m_LCFotocopiar.MoveWindow(rect);
	}
}

void CControlFotocopiasView::OnBnClickedOk()
{
	CMyTime tiempo;
	CString temp;

	if(m_CBSolicitante.SelectedIndex==-1) {
		SetErrorEx(&m_CBSolicitante, "Debe ingresar seleccionar un solicitante.", 2, "controlfotocopias");
		return;
	}
	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato.", 2, "controlfotocopias");
		return;
	}
	if(m_ETotal.Text.IsEmpty()) {
		SetErrorEx(&m_ETotal, "Debe ingresar un total de fotocopias.", 2, "controlfotocopias");
		return;
	}
	CWaitCursor wait;

	CQuery query("control_fotocopias");

	query["solicitante"]=m_CBSolicitante.Text;
	m_DTFecha.GetTime(tiempo);
	query["fecha"]=tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]=temp;
	query["numeropordocumento"]=m_EPorDocumento.Text;
	query["total"]=m_ETotal.Text;
	query["observaciones"]=m_EObservaciones.Text;
	
	int pos=-1;

	if(m_dwCurrentID) {
		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		temp.Format("%d", m_dwCurrentID);
		m_pConector->Query(InsertModification(temp));
		for(int i=0; i<m_LCFotocopiar.GetItemCount(); i++) {
			if(m_LCFotocopiar.GetItemData(i)==m_dwCurrentID) {
				pos=i;
				break;
			}
		}
	} else {
		m_pConector->Query(query.GetInsert(), query_nueva, this);
		pos= m_LCFotocopiar.InsertItem(0, "");
	}
	m_LCFotocopiar.Items[pos][0]=m_CBSolicitante.Text;
	m_LCFotocopiar.Items[pos][1]=tiempo.GetFecha();
	m_LCFotocopiar.Items[pos][2]=m_CBContrato.Text;
	m_LCFotocopiar.Items[pos][3]=m_EPorDocumento.Text;
	m_LCFotocopiar.Items[pos][4]=m_ETotal.Text;
	m_LCFotocopiar.Items[pos][5]=m_EObservaciones.Text;

	OnBnClickedCancel();
}

void CControlFotocopiasView::OnBnClickedCancel()
{
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_CBContrato.Text="";
	m_EPorDocumento.Text="";
	m_ETotal.Text="";
	m_EObservaciones.Text="";
	m_dwCurrentID=0;
	m_BAceptar.SetWindowText("&Agregar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_CBSolicitante.SetFocus();
}

LRESULT CControlFotocopiasView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_fotocopias) {

				CWaitCursor wait;
				int pos= m_LCFotocopiar.AddItem(query["solicitante"]);
				CMyTime tiempo(query["fecha"]);
				m_LCFotocopiar.SetItemText(pos, 1, tiempo.GetFecha());
				int sel= m_CBContrato.SelectedIndex;
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				if(m_CBContrato.SelectedIndex!=-1)
					m_LCFotocopiar.SetItemText(pos, 2, m_CBContrato.Text);
				m_CBContrato.SelectedIndex=sel;
				m_LCFotocopiar.SetItemText(pos, 3, query["numeropordocumento"]);
				m_LCFotocopiar.SetItemText(pos, 4, query["total"]);
				m_LCFotocopiar.SetItemText(pos, 5, query["observaciones"]);
				m_LCFotocopiar.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_nueva) {
				m_pConector->Query(InsertModification(query[0]));
				for(int i=0; i<m_LCFotocopiar.GetItemCount(); i++) {
					if(!m_LCFotocopiar.GetItemData(i)) {
						m_LCFotocopiar.SetItemData(i, atoi(query[0]));
						break;
					}
				}
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]),atoi(query["id"]));
			} else if(query.GetID()==query_solicitante) {
				m_CBSolicitante.SetItemData(m_CBSolicitante.AddString(query["nombre"]), atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_fotocopias) {
				m_LCFotocopiar.AutoSizeColumns();
				m_LCFotocopiar.Mensaje="No se encontraron fotocopias";
			} else if(query.GetID()==query_solicitante) {
				m_CBSolicitante.SelectedData= m_pUsuario->GetID();
			}
			break;
	}
	return 0;
}

void CControlFotocopiasView::OnEliminar() {

	if(m_LCFotocopiar.SelectedIndex==-1)
		return;

	if(m_LCFotocopiar.GetItemData(m_LCFotocopiar.SelectedIndex)) {
		
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM control_fotocopias WHERE id='%d'", m_LCFotocopiar.GetItemData(m_LCFotocopiar.SelectedIndex));
		m_pConector->Query(temp);
		temp.Format("%d", m_LCFotocopiar.GetItemData(m_LCFotocopiar.SelectedIndex));
		m_pConector->Query(InsertModification(temp));
	}
	m_LCFotocopiar.DeleteItem(m_LCFotocopiar.SelectedIndex);
}

void CControlFotocopiasView::OnEditar() {
	
	if(m_LCFotocopiar.SelectedIndex==-1)
		return;

	int pos= m_LCFotocopiar.SelectedIndex;
	m_dwCurrentID= m_LCFotocopiar.GetItemData(pos);
	m_CBSolicitante.Text= m_LCFotocopiar.GetItemText(pos, 0);
	CMyTime tiempo;
	tiempo.ParseDateTime(m_LCFotocopiar.GetItemText(pos, 1));
	m_DTFecha.SetTime(tiempo);
	m_CBContrato.Text= m_LCFotocopiar.GetItemText(pos, 2);
	m_EPorDocumento.Text= m_LCFotocopiar.GetItemText(pos, 3);
	m_ETotal.Text= m_LCFotocopiar.GetItemText(pos, 4);
	m_EObservaciones.Text= m_LCFotocopiar.GetItemText(pos, 5);
	
	m_BAceptar.SetWindowText("&Editar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
	CString temp;
	temp.Format("%d", m_dwCurrentID);
	SetModificacion(temp);
}

void CControlFotocopiasView::OnNMDblclkLfotocopias(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CControlFotocopiasView::OnNMRClickLfotocopias(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 2000, "&Editar");
	menu.AppendMenu(MF_STRING, 2001, "&Eliminar");

	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());

	*pResult = 0;
}

void CControlFotocopiasView::OnCbnSelchangeCsolicitante()
{
	m_pConector->KillQuery(query_fotocopias, this);

	CQuery query("control_fotocopias");

	query["id"]="id";
	query["solicitante"]="solicitante";
	query["fecha"]="fecha";
	query["contrato"]="contrato";
	query["numeropordocumento"]="numeropordocumento";
	query["total"]="total";
	query["observaciones"]="observaciones";

	CString where, order;
	if(m_CBSolicitante.SelectedIndex==-1) {
		order= "ORDER BY fecha DESC";
	} else {
		where= "solicitante='" + m_CBSolicitante.Text + "'";
	}
	m_LCFotocopiar.DeleteAllItems();
	m_pConector->Query(query.GetSelect(where, order), query_fotocopias, this);
}

void CControlFotocopiasView::OnLvnKeydownLfotocopias(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnEliminar();
	*pResult = 0;
}


void CControlFotocopiasView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CControlFotocopiasView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CControlFotocopiasView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(true);
}
void CControlFotocopiasView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CControlFotocopiasView::OnFileSendMailRange(UINT id) {

	if(id==ID_FILE_SEND_MAIL_EXCEL) {
		if(SaveToExcel(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
		}
	} else {
		if(SaveToPDF(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"), false)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"));
		}
	}
}

