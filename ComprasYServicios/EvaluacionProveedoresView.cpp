// EvaluacionProveedoresView.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "EvaluacionProveedoresView.h"
#include "FiltroProveedoresDlg.h"
# include "ProveedorDlg.h"
# include "../comun/comun.h"
// CEvaluacionProveedoresView

IMPLEMENT_DYNCREATE(CEvaluacionProveedoresView, CFormViewOrganizationExample17)

CEvaluacionProveedoresView::CEvaluacionProveedoresView()
	: CFormViewOrganizationExample17(CEvaluacionProveedoresView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-203","3","03/03/2010");
}

CEvaluacionProveedoresView::~CEvaluacionProveedoresView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CEvaluacionProveedoresView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CPROVEEDOR, m_CBProveedor);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
	DDX_Control(pDX, IDC_ESERVICIOS, m_EServicios);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_DHASTA, m_DTHasta);
	DDX_Control(pDX, IDC_LEVALUACION, m_LCEvaluacion);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDC_EMAXIMO, m_EDe);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_EMenos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CEvaluacionProveedoresView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CEvaluacionProveedoresView::OnEnKillfocusEnumero)
	ON_CBN_SELCHANGE(IDC_CPROVEEDOR, &CEvaluacionProveedoresView::OnCbnSelchangeCproveedor)
	ON_BN_CLICKED(IDC_BFILTRAR, &CEvaluacionProveedoresView::OnBnClickedBfiltrar)
	ON_BN_CLICKED(IDC_BMAS, &CEvaluacionProveedoresView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CEvaluacionProveedoresView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDOK, &CEvaluacionProveedoresView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CEvaluacionProveedoresView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL,OnMySQLMessage)
	ON_WM_DESTROY()
	ON_NOTIFY(LVN_KEYDOWN, IDC_LEVALUACION, &CEvaluacionProveedoresView::OnLvnKeydownLevaluacion)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LEVALUACION, OnLvnEndEditLabelLEvaluacion)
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


// CEvaluacionProveedoresView diagnostics

#ifdef _DEBUG
void CEvaluacionProveedoresView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CEvaluacionProveedoresView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CEvaluacionProveedoresView message handlers

