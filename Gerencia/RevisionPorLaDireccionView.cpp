// RevisionPorLaDireccionView.cpp : implementation file
//

#include "stdafx.h"
#include "gerencia.h"
#include "RevisionPorLaDireccionView.h"
# include "../comun/comun.h"

// CRevisionPorLaDireccionView

IMPLEMENT_DYNCREATE(CRevisionPorLaDireccionView, CFormViewOrganizationExample17)

CRevisionPorLaDireccionView::CRevisionPorLaDireccionView()
	: CFormViewOrganizationExample17(CRevisionPorLaDireccionView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MG-004","3","03/02/2010");
}

CRevisionPorLaDireccionView::~CRevisionPorLaDireccionView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CRevisionPorLaDireccionView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_EFecha);
	DDX_Control(pDX, IDC_EPROCESO, m_EProceso);
	DDX_Control(pDX, IDC_ERESPONSABLE, m_EResponsable);
	DDX_Control(pDX, IDC_ERESULTADOS, m_EResultados);
	DDX_Control(pDX, IDC_EDOCUMENTOS, m_EDocumentos);
	DDX_Control(pDX, IDC_ENOCONFORMIDADES, m_ENoConformidades);
	DDX_Control(pDX, IDC_ERETROALIMENTACION, m_ERetroalimentacion);
	DDX_Control(pDX, IDC_EINDICADORES, m_EIndicadores);
	DDX_Control(pDX, IDC_ECORRECTIVAS, m_ECorrectivas);
	DDX_Control(pDX, IDC_EPREVENTIVAS, m_EPreventivas);
	DDX_Control(pDX, IDC_LACCIONES, m_LCAcciones);
	DDX_Control(pDX, IDC_BADD, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EFORTALEZAS, m_EFortalezas);
	DDX_Control(pDX, IDC_BACEPTAR, m_BAceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CRevisionPorLaDireccionView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CRevisionPorLaDireccionView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LACCIONES, &CRevisionPorLaDireccionView::OnNMRClickLacciones)
	ON_BN_CLICKED(IDC_BADD, &CRevisionPorLaDireccionView::OnBnClickedBadd)
	ON_BN_CLICKED(IDC_BMENOS, &CRevisionPorLaDireccionView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDC_BACEPTAR, &CRevisionPorLaDireccionView::OnBnClickedBaceptar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CRevisionPorLaDireccionView::OnBnClickedBcancelar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000,OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LACCIONES, &CRevisionPorLaDireccionView::OnLvnKeydownLacciones)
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


// CRevisionPorLaDireccionView diagnostics

#ifdef _DEBUG
void CRevisionPorLaDireccionView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CRevisionPorLaDireccionView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CRevisionPorLaDireccionView message handlers

