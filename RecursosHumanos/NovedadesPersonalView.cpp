// NovedadesPersonalView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "NovedadesPersonalView.h"
# include "../comun/comun.h"

// CNovedadesPersonalView

IMPLEMENT_DYNCREATE(CNovedadesPersonalView, CFormViewOrganizationExample17)

CNovedadesPersonalView::CNovedadesPersonalView()
	: CFormViewOrganizationExample17(CNovedadesPersonalView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-220","2","03/03/2010");
}

CNovedadesPersonalView::~CNovedadesPersonalView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CNovedadesPersonalView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EPROYECTO, m_EProyecto);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_DHASTA, m_DTHasta);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_EINFORMADOR, m_EInformador);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_CAPROBADO, m_CAprobado);
	DDX_Control(pDX, IDC_CNOMBRE, m_CBNombre);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CNovedadesPersonalView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CNovedadesPersonalView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CNovedadesPersonalView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNovedadesPersonalView::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BFILTRO, &CNovedadesPersonalView::OnBnClickedBfiltro)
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
	ON_BN_CLICKED(IDC_CAPROBADO, OnBnClickedCaprobado)
END_MESSAGE_MAP()


// CNovedadesPersonalView diagnostics

#ifdef _DEBUG
void CNovedadesPersonalView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CNovedadesPersonalView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CNovedadesPersonalView message handlers

void CNovedadesPersonalView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Novedades de personal");

	m_EObservaciones.InitMultiline();
	m_CAprobado.EnableWindow(m_pUsuario3->IsAdmin(this));

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=15 AND (szReservado IS NULL OR szReservado!=-1)"), query_tipos, this);

	m_pConector->Query("SELECT nombre FROM recurso_humano WHERE activo=1 GROUP BY nombre", query_nombres, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CNovedadesPersonalView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CNovedadesPersonalView::Clean() {

	m_szCurrentID="";
	m_szAprobado="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_CBNombre.Text="";
	m_ECargo.Text="";
	m_EProyecto.Text="";
	m_CBTipo.Text="";
	m_DTDesde.SetTime(tiempo);
	m_DTHasta.SetTime(tiempo);
	m_EObservaciones.Text="";
	m_EInformador.Text="";
	m_CAprobado.SetCheck(0);
	OnBnClickedCaprobado();
}

LRESULT CNovedadesPersonalView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szOldNumero=query[0];
			} else if(query.GetID()==query_tipos) {
				m_CBTipo.SetItemData(m_CBTipo.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_novedades) {

				m_szCurrentID= m_szOldNumero;
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_CBNombre.Text= query["nombre"];
				m_ECargo.Text= query["cargo"];
				m_EProyecto.Text= query["proyecto"];
				m_EObservaciones.Text= query["observaciones"];
				m_CBTipo.SelectedData= atoi(query["tipo"]);
				tiempo.SetStringDateTime(query["desde"]);
				m_DTDesde.SetTime(tiempo);
				tiempo.SetStringDateTime(query["hasta"]);
				m_DTHasta.SetTime(tiempo);
				m_EInformador.Text= query["informador"];
				m_szAprobado= query["aprobador"];
				m_CAprobado.SetCheck(!query["aprobador"].IsEmpty());
				if(!query["aprobador"].IsEmpty())
					m_CAprobado.SetWindowText("Aprobado por: " + query["aprobador"]);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_nombres) {
				m_CBNombre.AddString(query[0]);
			} else if(query.GetID()==query_insertar) {
				m_pConector->Query(InsertModification(query[0]));
			}
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

void CNovedadesPersonalView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("novedad");

	query["fecha"]="novedad.fecha";
	query["nombre"]="novedad.nombre";
	query["cargo"]="novedad.cargo";
	query["proyecto"]="novedad.proyecto";
	query["observaciones"]="novedad.observaciones";
	query["tipo"]="novedad.tipo";
	query["desde"]="novedad.desde";
	query["hasta"]="novedad.hasta";
	query["informador"]="novedad.informador";
	query["aprobador"]="novedad.aprobador";

	if(m_pUsuario3->IsAdmin(this)) {
		m_pConector->Query(query.GetSelect("novedad.id='" + temp + "'"),query_novedades, this);
	} else {
		CString join, condicion;
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=novedad.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("novedad.id='%s' AND modificaciones.usuario='%d' GROUP BY novedad.id", temp, m_pUsuario3->GetID());
		m_pConector->Query(query.GetSelect(condicion, join),query_novedades, this);
	}
}

void CNovedadesPersonalView::OnBnClickedOk()
{
	CQuery query("novedad");
	CMyTime tiempo;
	CString temp;

	if(m_CBNombre.Text.IsEmpty()) {
		SetErrorEx(&m_CBNombre, "Por favor ingrese un nombre", 2, "novedades");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "novedades");
		return;
	}
	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo", 2, "novedades");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["nombre"]= m_CBNombre.Text;
	query["cargo"]= m_ECargo.Text;
	query["proyecto"]= m_EProyecto.Text;
	query["observaciones"]= m_EObservaciones.Text;
	temp.Format("%d", m_CBTipo.SelectedData);
	query["tipo"]= temp;
	m_DTDesde.GetTime(tiempo);
	query["desde"]= tiempo.GetFormatoMysql();
	m_DTHasta.GetTime(tiempo);
	query["hasta"]= tiempo.GetFormatoMysql();
	query["informador"]= m_EInformador.Text;
	if(m_pUsuario3->IsAdmin(this)) {
		if(m_szAprobado.IsEmpty()==m_CAprobado.GetCheck()) {
			query["aprobador"]= m_CAprobado.GetCheck() ? m_pUsuario3->GetNombreCompleto() : "";
		}
	}

	if(m_szCurrentID.IsEmpty()) {
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		m_pConector->Query(InsertModification(m_szCurrentID));
	}

	OnBnClickedCancel();
}

void CNovedadesPersonalView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM novedad", query_numero, this);	
}

void CNovedadesPersonalView::OnBnClickedBfiltro()
{
	if(m_CBNombre.Text.IsEmpty()) {
		SetErrorEx(&m_CBNombre, "Por favor ingrese un nombre", 2, "novedadespersonal");
		return ;
	}

	CQuery query("novedad");

	query["Número"]="novedad.id";
	query["Nombre"]="novedad.nombre";
	query["Cargo"]="novedad.cargo";
	query["Fecha"]="DATE_FORMAT(novedad.fecha, '%Y/%m/%d')";

	CString join, condicion;

	if(m_pUsuario3->IsAdmin(this)) {
		condicion.Format("novedad.nombre LIKE '%%%s%%'", m_CBNombre.Text);
	} else {
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=novedad.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("modificaciones.usuario='%d' AND novedad.nombre LIKE '%%%s%%' GROUP BY novedad.id", m_pUsuario3->GetID(), m_CBNombre.Text);
	}

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(condicion, join), "Nombre " + m_CBNombre.Text);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}	
}

void CNovedadesPersonalView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CNovedadesPersonalView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CNovedadesPersonalView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CNovedadesPersonalView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CNovedadesPersonalView::OnFileSendMailRange(UINT id) {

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


BOOL CNovedadesPersonalView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CNovedadesPersonalView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CNovedadesPersonalView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CNovedadesPersonalView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CNovedadesPersonalView::OnBnClickedCaprobado()
{
	m_CAprobado.SetWindowText(m_CAprobado.GetCheck() ? ("Aprobado por: " + m_pUsuario3->GetNombreCompleto()) : "Sin aprobar");
}
