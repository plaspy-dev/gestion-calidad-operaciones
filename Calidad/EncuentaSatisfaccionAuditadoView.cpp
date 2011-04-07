// EncuentaSatisfaccionAuditadoView.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "EncuentaSatisfaccionAuditadoView.h"
# include "../comun/comun.h"

// CEncuentaSatisfaccionAuditadoView

IMPLEMENT_DYNCREATE(CEncuentaSatisfaccionAuditadoView, CFormViewOrganizationExample17)

CEncuentaSatisfaccionAuditadoView::CEncuentaSatisfaccionAuditadoView()
	: CFormViewOrganizationExample17(CEncuentaSatisfaccionAuditadoView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-009","3","03/03/2010");
}

CEncuentaSatisfaccionAuditadoView::~CEncuentaSatisfaccionAuditadoView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CEncuentaSatisfaccionAuditadoView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EAUDITADO, m_EAuditado);
	DDX_Control(pDX, IDC_LPREGUNTAS, m_LCPreguntas);
	DDX_Control(pDX, IDC_BMAS, m_BMAs);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EDEBILIDADES, m_EDebilidades);
	DDX_Control(pDX, IDC_EFORTALEZAS, m_EFortalezas);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CEncuentaSatisfaccionAuditadoView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CEncuentaSatisfaccionAuditadoView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LPREGUNTAS, &CEncuentaSatisfaccionAuditadoView::OnNMRClickLpreguntas)
	ON_BN_CLICKED(IDC_BMAS, &CEncuentaSatisfaccionAuditadoView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CEncuentaSatisfaccionAuditadoView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDOK, &CEncuentaSatisfaccionAuditadoView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CEncuentaSatisfaccionAuditadoView::OnBnClickedCancel)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPREGUNTAS, &CEncuentaSatisfaccionAuditadoView::OnLvnKeydownLpreguntas)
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


// CEncuentaSatisfaccionAuditadoView diagnostics

#ifdef _DEBUG
void CEncuentaSatisfaccionAuditadoView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CEncuentaSatisfaccionAuditadoView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CEncuentaSatisfaccionAuditadoView message handlers

void CEncuentaSatisfaccionAuditadoView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CEncuentaSatisfaccionAuditadoView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Encuesta de satisfacción del auditado");
	m_EFortalezas.InitMultiline();
	m_EDebilidades.InitMultiline();

	m_LCPreguntas.SetEdit(m_LCPreguntas.AddColumn("Pregunta"));
	m_LCPreguntas.SetEdit(m_LCPreguntas.AddColumn("Respuesta"));

	m_LCPreguntas.Mensaje="No hay preguntas";
	m_LCPreguntas.AutoSizeColumns();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCPreguntas.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCPreguntas.Init();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();


	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=25 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedpreguntas, this);
}

void CEncuentaSatisfaccionAuditadoView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EAuditado.Text="";
	m_LCPreguntas.DeleteAllItems();
	for(int i=0; i<m_saPreguntas.GetCount(); i++)
		m_LCPreguntas.AddItem(m_saPreguntas[i]);
	m_EDebilidades.Text="";
	m_EFortalezas.Text="";
}

void CEncuentaSatisfaccionAuditadoView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery encuesta("encuesta_satisfaccion_auditado");

	encuesta+="fecha";
	encuesta+="auditado";
	encuesta+="debilidades";
	encuesta+="fortalezas";

	m_pConector->Query(encuesta.GetSelect("id='" + temp + "'"),query_encuesta, this);
}

