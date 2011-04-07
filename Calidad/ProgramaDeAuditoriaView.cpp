// ProgramaDeAuditoriaView.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "ProgramaDeAuditoriaView.h"
#include "ProgramaAuditoriaDlg.h"
# include "../comun/comun.h"
// CProgramaDeAuditoriaView

IMPLEMENT_DYNCREATE(CProgramaDeAuditoriaView, CFormViewOrganizationExample17)

CProgramaDeAuditoriaView::CProgramaDeAuditoriaView()
	: CFormViewOrganizationExample17(CProgramaDeAuditoriaView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-005","4","02/07/2010");
}

CProgramaDeAuditoriaView::~CProgramaDeAuditoriaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CProgramaDeAuditoriaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_LPROGRAMAS, m_LCProgramas);
	DDX_Control(pDX, IDC_BADD, m_BMas);
	DDX_Control(pDX, IDC_BDEL, m_BMenos);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_EALCANCE, m_EAlcance);
}

BEGIN_MESSAGE_MAP(CProgramaDeAuditoriaView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CProgramaDeAuditoriaView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_DBLCLK, IDC_LPROGRAMAS, &CProgramaDeAuditoriaView::OnNMDblclkLprogramas)
	ON_NOTIFY(NM_RCLICK, IDC_LPROGRAMAS, &CProgramaDeAuditoriaView::OnNMRClickLprogramas)
	ON_BN_CLICKED(IDC_BADD, &CProgramaDeAuditoriaView::OnBnClickedBadd)
	ON_BN_CLICKED(IDC_BDEL, &CProgramaDeAuditoriaView::OnBnClickedBdel)
	ON_BN_CLICKED(IDCANCEL, &CProgramaDeAuditoriaView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CProgramaDeAuditoriaView::OnBnClickedOk)
	ON_COMMAND(2000,OnEditar)
	ON_COMMAND(2001, OnBnClickedBdel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPROGRAMAS, &CProgramaDeAuditoriaView::OnLvnKeydownLprogramas)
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


// CProgramaDeAuditoriaView diagnostics

#ifdef _DEBUG
void CProgramaDeAuditoriaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CProgramaDeAuditoriaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CProgramaDeAuditoriaView message handlers

void CProgramaDeAuditoriaView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CProgramaDeAuditoriaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Programa de auditorías internas de calidad");
	
	m_LCProgramas.Init();

	m_LCProgramas.SetEdit(m_LCProgramas.AddColumn("Proceso", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)),CListCtrlXP::tipocol_textomultiline);
	m_LCProgramas.SetEdit(m_LCProgramas.AddColumn("Responsable", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)),CListCtrlXP::tipocol_textomultiline);
	m_LCProgramas.SetEdit(m_LCProgramas.AddColumn("Criterios", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)),CListCtrlXP::tipocol_textomultiline);
	m_LCProgramas.SetEdit(m_LCProgramas.AddColumn("Auditor y equipo", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)),CListCtrlXP::tipocol_textomultiline);
	m_LCProgramas.SetDateTimePicker(m_LCProgramas.AddColumn("Fecha inicio", CListCtrlXP::tipocol_fechahora));
	m_LCProgramas.SetDateTimePicker(m_LCProgramas.AddColumn("Fecha final", CListCtrlXP::tipocol_fechahora), true);
	m_LCProgramas.SetEdit(m_LCProgramas.AddColumn("Observaciones", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "ancho", 200)),CListCtrlXP::tipocol_textomultiline);

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCProgramas.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCProgramas.AutoSizeColumns();
	m_LCProgramas.Mensaje="No hay programas";

	m_EAlcance.InitMultiline();
	m_EObjetivo.InitMultiline();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CProgramaDeAuditoriaView::Clean() {

	m_szCurrentID="";
	m_EObjetivo.Text="";
	m_EAlcance.Text="";
	m_DTFecha.SetTime(CMyTime(true));
	m_LCProgramas.DeleteAllItems();
}


void CProgramaDeAuditoriaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery programa("auditoria_interna");

	programa+="fecha";
	programa+="objetivo";
	programa+="alcance";

	m_pConector->Query(programa.GetSelect("id='" + temp + "'"),query_programa, this);
}

void CProgramaDeAuditoriaView::OnNMDblclkLprogramas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CProgramaDeAuditoriaView::OnNMRClickLprogramas(NMHDR *pNMHDR, LRESULT *pResult)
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

void CProgramaDeAuditoriaView::OnEditar() {

	if(m_LCProgramas.SelectedIndex==-1)
		return;
	m_LCProgramas.EditCampo(0, m_LCProgramas.SelectedIndex);
}

