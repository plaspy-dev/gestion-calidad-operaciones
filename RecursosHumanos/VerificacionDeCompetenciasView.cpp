// VerificacionDeCompetenciasView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "VerificacionDeCompetenciasView.h"
# include "../comun/comun.h"

// CVerificacionDeCompetenciasView

IMPLEMENT_DYNCREATE(CVerificacionDeCompetenciasView, CConectorFormView)

CVerificacionDeCompetenciasView::CVerificacionDeCompetenciasView()
	: CConectorFormView(CVerificacionDeCompetenciasView::IDD)
{
	m_pFormViewPrint=NULL;
}

CVerificacionDeCompetenciasView::~CVerificacionDeCompetenciasView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CVerificacionDeCompetenciasView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EACTIVIDADES, m_EActividades);
	DDX_Control(pDX, IDC_LREQUISITOS, m_LCRequisitos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_EAUTORIZACION, m_EAutorizacion);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CVerificacionDeCompetenciasView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CVerificacionDeCompetenciasView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CVerificacionDeCompetenciasView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CVerificacionDeCompetenciasView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CVerificacionDeCompetenciasView::OnBnClickedBfiltro)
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
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
END_MESSAGE_MAP()


// CVerificacionDeCompetenciasView diagnostics

#ifdef _DEBUG
void CVerificacionDeCompetenciasView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CVerificacionDeCompetenciasView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CVerificacionDeCompetenciasView message handlers

void CVerificacionDeCompetenciasView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Verificación de competencias");

	m_EActividades.InitMultiline();
	m_EObservaciones.InitMultiline();

	m_LCRequisitos.AddColumn("Requisito");
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Descripción"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Evidencias consultadas"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Cumple"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Observaciones"));

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCRequisitos.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCRequisitos.AddItem("Educación");
	m_LCRequisitos.AddItem("Formación");
	m_LCRequisitos.AddItem("Experiencia");
	m_LCRequisitos.AddItem("Habilidades");

	m_LCRequisitos.AutoSizeColumns();

	OnUpdateContratos(0,0);	

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CVerificacionDeCompetenciasView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CVerificacionDeCompetenciasView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CVerificacionDeCompetenciasView::Clean() {

	m_CBContrato.Text="";
	m_ENombre.Text="";
	m_ECargo.Text="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EActividades.Text="";
	m_EObservaciones.Text="";
	m_EAutorizacion.Text="";
	for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {
		for(int j=1; j<m_LCRequisitos.GetColumnCount(); j++) {
			m_LCRequisitos.SetItemText(i, j, "");
		}
		m_LCRequisitos.SetItemData(i, 0);
	}
}

