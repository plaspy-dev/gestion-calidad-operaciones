// ListaVerificacionAuditoriaView.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "ListaVerificacionAuditoriaView.h"
# include "../comun/comun.h"

// CListaVerificacionAuditoriaView

IMPLEMENT_DYNCREATE(CListaVerificacionAuditoriaView, CFormViewOrganizationExample17)

CListaVerificacionAuditoriaView::CListaVerificacionAuditoriaView()
	: CFormViewOrganizationExample17(CListaVerificacionAuditoriaView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-007","4","02/07/2010");
}

CListaVerificacionAuditoriaView::~CListaVerificacionAuditoriaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CListaVerificacionAuditoriaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EPROCESO, m_EProceso);
	DDX_Control(pDX, IDC_EAUDITOR, m_EAuditor);
	DDX_Control(pDX, IDC_EAUDITADO, m_EAuditado);
	DDX_Control(pDX, IDC_LLISTA, m_LCLista);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_EALCANCE, m_EAlcance);
	DDX_Control(pDX, IDC_ECRITERIOS, m_ECriterios);
}

BEGIN_MESSAGE_MAP(CListaVerificacionAuditoriaView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CListaVerificacionAuditoriaView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LLISTA, &CListaVerificacionAuditoriaView::OnNMRClickLlista)
	ON_BN_CLICKED(IDC_BMAS, &CListaVerificacionAuditoriaView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CListaVerificacionAuditoriaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDOK, &CListaVerificacionAuditoriaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CListaVerificacionAuditoriaView::OnBnClickedCancel)
	ON_WM_DESTROY()
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CListaVerificacionAuditoriaView::OnBnClickedBfiltro)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LLISTA, &CListaVerificacionAuditoriaView::OnLvnKeydownLlista)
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
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
END_MESSAGE_MAP()


// CListaVerificacionAuditoriaView diagnostics