void CRevisionPorLaDireccionView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Revisión por la dirección");
	m_EResultados.InitMultiline();
	m_EDocumentos.InitMultiline();
	m_ENoConformidades.InitMultiline();
	m_ERetroalimentacion.InitMultiline();
	m_EIndicadores.InitMultiline();
	m_ECorrectivas.InitMultiline();
	m_EPreventivas.InitMultiline();
	m_EFortalezas.InitMultiline();

	m_LCAcciones.Init();

	m_LCAcciones.SetEdit(m_LCAcciones.AddColumn("Acción", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCAcciones.SetEdit(m_LCAcciones.AddColumn("Responsable"));
	m_LCAcciones.SetEdit(m_LCAcciones.AddColumn("Recursos asociados", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);

	m_LCAcciones.AutoSizeColumns();
	m_LCAcciones.Mensaje="No hay acciones";

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedBcancelar();
}

void CRevisionPorLaDireccionView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CRevisionPorLaDireccionView::Clean() {

	m_szCurrentID="";
	m_EFecha.SetTime(CMyTime(true));
	m_EProceso.Text="";
	m_EResponsable.Text="";
	m_EResultados.Text="";
	m_EDocumentos.Text="";
	m_ENoConformidades.Text="";
	m_ERetroalimentacion.Text="";
	m_EIndicadores.Text="";
	m_ECorrectivas.Text="";
	m_EPreventivas.Text="";
	m_LCAcciones.DeleteAllItems();
	m_EFortalezas.Text="";
}

void CRevisionPorLaDireccionView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery revision("revision_direccion");

	revision+="fecha";
	revision+="proceso";
	revision+="responsable";
	revision+="resultados";
	revision+="documentos";
	revision+="noconformidades";
	revision+="retroalimentacion";
	revision+="indicadores";
	revision+="accionescorrectivas";
	revision+="accionespreventivas";
	revision+="fortalezas";

	m_pConector->Query(revision.GetSelect("id='" + temp + "'"),query_revision, this);
}

void CRevisionPorLaDireccionView::OnNMRClickLacciones(NMHDR *pNMHDR, LRESULT *pResult)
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

void CRevisionPorLaDireccionView::OnBnClickedBadd()
{
	m_LCAcciones.EditCampo(0,m_LCAcciones.AddItem("Nueva"));
}

void CRevisionPorLaDireccionView::OnBnClickedBmenos()
{
	if(m_LCAcciones.SelectedIndex==-1)
		return;
	if(m_LCAcciones.GetItemData(m_LCAcciones.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM acciones_revision_direccion WHERE id='%d'", m_LCAcciones.GetItemData(m_LCAcciones.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCAcciones.DeleteItem(m_LCAcciones.SelectedIndex);
}

void CRevisionPorLaDireccionView::OnEditar() {

	if(m_LCAcciones.SelectedIndex==-1)
		return;
	m_LCAcciones.EditCampo(0, m_LCAcciones.SelectedIndex);
}

void CRevisionPorLaDireccionView::OnBnClickedBaceptar()
{
	CMyTime tiempo;

	CQuery query("revision_direccion");
	m_EFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["proceso"]= m_EProceso.Text;
	query["responsable"]= m_EResponsable.Text;
	query["resultados"]= m_EResultados.Text;
	query["documentos"]= m_EDocumentos.Text;
	query["noconformidades"]= m_ENoConformidades.Text;
	query["retroalimentacion"]= m_ERetroalimentacion.Text;
	query["indicadores"]= m_EIndicadores.Text;
	query["accionescorrectivas"]= m_ECorrectivas.Text;
	query["accionespreventivas"]= m_EPreventivas.Text;
	query["fortalezas"]= m_EFortalezas.Text;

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

	for(int i=0; i<m_LCAcciones.GetItemCount(); i++) {

		CQuery acciones("acciones_revision_direccion");
		acciones["accion"]= m_LCAcciones.GetItemText(i, 0);
		acciones["responsable"]= m_LCAcciones.GetItemText(i, 1);
		acciones["recursos"]= m_LCAcciones.GetItemText(i, 2);

		if(m_LCAcciones.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCAcciones.GetItemData(i));
			m_pConector->Query(acciones.GetUpdate(temp));
		} else {
			acciones["revision_direccion"]=m_szCurrentID;
			m_pConector->Query(acciones.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedBcancelar();
}

void CRevisionPorLaDireccionView::OnBnClickedBcancelar()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM revision_direccion", query_numero, this);
	Clean();
}

LRESULT CRevisionPorLaDireccionView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_revision) {
			
				m_szCurrentID= m_szOldNumero;
				m_EFecha.SetTime(CMyTime(query["fecha"]));
				m_EProceso.Text= query["proceso"];
				m_EResponsable.Text= query["responsable"];
				m_EResultados.Text= query["resultados"];
				m_EDocumentos.Text= query["documentos"];
				m_ENoConformidades.Text= query["noconformidades"];
				m_ERetroalimentacion.Text= query["retroalimentacion"];
				m_EIndicadores.Text= query["indicadores"];
				m_ECorrectivas.Text= query["accionescorrectivas"];
				m_EPreventivas.Text= query["accionespreventivas"];
				m_EFortalezas.Text= query["fortalezas"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCAcciones.Mensaje="Cargando acciones";

				CQuery acciones("acciones_revision_direccion");

				acciones+="id";
				acciones+="accion";
				acciones+="responsable";
				acciones+="recursos";

				m_pConector->Query(acciones.GetSelect("revision_direccion='" + m_szCurrentID + "'"), query_acciones, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_acciones) {

				int pos= m_LCAcciones.AddItem(query["accion"]);
				m_LCAcciones.SetItemText(pos, 1, query["responsable"]);
				m_LCAcciones.SetItemText(pos, 2, query["recursos"]);
				m_LCAcciones.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_acciones) {
				
				m_LCAcciones.Mensaje="No hay acciones";
				m_LCAcciones.AutoSizeColumns();
			}
			break;
	}
	return 0;
}


void CRevisionPorLaDireccionView::OnLvnKeydownLacciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CRevisionPorLaDireccionView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CRevisionPorLaDireccionView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CRevisionPorLaDireccionView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}
void CRevisionPorLaDireccionView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CRevisionPorLaDireccionView::OnFileSendMailRange(UINT id) {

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

BOOL CRevisionPorLaDireccionView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CRevisionPorLaDireccionView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CRevisionPorLaDireccionView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CRevisionPorLaDireccionView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