LRESULT CVerificacionDeCompetenciasView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_verficacion) {

				m_szCurrentID= m_szOldNumero;
				m_CBContrato.Text=query["contrato"];
				m_ENombre.Text=query["nombre"];
				m_ECargo.Text=query["cargo"];
				m_EActividades.Text=query["actividades"];
				m_EObservaciones.Text=query["observaciones"];
				m_EAutorizacion.Text=query["autorizacion"];
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				CQuery requisitos("requisito_verificaion");

				requisitos+="id";
				requisitos+="requisito";
				requisitos+="descripcion";
				requisitos+="evidencias";
				requisitos+="cumple";
				requisitos+="observaciones";

				m_pConector->Query(requisitos.GetSelect("verificacion='" +m_szCurrentID +"'"), query_requisitos, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_requisitos) {

				int pos=-1;
				for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {
					if(m_LCRequisitos.GetItemText(i, 0)==query["requisito"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1) {
					pos= m_LCRequisitos.AddItem(query["requisito"]);
				}
				m_LCRequisitos.SetItemText(pos, 1, query["descripcion"]);
				m_LCRequisitos.SetItemText(pos, 2, query["evidencias"]);
				m_LCRequisitos.SetItemText(pos, 3, query["cumple"]);
				m_LCRequisitos.SetItemText(pos, 4, query["observaciones"]);
				m_LCRequisitos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_requisitos) {
				m_LCRequisitos.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CVerificacionDeCompetenciasView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("verificacion");

	query["contrato"]="verificacion.contrato";
	query["nombre"]="verificacion.nombre";
	query["cargo"]="verificacion.cargo";
	query["actividades"]="verificacion.actividades";
	query["observaciones"]="verificacion.observaciones";
	query["autorizacion"]="verificacion.autorizacion";
	query["fecha"]="verificacion.fecha";

	if(m_pUsuario3->IsAdmin(this)) {
		m_pConector->Query(query.GetSelect("verificacion.id='" + temp + "'"),query_verficacion, this);
	} else {
		CString join, condicion;
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=verificacion.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("verificacion.id='%s' AND modificaciones.usuario='%d' GROUP BY verificacion.id", temp, m_pUsuario3->GetID());
		m_pConector->Query(query.GetSelect(condicion, join),query_verficacion, this);
	}
}

void CVerificacionDeCompetenciasView::OnBnClickedOk()
{
	CQuery query("verificacion");
	CString temp;
	CMyTime tiempo;
	
	if(m_CBContrato.SelectedIndex==-1) {
		
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "verificacioncompetencias");
		return;
	}
	if(m_ENombre.Text.IsEmpty()) {

		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre", 2, "verificacioncompetencias");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {

		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "verificacioncompetencias");
		return;
	}

	query["contrato"]=m_CBContrato.Text;
	query["nombre"]=m_ENombre.Text;
	query["cargo"]=m_ECargo.Text;
	query["actividades"]=m_EActividades.Text;
	query["observaciones"]=m_EObservaciones.Text;
	query["autorizacion"]=m_EAutorizacion.Text;
	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {

		CQuery requisitos("requisito_verificaion");

		requisitos["requisito"]=m_LCRequisitos.GetItemText(i, 0);
		requisitos["descripcion"]=m_LCRequisitos.GetItemText(i, 1);
		requisitos["evidencias"]=m_LCRequisitos.GetItemText(i, 2);
		requisitos["cumple"]=m_LCRequisitos.GetItemText(i, 3);
		requisitos["observaciones"]=m_LCRequisitos.GetItemText(i, 4);

		if(m_LCRequisitos.GetItemData(i)) {
			temp.Format("id='%d'", m_LCRequisitos.GetItemData(i));
			m_pConector->Query(requisitos.GetUpdate(temp));
		} else {
			requisitos["verificacion"]=m_szCurrentID;
			m_pConector->Query(requisitos.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CVerificacionDeCompetenciasView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM verificacion", query_numero, this);
}

void CVerificacionDeCompetenciasView::OnBnClickedBfiltro()
{
	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre", 2, "CVerificacionDeCompetenciasView");
		return ;
	}

	CQuery query("verificacion");

	query["Número"]="verificacion.id";
	query["Nombre"]="verificacion.nombre";
	query["Cargo"]="verificacion.cargo";
	query["Contrato"]="verificacion.contrato";	

	CString join, condicion;

	if(m_pUsuario3->IsAdmin(this)) {
		condicion.Format("verificacion.nombre LIKE '%%%s%%'", m_ENombre.Text);
	} else {
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=verificacion.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("modificaciones.usuario='%d' AND verificacion.nombre LIKE '%%%s%%' GROUP BY verificacion.id", m_pUsuario3->GetID(), m_ENombre.Text);
	}

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(condicion, join), "Nombre " + m_ENombre.Text);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}


void CVerificacionDeCompetenciasView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CVerificacionDeCompetenciasView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CVerificacionDeCompetenciasView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CVerificacionDeCompetenciasView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CVerificacionDeCompetenciasView::OnFileSendMailRange(UINT id) {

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


BOOL CVerificacionDeCompetenciasView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CVerificacionDeCompetenciasView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CVerificacionDeCompetenciasView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CVerificacionDeCompetenciasView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