#ifdef _DEBUG
void CListaVerificacionAuditoriaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CListaVerificacionAuditoriaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CListaVerificacionAuditoriaView message handlers
void CListaVerificacionAuditoriaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Lista de verificación de auditoría interna");

	m_EObjetivo.InitMultiline();
	m_EAlcance.InitMultiline();
	m_ECriterios.InitMultiline();

	m_LCLista.Init();

	m_LCLista.SetEdit(m_LCLista.AddColumn("Actividad"));
	m_LCLista.SetEdit(m_LCLista.AddColumn("Criterio", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCLista.SetEdit(m_LCLista.AddColumn("Información que se espera encontrar", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCLista.SetEdit(m_LCLista.AddColumn("Documento o registro", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCLista.SetEdit(m_LCLista.AddColumn("Información recolectada en campo", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCLista.SetEdit(m_LCLista.AddColumn("Hallazgos", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCLista.SetImageList(&m_imageList2,LVSIL_SMALL);
	
	m_LCLista.AutoSizeColumns();
	m_LCLista.Mensaje="No hay actividades";

	OnUpdateContratos(0,0);
	
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CListaVerificacionAuditoriaView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CListaVerificacionAuditoriaView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CListaVerificacionAuditoriaView::Clean() {

	m_szCurrentID="";
	m_CBContrato.Text="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_EProceso.Text="";
	m_EObjetivo.Text="";
	m_EAlcance.Text="";
	m_ECriterios.Text="";
	m_EAuditor.Text="";
	m_EAuditado.Text="";
	m_LCLista.DeleteAllItems();
}

void CListaVerificacionAuditoriaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery listaverificacion("lista_verificacion");

	listaverificacion+="fecha";
	listaverificacion+="contrato";
	listaverificacion+="proceso";
	listaverificacion+="auditor";
	listaverificacion+="auditado";
	listaverificacion+="objetivo";
	listaverificacion+="alcance";
	listaverificacion+="criterios";

	m_pConector->Query(listaverificacion.GetSelect("id='" + temp + "'"),query_listaverificacion, this);
}

void CListaVerificacionAuditoriaView::OnNMRClickLlista(NMHDR *pNMHDR, LRESULT *pResult)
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

void CListaVerificacionAuditoriaView::OnEditar() {

	if(m_LCLista.SelectedIndex==-1)
		return;
	m_LCLista.EditCampo(0, m_LCLista.SelectedIndex);
}

void CListaVerificacionAuditoriaView::OnBnClickedBmas()
{
	m_LCLista.EditCampo(0, m_LCLista.AddItem("Nuevo"));
}

void CListaVerificacionAuditoriaView::OnBnClickedBmenos()
{
	if(m_LCLista.SelectedIndex==-1)
		return;
	if(m_LCLista.GetItemData(m_LCLista.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM lista_verificacion_items WHERE id='%d'", m_LCLista.GetItemData(m_LCLista.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCLista.DeleteItem(m_LCLista.SelectedIndex);
}

LRESULT CListaVerificacionAuditoriaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero=query[0];
			} else if(query.GetID()==query_listaverificacion) {
				m_szCurrentID= m_szOldNumero;

				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				m_EProceso.Text= query["proceso"];
				m_EAuditor.Text=query["auditor"];
				m_EAuditado.Text=query["auditado"];
				m_ECriterios.Text= query["criterios"];
				m_EObjetivo.Text=query["objetivo"];
				m_EAlcance.Text= query["alcance"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCLista.Mensaje="Cargando actividades";

				CQuery items("lista_verificacion_items");
				
				items+="id";
				items+="actividad";
				items+="criterio";
				items+="informacion_encontrar";
				items+="documento";
				items+="informacion_recolectada";
				items+="hallazgos";

				m_pConector->Query(items.GetSelect("lista_verificacion='" + m_szCurrentID + "'"), query_items, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_items) {

				int pos= m_LCLista.AddItem(query["actividad"]);
				m_LCLista.SetItemData(pos, atoi(query["id"]));
				m_LCLista.SetItemText(pos, 1, query["criterio"]);
				m_LCLista.SetItemText(pos, 2, query["informacion_encontrar"]);
				m_LCLista.SetItemText(pos, 3, query["documento"]);
				m_LCLista.SetItemText(pos, 4, query["informacion_recolectada"]);
				m_LCLista.SetItemText(pos, 5, query["hallazgos"]);

			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_items) {
				m_LCLista.Mensaje="No hay actividades";
				m_LCLista.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CListaVerificacionAuditoriaView::OnBnClickedOk()
{

	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return;
	}
	if(m_EProceso.Text.IsEmpty()) {
		SetError("Por favor ingrese un proceso", &m_EProceso, 2);
		return;
	}
	if(m_LCLista.GetItemCount()==0) {
		SetError("Por favor ingrese por lo menos una actividad", NULL, 2);
		OnBnClickedBmas();
		return;
	}

	CQuery listaverificacion("lista_verificacion");

	CMyTime tiempo;
	CString temp;

	m_DTFecha.GetTime(tiempo);
	listaverificacion["fecha"]=tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	listaverificacion["contrato"]=temp;
	listaverificacion["proceso"]= m_EProceso.Text;
	listaverificacion["auditor"]= m_EAuditor.Text;
	listaverificacion["auditado"]= m_EAuditado.Text;
	listaverificacion["objetivo"]= m_EObjetivo.Text;
	listaverificacion["alcance"]= m_EAlcance.Text;
	listaverificacion["criterios"]= m_ECriterios.Text;

	m_pConector->Query("START TRANSACTION;");
	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->QueryModal(listaverificacion.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID=valores[0];
	} else {
		m_pConector->Query(listaverificacion.GetUpdate("id='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCLista.GetItemCount(); i++) {

		CQuery items("lista_verificacion_items");

		items["actividad"]=m_LCLista.GetItemText(i, 0);
		items["criterio"]=m_LCLista.GetItemText(i, 1);
		items["informacion_encontrar"]=m_LCLista.GetItemText(i, 2);
		items["documento"]=m_LCLista.GetItemText(i, 3);
		items["informacion_recolectada"]=m_LCLista.GetItemText(i, 4);
		items["hallazgos"]=m_LCLista.GetItemText(i, 5);

		if(m_LCLista.GetItemData(i)) {

			temp.Format("id='%d'", m_LCLista.GetItemData(i));
			m_pConector->Query(items.GetUpdate(temp));
		} else {
			items["lista_verificacion"]=m_szCurrentID;
			m_pConector->Query(items.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CListaVerificacionAuditoriaView::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM lista_verificacion", query_numero, this);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	Clean();
}


void CListaVerificacionAuditoriaView::OnBnClickedBfiltro()
{
	if(m_EProceso.Text.IsEmpty()) {
		SetErrorEx(&m_EProceso, "Por favor ingrese un proceso", 2, "lista de verificacion");
		return ;
	}

	CQuery query("lista_verificacion");

	query["Número"]="lista_verificacion.id";
	query["Fecha"]="DATE_FORMAT(lista_verificacion.fecha, '%d/%m/%Y')";
	query["Contrato"]="IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central')";
	query["Proceso"]="lista_verificacion.proceso";

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("lista_verificacion.proceso LIKE '%" + m_EProceso.Text + "%'", " LEFT JOIN contratos ON (contratos.id=lista_verificacion.contrato) LEFT JOIN shared ON (shared.id=contratos.unidad) LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), "Proceso " + m_EProceso.Text);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}	
}

void CListaVerificacionAuditoriaView::OnLvnKeydownLlista(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CListaVerificacionAuditoriaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CListaVerificacionAuditoriaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CListaVerificacionAuditoriaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CListaVerificacionAuditoriaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CListaVerificacionAuditoriaView::OnFileSendMailRange(UINT id) {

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


BOOL CListaVerificacionAuditoriaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pFormViewPrint)
		delete m_pFormViewPrint;
	m_pFormViewPrint= new CCalidadPrint();

	m_pFormViewPrint->SetFormView(this);
	m_pFormViewPrint->SetAppName(CApplicacion::GetAppName());
	m_pFormViewPrint->SetDocTitle(GetDocument()->GetTitle());
	m_pFormViewPrint->SetFooterIzq(m_pUsuario3->GetNombreCompleto());

	m_pFormViewPrint->OnPreparePrinting(pInfo);

	m_pFormViewPrint->SetMarginBottomPix(AfxGetApp()->GetProfileInt("printer", "cy", 10));
	m_pFormViewPrint->SetMarginLeftPix(AfxGetApp()->GetProfileInt("printer", "x", 10));
	m_pFormViewPrint->SetMarginRightPix(AfxGetApp()->GetProfileInt("printer", "cx", 10));
	m_pFormViewPrint->SetMarginTopPix(AfxGetApp()->GetProfileInt("printer", "y", 10));

	return DoPreparePrinting(pInfo);
}

void CListaVerificacionAuditoriaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CListaVerificacionAuditoriaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CListaVerificacionAuditoriaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
