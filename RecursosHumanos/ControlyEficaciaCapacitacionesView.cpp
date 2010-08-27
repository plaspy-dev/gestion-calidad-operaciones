// ControlyEficaciaCapacitacionesView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "ControlyEficaciaCapacitacionesView.h"
# include "../comun/comun.h"

// CControlyEficaciaCapacitacionesView

IMPLEMENT_DYNCREATE(CControlyEficaciaCapacitacionesView, CConectorFormView)

CControlyEficaciaCapacitacionesView::CControlyEficaciaCapacitacionesView()
	: CConectorFormView(CControlyEficaciaCapacitacionesView::IDD)
{
	m_pFormViewPrint=NULL;
}

CControlyEficaciaCapacitacionesView::~CControlyEficaciaCapacitacionesView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CControlyEficaciaCapacitacionesView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_EPERSONAL, m_EPersonal);
	DDX_Control(pDX, IDC_EEFICACIA, m_EEficacia);
	DDX_Control(pDX, IDC_BUTTON2, m_BCancelar);
	DDX_Control(pDX, IDC_BUTTON1, m_BAceptar);
	DDX_Control(pDX, IDC_LASISTENTES, m_LCAsistentes);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_SARCHIVOLINK, m_SArchivo);
	DDX_Control(pDX, IDC_BEXAMINAR, m_BExaminar);
	DDX_Control(pDX, IDC_BELIMINAR, m_BEliminar);
}

BEGIN_MESSAGE_MAP(CControlyEficaciaCapacitacionesView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CControlyEficaciaCapacitacionesView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BUTTON1, &CControlyEficaciaCapacitacionesView::OnBnClickedAceptar)
	ON_BN_CLICKED(IDC_BUTTON2, &CControlyEficaciaCapacitacionesView::OnBnClickedCancelar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BMAS, &CControlyEficaciaCapacitacionesView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CControlyEficaciaCapacitacionesView::OnBnClickedBmenos)
	ON_NOTIFY(NM_RCLICK, IDC_LASISTENTES, &CControlyEficaciaCapacitacionesView::OnNMRClickLasistentes)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LASISTENTES, &CControlyEficaciaCapacitacionesView::OnLvnKeydownLasistentes)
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
	ON_BN_CLICKED(IDC_SARCHIVOLINK, &CControlyEficaciaCapacitacionesView::OnBnClickedSarchivo)
	ON_BN_CLICKED(IDC_BEXAMINAR, &CControlyEficaciaCapacitacionesView::OnBnClickedBexaminar)
	ON_BN_CLICKED(IDC_BELIMINAR, &CControlyEficaciaCapacitacionesView::OnBnClickedBeliminar)
END_MESSAGE_MAP()


// CControlyEficaciaCapacitacionesView diagnostics

#ifdef _DEBUG
void CControlyEficaciaCapacitacionesView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CControlyEficaciaCapacitacionesView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CControlyEficaciaCapacitacionesView message handlers

void CControlyEficaciaCapacitacionesView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Control y eficacia de capacitación");
	
	m_EObjetivo.InitMultiline();
	m_EPersonal.InitMultiline();
	m_EEficacia.InitMultiline();

	m_LCAsistentes.SetEdit(m_LCAsistentes.AddColumn("Asistente"));
	m_LCAsistentes.SetEdit(m_LCAsistentes.AddColumn("Cargo"));
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCAsistentes.SetImageList(&m_imageList2, LVSIL_SMALL);
	m_LCAsistentes.AutoSizeColumns();
	m_LCAsistentes.Init();
	m_SArchivo.m_bDefaultClickProcess=true;

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancelar();
}

