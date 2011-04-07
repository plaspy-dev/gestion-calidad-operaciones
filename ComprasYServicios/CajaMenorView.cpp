// CajaMenorView.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "CajaMenorView.h"
# include "../comun/comun.h"

// CCajaMenorView

IMPLEMENT_DYNCREATE(CCajaMenorView, CFormViewOrganizationExample17)

CCajaMenorView::CCajaMenorView()
	: CFormViewOrganizationExample17(CCajaMenorView::IDD)
{
	m_dwCurrentCaja=0;
	SetParametros("RG-EB-MA-207","3","03/02/2010");
}

CCajaMenorView::~CCajaMenorView()
{
}

void CCajaMenorView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ECODIGO, m_ECodigo);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_ECONCEPTO, m_EConcepto);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LCAJAMENOR, m_LCCaja);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_CAPROBADO, m_CAprobado);
	DDX_Control(pDX, IDC_EBENEFICIARIO, m_EBeneficiario);
}

BEGIN_MESSAGE_MAP(CCajaMenorView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDOK, &CCajaMenorView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCajaMenorView::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LCAJAMENOR, &CCajaMenorView::OnNMDblclkLcajamenor)
	ON_NOTIFY(NM_RCLICK, IDC_LCAJAMENOR, &CCajaMenorView::OnNMRClickLcajamenor)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_CLICK, IDC_LCAJAMENOR, &CCajaMenorView::OnNMClickLcajamenor)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LCAJAMENOR, &CCajaMenorView::OnLvnKeydownLcajamenor)
	ON_COMMAND(ID_FILE_PRINT, &CCajaMenorView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CCajaMenorView::OnUpdateFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, &CCajaMenorView::OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CCajaMenorView::OnFilePrintPreview)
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
END_MESSAGE_MAP()

// CCajaMenorView diagnostics

#ifdef _DEBUG
void CCajaMenorView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CCajaMenorView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CCajaMenorView message handlers
void CCajaMenorView::OnInitialUpdate()
{
	AddAnchor(IDC_ECODIGO, TOP_LEFT);
	AddAnchor(IDC_EVALOR, TOP_LEFT);
	AddAnchor(IDC_ECONCEPTO, TOP_LEFT);
	AddAnchor(IDC_DFECHA, TOP_LEFT);
	AddAnchor(IDC_CAPROBADO, TOP_LEFT);
	AddAnchor(IDC_SCODIGO, TOP_LEFT);
	AddAnchor(IDC_EBENEFICIARIO, TOP_LEFT);
	AddAnchor(IDC_SBENEFICIARIO, TOP_LEFT);
	AddAnchor(IDC_SVALOR, TOP_LEFT);
	AddAnchor(IDC_SCONCEPTO, TOP_LEFT);
	AddAnchor(IDC_SFECHA, TOP_LEFT);
	AddAnchor(IDOK, TOP_LEFT);
	AddAnchor(IDCANCEL, TOP_LEFT);

	AddAnchor(IDC_LCAJAMENOR, TOP_LEFT, BOTTOM_RIGHT);

	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Caja menor");

	m_CBTipo.SetItemData(m_CBTipo.AddString("Débito"), 1);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Crédito"), 2);
	
	m_EConcepto.InitMultiline();

	m_LCCaja.AddColumn("Fecha", CMyListCtrl::tipocol_fechahora);
	m_LCCaja.AddColumn("Código");
	m_LCCaja.AddColumn("Beneficiario");
	m_LCCaja.AddColumn("Concepto");
	m_LCCaja.AddColumn("Débito", CListCtrlXP::tipocol_double);
	m_LCCaja.AddColumn("Crédito", CListCtrlXP::tipocol_double);
	m_LCCaja.AddColumn("Saldo", CListCtrlXP::tipocol_double);
	m_LCCaja.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);

	m_LCCaja.SetOrdenable(true);
	m_LCCaja.Mensaje="Cargando caja menor";

	m_CAprobado.EnableWindow(m_pUsuario3->IsAdmin(this));
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));

	FillLista();
}

void CCajaMenorView::FillLista() {

	m_LCCaja.DeleteAllItems();

	CQuery query("caja_menor");

	query+="id";
	query+="fecha";
	query+="codigo";
	query+="concepto";
	query+="aprobado";
	query+="valor";
	query+="beneficiario";

	m_pConector->Query(query.GetSelect("", "ORDER BY fecha ASC"), query_cajamenor, this);
}

