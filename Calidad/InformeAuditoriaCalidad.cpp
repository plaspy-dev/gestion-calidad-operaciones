// InformeAuditoriaCalidad.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "InformeAuditoriaCalidad.h"
# include "../comun/comun.h"

// CInformeAuditoriaCalidad

IMPLEMENT_DYNCREATE(CInformeAuditoriaCalidad, CFormViewOrganizationExample17)

CInformeAuditoriaCalidad::CInformeAuditoriaCalidad()
	: CFormViewOrganizationExample17(CInformeAuditoriaCalidad::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-008","4","02/07/2010");
}

CInformeAuditoriaCalidad::~CInformeAuditoriaCalidad()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CInformeAuditoriaCalidad::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_EPPROCESO, m_EProceso);
	DDX_Control(pDX, IDC_EAUDITOR, m_EAuditor);
	DDX_Control(pDX, IDC_EAUDITADO, m_EAuditado);
	DDX_Control(pDX, IDC_EOBJETIVOS, m_EObjetivo);
	DDX_Control(pDX, IDC_EREQUISITOS, m_ERequisitos);
	DDX_Control(pDX, IDC_EHALLAZGO, m_EHallazgos);
	DDX_Control(pDX, IDC_ENOCONFORMIDADES, m_ENoConformidades);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ECONCLUSIONES, m_EConclusiones);
	DDX_Control(pDX, IDC_LNOCONFORMIDADES, m_LCNoConformidades);
}

BEGIN_MESSAGE_MAP(CInformeAuditoriaCalidad, CFormViewOrganizationExample17)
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
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CInformeAuditoriaCalidad::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CInformeAuditoriaCalidad message handlers
void CInformeAuditoriaCalidad::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CInformeAuditoriaCalidad::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Informe de auditoria interna de calidad");

	m_BIr.SetBitmap(::GetFlechaIr());
	m_EObjetivo.InitMultiline();
	m_ERequisitos.InitMultiline();
	m_ERequisitos.Mensaje="ISO 9001:2008";
	m_EHallazgos.InitMultiline();
	m_EHallazgos.Mensaje="de hallazgos encontrados";
	m_ENoConformidades.InitMultiline();
	m_ENoConformidades.Mensaje="de No Conformidades anteriores no cerradas";
	m_EConclusiones.InitMultiline();
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="de Observaciones y No Conformidades";

	m_LCNoConformidades.AddColumn("Numero");
	m_LCNoConformidades.SetEdit(m_LCNoConformidades.AddColumn("Numeral de la norma", CListCtrlXP::tipocol_textomultiline, 200), CListCtrlXP::tipocol_textomultiline);
	m_LCNoConformidades.SetEdit(m_LCNoConformidades.AddColumn("Descripción de la No conformidad", CListCtrlXP::tipocol_textomultiline, 200), CListCtrlXP::tipocol_textomultiline);
	m_LCNoConformidades.SetEdit(m_LCNoConformidades.AddColumn("Evidencia", CListCtrlXP::tipocol_textomultiline, 200), CListCtrlXP::tipocol_textomultiline);

	m_LCNoConformidades.Mensaje="No hay 'No conformidades'";
	m_LCNoConformidades.AutoSizeColumns();

	m_LCNoConformidades.Init();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCNoConformidades.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CInformeAuditoriaCalidad::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_LCNoConformidades.DeleteAllItems();
	m_EProceso.Text="";
	m_EAuditor.Text="";
	m_EAuditado.Text="";
	m_EObjetivo.Text="";
	m_ERequisitos.Text="";
	m_EHallazgos.Text="";
	m_ENoConformidades.Text="";
	m_EObservaciones.Text="";
	m_EConclusiones.Text="";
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
	informe+="proceso";
	informe+="auditor";
	informe+="auditado";
	informe+="objetivo";
	informe+="requisitos";
	informe+="hallazgos";
	informe+="noconformidades";
	informe+="observaciones";
	informe+="conclusiones";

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
				m_EProceso.Text=query["proceso"];
				m_EAuditor.Text=query["auditor"];
				m_EAuditado.Text=query["auditado"];
				m_EObjetivo.Text=query["objetivo"];
				m_ERequisitos.Text=query["requisitos"];
				m_EHallazgos.Text=query["hallazgos"];
				m_ENoConformidades.Text=query["noconformidades"];
				m_EObservaciones.Text=query["observaciones"];
				m_EConclusiones.Text=query["conclusiones"];

				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCNoConformidades.Mensaje="Cargando 'No conformidades'";
				CQuery auditores("auditores_informe_auditoria_interna");

				auditores+="id";
				auditores+="numeral";
				auditores+="descripcion";
				auditores+="evidencia";

				m_pConector->Query(auditores.GetSelect("informe='" +  m_szCurrentID + "'"), query_auditores, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_auditores) {
				CString temp;
				int pos= m_LCNoConformidades.AddItem("");
				temp.Format("%d", pos+1);
				m_LCNoConformidades.SetItemText(pos, 0, temp);
				m_LCNoConformidades.SetItemText(pos, 1, query["numeral"]);
				m_LCNoConformidades.SetItemText(pos, 2, query["descripcion"]);
				m_LCNoConformidades.SetItemText(pos, 3, query["evidencia"]);
				m_LCNoConformidades.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_auditores) {
				m_LCNoConformidades.Mensaje="No se encontraron 'No conformidades'";
				m_LCNoConformidades.AutoSizeColumns();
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

	if(m_LCNoConformidades.SelectedIndex==-1)
		return;
	m_LCNoConformidades.EditCampo(1, m_LCNoConformidades.SelectedIndex);
}

