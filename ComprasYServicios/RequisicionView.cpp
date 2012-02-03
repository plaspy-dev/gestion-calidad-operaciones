// RequisicionView.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "RequisicionView.h"
# include "../comun/comun.h"

// CRequisicionView

IMPLEMENT_DYNCREATE(CRequisicionView, CFormViewOrganizationExample17)

CRequisicionView::CRequisicionView()
	: CFormViewOrganizationExample17(CRequisicionView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-212","4","03/03/2010");
}

CRequisicionView::~CRequisicionView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CRequisicionView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ESOLICITANTE, m_ESolicitante);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_LSOLICITUDES, m_LCSolicitudes);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_CESTADO, m_CBEstado);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_CAPROBADOPOR, m_BAprobado);
}

BEGIN_MESSAGE_MAP(CRequisicionView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CRequisicionView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CRequisicionView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CRequisicionView::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BMENOS, &CRequisicionView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDC_BMAS, &CRequisicionView::OnBnClickedBmas)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LSOLICITUDES, &CRequisicionView::OnLvnKeydownLsolicitudes)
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
	ON_BN_CLICKED(IDC_CAPROBADOPOR, &CRequisicionView::OnBnClickedCaprobadopor)
END_MESSAGE_MAP()


// CRequisicionView diagnostics

#ifdef _DEBUG
void CRequisicionView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CRequisicionView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CRequisicionView message handlers

void CRequisicionView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Requisición");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";
	m_EObjetivo.InitMultiline();
	m_EObjetivo.Mensaje="Objetivos";
	
	m_LCSolicitudes.AddColumn("Cantidad", CListCtrlXP::tipocol_numero);
	m_LCSolicitudes.AddColumn("Descripción");

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCSolicitudes.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCSolicitudes.SetEdit(0, CListCtrlXP::tipocol_numero);
	m_LCSolicitudes.SetEdit(1);
	m_LCSolicitudes.SetEdit(2);

	m_LCSolicitudes.AutoSizeColumns();
	m_LCSolicitudes.Mensaje="No hay solicitudes";
	m_LCSolicitudes.Init();

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=8 AND (szReservado IS NULL OR szReservado!=-1)"), query_estados, this);

	OnUpdateContratos(0,0);
	
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_BAprobado.EnableWindow(m_pUsuario3->IsAdmin(this));
	OnBnClickedCancel();
}

LRESULT CRequisicionView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);

	return 0;
}

void CRequisicionView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

