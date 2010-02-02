// InformeAuditoriaCalidad.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "InformeAuditoriaCalidad.h"
# include "../comun/comun.h"

// CInformeAuditoriaCalidad

IMPLEMENT_DYNCREATE(CInformeAuditoriaCalidad, CConectorFormView)

CInformeAuditoriaCalidad::CInformeAuditoriaCalidad()
	: CConectorFormView(CInformeAuditoriaCalidad::IDD)
{
	m_pFormViewPrint=NULL;
}

CInformeAuditoriaCalidad::~CInformeAuditoriaCalidad()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CInformeAuditoriaCalidad::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EPREPARADOPOR, m_EPreparadoPor);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_LAUDITORES, m_LCAuditores);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EACTIVIDADES, m_EActividades);
	DDX_Control(pDX, IDC_EHALLAZGOS, m_EHallazgos);
	DDX_Control(pDX, IDC_EFORTALEZAS, m_EFortalezas);
	DDX_Control(pDX, IDC_EDEBILIDADES, m_EDebilidades);
	DDX_Control(pDX, IDC_EPOSIBILIDADES, m_EPosibilidades);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CInformeAuditoriaCalidad, CConectorFormView)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CInformeAuditoriaCalidad::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LAUDITORES, &CInformeAuditoriaCalidad::OnNMRClickLauditores)
	ON_BN_CLICKED(IDC_BMAS, &CInformeAuditoriaCalidad::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CInformeAuditoriaCalidad::OnBnClickedBmenos)
	ON_BN_CLICKED(IDOK, &CInformeAuditoriaCalidad::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CInformeAuditoriaCalidad::OnBnClickedCancel)
	ON_WM_DESTROY()
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LAUDITORES, &CInformeAuditoriaCalidad::OnLvnKeydownLauditores)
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


// CInformeAuditoriaCalidad diagnostics

#ifdef _DEBUG
void CInformeAuditoriaCalidad::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CInformeAuditoriaCalidad::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CInformeAuditoriaCalidad message handlers
void CInformeAuditoriaCalidad::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CInformeAuditoriaCalidad::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Informe de auditoria interna de calidad");

	m_BIr.SetBitmap(::GetFlechaIr());
	m_EObjetivo.InitMultiline();
	m_EActividades.InitMultiline();
	m_EHallazgos.InitMultiline();
	m_EFortalezas.InitMultiline();
	m_EDebilidades.InitMultiline();
	m_EPosibilidades.InitMultiline();

	m_LCAuditores.AddColumn("Numero");
	m_LCAuditores.SetEdit(m_LCAuditores.AddColumn("Nombre"));
	m_LCAuditores.SetEdit(m_LCAuditores.AddColumn("Proyecto"));
	m_LCAuditores.SetEdit(m_LCAuditores.AddColumn("Cargo"));

	m_LCAuditores.Mensaje="No hay auditores";
	m_LCAuditores.AutoSizeColumns();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCAuditores.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CInformeAuditoriaCalidad::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EPreparadoPor.Text="";
	m_ECargo.Text="";
	m_EObjetivo.Text="";
	m_LCAuditores.DeleteAllItems();
	m_EActividades.Text="";
	m_EHallazgos.Text="";
	m_EFortalezas.Text="";
	m_EDebilidades.Text="";
	m_EPosibilidades.Text="";
}

void CInformeAuditoriaCalidad::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery informe("informe_auditoria_interna");

	informe+="fecha";
	informe+="preparadopor";
	informe+="cargo";
	informe+="objetivo";
	informe+="actividades";
	informe+="hallazgos";
	informe+="fortalezas";
	informe+="debilidades";
	informe+="mejoras";

	m_pConector->Query(informe.GetSelect("id='" + temp + "'"),query_informe, this);
}