void CCajaMenorView::OnBnClickedOk()
{

	CQuery query("caja_menor");
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);

	if(m_EConcepto.Text.IsEmpty()) {
		SetErrorEx(&m_EConcepto, "Por favor ingrese un concepto", 2, "cajamenor");
		return;
	}
	if(atof(m_EValor.GetCleanNumero())==0) {
		SetErrorEx(&m_EValor, "Por favor ingrese un valor", 2, "cajamenor");
		return;
	}
	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo.", 2, "cajamenor");
		return;
	}

	query["fecha"]= tiempo.GetFormatoMysql();
	query["codigo"]= m_ECodigo.Text;
	query["concepto"]= m_EConcepto.Text;
	query["beneficiario"]= m_EBeneficiario.Text;
	CString temp;
	temp.Format("%d", m_CAprobado.GetCheck());
	query["aprobado"]= temp;

	if(m_CBTipo.SelectedData==1)
		query["valor"]= m_EValor.GetCleanNumero();
	else query["valor"]= "-" + m_EValor.GetCleanNumero();

	m_pConector->Query("START TRANSACTION;");

	int pos;
	if(m_dwCurrentCaja) {
		CString temp;
		temp.Format("id='%d'", m_dwCurrentCaja);
		for(int i=0; i<m_LCCaja.GetItemCount(); i++) {
			if(m_LCCaja.GetItemData(i)==m_dwCurrentCaja) {
				m_LCCaja.SetItemText(i, 0, tiempo.GetFecha());
				pos=i;
				break;
			}
		}
		m_pConector->Query(query.GetUpdate(temp));
		temp.Format("%d", m_dwCurrentCaja);
		m_pConector->Query(InsertModification(temp));
		CMiscelaneosEx *info= m_pIDS.Find(m_dwCurrentCaja);
		if(info) 
			info->SetNombre(m_CAprobado.GetCheck() ? "1" : "0");
		else m_pIDS.Add(m_CAprobado.GetCheck() ? "1" : "0", m_dwCurrentCaja);
	} else {

		pos=m_LCCaja.InsertItem(0,tiempo.GetFecha());
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	}
	m_pConector->Query("COMMIT;");

	m_LCCaja.SetItemText(pos, 1, m_ECodigo.Text);
	m_LCCaja.SetItemText(pos, 2, m_EBeneficiario.Text);
	m_LCCaja.SetItemText(pos, 3, m_EConcepto.Text);
	m_LCCaja.SetItemText(pos, 6, "");
	m_LCCaja.SetCheck(pos, m_CAprobado.GetCheck());

	if(m_CBTipo.SelectedData==1) {
		m_LCCaja.SetItemText(pos, 4, m_EValor.Text);
		m_LCCaja.SetItemText(pos, 5, "");
		if(m_LCCaja.GetItemCount()>1) 
			m_LCCaja.SetItemText(pos, 6, CEditFloat::GetFormatNumber(atof(m_EValor.GetCleanNumero())+atof(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos+1, 6)))));
		else m_LCCaja.SetItemText(pos, 6, m_EValor.Text);
	} else {
		m_LCCaja.SetItemText(pos, 4, "");
		m_LCCaja.SetItemText(pos, 5, m_EValor.Text);
		if(m_LCCaja.GetItemCount()>0) 
			m_LCCaja.SetItemText(pos, 6, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos+1, 6)))-atof(m_EValor.GetCleanNumero())));
		else m_LCCaja.SetItemText(pos, 6, "-" + m_EValor.Text);
	}
	OnBnClickedCancel();
}

void CCajaMenorView::OnBnClickedCancel()
{
	FillLista();
	m_dwCurrentCaja=0;
	m_ECodigo.Text="";
	m_EBeneficiario.Text="";
	m_EConcepto.Text="";
	m_EValor.Text="";
	m_CBTipo.Text="";
	m_CAprobado.SetCheck(0);
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_BAceptar.SetWindowText("Agregar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_ECodigo.SetFocus();
}

LRESULT CCajaMenorView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_cajamenor) {

				CMyTime tiempo(query["fecha"]);
				int pos= m_LCCaja.InsertItem(0, tiempo.GetFecha());
				m_LCCaja.SetItemText(pos, 1, query["codigo"]);
				m_LCCaja.SetItemText(pos, 2, query["beneficiario"]);
				m_LCCaja.SetItemText(pos, 3, query["concepto"]);
				m_LCCaja.SetCheck(pos, atoi(query["aprobado"]));
				m_pIDS.Add(query["aprobado"].IsEmpty() ? "0" : query["aprobado"] ,atoi(query["id"]));
				double valor= atof(query["valor"]);
				if(valor>0)
					m_LCCaja.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["valor"]));
				else m_LCCaja.SetItemText(pos, 5, CEditFloat::GetFormatNumber(abs(atof(query["valor"]))));
				if(m_LCCaja.GetItemCount()>1) 
					m_LCCaja.SetItemText(pos, 6, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos+1, 6)))+valor));
				else m_LCCaja.SetItemText(pos, 6, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCCaja.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_insertar) {
				m_pConector->Query(InsertModification(query[0]));
				for(int i=0; i<m_LCCaja.GetItemCount(); i++) {
					if(!m_LCCaja.GetItemData(i)) {
						m_LCCaja.SetItemData(i, atoi(query[0]));
						m_pIDS.Add(m_LCCaja.GetCheck(i) ? "1" : "0", atoi(query[0]));
						break;
					}
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_cajamenor) {
				m_LCCaja.Mensaje="no hay caja menor";
				m_LCCaja.AutoSizeColumns();
			}
			break;
	}
	return 0;
}