void CInformeAuditoriaCalidad::OnBnClickedBmas()
{
	CString temp;
	int pos=m_LCNoConformidades.AddItem("");
	temp.Format("%d", pos+1);
	m_LCNoConformidades.SetItemText(pos, 0, temp);
	m_LCNoConformidades.SetItemText(pos, 1, "Nuevo");
	m_LCNoConformidades.EditCampo(1, pos);
}

void CInformeAuditoriaCalidad::OnBnClickedBmenos()
{
	if(m_LCNoConformidades.SelectedIndex==-1)
		return;
	if(m_LCNoConformidades.GetItemData(m_LCNoConformidades.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM auditores_informe_auditoria_interna WHERE id='%d'", m_LCNoConformidades.GetItemData(m_LCNoConformidades.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCNoConformidades.DeleteItem(m_LCNoConformidades.SelectedIndex);
	CString temp;
	for(int i=0; i<m_LCNoConformidades.GetItemCount(); i++) {
		
		temp.Format("%d", i+1);
		m_LCNoConformidades.SetItemText(i, 0, temp);
	}
}

void CInformeAuditoriaCalidad::OnBnClickedOk()
{
	if(m_EProceso.Text.IsEmpty()) {
		SetError("Por favor ingrese un proceso", &m_EProceso, 2);
		return;
	}
	if(m_EAuditor.Text.IsEmpty()) {
		SetError("Por favor ingrese un auditor", &m_EAuditor, 2);
		return;
	}
	if(m_EAuditado.Text.IsEmpty()) {
		SetError("Por favor ingrese un auditado", &m_EAuditado, 2);
		return;
	}
	if(m_EObjetivo.Text.IsEmpty()) {
		SetError("Por favor ingrese un objetivo", &m_EObjetivo, 2);
		return;
	}
	if(m_ERequisitos.Text.IsEmpty()) {
		SetError("Por favor ingrese unos requisitos", &m_ERequisitos, 2);
		return;
	}
	if(m_EHallazgos.Text.IsEmpty()) {
		SetError("Por favor ingrese un hallazgo", &m_ERequisitos, 2);
		return;
	}

	CQuery informe("informe_auditoria_interna");
	CMyTime tiempo;

	m_DTFecha.GetTime(tiempo);
	informe["fecha"]=tiempo.GetFormatoMysql();

	informe["proceso"]= m_EProceso.Text;
	informe["auditor"]= m_EAuditor.Text;
	informe["auditado"]= m_EAuditado.Text;
	informe["objetivo"]= m_EObjetivo.Text;
	informe["requisitos"]= m_ERequisitos.Text;
	informe["hallazgos"]= m_EHallazgos.Text;
	informe["noconformidades"]= m_ENoConformidades.Text;
	informe["observaciones"]= m_EObservaciones.Text;
	informe["conclusiones"]= m_EConclusiones.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->QueryModal(informe.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID=valores[0];
	} else {
		m_pConector->Query(informe.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));
	for(int i=0; i<m_LCNoConformidades.GetItemCount(); i++) {
		
		CQuery auditores("auditores_informe_auditoria_interna");

		auditores["numeral"]=m_LCNoConformidades.GetItemText(i, 1);
		auditores["descripcion"]=m_LCNoConformidades.GetItemText(i, 2);
		auditores["evidencia"]=m_LCNoConformidades.GetItemText(i, 3);

		if(m_LCNoConformidades.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCNoConformidades.GetItemData(i));
			m_pConector->Query(auditores.GetUpdate(temp));
		} else {
			auditores["informe"]= m_szCurrentID;
			m_pConector->Query(auditores.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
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
