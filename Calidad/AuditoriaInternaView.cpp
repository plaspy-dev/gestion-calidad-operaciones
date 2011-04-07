// AuditoriaInternaView.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "AuditoriaInternaView.h"
#include "ItinerarioDlg.h"
# include "../comun/comun.h"
// CAuditoriaInternaView

IMPLEMENT_DYNCREATE(CAuditoriaInternaView, CFormViewOrganizationExample17)

CAuditoriaInternaView::CAuditoriaInternaView()
	: CFormViewOrganizationExample17(CAuditoriaInternaView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-006","4","02/07/2010");
}

CAuditoriaInternaView::~CAuditoriaInternaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CAuditoriaInternaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ECRITERIOS, m_ECriterio);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_EDOCUMENTOS, m_EDocumento);
	DDX_Control(pDX, IDC_EALCANCE, m_EAlcance);
	DDX_Control(pDX, IDC_LITINERARIO, m_LCItinerario);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CAuditoriaInternaView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CAuditoriaInternaView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_DBLCLK, IDC_LITINERARIO, &CAuditoriaInternaView::OnNMDblclkLitinerario)
	ON_NOTIFY(NM_RCLICK, IDC_LITINERARIO, &CAuditoriaInternaView::OnNMRClickLitinerario)
	ON_BN_CLICKED(IDC_BMENOS, &CAuditoriaInternaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDC_BMAS, &CAuditoriaInternaView::OnBnClickedBmas)
	ON_BN_CLICKED(IDCANCEL, &CAuditoriaInternaView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CAuditoriaInternaView::OnBnClickedOk)
	ON_WM_DESTROY()
	ON_COMMAND(2000,OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CAuditoriaInternaView::OnBnClickedBfiltro)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LITINERARIO, &CAuditoriaInternaView::OnLvnKeydownLitinerario)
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
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
END_MESSAGE_MAP()


// CAuditoriaInternaView diagnostics

#ifdef _DEBUG
void CAuditoriaInternaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CAuditoriaInternaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CAuditoriaInternaView message handlers
void CAuditoriaInternaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());

	GetDocument()->SetTitle("Plan de auditoria interna de calidad");
	m_ECriterio.InitMultiline();
	m_EObjetivo.InitMultiline();
	m_EDocumento.InitMultiline();
	m_EAlcance.InitMultiline();
	
	m_LCItinerario.AddColumn("Fecha", CMyListCtrl::tipocol_fechahora);
	m_LCItinerario.AddColumn("Lugar");
	m_LCItinerario.AddColumn("Actividad", CListCtrlXP::tipocol_textomultiline, 200);
	m_LCItinerario.AddColumn("Temas", CListCtrlXP::tipocol_textomultiline, 200);
	m_LCItinerario.AddColumn("Participantes", CListCtrlXP::tipocol_textomultiline, 200);
	m_LCItinerario.AddColumn("Auditor");
	m_LCItinerario.AddColumn("Duración");

	m_LCItinerario.AutoSizeColumns();
	m_LCItinerario.Mensaje="No hay itinerario";
	m_LCItinerario.Init();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CAuditoriaInternaView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_ECriterio.Text="";
	m_EObjetivo.Text="";
	m_EDocumento.Text="";
	m_EAlcance.Text="";
	m_LCItinerario.DeleteAllItems();
}

void CAuditoriaInternaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery auditoria("auditoria_interna_calidad");

	auditoria+="fecha";
	auditoria+="criterios";
	auditoria+="objetivos";
	auditoria+="documentos";
	auditoria+="alcance";

	m_pConector->Query(auditoria.GetSelect("id='" + temp + "'"),query_auditoria, this);
}