void CCajaMenorView::OnNMDblclkLcajamenor(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CCajaMenorView::OnNMRClickLcajamenor(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem==-1)
		return;

	CNewMenu menu;
	menu.CreatePopupMenu();
	
	menu.AppendMenu(MF_STRING, 2000, "&Editar");
	menu.AppendMenu(MF_STRING, 2001, "Eliminar");
	
	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	*pResult = 0;
}

void CCajaMenorView::OnEditar() {

	if(m_LCCaja.SelectedIndex==-1)
		return;
	int pos= m_LCCaja.SelectedIndex;
	CMyTime tiempo;
	tiempo.ParseDateTime(m_LCCaja.GetItemText(pos, 0));
	m_DTFecha.SetTime(tiempo);
	m_ECodigo.Text= m_LCCaja.GetItemText(pos, 1);
	m_EBeneficiario.Text= m_LCCaja.GetItemText(pos, 2);
	m_EConcepto.Text= m_LCCaja.GetItemText(pos, 3);

	if(m_LCCaja.GetItemText(pos, 4).IsEmpty()) {
		m_EValor.SetNumero(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos,5)));
		m_CBTipo.SelectedData=2;
	} else {
		m_EValor.SetNumero(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos,4)));
		m_CBTipo.SelectedData=1;
	}
	m_dwCurrentCaja= m_LCCaja.GetItemData(pos);
	CMiscelaneosEx *info= m_pIDS.Find(m_dwCurrentCaja);
	if(info) 
		m_CAprobado.SetCheck(atoi(info->GetNombre()));
	else m_CAprobado.SetCheck(m_LCCaja.GetCheck(pos));
	m_BAceptar.SetWindowText("Editar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
	CString temp;
	temp.Format("%d", m_dwCurrentCaja);
	SetModificacion(temp);
}

void CCajaMenorView::OnEliminar() {

	if(m_LCCaja.SelectedIndex==-1)
		return;

	if(m_LCCaja.GetItemData(m_LCCaja.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM caja_menor WHERE id='%d'", m_LCCaja.GetItemData(m_LCCaja.SelectedIndex));
		m_pConector->Query(temp);
		temp.Format("%d", m_LCCaja.GetItemData(m_LCCaja.SelectedIndex));
		m_pConector->Query(InsertModification(temp));
	}
	m_LCCaja.DeleteItem(m_LCCaja.SelectedIndex);
	OnBnClickedCancel();
}

void CCajaMenorView::UpdateAutorizacion(int index) {

	if(!m_pUsuario3->IsAdmin(this)) 
		return;
	CMiscelaneosEx *info= m_pIDS.Find(m_LCCaja.GetItemData(index));
	if(info && atoi(info->GetNombre())!=m_LCCaja.GetCheck(index)) {
		if(m_LCCaja.GetCheck(index)) {
			if( MessageBox("¿Esta seguro de autorizar este item?", NULL, MB_YESNO)==IDNO) {
				m_LCCaja.SetCheck(index, !m_LCCaja.GetCheck(index));
				return;	
			}
		} else {
			if( MessageBox("¿Esta seguro de desautorizar este item?", NULL, MB_YESNO)==IDNO) {
				m_LCCaja.SetCheck(index, !m_LCCaja.GetCheck(index));
				return;
			}
		}
		CString query;
		query.Format("UPDATE caja_menor SET aprobado='%d' WHERE id='%d'", m_LCCaja.GetCheck(index), m_LCCaja.GetItemData(index));
		m_pConector->Query(query);
		info->SetNombre(m_LCCaja.GetCheck(index) ? "1" : "0");
	}
}

void CCajaMenorView::OnNMClickLcajamenor(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) 
		UpdateAutorizacion(pNMItemActivate->iItem);
	*pResult = 0;
}

void CCajaMenorView::OnLvnKeydownLcajamenor(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_SPACE && m_LCCaja.SelectedIndex!=-1) { // me interesa los espacios
		m_LCCaja.SetCheck(m_LCCaja.SelectedIndex, !m_LCCaja.GetCheck(m_LCCaja.SelectedIndex));
		UpdateAutorizacion(m_LCCaja.SelectedIndex);
		m_LCCaja.SetCheck(m_LCCaja.SelectedIndex, !m_LCCaja.GetCheck(m_LCCaja.SelectedIndex));
	} else if(pLVKeyDow->wVKey==VK_DELETE) 
		OnEliminar();
	*pResult = 0;
}

void CCajaMenorView::OnFilePrint() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\cajamenor.html"), m_pUsuario3->GetNombreCompleto());
}

void CCajaMenorView::OnUpdateFilePrint(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_LCCaja.GetItemCount());
}

void CCajaMenorView::OnFilePrintPreview() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrintPreview(this, CApplicacion::GetAppPath("impresion\\cajamenor.html"), m_pUsuario3->GetNombreCompleto());
}

void CCajaMenorView::OnPrepareToPrint() {

	CString temp;

	m_pHtmlPrint["$fechaactual"]=CMyTime(true).GetFecha();
	m_pHtmlPrint.AddLista("cajamenor", &m_LCCaja);
}

void CCajaMenorView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CCajaMenorView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CCajaMenorView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this));
}

void CCajaMenorView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CCajaMenorView::OnFileSendMailRange(UINT id) {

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

