// ProgramaDeAuditoriaView.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "ProgramaDeAuditoriaView.h"
#include "ProgramaAuditoriaDlg.h"
# include "../comun/comun.h"
// CProgramaDeAuditoriaView

IMPLEMENT_DYNCREATE(CProgramaDeAuditoriaView, CConectorFormView)

CProgramaDeAuditoriaView::CProgramaDeAuditoriaView()
	: CConectorFormView(CProgramaDeAuditoriaView::IDD)
{
	m_pFormViewPrint=NULL;
}

CProgramaDeAuditoriaView::~CProgramaDeAuditoriaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CProgramaDeAuditoriaView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_LPROGRAMAS, m_LCProgramas);
	DDX_Control(pDX, IDC_BADD, m_BMas);
	DDX_Control(pDX, IDC_BDEL, m_BMenos);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CProgramaDeAuditoriaView, CConectorFormView)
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
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CProgramaDeAuditoriaView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CProgramaDeAuditoriaView message handlers

void CProgramaDeAuditoriaView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CProgramaDeAuditoriaView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Programa de auditorías internas de calidad");
	
	m_LCProgramas.Init();

	m_LCProgramas.AddColumn("Proyecto", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCProgramas.AddColumn("Macroproceso", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCProgramas.AddColumn("Proceso", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCProgramas.AddColumn("Numerales ISO", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCProgramas.AddColumn("Auditor");
	m_LCProgramas.AddColumn("Auditado");
	m_LCProgramas.AddColumn("Procedimiento", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCProgramas.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCProgramas.AutoSizeColumns();
	m_LCProgramas.Mensaje="No hay programas";

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CProgramaDeAuditoriaView::Clean() {

	m_szCurrentID="";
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
	int pos= m_LCProgramas.SelectedIndex;

	CProgramaAuditoriaDlg dlg;

	dlg.m_szPrograma= m_LCProgramas.GetItemText(pos, 0);
	dlg.m_szMacroproceso= m_LCProgramas.GetItemText(pos, 1);
	dlg.m_szProceso= m_LCProgramas.GetItemText(pos, 2);
	dlg.m_szNumerales= m_LCProgramas.GetItemText(pos, 3);
	dlg.m_szAuditor= m_LCProgramas.GetItemText(pos, 4);
	dlg.m_szAuditado= m_LCProgramas.GetItemText(pos, 5);
	dlg.m_szProcedimiento= m_LCProgramas.GetItemText(pos, 6);
	
	if(dlg.DoModal()==IDOK) {

		m_LCProgramas.SetItemText(pos, 0, dlg.m_szPrograma);
		m_LCProgramas.SetItemText(pos, 1, dlg.m_szMacroproceso);
		m_LCProgramas.SetItemText(pos, 2, dlg.m_szProceso);
		m_LCProgramas.SetItemText(pos, 3, dlg.m_szNumerales);
		m_LCProgramas.SetItemText(pos, 4, dlg.m_szAuditor);
		m_LCProgramas.SetItemText(pos, 5, dlg.m_szAuditado);
		m_LCProgramas.SetItemText(pos, 6, dlg.m_szProcedimiento);
	}
}

void CProgramaDeAuditoriaView::OnBnClickedBadd()
{
	CProgramaAuditoriaDlg dlg;
	if(dlg.DoModal()==IDOK) {

		int pos= m_LCProgramas.AddItem(dlg.m_szPrograma);

		m_LCProgramas.SetItemText(pos, 1, dlg.m_szMacroproceso);
		m_LCProgramas.SetItemText(pos, 2, dlg.m_szProceso);
		m_LCProgramas.SetItemText(pos, 3, dlg.m_szNumerales);
		m_LCProgramas.SetItemText(pos, 4, dlg.m_szAuditor);
		m_LCProgramas.SetItemText(pos, 5, dlg.m_szAuditado);
		m_LCProgramas.SetItemText(pos, 6, dlg.m_szProcedimiento);
	}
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

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(query.GetUpdate("id='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCProgramas.GetItemCount(); i++) {

		CQuery programa("programa_auditoria_interna");

		programa["proyecto"]=m_LCProgramas.GetItemText(i, 0);
		programa["macroproceso"]=m_LCProgramas.GetItemText(i, 1);
		programa["proceso"]=m_LCProgramas.GetItemText(i, 2);
		programa["manuales"]=m_LCProgramas.GetItemText(i, 3);
		programa["auditor"]=m_LCProgramas.GetItemText(i, 4);
		programa["auditado"]=m_LCProgramas.GetItemText(i, 5);
		programa["procedimiento"]=m_LCProgramas.GetItemText(i, 6);

		if(m_LCProgramas.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCProgramas.GetItemData(i));
			m_pConector->Query(programa.GetUpdate(temp));
		} else {
			programa["auditoria"]= m_szCurrentID;
			m_pConector->Query(programa.GetInsert());
		}
	}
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
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCProgramas.Mensaje="Cargando programas";

				CQuery programa("programa_auditoria_interna");
				programa+="id";
				programa+="proyecto";
				programa+="macroproceso";
				programa+="proceso";
				programa+="manuales";
				programa+="auditor";
				programa+="auditado";
				programa+="procedimiento";

				m_pConector->Query(programa.GetSelect("auditoria='" + m_szCurrentID + "'"), query_programas, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_programas) {
				int pos= m_LCProgramas.AddItem(query["proyecto"]);
				m_LCProgramas.SetItemData(pos, atoi(query["id"]));
				m_LCProgramas.SetItemText(pos, 1, query["macroproceso"]);
				m_LCProgramas.SetItemText(pos, 2, query["proceso"]);
				m_LCProgramas.SetItemText(pos, 3, query["manuales"]);
				m_LCProgramas.SetItemText(pos, 4, query["auditor"]);
				m_LCProgramas.SetItemText(pos, 5, query["auditado"]);
				m_LCProgramas.SetItemText(pos, 6, query["procedimiento"]);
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
	m_pFormViewPrint= new CPrintFormView();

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