void CEvaluacionProveedoresView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Evaluación proveedores");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";
	m_EServicios.InitMultiline();

	m_LCEvaluacion.Init();
	m_LCEvaluacion.SetEdit(m_LCEvaluacion.AddColumn("Objeto de evaluación"));
	m_LCEvaluacion.SetEdit(m_LCEvaluacion.AddColumn("Calificación", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCEvaluacion.SetEdit(m_LCEvaluacion.AddColumn("Observaciones", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCEvaluacion.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCEvaluacion.AutoSizeColumns();
	m_LCEvaluacion.Mensaje="No hay objetos";

	CQuery query("proveedores");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_proveedores, this);

	query.SetTabla("shared");
	m_pConector->Query(query.GetSelect("nReservado='5' AND (szReservado IS NULL OR szReservado!=-1)"), query_bienes, this);
	m_pConector->Query(query.GetSelect("nReservado='6' AND (szReservado IS NULL OR szReservado!=-1)"), query_servicios, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CEvaluacionProveedoresView::OnEnKillfocusEnumero()
{
	CString temp= m_szNumero;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("evaluacion_proveedor");
	
	query+="proveedor";
	query+="desde";
	query+="hasta";
	query+="observaciones";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_evaluacion , this);
}

void CEvaluacionProveedoresView::OnCbnSelchangeCproveedor()
{
	m_pConector->KillQuery(query_proveedor, this);
	if(m_CBProveedor.SelectedIndex!=-1) {
		
		m_BFiltrar.EnableWindow(true);

		CString temp;
		temp.Format("SELECT tipo,servicios FROM proveedores WHERE id='%d'", m_CBProveedor.SelectedData);
		m_pConector->Query(temp, query_proveedor, this);
	} else {
		m_BFiltrar.EnableWindow(false);
	}
}

void CEvaluacionProveedoresView::OnBnClickedBfiltrar()
{
	if(m_CBProveedor.SelectedIndex==-1) {
		if(m_CBProveedor.Text.IsEmpty())
			return;
		// aqui lo creamos nuevo
		if(MessageBox("El proveedor '" + m_CBProveedor.Text + "' no existe.\n¿Desea crearlo?", NULL, MB_YESNO)==IDNO)
			return;
		CProveedorDlg dlg(m_CBProveedor.Text, m_pConector);
		if(dlg.DoModal()==IDOK) {
			m_CBProveedor.ResetContent(false);
			CQuery query("proveedores");
			query+="id";
			query+="nombre";
			m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_proveedores, this);
		}
		return;
	}
	CFiltroProveedoresDlg dlg(m_pConector, m_CBProveedor.SelectedData);
	if(dlg.DoModal()==IDOK) {
		OnBnClickedCancel();
		m_szNumero= dlg.m_szSeleccion;
		OnEnKillfocusEnumero();
	}
}

void CEvaluacionProveedoresView::OnBnClickedBmas()
{
	int pos= m_LCEvaluacion.AddItem("Nuevo");
	CString temp;
	temp.Format("%d", m_LCEvaluacion.GetItemCount()*5);
	m_EDe.Text=temp;
	m_LCEvaluacion.EditCampo(0, pos);
}

void CEvaluacionProveedoresView::OnBnClickedBmenos()
{
	if(m_LCEvaluacion.SelectedIndex==-1)
		return;
	if(m_LCEvaluacion.GetItemData(m_LCEvaluacion.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM objetos_evaluacion_proveedor WHERE id='%d'", m_LCEvaluacion.GetItemData(m_LCEvaluacion.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCEvaluacion.DeleteItem(m_LCEvaluacion.SelectedIndex);
}

void CEvaluacionProveedoresView::OnBnClickedOk()
{
	CQuery query("evaluacion_proveedor");
	CString temp;
	CMyTime tiempo;

	if(m_CBProveedor.SelectedIndex==-1) {
		SetErrorEx(&m_CBProveedor, "Debe seleccionar un proveedor", 2, "evaluacion proveedores");
		return;
	}
	for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) {
		if(m_LCEvaluacion.GetItemText(i, 0).IsEmpty()) {
			SetErrorEx(NULL, "Debe ingresar un objeto de evaluación", 2, "evaluacion proveedores");
			m_LCEvaluacion.EditCampo(0, i);
			return;
		}
	}
	
	temp.Format("%d", m_CBProveedor.SelectedData);
	query["proveedor"]=temp;
	m_DTDesde.GetTime(tiempo);
	query["desde"]= tiempo.GetFormatoMysql();
	m_DTHasta.GetTime(tiempo);
	query["hasta"]= tiempo.GetFormatoMysql();
	query["observaciones"]=m_EObservaciones.Text;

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

	for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) {

		CQuery objetos("objetos_evaluacion_proveedor");
		
		objetos["objeto"]=m_LCEvaluacion.GetItemText(i, 0);
		objetos["calificacion"]=CEditFloat::GetNormal(m_LCEvaluacion.GetItemText(i,1));
		objetos["observaciones"]=m_LCEvaluacion.GetItemText(i,2);

		if(m_LCEvaluacion.GetItemData(i)) {
			temp.Format("id='%d'", m_LCEvaluacion.GetItemData(i));
			m_pConector->Query(objetos.GetUpdate(temp));
		} else {
			objetos["evaluacion"]= m_szCurrentID;
			m_pConector->Query(objetos.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CEvaluacionProveedoresView::Clean() {

	m_szCurrentID="";
	m_CBProveedor.Text="";
	m_BFiltrar.EnableWindow(false);
	m_EServicios.Text="";
	m_ETotal.Text="";
	m_EDe.Text="";
	m_EObservaciones.Text="";
	m_szCurrentID="";

	CMyTime tiempo(true);
	m_DTDesde.SetTime(tiempo);
	m_DTHasta.SetTime(tiempo);
	m_LCEvaluacion.DeleteAllItems();
}

void CEvaluacionProveedoresView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_szNumero="";
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_CBProveedor.SetFocus();
}

LRESULT CEvaluacionProveedoresView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_proveedor) {
				m_EServicios.Text= query["servicios"];
				if(m_szCurrentID.IsEmpty()) {
					int tipo= atoi(query["tipo"]);
					m_LCEvaluacion.DeleteAllItems();
					if(tipo&1) { // bienes
						for(int i=0; i<m_saBienes.GetCount(); i++) 
							m_LCEvaluacion.AddItem(m_saBienes[i]);
					}
					if(tipo&2) { // servicios
						for(int i=0; i<m_saServicios.GetCount(); i++) 
							m_LCEvaluacion.AddItem(m_saServicios[i]);
					}
					CString temp;
					temp.Format("%d", m_LCEvaluacion.GetItemCount()*5);
					m_EDe.Text=temp;
				}
			} else if(query.GetID()==query_evaluacion) {

				m_szCurrentID= m_szCurrentNumero;
				m_CBProveedor.SelectedData= atoi(query["proveedor"]);
				CMyTime tiempo(query["desde"]);
				m_DTDesde.SetTime(tiempo);
				tiempo.SetStringDateTime(query["hasta"]);
				m_DTHasta.SetTime(tiempo);
				m_EObservaciones.Text=query["observaciones"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCEvaluacion.Mensaje="Cargando objetos";
				CQuery objetos("objetos_evaluacion_proveedor");
				objetos+="id";
				objetos+="objeto";
				objetos+="calificacion";
				objetos+="observaciones";
				m_pConector->Query(objetos.GetSelect("evaluacion='" + m_szCurrentNumero + "'"), query_objetos, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_objetos) {
				int pos= m_LCEvaluacion.AddItem(query["objeto"]);
				m_LCEvaluacion.SetItemData(pos, atoi(query["id"]));
				m_LCEvaluacion.SetItemText(pos, 1, CEditFloat::GetFormatNumber(query["calificacion"]));
				m_LCEvaluacion.SetItemText(pos, 2, query["observaciones"]);
			} else if(query.GetID()==query_proveedores) {
				m_CBProveedor.SetItemData(m_CBProveedor.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_bienes) {
				m_saBienes.Add(query["nombre"]);
			} else if(query.GetID()==query_servicios) {
				m_saServicios.Add(query["nombre"]);
			}
			break;
		case THREAD_END:
			if(query.GetID()==query_objetos) {
				m_LCEvaluacion.Mensaje="No se encontraron objetos";
				m_LCEvaluacion.AutoSizeColumns();
				CString temp;
				temp.Format("%d", m_LCEvaluacion.GetItemCount()*5);
				m_EDe.Text=temp;

				double total=0;
				for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) 
					total+=atof(CEditFloat::GetNormal(m_LCEvaluacion.GetItemText(i, 1)));
				m_ETotal.SetNumero(total);
			} else if(query.GetID()==query_proveedores) {
				m_CBProveedor.Text= m_CBProveedor.Text;
			}
			break;
	}
	return 0;
}

void CEvaluacionProveedoresView::OnDestroy()
{
	m_szNumero="";
	m_CBProveedor.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CEvaluacionProveedoresView::OnLvnEndEditLabelLEvaluacion(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	if(item->iSubItem==1) {

		CString valor= CEditFloat::GetNormal(m_LCEvaluacion.GetItemText(item->iItem, 1));
		if(atof(valor)>5) {
			SetErrorEx(NULL, "Valor máximo 5", 2, "EvaluacionProveedoresNota");
			m_LCEvaluacion.SetItemText(item->iItem, 1, "5");
			m_LCEvaluacion.EditCampo(1, item->iItem);
		}
		double total=0;
		for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) 
			total+=atof(CEditFloat::GetNormal(m_LCEvaluacion.GetItemText(i, 1)));
		m_ETotal.SetNumero(total);
	}
}

BOOL CEvaluacionProveedoresView::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN || pMsg->message==WM_KEYUP) {
		if( pMsg->wParam== VK_RETURN) {
			CWnd *foco= GetFocus();
			if( foco && (foco==&m_CBProveedor || foco==m_CBProveedor.GetEdit())) {
				OnBnClickedBfiltrar();
				return FALSE;
			}
		}
	}
	return CFormViewOrganizationExample17::PreTranslateMessage(pMsg);
}

void CEvaluacionProveedoresView::OnLvnKeydownLevaluacion(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}
void CEvaluacionProveedoresView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CEvaluacionProveedoresView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CEvaluacionProveedoresView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}
void CEvaluacionProveedoresView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CEvaluacionProveedoresView::OnFileSendMailRange(UINT id) {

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


BOOL CEvaluacionProveedoresView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CEvaluacionProveedoresView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CEvaluacionProveedoresView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CEvaluacionProveedoresView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