void CProgramaDeAuditoriaView::OnBnClickedBadd()
{
	int pos= m_LCProgramas.AddItem("Nueva");
	m_LCProgramas.EditCampo(0, pos);
}

void CProgramaDeAuditoriaView::OnBnClickedBdel()
{
	if(m_LCProgramas.SelectedIndex==-1)
		return;
	if(m_LCProgramas.GetItemData(m_LCProgramas.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM programa_auditoria_interna WHERE id='%d'", m_LCProgramas.GetItemData(m_LCProgramas.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCProgramas.DeleteItem(m_LCProgramas.SelectedIndex);
}

void CProgramaDeAuditoriaView::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM auditoria_interna", query_numero, this);
	Clean();
}

void CProgramaDeAuditoriaView::OnBnClickedOk()
{
	CMyTime tiempo;
	CQuery query("auditoria_interna");

	m_DTFecha.GetTime(tiempo);
	query["fecha"]=tiempo.GetFormatoMysql();
	query["objetivo"]= m_EObjetivo.Text;
	query["alcance"]= m_EAlcance.Text;

	if(m_EObjetivo.Text.IsEmpty()) {
		SetError("Por favor ingrese un objetivo", &m_EObjetivo, 2);
		return;
	}
	if(m_EAlcance.Text.IsEmpty()) {
		SetError("Por favor ingrese un alcance", &m_EAlcance, 2);
		return;
	}
	if(m_LCProgramas.GetItemCount()==0) {

		SetError("Por favor ingrese un programa", NULL, 2);
		OnBnClickedBadd();
		return;
	}

	m_pConector->Query("START TRANSACTION;");
	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(query.GetUpdate("id='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCProgramas.GetItemCount(); i++) {

		CQuery programa("programa_auditoria_interna");

		programa["proceso"]=m_LCProgramas.GetItemText(i, 0);
		programa["responsable"]=m_LCProgramas.GetItemText(i, 1);
		programa["criterios"]=m_LCProgramas.GetItemText(i, 2);
		programa["auditor"]=m_LCProgramas.GetItemText(i, 3);
		tiempo.ParseDateTime(m_LCProgramas.GetItemText(i, 4));
		programa["inicio"]=tiempo.GetFormatoMysql();
		tiempo.ParseDateTime(m_LCProgramas.GetItemText(i, 5));
		programa["fin"]=tiempo.GetFormatoMysql();
		programa["observaciones"]=m_LCProgramas.GetItemText(i, 6);

		if(m_LCProgramas.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCProgramas.GetItemData(i));
			m_pConector->Query(programa.GetUpdate(temp));
		} else {
			programa["auditoria"]= m_szCurrentID;
			m_pConector->Query(programa.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}


LRESULT CProgramaDeAuditoriaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szOldNumero= query[0];
			} else if(query.GetID()==query_programa) {
				m_szCurrentID= m_szOldNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EObjetivo.Text= query["objetivo"];
				m_EAlcance.Text= query["alcance"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCProgramas.Mensaje="Cargando programas";

				CQuery programa("programa_auditoria_interna");
				programa+="id";
				programa+="proceso";
				programa+="responsable";
				programa+="criterios";
				programa+="auditor";
				programa+="inicio";
				programa+="fin";
				programa+="observaciones";

				m_pConector->Query(programa.GetSelect("auditoria='" + m_szCurrentID + "'"), query_programas, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_programas) {
				int pos= m_LCProgramas.AddItem(query["proceso"]);
				m_LCProgramas.SetItemData(pos, atoi(query["id"]));
				m_LCProgramas.SetItemText(pos, 1, query["responsable"]);
				m_LCProgramas.SetItemText(pos, 2, query["criterios"]);
				m_LCProgramas.SetItemText(pos, 3, query["auditor"]);
				m_LCProgramas.SetItemText(pos, 4, CMyTime(query["inicio"]).GetFecha());
				m_LCProgramas.SetItemText(pos, 5, CMyTime(query["fin"]).GetFecha());
				m_LCProgramas.SetItemText(pos, 6, query["observaciones"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_programas) {
				m_LCProgramas.Mensaje="No hay programas";
				m_LCProgramas.AutoSizeColumns();
			}
			break;
	}
	return 0;
}
void CProgramaDeAuditoriaView::OnLvnKeydownLprogramas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBdel();
	*pResult = 0;
}
void CProgramaDeAuditoriaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CProgramaDeAuditoriaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CProgramaDeAuditoriaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CProgramaDeAuditoriaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CProgramaDeAuditoriaView::OnFileSendMailRange(UINT id) {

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


BOOL CProgramaDeAuditoriaView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CProgramaDeAuditoriaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CProgramaDeAuditoriaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CProgramaDeAuditoriaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