LRESULT CEncuentaSatisfaccionAuditadoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_encuesta) {

				m_szCurrentID= m_szOldNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EAuditado.Text= query["auditado"];
				m_EDebilidades.Text= query["debilidades"];
				m_EFortalezas.Text= query["fortalezas"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCPreguntas.Mensaje="Cargando preguntas";

				CQuery preguntas("preguntas_encuenta_satisfaccion_auditado");

				preguntas+="id";
				preguntas+="pregunta";
				preguntas+="respuesta";

				m_pConector->Query(preguntas.GetSelect("encuesta='" + m_szCurrentID + "'"), query_preguntas, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_preguntas) {

				int pos=-1;
				for(int i=0; i<m_LCPreguntas.GetItemCount(); i++) {
					if(m_LCPreguntas.GetItemText(i,0)==query["pregunta"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCPreguntas.AddItem(query["pregunta"]);
				m_LCPreguntas.SetItemText(pos, 1, query["respuesta"]);
				m_LCPreguntas.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_sharedpreguntas) {
				m_LCPreguntas.AddItem(query["nombre"]);
				m_saPreguntas.Add(query["nombre"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_preguntas) {
				m_LCPreguntas.Mensaje="No hay preguntas";
				m_LCPreguntas.AutoSizeColumns();
			} else if(query.GetID()==query_sharedpreguntas) {
				m_LCPreguntas.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CEncuentaSatisfaccionAuditadoView::OnEditar() {
	
	if(m_LCPreguntas.SelectedIndex==-1)
		return;
	m_LCPreguntas.EditCampo(0, m_LCPreguntas.SelectedIndex);
}

void CEncuentaSatisfaccionAuditadoView::OnNMRClickLpreguntas(NMHDR *pNMHDR, LRESULT *pResult)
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

void CEncuentaSatisfaccionAuditadoView::OnBnClickedBmas()
{
	m_LCPreguntas.EditCampo(0, m_LCPreguntas.AddItem("Nueva"));	
}

void CEncuentaSatisfaccionAuditadoView::OnBnClickedBmenos()
{
	if(m_LCPreguntas.SelectedIndex==-1)
		return;
	if(m_LCPreguntas.GetItemData(m_LCPreguntas.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM preguntas_encuenta_satisfaccion_auditado WHERE id='%d'", m_LCPreguntas.GetItemData(m_LCPreguntas.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCPreguntas.DeleteItem(m_LCPreguntas.SelectedIndex);
}

void CEncuentaSatisfaccionAuditadoView::OnBnClickedOk()
{
	CQuery encuesta("encuesta_satisfaccion_auditado");

	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	encuesta["fecha"]=tiempo.GetFormatoMysql();
	encuesta["auditado"]=m_EAuditado.Text;
	encuesta["debilidades"]=m_EDebilidades.Text;
	encuesta["fortalezas"]=m_EFortalezas.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->QueryModal(encuesta.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(encuesta.GetUpdate("id='" +m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCPreguntas.GetItemCount(); i++) {

		CQuery preguntas("preguntas_encuenta_satisfaccion_auditado");

		preguntas["pregunta"]=m_LCPreguntas.GetItemText(i, 0);
		preguntas["respuesta"]=m_LCPreguntas.GetItemText(i, 1);

		if(m_LCPreguntas.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCPreguntas.GetItemData(i));
			m_pConector->Query(preguntas.GetUpdate(temp));
		} else {
			preguntas["encuesta"]=m_szCurrentID;
			m_pConector->Query(preguntas.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CEncuentaSatisfaccionAuditadoView::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM encuesta_satisfaccion_auditado", query_numero, this);
	Clean();
}

void CEncuentaSatisfaccionAuditadoView::OnLvnKeydownLpreguntas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CEncuentaSatisfaccionAuditadoView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CEncuentaSatisfaccionAuditadoView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CEncuentaSatisfaccionAuditadoView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CEncuentaSatisfaccionAuditadoView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CEncuentaSatisfaccionAuditadoView::OnFileSendMailRange(UINT id) {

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

BOOL CEncuentaSatisfaccionAuditadoView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CEncuentaSatisfaccionAuditadoView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CEncuentaSatisfaccionAuditadoView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CEncuentaSatisfaccionAuditadoView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
