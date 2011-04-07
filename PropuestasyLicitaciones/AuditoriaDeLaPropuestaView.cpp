// AuditoriaDeLaPropuestaView.cpp : implementation file
//

#include "stdafx.h"
# include "PropuestasyLicitaciones.h"
#include "AuditoriaDeLaPropuestaView.h"
# include "../comun/comun.h"
# include <IOFile/IOFile.h>
// CAuditoriaDeLaPropuestaView

IMPLEMENT_DYNCREATE(CAuditoriaDeLaPropuestaView, CFormViewOrganizationExample17)

CAuditoriaDeLaPropuestaView::CAuditoriaDeLaPropuestaView()
	: CFormViewOrganizationExample17(CAuditoriaDeLaPropuestaView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MP-100C","1","06/21/2010");
}

CAuditoriaDeLaPropuestaView::~CAuditoriaDeLaPropuestaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CAuditoriaDeLaPropuestaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EAUDITORES, m_EAuditores);
	DDX_Control(pDX, IDC_EENTIDAD, m_EEntidad);
	DDX_Control(pDX, IDC_EPRESUPUESTO, m_EPresupuesto);
	DDX_Control(pDX, IDC_EMEDIO, m_EMedio);
	DDX_Control(pDX, IDC_CCLASE, m_CBClase);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_DEAUDITORIA, m_DTEAuditoria);
	DDX_Control(pDX, IDC_DEPROPUESTA, m_DTEPropuesta);
	DDX_Control(pDX, IDC_LREQUISITOS, m_LCRequisitos);
	DDX_Control(pDX, IDC_BADD, m_BAgregar);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_EOBSERVACIONESADICIONALES, m_EObservacionesAdicionales);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CAuditoriaDeLaPropuestaView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CAuditoriaDeLaPropuestaView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LREQUISITOS, &CAuditoriaDeLaPropuestaView::OnNMRClickLrequisitos)
	ON_BN_CLICKED(IDC_BADD, &CAuditoriaDeLaPropuestaView::OnBnClickedBadd)
	ON_BN_CLICKED(IDC_BMENOS, &CAuditoriaDeLaPropuestaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDOK, &CAuditoriaDeLaPropuestaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAuditoriaDeLaPropuestaView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LREQUISITOS, &CAuditoriaDeLaPropuestaView::OnLvnKeydownLrequisitos)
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

// CAuditoriaDeLaPropuestaView diagnostics

#ifdef _DEBUG
void CAuditoriaDeLaPropuestaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CAuditoriaDeLaPropuestaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CAuditoriaDeLaPropuestaView message handlers

void CAuditoriaDeLaPropuestaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());

	GetDocument()->SetTitle("Auditoría de la propuesta");
	m_EObjeto.InitMultiline();
	m_EObservaciones.InitMultiline();
	m_EObservacionesAdicionales.InitMultiline();
	m_EObservaciones.Mensaje="Sobre el cumplimiento de requisitos";
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Auditor responsable"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Código"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Requisitos"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Sí/No"));
	m_LCRequisitos.Mensaje="No hay requisitos";
	m_LCRequisitos.AutoSizeColumns();
	m_LCRequisitos.SetImageList(&m_imageList2, LVSIL_SMALL);
	
	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=21 AND (szReservado IS NULL OR szReservado!=-1)"), query_clases, this);
	m_pConector->Query(query.GetSelect("nReservado=24 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedrequisitos, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CAuditoriaDeLaPropuestaView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CAuditoriaDeLaPropuestaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("verificacion_opciones_contratacion");

	query+="fecha";
	query+="valor";
	query+="clase";
	query+="objeto";
	query+="entidad";
	query+="medio";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_verificacion, this);

	CQuery auditoria("auditoria_propuesta");

	auditoria+="auditores";
	auditoria+="entregaauditoria";
	auditoria+="entregapropuesta";
	auditoria+="observaciones";
	auditoria+="observacionesa";

	m_pConector->Query(auditoria.GetSelect("id='" + temp + "'"), query_auditoria, this);
}

void CAuditoriaDeLaPropuestaView::Clean() {

	CMyTime tiempo(true);
	m_szCurrentID="";
	m_szCurrentIDAutitoria="";
	m_DTFecha.SetTime(tiempo);
	m_EAuditores.Text="";
	m_EEntidad.Text="";
	m_EPresupuesto.Text="";
	m_EMedio.Text="";
	m_CBClase.Text="";
	m_EObjeto.Text="";
	tiempo.m_status= COleDateTime::error;
	m_DTEAuditoria.SetTime(tiempo);
	m_DTEPropuesta.SetTime(tiempo);
	m_LCRequisitos.DeleteAllItems();
	for(int i=0; i<m_saRequisitos.GetCount(); i++)
		m_LCRequisitos.SetItemText(m_LCRequisitos.AddItem(""), 2, m_saRequisitos[i]);
	m_EObservaciones.Text="";
	m_EObservacionesAdicionales.Text="";
}

LRESULT CAuditoriaDeLaPropuestaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_clases) {
				m_CBClase.SetItemData(m_CBClase.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_verificacion) {
				
				m_szCurrentID= m_szCurrentNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EPresupuesto.Number =query["valor"];
				m_CBClase.SelectedData=atoi(query["clase"]);
				m_EObjeto.Text=query["objeto"];
				m_EEntidad.Text=query["entidad"];
				m_EMedio.Text=query["medio"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

			} else if(query.GetID()==query_auditoria) {

				m_szCurrentIDAutitoria=m_szCurrentID;
				m_EAuditores.Text=query["auditores"];
				m_DTEAuditoria.SetTime(CMyTime(query["entregaauditoria"]));
				m_DTEPropuesta.SetTime(CMyTime(query["entregapropuesta"]));
				m_EObservaciones.Text=query["observaciones"];
				m_EObservacionesAdicionales.Text=query["observacionesa"];

				m_LCRequisitos.Mensaje="Cargando requisitos";

				CString temp;
				temp.Format("auditoria_propuesta='%s'", m_szCurrentID);
				CQuery requisitos("requisito_auditoria_propuesta");
				requisitos+="id";
				requisitos+="auditor";
				requisitos+="codigo";
				requisitos+="requisitos";
				requisitos+="sino";
				
				m_pConector->Query(requisitos.GetSelect(temp), query_requisitos, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_requisitos) {

				int pos= -1;
				for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {
					if(m_LCRequisitos.GetItemText(i, 2)==query["requisitos"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCRequisitos.AddItem("");
				m_LCRequisitos.SetItemText(pos, 0, query["auditor"]);
				m_LCRequisitos.SetItemText(pos, 1, query["codigo"]);
				m_LCRequisitos.SetItemText(pos, 2, query["requisitos"]);
				m_LCRequisitos.SetItemText(pos, 3, query["sino"]);
				m_LCRequisitos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_sharedrequisitos) {
				m_LCRequisitos.SetItemText(m_LCRequisitos.AddItem(""), 2, query["nombre"]);
				m_saRequisitos.Add(query["nombre"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_requisitos || query.GetID()==query_sharedrequisitos) {
				
				m_LCRequisitos.Mensaje="No hay requisitos";
				m_LCRequisitos.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CAuditoriaDeLaPropuestaView::OnNMRClickLrequisitos(NMHDR *pNMHDR, LRESULT *pResult)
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

void CAuditoriaDeLaPropuestaView::OnBnClickedBadd()
{
	m_LCRequisitos.EditCampo(0, m_LCRequisitos.AddItem(""));
}

void CAuditoriaDeLaPropuestaView::OnBnClickedBmenos()
{
	if(m_LCRequisitos.SelectedIndex==-1)
		return;
	if(m_LCRequisitos.GetItemData(m_LCRequisitos.SelectedIndex)) {
		
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM requisito_auditoria_propuesta WHERE id='%d'", m_LCRequisitos.GetItemData(m_LCRequisitos.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCRequisitos.DeleteItem(m_LCRequisitos.SelectedIndex);
}

void CAuditoriaDeLaPropuestaView::OnBnClickedOk()
{
	CQuery query("verificacion_opciones_contratacion");
	CMyTime tiempo;
	CString temp;

	if(m_CBClase.SelectedIndex==-1) {
		SetErrorEx(&m_CBClase, "Por favor seleccione una clase", 2, "CVerificacionDeOpcionesDeContratacionView");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["valor"]= m_EPresupuesto.Number;
	temp.Format("%d", m_CBClase.SelectedData);
	query["clase"]= temp;
	query["objeto"]= m_EObjeto.Text;
	query["entidad"]= m_EEntidad.Text;
	query["medio"]= m_EMedio.Text;

	CQuery auditoria("auditoria_propuesta");

	temp= m_EAuditores.Text;
	auditoria["auditores"]= m_EAuditores.Text;
	m_DTEAuditoria.GetTime(tiempo);
	auditoria["entregaauditoria"]= tiempo.GetFormatoMysql();
	m_DTEPropuesta.GetTime(tiempo);
	auditoria["entregapropuesta"]= tiempo.GetFormatoMysql();
	auditoria["observaciones"]= m_EObservaciones.Text;
	auditoria["observacionesa"]= m_EObservacionesAdicionales.Text;
	
	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return ;
		}
		m_szCurrentID=valores[0];
		auditoria["id"]= m_szCurrentID;
		m_pConector->Query(auditoria.GetInsert());
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		
		if(m_szCurrentIDAutitoria.IsEmpty()) {
			auditoria["id"]= m_szCurrentID;
			m_pConector->Query(auditoria.GetInsert());
		} else {
			m_pConector->Query(auditoria.GetUpdate("id='" + m_szCurrentIDAutitoria + "'"));
		}
	}

	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {

		CQuery temporal("requisito_auditoria_propuesta");
		temporal["auditor"]= m_LCRequisitos.GetItemText(i, 0);
		temporal["codigo"]= m_LCRequisitos.GetItemText(i, 1);
		temporal["requisitos"]= m_LCRequisitos.GetItemText(i, 2);
		temporal["sino"]= m_LCRequisitos.GetItemText(i, 3);
		
		if(m_LCRequisitos.GetItemData(i)) {
			temp.Format("id='%d'", m_LCRequisitos.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["auditoria_propuesta"]= m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CAuditoriaDeLaPropuestaView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM verificacion_opciones_contratacion", query_numero, this);
}

void CAuditoriaDeLaPropuestaView::OnEditar() {

	if(m_LCRequisitos.SelectedIndex==-1)
		return;
	m_LCRequisitos.EditCampo(0, m_LCRequisitos.SelectedIndex);
}

void CAuditoriaDeLaPropuestaView::OnLvnKeydownLrequisitos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CAuditoriaDeLaPropuestaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CAuditoriaDeLaPropuestaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CAuditoriaDeLaPropuestaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CAuditoriaDeLaPropuestaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CAuditoriaDeLaPropuestaView::OnFileSendMailRange(UINT id) {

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


BOOL CAuditoriaDeLaPropuestaView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CAuditoriaDeLaPropuestaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CAuditoriaDeLaPropuestaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CAuditoriaDeLaPropuestaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