LRESULT CRequisicionView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_requisicion) {
				m_szCurrentID= m_szCurrentNumero;

				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_ESolicitante.Text= query["solicitante"];
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				m_EObservaciones.Text= query["observaciones"];
				m_EObjetivo.Text=query["objetivos"];
				m_CBEstado.SelectedData= atoi(query["estado"]);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
				m_BAprobado.SetCheck(atoi(query["aprobado"]));
				m_nAprobado= atoi(query["aprobado"]);
				if(m_BAprobado.GetCheck()) 
					m_pConector->Query("SELECT nombre FROM usuario WHERE id='" + query["aprobado"] + "'", query_aprobador, this);

				m_LCSolicitudes.Mensaje="Cargando requisiciones";
				CQuery requisicion("descripcion_requisicion");
				
				requisicion+="id";
				requisicion+="descripcion";
				requisicion+="cantidad";

				m_pConector->Query(requisicion.GetSelect("requisicion='" + m_szCurrentNumero + "'"), query_descripcion, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_descripcion) {

				int pos=m_LCSolicitudes.AddItem(query["cantidad"]);
				m_LCSolicitudes.SetItemData(pos, atoi(query["id"]));
				m_LCSolicitudes.SetItemText(pos, 1, query["descripcion"]);

			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_estados) {
				m_CBEstado.SetItemData(m_CBEstado.AddString(query["nombre"]),atoi(query["id"]));
			} else if(query.GetID()==query_aprobador) {
				m_BAprobado.SetWindowText("Aprobado por " + query[0]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_descripcion) {
				m_LCSolicitudes.Mensaje="No se encontraron requisiciones";
				m_LCSolicitudes.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CRequisicionView::Clean() {

	m_szCurrentID="";
	m_nAprobado=0;
	m_BAprobado.SetCheck(false);
	m_EObservaciones.Text="";
	m_EObjetivo.Text="";
	m_DTFecha.SetTime(CMyTime(true));
	m_ESolicitante.Text="";
	m_CBEstado.Text="";
	m_CBContrato.Text="";
	m_LCSolicitudes.DeleteAllItems();
	OnBnClickedCaprobadopor();
}

void CRequisicionView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("requisicion");

	query+="fecha";
	query+="solicitante";
	query+="contrato";
	query+="observaciones";
	query+="objetivos";
	query+="estado";
	query+="aprobado";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_requisicion, this);
}

void CRequisicionView::OnBnClickedOk()
{
	CQuery query("requisicion");
	CString temp;
	CMyTime tiempo;

	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Debe seleccionar un contrato.", 2, "requisicion");
		return;
	}
	if(m_CBEstado.SelectedIndex==-1) {
		SetErrorEx(&m_CBEstado, "Debe seleccionar un estado.", 2, "requisicion");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["solicitante"]= m_ESolicitante.Text;
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]= temp;
	temp.Format("%d", m_CBEstado.SelectedData);
	query["estado"]= temp;
	query["observaciones"]= m_EObservaciones.Text;
	query["objetivos"]=m_EObjetivo.Text;
	if(m_nAprobado && m_BAprobado.GetCheck()) {
		// no se hace nada
	} else {
		temp.Format("%d", m_BAprobado.GetCheck() ? m_pUsuario3->GetID() : 0);
		query["aprobado"]=temp;
	}

	m_pConector->Query("START TRANSACTION;");
	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return ;
		}
		m_szCurrentID=valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCSolicitudes.GetItemCount(); i++) {

		CQuery descripcion("descripcion_requisicion");

		descripcion["cantidad"]=m_LCSolicitudes.GetItemText(i, 0);
		descripcion["descripcion"]=m_LCSolicitudes.GetItemText(i, 1);

		if(m_LCSolicitudes.GetItemData(i)) {
			temp.Format("id='%d'", m_LCSolicitudes.GetItemData(i));
			m_pConector->Query(descripcion.GetUpdate(temp));
		} else {
			descripcion["requisicion"]= m_szCurrentID;
			m_pConector->Query(descripcion.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CRequisicionView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM requisicion", query_numero, this);
}

void CRequisicionView::OnBnClickedBmenos()
{
	if(m_LCSolicitudes.SelectedIndex==-1)
		return;
	if(m_LCSolicitudes.GetItemData(m_LCSolicitudes.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM descripcion_requisicion WHERE id='%d'", m_LCSolicitudes.GetItemData(m_LCSolicitudes.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCSolicitudes.DeleteItem(m_LCSolicitudes.SelectedIndex);
}

void CRequisicionView::OnBnClickedBmas()
{
	int pos= m_LCSolicitudes.AddItem("");
	m_LCSolicitudes.SetItemText(pos, 2, "Nuevo");
	m_LCSolicitudes.EditCampo(0, pos);
}

void CRequisicionView::OnLvnKeydownLsolicitudes(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}


void CRequisicionView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CRequisicionView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CRequisicionView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}
void CRequisicionView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CRequisicionView::OnFileSendMailRange(UINT id) {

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


BOOL CRequisicionView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CRequisicionView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CRequisicionView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CRequisicionView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CRequisicionView::OnBnClickedCaprobadopor()
{
	m_BAprobado.SetWindowText(m_BAprobado.GetCheck() ? ("Aprobado por " + m_pUsuario3->GetNombreCompleto()) : "Sin aprobar");
}