LRESULT CInformeAuditoriaCalidad::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szOldNumero= query[0];
			} else if(query.GetID()==query_informe) {
				m_szCurrentID= m_szOldNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EPreparadoPor.Text= query["preparadopor"];
				m_ECargo.Text= query["cargo"];
				m_EObjetivo.Text= query["objetivo"];
				m_EActividades.Text= query["actividades"];
				m_EHallazgos.Text= query["hallazgos"];
				m_EFortalezas.Text= query["fortalezas"];
				m_EDebilidades.Text= query["debilidades"];
				m_EPosibilidades.Text= query["mejoras"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCAuditores.Mensaje="Cargando auditores";
				CQuery auditores("auditores_informe_auditoria_interna");

				auditores+="id";
				auditores+="nombre";
				auditores+="proyecto";
				auditores+="cargo";

				m_pConector->Query(auditores.GetSelect("informe='" +  m_szCurrentID + "'"), query_auditores, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_auditores) {
				CString temp;
				int pos= m_LCAuditores.AddItem("");
				temp.Format("%d", pos+1);
				m_LCAuditores.SetItemText(pos, 0, temp);
				m_LCAuditores.SetItemText(pos, 1, query["nombre"]);
				m_LCAuditores.SetItemText(pos, 2, query["proyecto"]);
				m_LCAuditores.SetItemText(pos, 3, query["cargo"]);
				m_LCAuditores.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_auditores) {
				m_LCAuditores.Mensaje="No se encontraron auditores";
				m_LCAuditores.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CInformeAuditoriaCalidad::OnNMRClickLauditores(NMHDR *pNMHDR, LRESULT *pResult)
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

void CInformeAuditoriaCalidad::OnEditar() {

	if(m_LCAuditores.SelectedIndex==-1)
		return;
	m_LCAuditores.EditCampo(1, m_LCAuditores.SelectedIndex);
}

void CInformeAuditoriaCalidad::OnBnClickedBmas()
{
	CString temp;
	int pos=m_LCAuditores.AddItem("");
	temp.Format("%d", pos+1);
	m_LCAuditores.SetItemText(pos, 0, temp);
	m_LCAuditores.SetItemText(pos, 1, "Nuevo");
	m_LCAuditores.EditCampo(1, pos);
}

void CInformeAuditoriaCalidad::OnBnClickedBmenos()
{
	if(m_LCAuditores.SelectedIndex==-1)
		return;
	if(m_LCAuditores.GetItemData(m_LCAuditores.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM auditores_informe_auditoria_interna WHERE id='%d'", m_LCAuditores.GetItemData(m_LCAuditores.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCAuditores.DeleteItem(m_LCAuditores.SelectedIndex);
}

void CInformeAuditoriaCalidad::OnBnClickedOk()
{
	CQuery informe("informe_auditoria_interna");
	CMyTime tiempo;

	m_DTFecha.GetTime(tiempo);
	informe["fecha"]=tiempo.GetFormatoMysql();
	informe["preparadopor"]= m_EPreparadoPor.Text;
	informe["cargo"]= m_ECargo.Text;
	informe["objetivo"]= m_EObjetivo.Text;
	informe["actividades"]=m_EActividades.Text;
	informe["hallazgos"]=m_EHallazgos.Text;
	informe["fortalezas"]= m_EFortalezas.Text;
	informe["debilidades"]= m_EDebilidades.Text;
	informe["mejoras"]=m_EPosibilidades.Text;

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->Find(informe.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID=valores[0];
	} else {
		m_pConector->Query(informe.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));
	for(int i=0; i<m_LCAuditores.GetItemCount(); i++) {
		
		CQuery auditores("auditores_informe_auditoria_interna");

		auditores["nombre"]=m_LCAuditores.GetItemText(i, 1);
		auditores["proyecto"]=m_LCAuditores.GetItemText(i, 2);
		auditores["cargo"]=m_LCAuditores.GetItemText(i, 3);

		if(m_LCAuditores.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCAuditores.GetItemData(i));
			m_pConector->Query(auditores.GetUpdate(temp));
		} else {
			auditores["informe"]= m_szCurrentID;
			m_pConector->Query(auditores.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CInformeAuditoriaCalidad::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM informe_auditoria_interna", query_numero, this);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	Clean();
}

void CInformeAuditoriaCalidad::OnLvnKeydownLauditores(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CInformeAuditoriaCalidad::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CInformeAuditoriaCalidad::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CInformeAuditoriaCalidad::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CInformeAuditoriaCalidad::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CInformeAuditoriaCalidad::OnFileSendMailRange(UINT id) {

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


BOOL CInformeAuditoriaCalidad::OnPreparePrinting(CPrintInfo* pInfo)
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

void CInformeAuditoriaCalidad::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CInformeAuditoriaCalidad::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CInformeAuditoriaCalidad::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