LRESULT CAuditoriaInternaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szOldNumero= query[0];
			} else if(query.GetID()==query_auditoria) {
				
				m_szCurrentID= m_szOldNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_ECriterio.Text=query["criterios"];
				m_EObjetivo.Text=query["objetivos"];
				m_EDocumento.Text=query["documentos"];
				m_EAlcance.Text=query["alcance"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				CQuery itinerario("itinerario_auditoria_interna_calidad");
				itinerario+="id";
				itinerario+="inicio";
				itinerario+="lugar";
				itinerario+="actividad";
				itinerario+="temas";
				itinerario+="participantes";
				itinerario+="auditor";
				itinerario+="duracion";
				
				m_pConector->Query(itinerario.GetSelect("auditoria='" + m_szCurrentID + "'"), query_itinerario, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_itinerario) {

				CMyTime tiempo(query["inicio"]);
				int pos= m_LCItinerario.AddItem(tiempo.GetFechaHora());
				m_LCItinerario.SetItemText(pos, 1, query["lugar"]);
				m_LCItinerario.SetItemText(pos, 2, query["actividad"]);
				m_LCItinerario.SetItemText(pos, 3, query["temas"]);
				m_LCItinerario.SetItemText(pos, 4, query["participantes"]);
				m_LCItinerario.SetItemText(pos, 5, query["auditor"]);
				m_LCItinerario.SetItemText(pos, 6, query["duracion"]);
				m_LCItinerario.SetItemData(pos, atof(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_itinerario) {
				m_LCItinerario.Mensaje="";
				m_LCItinerario.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CAuditoriaInternaView::OnNMDblclkLitinerario(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CAuditoriaInternaView::OnEditar() {

	if(m_LCItinerario.SelectedIndex==-1)
		return;
	int pos= m_LCItinerario.SelectedIndex;

	CItinerarioDlg dlg;

	dlg.m_dtInicio.ParseDateTime(m_LCItinerario.GetItemText(pos, 0));

	dlg.m_szLugar= m_LCItinerario.GetItemText(pos, 1);
	dlg.m_szActividad=m_LCItinerario.GetItemText(pos, 2);
	dlg.m_szTemas=m_LCItinerario.GetItemText(pos, 3);
	dlg.m_szParticipantes=m_LCItinerario.GetItemText(pos, 4);
	dlg.m_szAuditor=m_LCItinerario.GetItemText(pos, 5);
	dlg.m_szDuracion=m_LCItinerario.GetItemText(pos, 6);

	if(dlg.DoModal()==IDOK) {

		m_LCItinerario.SetItemText(pos, 0, dlg.m_dtInicio.GetFechaHora());
		m_LCItinerario.SetItemText(pos, 1, dlg.m_szLugar);
		m_LCItinerario.SetItemText(pos, 2, dlg.m_szActividad);
		m_LCItinerario.SetItemText(pos, 3, dlg.m_szTemas);
		m_LCItinerario.SetItemText(pos, 4, dlg.m_szParticipantes);
		m_LCItinerario.SetItemText(pos, 5, dlg.m_szAuditor);
		m_LCItinerario.SetItemText(pos, 6, dlg.m_szDuracion);
	}
}

void CAuditoriaInternaView::OnNMRClickLitinerario(NMHDR *pNMHDR, LRESULT *pResult)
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

void CAuditoriaInternaView::OnBnClickedBmenos()
{
	if(m_LCItinerario.SelectedIndex==-1)
		return;
	if(m_LCItinerario.GetItemData(m_LCItinerario.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM itinerario_auditoria_interna_calidad WHERE id='%d'", m_LCItinerario.GetItemData(m_LCItinerario.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCItinerario.DeleteItem(m_LCItinerario.SelectedIndex);
}

void CAuditoriaInternaView::OnBnClickedBmas()
{
	CItinerarioDlg dlg;
	if(dlg.DoModal()==IDOK) {
		int pos= m_LCItinerario.AddItem(dlg.m_dtInicio.GetFechaHora());
		m_LCItinerario.SetItemText(pos, 1, dlg.m_szLugar);
		m_LCItinerario.SetItemText(pos, 2, dlg.m_szActividad);
		m_LCItinerario.SetItemText(pos, 3, dlg.m_szTemas);
		m_LCItinerario.SetItemText(pos, 4, dlg.m_szParticipantes);
		m_LCItinerario.SetItemText(pos, 5, dlg.m_szAuditor);
		m_LCItinerario.SetItemText(pos, 6, dlg.m_szDuracion);
	}
}

void CAuditoriaInternaView::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM auditoria_interna_calidad", query_numero, this);
	Clean();
}

void CAuditoriaInternaView::OnBnClickedOk()
{
	CQuery auditoria("auditoria_interna_calidad");
	CMyTime tiempo;

	m_DTFecha.GetTime(tiempo);
	auditoria["fecha"]=tiempo.GetFormatoMysql();
	auditoria["criterios"]=m_ECriterio.Text;
	auditoria["objetivos"]=m_EObjetivo.Text;
	auditoria["documentos"]=m_EDocumento.Text;
	auditoria["alcance"]= m_EAlcance.Text;

	m_pConector->Query("START TRANSACTION;");
	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->QueryModal(auditoria.GetInsert(),&valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(auditoria.GetUpdate("id='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCItinerario.GetItemCount(); i++) {

		CQuery itinerario("itinerario_auditoria_interna_calidad");

		tiempo.ParseDateTime(m_LCItinerario.GetItemText(i, 0));
		itinerario["inicio"]=tiempo.GetFormatoMysql(true);
		itinerario["lugar"]=m_LCItinerario.GetItemText(i, 1);
		itinerario["actividad"]=m_LCItinerario.GetItemText(i, 2);
		itinerario["temas"]=m_LCItinerario.GetItemText(i, 3);
		itinerario["participantes"]=m_LCItinerario.GetItemText(i, 4);
		itinerario["auditor"]=m_LCItinerario.GetItemText(i, 5);
		itinerario["duracion"]=m_LCItinerario.GetItemText(i, 6);

		if(m_LCItinerario.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCItinerario.GetItemData(i));
			m_pConector->Query(itinerario.GetUpdate(temp));
		} else {
			itinerario["auditoria"]= m_szCurrentID;
			m_pConector->Query(itinerario.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CAuditoriaInternaView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CAuditoriaInternaView::OnBnClickedBfiltro()
{
	CQuery query("auditoria_interna_calidad");

	query["Número"]="id";
	query["Fecha"]="DATE_FORMAT(fecha, '%d/%m/%Y')";
	query["Criterios"]="criterios";
	query["Objetivos"]="objetivos";

	COleDateTime tiempo;
	m_DTFecha.GetTime(tiempo);

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(tiempo.Format("YEAR(fecha)='%Y'")), "Año " + tiempo.Format("%Y"));
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CAuditoriaInternaView::OnLvnKeydownLitinerario(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}


void CAuditoriaInternaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CAuditoriaInternaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CAuditoriaInternaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CAuditoriaInternaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CAuditoriaInternaView::OnFileSendMailRange(UINT id) {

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


BOOL CAuditoriaInternaView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CAuditoriaInternaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CAuditoriaInternaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CAuditoriaInternaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