void CControlyEficaciaCapacitacionesView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CControlyEficaciaCapacitacionesView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("capacitacion");

	query["objetivo"]="capacitacion.objetivo";
	query["personal"]="capacitacion.personal";
	query["fecha"]="capacitacion.fecha";
	query["eficacia"]="capacitacion.eficacia";

	if(m_pUsuario3->IsAdmin(this)) {
		m_pConector->Query(query.GetSelect("capacitacion.id='" + temp + "'"),query_capacitacion, this);
	} else {
		CString join, condicion;
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=capacitacion.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("capacitacion.id='%s' AND modificaciones.usuario='%d' GROUP BY capacitacion.id", temp, m_pUsuario3->GetID());
		m_pConector->Query(query.GetSelect(condicion, join),query_capacitacion, this);
	}
}

void CControlyEficaciaCapacitacionesView::OnBnClickedAceptar()
{
	CMyTime tiempo;
	CQuery query("capacitacion");

	if(m_EObjetivo.Text.IsEmpty()) {

		SetError("Por favor ingrese un objetivo", &m_EObjetivo, 2);
		return;
	}
	if(m_EPersonal.Text.IsEmpty()) {

		SetError("Por favor ingrese un objetivo", &m_EPersonal, 2);
		return;
	}
	if(m_LCAsistentes.GetItemCount()==0) {

		SetError("Por favor ingrese un asistente", &m_BMas, 2);
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();

	query["objetivo"]=m_EObjetivo.Text;
	query["personal"]=m_EPersonal.Text;
	query["eficacia"]=m_EEficacia.Text;

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1)
			return ;
		m_szCurrentID=valores[0];
	} else {

		CString temp;
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCAsistentes.GetItemCount(); i++) {

		CQuery asistentes("asistente_capacitacion");

		asistentes["asistente"]=m_LCAsistentes.GetItemText(i,0);
		asistentes["cargo"]= m_LCAsistentes.GetItemText(i, 1);

		if(m_LCAsistentes.GetItemData(i)) {

			CString temp;
			temp.Format("id='%d'", m_LCAsistentes.GetItemData(i));
			m_pConector->Query(asistentes.GetUpdate(temp));
		} else {
			asistentes["capacitacion"]= m_szCurrentID;
			m_pConector->Query(asistentes.GetInsert());
		}
	}

	CQuery archivo("documento_capacitacion");
	archivo["nombre"]= m_pArchivos.m_szArchivo;
	if(m_pArchivos.HasFile()) {
		if(!m_pArchivos.GetID()) 
			archivo["capacitacion"]=m_szCurrentID;
		GetUploadDlg(&archivo, &m_pArchivos, "Subiendo " + m_pArchivos.m_szArchivo);
	} else {
		CString temp;
		if(m_pArchivos.GetID()) {
			temp.Format("id='%d'", m_pArchivos.GetID());
			m_pConector->Query(archivo.GetUpdate(temp));
		} else {
			archivo["capacitacion"]=m_szCurrentID;
			m_pConector->Query(archivo.GetInsert());
		}
	}

	OnBnClickedCancelar();
}

void CControlyEficaciaCapacitacionesView::OnBnClickedCancelar()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM capacitacion", query_numero, this);	
}

void CControlyEficaciaCapacitacionesView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EObjetivo.Text="";
	m_EPersonal.Text="";
	m_EEficacia.Text="";
	m_LCAsistentes.DeleteAllItems();

	m_pArchivos.Clean();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BEliminar.EnableWindow(false);
}

LRESULT CControlyEficaciaCapacitacionesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero=query[0];
			} else if(query.GetID()==query_capacitacion) {

				m_szCurrentID= m_szOldNumero;

				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EObjetivo.Text= query["objetivo"];
				m_EPersonal.Text= query["personal"];
				m_EEficacia.Text= query["eficacia"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCAsistentes.Mensaje="Cargando asistentes";

				CQuery asistentes("asistente_capacitacion");

				asistentes+="id";
				asistentes+="asistente";
				asistentes+="cargo";

				m_pConector->Query(asistentes.GetSelect("capacitacion='" + m_szCurrentID + "'"), query_asistentes, this);

				CQuery archivo("documento_capacitacion");
				archivo+="id";
				archivo+="nombre";
				m_pConector->Query(archivo.GetSelect("capacitacion='" + m_szCurrentID + "'"), query_documentacion, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_asistentes) {

				int pos= m_LCAsistentes.AddItem(query["asistente"]);
				m_LCAsistentes.SetItemText(pos, 1, query["cargo"]);
				m_LCAsistentes.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_archivo) {
				m_pArchivos.SetFile(query.GetBinaryData());
				AfxGetApp()->EndWaitCursor();
				if(m_pArchivos.HasFile())
					OnBnClickedSarchivo();
			} else if(query.GetID()==query_documentacion) {

				m_pArchivos.SetID(atoi(query["id"]));
				m_pArchivos.m_szArchivo= query["nombre"];

				m_SArchivo.SetWindowText(m_pArchivos.m_szArchivo);
				m_SArchivo.SetURL("");
				m_SArchivo.SizeToContent();
				m_BEliminar.EnableWindow(!m_pArchivos.m_szArchivo.IsEmpty());
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_asistentes) {
				m_LCAsistentes.Mensaje="No hay asistentes";
				m_LCAsistentes.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CControlyEficaciaCapacitacionesView::OnBnClickedBmas()
{
	m_LCAsistentes.EditCampo(0,m_LCAsistentes.AddItem(""));
}

void CControlyEficaciaCapacitacionesView::OnBnClickedBmenos()
{
	if(m_LCAsistentes.SelectedIndex==-1)
		return;
	if(m_LCAsistentes.GetItemData(m_LCAsistentes.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString query;
		query.Format("DELETE FROM asistente_capacitacion WHERE id='%d'", m_LCAsistentes.GetItemData(m_LCAsistentes.SelectedIndex));
		m_pConector->Query(query);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCAsistentes.DeleteItem(m_LCAsistentes.SelectedIndex);
}

void CControlyEficaciaCapacitacionesView::OnEditar() {

	if(m_LCAsistentes.SelectedIndex==-1)
		return;
	m_LCAsistentes.EditCampo(0, m_LCAsistentes.SelectedIndex);
}

void CControlyEficaciaCapacitacionesView::OnNMRClickLasistentes(NMHDR *pNMHDR, LRESULT *pResult)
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

void CControlyEficaciaCapacitacionesView::OnLvnKeydownLasistentes(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CControlyEficaciaCapacitacionesView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CControlyEficaciaCapacitacionesView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CControlyEficaciaCapacitacionesView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CControlyEficaciaCapacitacionesView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CControlyEficaciaCapacitacionesView::OnFileSendMailRange(UINT id) {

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


BOOL CControlyEficaciaCapacitacionesView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CControlyEficaciaCapacitacionesView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CControlyEficaciaCapacitacionesView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CControlyEficaciaCapacitacionesView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CControlyEficaciaCapacitacionesView::OnBnClickedSarchivo()
{
	if(m_pArchivos.GetID() && !m_pArchivos.m_szArchivo.IsEmpty() && !m_pArchivos.HasFile() ) { // cargamos el archivo de la base de datos

		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documento_capacitacion WHERE id='%d'", m_pArchivos.GetID());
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

void CControlyEficaciaCapacitacionesView::OnBnClickedBexaminar()
{
	CFileDialog dlg(true);
	if(dlg.DoModal()==IDOK) {
		if(!m_pArchivos.SetFile(dlg.GetPathName())) {
			AfxMessageBox("No se puede tener acceso al archivo '" + dlg.GetPathName() + "'.\nCompruebe que el archivo no este siendo usado por otra aplicación.", MB_ICONERROR);
			return;
		}
		m_pArchivos.m_szArchivo= dlg.GetFileName();
		m_SArchivo.SetWindowText(m_pArchivos.m_szArchivo);
		m_SArchivo.SetURL("");
		m_SArchivo.SizeToContent();
		m_BEliminar.EnableWindow(!m_pArchivos.m_szArchivo.IsEmpty());
	}
}

void CControlyEficaciaCapacitacionesView::OnBnClickedBeliminar()
{
	m_pArchivos.m_szArchivo="";
	m_pArchivos.GetArchivo()->RemoveAll();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BEliminar.EnableWindow(false);
}