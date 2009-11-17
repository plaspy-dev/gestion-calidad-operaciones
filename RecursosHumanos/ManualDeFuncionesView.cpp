// ManualDeFuncionesView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "ManualDeFuncionesView.h"
# include "../comun/comun.h"

// CManualDeFuncionesView

IMPLEMENT_DYNCREATE(CManualDeFuncionesView, CConectorFormView)

CManualDeFuncionesView::CManualDeFuncionesView()
	: CConectorFormView(CManualDeFuncionesView::IDD)
{
	m_pFormViewPrint=NULL;
}

CManualDeFuncionesView::~CManualDeFuncionesView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CManualDeFuncionesView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_EUNIDAD, m_EUnidad);
	DDX_Control(pDX, IDC_ERESPONSABLE, m_EResponsable);
	DDX_Control(pDX, IDC_ECARGOS, m_ESubordinados);
	DDX_Control(pDX, IDC_EELABORADOR, m_EElaborador);
	DDX_Control(pDX, IDC_EPROPOSITOS, m_EPropositos);
	DDX_Control(pDX, IDC_EFUNCIONES, m_EFunciones);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_LACTIVIDADES, m_LCActividades);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
}

BEGIN_MESSAGE_MAP(CManualDeFuncionesView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CManualDeFuncionesView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CManualDeFuncionesView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CManualDeFuncionesView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CManualDeFuncionesView::OnBnClickedBfiltro)
	ON_BN_CLICKED(IDC_BMAS, &CManualDeFuncionesView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CManualDeFuncionesView::OnBnClickedBmenos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LACTIVIDADES, &CManualDeFuncionesView::OnLvnKeydownLactividades)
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


// CManualDeFuncionesView diagnostics

#ifdef _DEBUG
void CManualDeFuncionesView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CManualDeFuncionesView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CManualDeFuncionesView message handlers

void CManualDeFuncionesView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Manual de funciones");
	
	m_EFunciones.InitMultiline();
	m_EPropositos.InitMultiline();
	
	m_LCActividades.SetEdit(m_LCActividades.AddColumn("Actividad"));
	m_LCActividades.SetEdit(m_LCActividades.AddColumn("Meta"));
	m_LCActividades.SetEdit(m_LCActividades.AddColumn("Indicador"));
	m_LCActividades.SetEdit(m_LCActividades.AddColumn("Avance"));

	m_LCActividades.AutoSizeColumns();
	m_LCActividades.Init();
	m_LCActividades.Mensaje="No hay actividades";

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCActividades.SetImageList(&m_imageList2, LVSIL_SMALL);

	OnUpdateContratos(0,0);	

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CManualDeFuncionesView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);

	return 0;
}

void CManualDeFuncionesView::OnDestroy()
{
	CConectorFormView::OnDestroy();
}

void CManualDeFuncionesView::OnEnKillfocusEnumero()
{
	Clean();

	CQuery query("funciones");

	query["fecha"]="funciones.fecha";
	query["contrato"]="funciones.contrato";
	query["cargo"]="funciones.cargo";
	query["unidadprincipal"]="funciones.unidadprincipal";
	query["responsableante"]="funciones.responsableante";
	query["cargossubordinados"]="funciones.cargossubordinados";
	query["elaboradopor"]="funciones.elaboradopor";
	query["propositos"]="funciones.propositos";
	query["funciones"]="funciones.funciones";

	if(m_pUsuario3->IsAdmin(this)) {
		m_pConector->Query(query.GetSelect("funciones.id='" + m_szOldNumero + "'"),query_funciones, this);
	} else {
		CString join, condicion;
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=funciones.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("funciones.id='%s' AND modificaciones.usuario='%d' GROUP BY funciones.id", m_szOldNumero, m_pUsuario3->GetID());
		m_pConector->Query(query.GetSelect(condicion, join),query_funciones, this);
	}
}

void CManualDeFuncionesView::OnBnClickedOk()
{
	CQuery query("funciones");
	CMyTime tiempo;
	CString temp;

	if(m_ENombre.Text.IsEmpty()) {
		SetError("Por favor ingrese un nombre.", &m_ENombre, 2);
		return;
	}
	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["cargo"]=m_ENombre.Text;
	query["unidadprincipal"]=m_EUnidad.Text;
	query["responsableante"]=m_EResponsable.Text;
	query["cargossubordinados"]=m_ESubordinados.Text;
	query["elaboradopor"]=m_EElaborador.Text;
	query["propositos"]=m_EPropositos.Text;
	query["funciones"]=m_EFunciones.Text;
	temp.Format("%d",m_CBContrato.SelectedData);
	query["contrato"]= temp;
	
	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		CString temp;
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCActividades.GetItemCount(); i++) {

		CQuery actividades("funciones_actividades");
		actividades["actividad"]= m_LCActividades.GetItemText(i, 0);
		actividades["meta"]= m_LCActividades.GetItemText(i, 1);
		actividades["indicador"]= m_LCActividades.GetItemText(i, 2);
		actividades["avance"]= m_LCActividades.GetItemText(i, 3);

		if(m_LCActividades.GetItemData(i)) {
			
			temp.Format("id='%d'", m_LCActividades.GetItemData(i));
			m_pConector->Query(actividades.GetUpdate(temp));
		} else {
			
			actividades["funciones"]= m_szCurrentID;
			m_pConector->Query(actividades.GetInsert());
		}
	}

	OnBnClickedCancel();
}

