// ControlyEficaciaCapacitacionesView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "ControlyEficaciaCapacitacionesView.h"
# include "../comun/comun.h"

# define TAMANO_DATECTRL	100
// CControlyEficaciaCapacitacionesView

IMPLEMENT_DYNCREATE(CControlyEficaciaCapacitacionesView, CFormViewOrganizationExample17)

CControlyEficaciaCapacitacionesView::CControlyEficaciaCapacitacionesView()
	: CFormViewOrganizationExample17(CControlyEficaciaCapacitacionesView::IDD)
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
	CFormViewOrganizationExample17::DoDataExchange(pDX);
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
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMASDOCUMENTOS, m_BMasDocumentos);
	DDX_Control(pDX, IDC_BMENOSDOCUMENTOS, m_BMenosDocumentos);
}

BEGIN_MESSAGE_MAP(CControlyEficaciaCapacitacionesView, CFormViewOrganizationExample17)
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
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CControlyEficaciaCapacitacionesView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CControlyEficaciaCapacitacionesView::OnNMDblclkLdocumentos)
	ON_BN_CLICKED(IDC_BMASDOCUMENTOS, &CControlyEficaciaCapacitacionesView::OnBnClickedBmasdocumentos)
	ON_BN_CLICKED(IDC_BMENOSDOCUMENTOS, &CControlyEficaciaCapacitacionesView::OnBnClickedBmenosdocumentos)
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenosdocumentos)
END_MESSAGE_MAP()


// CControlyEficaciaCapacitacionesView diagnostics

#ifdef _DEBUG
void CControlyEficaciaCapacitacionesView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CControlyEficaciaCapacitacionesView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CControlyEficaciaCapacitacionesView message handlers

void CControlyEficaciaCapacitacionesView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Control y eficacia de capacitación");
	
	m_EObjetivo.InitMultiline();
	m_EPersonal.InitMultiline();
	m_EEficacia.InitMultiline();

	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
	m_LCDocumentos.AddColumn("Ubicación");

	m_LCDocumentos.Mensaje="No hay documentos";

	CImageList m_imageList;
	m_imageList.Create(1,20,ILC_COLOR4,1,1);

	m_LCDocumentos.SetImageList(&m_imageList,LVSIL_SMALL);
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	m_LCAsistentes.SetEdit(m_LCAsistentes.AddColumn("Asistente"));
	m_LCAsistentes.SetEdit(m_LCAsistentes.AddColumn("Cargo"));
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCAsistentes.SetImageList(&m_imageList2, LVSIL_SMALL);
	m_LCAsistentes.AutoSizeColumns();
	m_LCAsistentes.Init();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancelar();
}

void CControlyEficaciaCapacitacionesView::OnDestroy()
{
	m_ENumero.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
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

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return ;
		}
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

	CString temp;

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documento_capacitacion");
		if(info->m_szDocumento.IsEmpty()) {
			if(temp.IsEmpty())
				continue;
		}
		ASSERT(info);
		documentos["documento"]=info->m_szDocumento;
		documentos["nombre"]=info->m_szArchivo;
		documentos["fecha"]= info->m_dtFecha.GetFormatoMysql();
		documentos["ubicacion"]= info->m_szUbicacion;
		if(info->m_szArchivo.IsEmpty()) { // limpiamos el archivo.
			documentos["archivo"]="";
			info->GetArchivo()->RemoveAll();
		}
		if(info->HasFile()) {
			if(temp.IsEmpty()) 
				documentos["capacitacion"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["capacitacion"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}
	m_pConector->Query("COMMIT;");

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

	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}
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

				CQuery documentos("documento_capacitacion");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("capacitacion='" + m_szCurrentID + "'"), query_documentacion, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_asistentes) {

				int pos= m_LCAsistentes.AddItem(query["asistente"]);
				m_LCAsistentes.SetItemText(pos, 1, query["cargo"]);
				m_LCAsistentes.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_archivo) {
				CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
				ASSERT(info);
				if(info) {
					info->SetFile(query.GetBinaryData());
					AfxGetApp()->EndWaitCursor();
					if(info->HasFile())
						OnVerDocumento();
				} else {
					AfxGetApp()->EndWaitCursor();
				}
			} else if(query.GetID()==query_documentacion) {

				int pos= m_LCDocumentos.AddItem(query["documento"]);
				CArchivosID *info= new CArchivosID(atoi(query["id"]));
				info->m_szDocumento=query["documento"];
				info->m_szArchivo= query["nombre"];
				info->m_dtFecha= CMyTime(query["fecha"]);
				info->m_szUbicacion= query["ubicacion"];

				m_LCDocumentos.SetItemData(pos, ( DWORD_PTR) info);
				m_LCDocumentos.SetItemText(pos, 1, query["nombre"]);
				m_LCDocumentos.SetItemText(pos, 2, CMyTime(query["fecha"]).GetFecha());
				m_LCDocumentos.SetItemText(pos, 3, query["ubicacion"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_asistentes) {
				m_LCAsistentes.Mensaje="No hay asistentes";
				m_LCAsistentes.AutoSizeColumns();
			} else if(query.GetID()==query_documentacion) {
				m_LCDocumentos.AutoSizeColumns();
				if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
					int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
					m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
					m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
				}
				m_LCDocumentos.Mensaje="No se encontraron documentos.";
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

void CControlyEficaciaCapacitacionesView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
			menu.AppendMenu(MF_STRING, 4000, "&Ver archivo");
		menu.AppendMenu(MF_STRING, 4001, "&Editar");
		menu.AppendMenu(MF_STRING, 4002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CControlyEficaciaCapacitacionesView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CControlyEficaciaCapacitacionesView::OnBnClickedBmasdocumentos()
{
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector);
	if(dlg) {

		CArchivosID *info= new CArchivosID();
		*info= dlg->m_pArchivo;
		int pos= m_LCDocumentos.AddItem(info->m_szDocumento);
		m_LCDocumentos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCDocumentos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCDocumentos.SetItemText(pos, 3, info->m_szUbicacion);
		m_LCDocumentos.SetItemData(pos, (DWORD_PTR) info);
		delete dlg;
	}	
}

void CControlyEficaciaCapacitacionesView::OnBnClickedBmenosdocumentos()
{
	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	if(m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
		temp.Format("DELETE FROM asistente_capacitacion WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CControlyEficaciaCapacitacionesView::OnVerDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM asistente_capacitacion WHERE id='%d'", info->GetID());
		m_pConector->QueryBinary(temp, query_archivo, this);
		return;
	}
	if(!info->HasFile())
		return;
	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(info->m_szArchivo);
	if(info->SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);
}

void CControlyEficaciaCapacitacionesView::OnEditarDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	int pos= m_LCDocumentos.SelectedIndex;

	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(pos);
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector, info);
	if(dlg) {

		*info= dlg->m_pArchivo;
		m_LCDocumentos.SetItemText(pos, 0, info->m_szDocumento);
		m_LCDocumentos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCDocumentos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCDocumentos.SetItemText(pos, 3, info->m_szUbicacion);
		delete dlg;
	}
}