// RecibosDeCajaView.cpp : implementation file
//

#include "stdafx.h"
#include "financiero.h"
#include "RecibosDeCajaView.h"
# include <math.h>
# include "../comun/comun.h"

// CRecibosDeCajaView

IMPLEMENT_DYNCREATE(CRecibosDeCajaView, CFormViewOrganizationExample17)

CRecibosDeCajaView::CRecibosDeCajaView()
	: CFormViewOrganizationExample17(CRecibosDeCajaView::IDD)
{
	
}

CRecibosDeCajaView::~CRecibosDeCajaView()
{
}

void CRecibosDeCajaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ERECIBIDO, m_ERecibido);
	DDX_Control(pDX, IDC_ECHEQUE, m_ECheque);
	DDX_Control(pDX, IDC_EBANCO, m_EBanco);
	DDX_Control(pDX, IDC_ECONCEPTO, m_EConcepto);
	DDX_Control(pDX, IDC_LDETALLE, m_LCDetalle);
	DDX_Control(pDX, IDC_BADD, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_ESUBTOTAL, m_ESubtotal);
	DDX_Control(pDX, IDC_ERETEFUENTE, m_ERetefuente);
	DDX_Control(pDX, IDC_ERETEIVA, m_EReteIVA);
	DDX_Control(pDX, IDC_ERETEICA, m_EReteICA);
}

BEGIN_MESSAGE_MAP(CRecibosDeCajaView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDOK, &CRecibosDeCajaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CRecibosDeCajaView::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BADD, &CRecibosDeCajaView::OnBnClickedBadd)
	ON_BN_CLICKED(IDC_BMENOS, &CRecibosDeCajaView::OnBnClickedBmenos)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CRecibosDeCajaView::OnEnKillfocusEnumero)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LDETALLE, &CRecibosDeCajaView::OnLvnKeydownLdetalle)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LDETALLE, OnLvnEndEditLabelLDetalle)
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
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DFECHA, &CRecibosDeCajaView::OnDtnDatetimechangeDfecha)
	ON_EN_CHANGE(IDC_ERETEFUENTE, &CRecibosDeCajaView::OnEnChangeEretefuente)
	ON_EN_CHANGE(IDC_ERETEIVA, &CRecibosDeCajaView::OnEnChangeEretefuente)
	ON_EN_CHANGE(IDC_ERETEICA, &CRecibosDeCajaView::OnEnChangeEretefuente)
END_MESSAGE_MAP()


// CRecibosDeCajaView diagnostics

#ifdef _DEBUG
void CRecibosDeCajaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CRecibosDeCajaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CRecibosDeCajaView message handlers

void CRecibosDeCajaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Recibo de caja");

	m_EObservaciones.Mensaje="Observaciones";
	m_EObservaciones.InitMultiline();
	m_EConcepto.InitMultiline();

	m_LCDetalle.SetCombo(m_LCDetalle.AddColumn("Cuenta"));
	m_LCDetalle.SetEdit(m_LCDetalle.AddColumn("Débito", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCDetalle.SetEdit(m_LCDetalle.AddColumn("Crédito", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCDetalle.SetImageList(&m_imageList2, LVSIL_SMALL);
	m_LCDetalle.Mensaje="No hay detalle";
	m_LCDetalle.AutoSizeColumns();
	m_LCDetalle.Init();

	OnUpdateContratos(0,0);
	
	CQuery query("shared");
	query+="id";
	query+="nombre";
	query+="descripcion";
	m_pConector->Query(query.GetSelect("nReservado=7 AND (szReservado IS NULL OR szReservado!=-1)"), query_cuentas, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CRecibosDeCajaView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CRecibosDeCajaView::OnDestroy()
{
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	m_szOldTime= tiempo.Format("%y%m");
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CRecibosDeCajaView::OnBnClickedOk()
{
	CQuery query("recibo_caja");
	CMyTime tiempo;
	CString temp;

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	if(m_CBContrato.SelectedIndex!=-1)
		temp.Format("%d", m_CBContrato.SelectedData);
	else temp="";
	query["contrato"]= temp;
	query["recibido"]=m_ERecibido.Text;
	query["cheque"]= m_ECheque.Text;
	query["banco"]= m_EBanco.Text;
	query["concepto"]=m_EConcepto.Text;
	query["observaciones"]= m_EObservaciones.Text;
	query["total"]= m_ETotal.Number;
	query["subtotal"]= m_ESubtotal.Number;
	query["reteica"]= m_EReteICA.Number;
	query["reteiva"]= m_EReteIVA.Number;
	query["retefuente"]= m_ERetefuente.Number;

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		CMyTime tiempo;
		m_DTFecha.GetTime(tiempo);

		temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM recibo_caja WHERE DATE_FORMAT(fecha,'%%y%%m')='%s'", tiempo.Format("%y%m"));
		if(m_pConector->Find(temp, this, &valores)<1) {
			SetErrorEx(NULL, "Error obteniendo el consecutivo", 3, "actacomite");
			return;
		}
		query["consecutivo"]=valores[0];

		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {

			SetErrorEx(NULL, "Error obteniendo el consecutivo", 3, "actacomite");
			return ;
		}
		m_szCurrentID=valores[0];
	} else {
		
		query["consecutivo"]= m_ENumero.Text;
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCDetalle.GetItemCount(); i++) {

		CQuery detalle("recibo_caja_items");
		CComboBoxXP *combo= (CComboBoxXP *)m_LCDetalle.GetControl(0);
		combo->Text= m_LCDetalle.GetItemText(i, 0);
		temp.Format("%d", combo->SelectedData);
		detalle["cuenta"]= temp;
		detalle["debito"]= CEditFloat::GetNormal(m_LCDetalle.GetItemText(i, 1));
		detalle["credito"]= CEditFloat::GetNormal(m_LCDetalle.GetItemText(i, 2));
		
		// cheque de cuenta
		CQuery cheques("cheque");

		m_DTFecha.GetTime(tiempo);
		cheques["fecha"]=tiempo.GetFormatoMysql();
		if(m_CBContrato.SelectedIndex!=-1)
			temp.Format("%d", m_CBContrato.SelectedData);
		else temp="";
		cheques["contrato"]= temp;
		temp.Format("%d", combo->SelectedData);
		cheques["cuenta"]=temp;
		cheques["concepto"]=m_EConcepto.Text;
		cheques["cheque"]=m_ECheque.Text;
		cheques["beneficiario"]=m_ERecibido.Text;

		cheques["debito"]= CEditFloat::GetNormal(m_LCDetalle.GetItemText(i, 1));
		cheques["credito"]= CEditFloat::GetNormal(m_LCDetalle.GetItemText(i, 2));


		if(m_LCDetalle.GetItemData(i)) {

			temp.Format("id='%d'", m_LCDetalle.GetItemData(i));
			m_pConector->Query(detalle.GetUpdate(temp));
			temp.Format("concepto_recibo='%d'", m_LCDetalle.GetItemData(i));
			m_pConector->Query(cheques.GetUpdate(temp));
		} else {
			detalle["recibo"]= m_szCurrentID;
			CStringArray valores;
			if(m_pConector->Find(detalle.GetInsert(), this, &valores)<0) 
				return;

			cheques["concepto_recibo"]= valores[0];
			m_pConector->Query(cheques.GetInsert());
		}
	}
	((CMDIFrameWndXP *)AfxGetMainWnd())->SendMessageBroadCast(WM_CHANGEFACTURAS, NULL, (LPARAM)this);
	OnBnClickedCancel();
}

void CRecibosDeCajaView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_szOldTime="";
	m_DTFecha.SetTime(CMyTime(true));
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));

	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	CString temp;
	temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM recibo_caja WHERE DATE_FORMAT(fecha,'%%y%%m')='%s'", tiempo.Format("%y%m"));
	m_pConector->Query(temp, query_numero, this);
}

void CRecibosDeCajaView::OnBnClickedBadd()
{
	m_LCDetalle.EditCampo(0, m_LCDetalle.AddItem(""));
}

void CRecibosDeCajaView::OnBnClickedBmenos()
{
	if(m_LCDetalle.SelectedIndex==-1)
		return;
	if(m_LCDetalle.GetItemData(m_LCDetalle.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}

		CString temp;
		temp.Format("DELETE FROM recibo_caja_items WHERE id='%d'", m_LCDetalle.GetItemData(m_LCDetalle.SelectedIndex));
		m_pConector->Query(temp);
		temp.Format("DELETE FROM cheque WHERE concepto_recibo='%d'", m_LCDetalle.GetItemData(m_LCDetalle.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCDetalle.DeleteItem(m_LCDetalle.SelectedIndex);
	NMITEMACTIVATE item;
	item.iItem= 0;
	item.iSubItem= 1;
	LRESULT result;
	OnLvnEndEditLabelLDetalle((NMHDR *)&item, &result);
}

LRESULT CRecibosDeCajaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);

	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_recibo) {
				
				m_szCurrentID=query["id"];
				m_EConcepto.Text=query["concepto"];
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_CBContrato.SelectedData=atoi(query["contrato"]);
				m_ERecibido.Text=query["recibido"];
				m_ECheque.Text= query["cheque"];
				m_EBanco.Text= query["banco"];
				m_EObservaciones.Text= query["observaciones"];
				m_ESubtotal.Number= query["subtotal"];
				m_ERetefuente.Number= query["retefuente"];
				m_EReteIVA.Number= query["reteiva"];
				m_EReteICA.Number= query["reteica"];
				m_ETotal.Number= query["total"];

				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCDetalle.Mensaje="Cargando detalle";
				CQuery detalle("recibo_caja_items");

				detalle+="id";
				detalle+="cuenta";
				detalle+="debito";
				detalle+="credito";
				
				m_pConector->Query(detalle.GetSelect("recibo='" +  m_szCurrentID + "'"), query_detalle, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_detalle) {

				CComboBoxXP *combo= (CComboBoxXP *) m_LCDetalle.GetControl(0);
				combo->SelectedData=atoi(query["cuenta"]);
				int pos= m_LCDetalle.AddItem(combo->Text);
				m_LCDetalle.SetItemData(pos, atoi(query["id"]));
				m_LCDetalle.SetItemText(pos, 1, CEditFloat::GetFormatNumber(query["debito"]));
				m_LCDetalle.SetItemText(pos, 2, CEditFloat::GetFormatNumber(query["credito"]));

				NMITEMACTIVATE item;
				item.iItem= pos;
				item.iSubItem= 1;
				LRESULT result;
				OnLvnEndEditLabelLDetalle((NMHDR *)&item, &result);
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_cuentas) {
				CComboBoxXP *combo= (CComboBoxXP *)m_LCDetalle.GetControl(0);
				combo->SetItemData(combo->AddString(query["nombre"] + " - " + query["descripcion"]),atoi(query["id"]));
			}
		case QUERY_END:
			if(query.GetID()==query_detalle) {
				m_LCDetalle.Mensaje="No se encontro detalle";
				m_LCDetalle.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CRecibosDeCajaView::Clean() {

	m_szCurrentID="";
	m_CBContrato.Text="";
	m_ERecibido.Text="";
	m_ECheque.Text="";
	m_EBanco.Text="";
	m_EConcepto.Text="";
	m_EObservaciones.Text="";
	m_ETotal.Number="";
	m_ESubtotal.Number="";
	m_ERetefuente.Number="";
	m_EReteICA.Number="";
	m_EReteIVA.Number="";
	m_LCDetalle.DeleteAllItems();
}

void CRecibosDeCajaView::OnEnKillfocusEnumero()
{

	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("recibo_caja");

	query+="id";
	query+="fecha";
	query+="contrato";
	query+="recibido";
	query+="cheque";
	query+="banco";
	query+="concepto";
	query+="total";
	query+="observaciones";
	query+="subtotal";
	query+="reteiva";
	query+="reteica";
	query+="retefuente";

	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	temp.Format("consecutivo='" + temp + "' AND DATE_FORMAT(fecha,'%%y%%m')='%s'", tiempo.Format("%y%m"));

	m_pConector->Query(query.GetSelect(temp), query_recibo, this);
}

void CRecibosDeCajaView::OnLvnEndEditLabelLDetalle(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	int col= item->iSubItem;
	int row= item->iItem;
	if(col==1 || col==2) {
		double total=0;
		for(int i=0; i<m_LCDetalle.GetItemCount(); i++) {
			total+=atof(CEditFloat::GetNormal(m_LCDetalle.GetItemText(i, 1)));
			total-=atof(CEditFloat::GetNormal(m_LCDetalle.GetItemText(i, 2)));
		}
		m_ESubtotal.Number= fabs(total);
		OnEnChangeEretefuente();
	}
	*pResult=0;
}

void CRecibosDeCajaView::OnLvnKeydownLdetalle(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}


void CRecibosDeCajaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CRecibosDeCajaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CRecibosDeCajaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}
void CRecibosDeCajaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CRecibosDeCajaView::OnFileSendMailRange(UINT id) {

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

void CRecibosDeCajaView::OnPrepareToPrint() {

	CString temp;
	CMyTime fecha;

	// numero-mm-aa
	m_DTFecha.GetTime(fecha);

	m_pHtmlPrint["$numero"]=m_ENumero.Text + fecha.GetCustomFormat("-MM-yy");	
	m_pHtmlPrint["$fecha"]=fecha.GetFecha(true);
	m_pHtmlPrint["$contrato"]= m_CBContrato.Text;
	m_pHtmlPrint["$recibidode"]= m_ERecibido.Text;
	m_pHtmlPrint["$banco"]= m_EBanco.Text;
	m_pHtmlPrint["$cheque"]= m_ECheque.Text;
	m_pHtmlPrint["$concepto"]= m_EConcepto.Text;
	m_pHtmlPrint["$total"]= m_ETotal.Text;
	m_pHtmlPrint["$retefuente"]= m_ERetefuente.Text;
	m_pHtmlPrint["$reteiva"]= m_EReteIVA.Text;
	m_pHtmlPrint["$reteica"]= m_EReteICA.Text;

	for(int i=0; i<m_LCDetalle.GetItemCount(); i++) {
		temp.Format("$cuenta[%d]", i);
		m_pHtmlPrint[temp]=m_LCDetalle.GetItemText(i, 0);
		temp.Format("$debito[%d]", i);
		m_pHtmlPrint[temp]=m_LCDetalle.GetItemText(i, 1);
		temp.Format("$credito[%d]", i);
		m_pHtmlPrint[temp]=m_LCDetalle.GetItemText(i, 2);
	}

	for(int i=m_LCDetalle.GetItemCount(); i<10; i++) {
		temp.Format("$cuenta[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$debito[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$credito[%d]", i);
		m_pHtmlPrint[temp]="";
	}

	m_pHtmlPrint.SetFooter(" ");
	m_pHtmlPrint.SetHeader(" ");
}

void CRecibosDeCajaView::OnFilePrint() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\recibodecaja.html"), m_pUsuario3->GetNombreCompleto());
}

void CRecibosDeCajaView::OnFilePrintPreview() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrintPreview(this, CApplicacion::GetAppPath("impresion\\recibodecaja.html"), m_pUsuario3->GetNombreCompleto());
}

void CRecibosDeCajaView::OnDtnDatetimechangeDfecha(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	CString temp= tiempo.Format("%y%m");
	if(temp==m_szOldTime)
		return;
	m_szOldTime= temp;
	temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM recibo_caja WHERE DATE_FORMAT(fecha,'%%y%%m')='%s'", tiempo.Format("%y%m"));
	m_pConector->Query(temp, query_numero, this);
	*pResult = 0;
}

void CRecibosDeCajaView::OnEnChangeEretefuente()
{
	double total= atof(m_ESubtotal.Number);
	m_ETotal.SetNumero(total-atof(m_ERetefuente.Number)-atof(m_EReteICA.Number)-atof(m_EReteIVA.Number));
}
