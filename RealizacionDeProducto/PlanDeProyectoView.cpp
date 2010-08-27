// PlanDeProyectoView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
#include "PlanDeProyectoView.h"
# include "../comun/comun.h"

// CPlanDeProyectoView

IMPLEMENT_DYNCREATE(CPlanDeProyectoView, CConectorFormView)

CPlanDeProyectoView::CPlanDeProyectoView() : CConectorFormView(CPlanDeProyectoView::IDD)
{
	m_pFormViewPrint=NULL;
}

CPlanDeProyectoView::~CPlanDeProyectoView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CPlanDeProyectoView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_DFECHA, m_DTFEcha);
	DDX_Control(pDX, IDC_ECONTRATANTE, m_EContratante);
	DDX_Control(pDX, IDC_EGERENTE, m_EGerente);
	DDX_Control(pDX, IDC_ECORDINADOR, m_ECoordinador);
	DDX_Control(pDX, IDC_EJUSTIFICACION, m_EJustificacion);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_EDescripcion);
	DDX_Control(pDX, IDC_EPRODUCTOS, m_EProductos);
	DDX_Control(pDX, IDC_ECRITERIOS, m_ECriterios);
	DDX_Control(pDX, IDC_ERIESGOS, m_ERiesgos);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}

BEGIN_MESSAGE_MAP(CPlanDeProyectoView, CConectorFormView)
	ON_BN_CLICKED(IDC_BIR, &CPlanDeProyectoView::OnBnClickedBir)
	ON_BN_CLICKED(IDC_BFILTRO, &CPlanDeProyectoView::OnBnClickedBfiltro)
	ON_BN_CLICKED(IDOK, &CPlanDeProyectoView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CPlanDeProyectoView::OnBnClickedCancel)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CPlanDeProyectoView::OnEnKillfocusEnumero)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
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


// Diagnósticos de CPlanDeProyectoView

#ifdef _DEBUG
void CPlanDeProyectoView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CPlanDeProyectoView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CPlanDeProyectoView

void CPlanDeProyectoView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Plan de proyecto");

	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());

	m_ENombre.InitMultiline();
	m_EContratante.InitMultiline();
	m_EGerente.InitMultiline();
	m_ECoordinador.InitMultiline();
	m_EJustificacion.InitMultiline();
	m_EDescripcion.InitMultiline();
	m_EProductos.InitMultiline();
	m_ECriterios.InitMultiline();
	m_ERiesgos.InitMultiline();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CPlanDeProyectoView::Clean() {

	m_szCurrentID="";
	m_ENombre.Text="";
	m_DTFEcha.SetTime(CMyTime(true));
	m_EContratante.Text="";
	m_EGerente.Text="";
	m_ECoordinador.Text="";
	m_EJustificacion.Text="";
	m_EDescripcion.Text="";
	m_EProductos.Text="";
	m_ECriterios.Text="";
	m_ERiesgos.Text="";
}

void CPlanDeProyectoView::OnBnClickedBir()
{
	
}

void CPlanDeProyectoView::OnBnClickedBfiltro()
{
	if(m_ENombre.Text.IsEmpty()) {
		SetError("Por favor ingrese un nombre",&m_ENombre, 2);
		return ;
	}

	CQuery query("plan_proyecto");

	query["Número"]="id";
	query["Fecha"]="DATE_FORMAT(fecha, '%d/%m/%Y')";
	query["Nombre"]="nombre";

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("nombre LIKE '%" + m_ENombre.Text + "%'"), "Nombre " + m_ENombre.Text);
	if(dlg) {
		m_szCurrentNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CPlanDeProyectoView::OnBnClickedOk()
{
	CQuery query("plan_proyecto");
	CMyTime tiempo;
	CString temp;

	if(m_ENombre.Text.IsEmpty()) {
		SetError("Por favor ingrese un nombre de proyecto.", &m_ENombre, 2);
		return;
	}

	if(m_EContratante.Text.IsEmpty()) {
		SetError("Por favor ingrese un contratante.", &m_EContratante, 2);
		return;
	}

	if(m_EDescripcion.Text.IsEmpty()) {
		SetError("Por favor ingrese una descripción.", &m_EDescripcion, 2);
		return;
	}


	m_DTFEcha.GetTime(tiempo);

	query["fecha"]= tiempo.GetFormatoMysql();
	query["nombre"]= m_ENombre.Text;
	query["contratante"]= m_EContratante.Text;
	query["gerente"]= m_EGerente.Text;
	query["coordinador"]= m_ECoordinador.Text;
	query["justificacion"]= m_EJustificacion.Text;
	query["descripcion"]= m_EDescripcion.Text;
	query["productos"]= m_EProductos.Text;
	query["criterios"]= m_ECriterios.Text;
	query["riesgos"]= m_ERiesgos.Text;

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1)
			return ;
		m_szCurrentID=valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	m_pConector->Query(InsertModification(m_szCurrentID));

	OnBnClickedCancel();
}

void CPlanDeProyectoView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM plan_proyecto", query_numero, this);
}

void CPlanDeProyectoView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("plan_proyecto");

	query+="fecha";
	query+="nombre";
	query+="contratante";
	query+="gerente";
	query+="coordinador";
	query+="justificacion";
	query+="descripcion";
	query+="productos";
	query+="criterios";
	query+="riesgos";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_plan, this);
}

LRESULT CPlanDeProyectoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_plan) {

				m_szCurrentID= m_szCurrentNumero;
				
				m_DTFEcha.SetTime(CMyTime(query["fecha"]));
				m_ENombre.Text= query["nombre"];
				m_EContratante.Text= query["contratante"];
				m_EGerente.Text= query["gerente"];
				m_ECoordinador.Text= query["coordinador"];
				m_EJustificacion.Text= query["justificacion"];
				m_EDescripcion.Text= query["descripcion"];
				m_EProductos.Text= query["productos"];
				m_ECriterios.Text= query["criterios"];
				m_ERiesgos.Text= query["riesgos"];

				SetModificacion(m_szCurrentID);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
			}
			break;
	}
	return 0;
}

void CPlanDeProyectoView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}


void CPlanDeProyectoView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CPlanDeProyectoView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CPlanDeProyectoView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CPlanDeProyectoView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CPlanDeProyectoView::OnFileSendMailRange(UINT id) {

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


BOOL CPlanDeProyectoView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CPlanDeProyectoView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CPlanDeProyectoView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CPlanDeProyectoView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