void CManualDeFuncionesView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_szCurrentID="";
	m_ENombre.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM funciones", query_numero, this);
}

void CManualDeFuncionesView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_ENombre.Text="";
	m_EUnidad.Text="";
	m_EResponsable.Text="";
	m_ESubordinados.Text="";
	m_EElaborador.Text="";
	m_EPropositos.Text="";
	m_EFunciones.Text="";
	m_CBContrato.Text="";
	m_LCActividades.DeleteAllItems();
}

LRESULT CManualDeFuncionesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_szOldNumero=query[0];
			} else if(query.GetID()==query_funciones) {

				m_szCurrentID= m_szOldNumero;

				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_ENombre.Text= query["cargo"];
				m_EUnidad.Text= query["unidadprincipal"];
				m_EResponsable.Text= query["responsableante"];
				m_ESubordinados.Text= query["cargossubordinados"];
				m_EElaborador.Text= query["elaboradopor"];
				m_EPropositos.Text= query["propositos"];
				m_EFunciones.Text= query["funciones"];
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCActividades.Mensaje="Cargando actividades";
				CQuery funciones_actividades("funciones_actividades");
				
				funciones_actividades+="id";
				funciones_actividades+="actividad";
				funciones_actividades+="meta";
				funciones_actividades+="indicador";
				funciones_actividades+="avance";

				m_pConector->Query(funciones_actividades.GetSelect("funciones='" + m_szCurrentID + "'"), query_actividades, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_actividades) {

				int pos= m_LCActividades.AddItem(query["actividad"]);
				m_LCActividades.SetItemText(pos, 1, query["meta"]);
				m_LCActividades.SetItemText(pos, 2, query["indicador"]);
				m_LCActividades.SetItemText(pos, 3, query["avance"]);
				m_LCActividades.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_actividades) {
				
				m_LCActividades.AutoSizeColumns();
				m_LCActividades.Mensaje="No hay actividades";
			}
			break;
	}
	return 0;
}


void CManualDeFuncionesView::OnBnClickedBfiltro()
{
	if(m_ENombre.Text.IsEmpty() && m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre o seleccione un contrato", 2, "CManualDeFuncionesView");
		return ;
	}

	CString temp,titulo, join;
	CQuery query("funciones");

	query["Número"]="funciones.id";
	query["Cargo"]="funciones.cargo";
	query["Contrato"]="IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central')";
	query["Fecha"]="DATE_FORMAT(funciones.fecha,'%d/%m/%Y')";

	if(m_CBContrato.SelectedIndex!=-1) {
		titulo="Contrato " + m_CBContrato.Text;
		temp.Format("funciones.contrato='%d'", m_CBContrato.SelectedData);
	}
	if(!m_ENombre.Text.IsEmpty()) {
		if(!temp.IsEmpty()) {
			temp+=" OR ";
			titulo+=" y ";
		}
		temp+= "funciones.cargo LIKE '%"+ m_ENombre.Text + "%'";
		titulo+="Nombre " + m_ENombre.Text;
	}
	join="LEFT JOIN contratos ON (contratos.id=funciones.contrato) LEFT JOIN shared ON (shared.id=contratos.unidad) LEFT JOIN entidades ON (entidades.id=contratos.cliente) ";

	if(m_pUsuario3->IsAdmin(this)) {

	} else {
		join.Format(join + "LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=funciones.id)", GetRuntimeClass()->m_lpszClassName);
		CString condicion;
		condicion.Format(" AND modificaciones.usuario='%d'", m_pUsuario3->GetID());
		temp+=condicion;
	}

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(temp, join), titulo);
	if(dlg) {

		m_szOldNumero= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CManualDeFuncionesView::OnBnClickedBmas()
{
	m_LCActividades.EditCampo(0,m_LCActividades.AddItem(""));
}

void CManualDeFuncionesView::OnBnClickedBmenos()
{
	if(m_LCActividades.SelectedIndex==-1)
		return;
	if(m_LCActividades.GetItemData(m_LCActividades.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM funciones_actividades WHERE id='%d'", m_LCActividades.GetItemData(m_LCActividades.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCActividades.DeleteItem(m_LCActividades.SelectedIndex);
}

void CManualDeFuncionesView::OnLvnKeydownLactividades(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CManualDeFuncionesView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CManualDeFuncionesView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CManualDeFuncionesView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CManualDeFuncionesView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CManualDeFuncionesView::OnFileSendMailRange(UINT id) {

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

BOOL CManualDeFuncionesView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CManualDeFuncionesView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CManualDeFuncionesView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CManualDeFuncionesView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
