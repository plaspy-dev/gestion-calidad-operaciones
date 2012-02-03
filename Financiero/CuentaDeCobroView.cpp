// CuentaDeCobroView.cpp : implementation file
//

#include "stdafx.h"
#include "financiero.h"
#include "CuentaDeCobroView.h"
# include "../comun/comun.h"

// CCuentaDeCobroView

IMPLEMENT_DYNCREATE(CCuentaDeCobroView, CFormViewOrganizationExample17)

CCuentaDeCobroView::CCuentaDeCobroView()
	: CFormViewOrganizationExample17(CCuentaDeCobroView::IDD)
{
	m_dwOldContrato=-1;
}

CCuentaDeCobroView::~CCuentaDeCobroView()
{
}

void CCuentaDeCobroView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_LCONCEPTO, m_LCConcepto);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ESUBTOTAL, m_ESubtotal);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_ETIPO, m_ETipo);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CCuentaDeCobroView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CCuentaDeCobroView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LCONCEPTO, &CCuentaDeCobroView::OnNMRClickLconcepto)
	ON_BN_CLICKED(IDC_BMAS, &CCuentaDeCobroView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CCuentaDeCobroView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDCANCEL, &CCuentaDeCobroView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CCuentaDeCobroView::OnBnClickedOk)
	ON_WM_DESTROY()
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_MESSAGE(WM_MYSQL,OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CCuentaDeCobroView::OnBnClickedBfiltro)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LCONCEPTO, &CCuentaDeCobroView::OnLvnKeydownLconcepto)
	ON_COMMAND(ID_FILE_PRINT, &CCuentaDeCobroView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CCuentaDeCobroView::OnUpdateFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, &CCuentaDeCobroView::OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CCuentaDeCobroView::OnFilePrintPreview)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LCONCEPTO, OnLvnEndEditLabelLConcepto)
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
	ON_CBN_KILLFOCUS(IDC_CCONTRATO, &CCuentaDeCobroView::OnCbnKillfocusCcontrato)
	ON_EN_KILLFOCUS(IDC_ETIPO, &CCuentaDeCobroView::OnEnKillfocusEtipo)
END_MESSAGE_MAP()


// CCuentaDeCobroView diagnostics

#ifdef _DEBUG
void CCuentaDeCobroView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CCuentaDeCobroView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CCuentaDeCobroView message handlers

void CCuentaDeCobroView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());

	GetDocument()->SetTitle("Cuenta de cobro");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	CImageList m_imageList2;
	m_imageList2.Create(1,24,ILC_COLOR4,1,1);
	m_LCConcepto.SetEdit(m_LCConcepto.AddColumn("Concepto", CListCtrlXP::tipocol_texto, 2*AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	((CEditFloat *)m_LCConcepto.SetEdit(m_LCConcepto.AddColumn("Valor", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double))->EnableMinus();

	m_LCConcepto.Mensaje="No hay conceptos";
	m_LCConcepto.AutoSizeColumns();
	m_LCConcepto.SetImageList(&m_imageList2, LVSIL_SMALL);
	m_LCConcepto.Init();

	OnUpdateContratos(0,0);	

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CCuentaDeCobroView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CCuentaDeCobroView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero || m_CBContrato.SelectedIndex==-1)
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("cuenta_de_cobro");

	query+="id";
	query+="fecha";
	query+="tipo";
	query+="subtotal";
	query+="contrato";
	query+="total";
	query+="observaciones";

	temp.Format("consecutivo='%s' AND contrato='%d' AND tipo%s", m_szCurrentNumero, m_CBContrato.SelectedData, (m_szOldTipo.IsEmpty() || m_szOldTipo=="---1---?") ? " IS NULL" : "='" + m_szOldTipo + "'");
	m_pConector->Query(query.GetSelect(temp), query_cuenta, this);
}

void CCuentaDeCobroView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_LCConcepto.DeleteAllItems();
	m_EObservaciones.Text="";
	m_ESubtotal.Number="";
	m_ETotal.Number="";
}

LRESULT CCuentaDeCobroView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);

	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_cuenta) {

				m_szCurrentID= query["id"];
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				m_ETipo.Text=query["tipo"];
				m_ESubtotal.Number= query["subtotal"];
				m_ETotal.Number= query["total"];
				m_EObservaciones.Text= query["observaciones"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCConcepto.Mensaje="Cargando conceptos";

				CQuery items("cuenta_de_cobro_items");

				items+="id";
				items+="concepto";
				items+="valor";

				m_pConector->Query(items.GetSelect("cuenta='" + m_szCurrentID + "'"), query_conceptos, this);

				m_szNIT= m_szNombreCliente="";
				CQuery cliente("contratos"); 

				cliente["nit"]="entidades.nit";
				cliente["nombre"]="entidades.nombre";

				m_pConector->Query(cliente.GetSelect("contratos.id='" + query["contrato"] + "'", "LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_cliente, this);

			} else if(query.GetID()==query_conceptos) {

				int pos= m_LCConcepto.AddItem(query["concepto"]);
				m_LCConcepto.SetItemText(pos, 1, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCConcepto.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_cliente) {

				m_szNIT= query["nit"];
				m_szNombreCliente= query["nombre"];
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_conceptos) {
				m_LCConcepto.AutoSizeColumns();
				m_LCConcepto.Mensaje="No hay conceptos";
			}
			break;
	}
	return 0;
}

void CCuentaDeCobroView::OnEditar() {

	if(m_LCConcepto.SelectedIndex==-1)
		return;
	m_LCConcepto.EditCampo(0, m_LCConcepto.SelectedIndex);
}

void CCuentaDeCobroView::OnEliminar() {

	OnBnClickedBmenos();
}

void CCuentaDeCobroView::OnNMRClickLconcepto(NMHDR *pNMHDR, LRESULT *pResult)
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

void CCuentaDeCobroView::OnBnClickedBmas()
{
	m_LCConcepto.EditCampo(0, m_LCConcepto.AddItem(""));
}

void CCuentaDeCobroView::OnBnClickedBmenos()
{
	if(m_LCConcepto.SelectedIndex==-1)
		return;
	if(m_LCConcepto.GetItemData(m_LCConcepto.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}

		CString temp;
		temp.Format("DELETE FROM cuenta_de_cobro_items WHERE id='%d'", m_LCConcepto.GetItemData(m_LCConcepto.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCConcepto.DeleteItem(m_LCConcepto.SelectedIndex);

	NMITEMACTIVATE item;
	item.iItem= 0;
	item.iSubItem= 1;
	LRESULT result;
	OnLvnEndEditLabelLConcepto((NMHDR *)&item, &result);
}

void CCuentaDeCobroView::OnBnClickedCancel()
{
	Clean();
	m_dwOldContrato=-1;
	m_szOldTipo="---1---?";
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_CBContrato.Text="";
	m_ETipo.Text="";
	m_CBContrato.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	// m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM cuenta_de_cobro", query_numero, this);
}

void CCuentaDeCobroView::OnBnClickedOk()
{
	CQuery query("cuenta_de_cobro");
	CMyTime tiempo;
	CString temp;
	bool nueva= m_szCurrentID.IsEmpty();

	if(m_CBContrato.Text.IsEmpty()) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "cuentadecobro");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]= temp;
	query["tipo"]=m_ETipo.Text;
	query["subtotal"]= m_ESubtotal.Number;
	query["total"]= m_ETotal.Number;
	query["observaciones"]= m_EObservaciones.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM cuenta_de_cobro WHERE contrato='%d' AND tipo%s", m_CBContrato.SelectedData, (m_szOldTipo.IsEmpty() || m_szOldTipo=="---1---?") ? " IS NULL" : "='" + m_szOldTipo + "'");
		if(m_pConector->QueryModal(temp, &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		query["consecutivo"]=valores[0];

		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return ;
		}
		m_szCurrentID=valores[0];
	} else {
		query["consecutivo"]= m_ENumero.Text;
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	CQuery cuenta("cuenta");

	temp.Format("%d", m_CBContrato.SelectedData);
	cuenta["contrato"]= temp;
	cuenta["beneficiario"]= m_CBContrato.Text;
	cuenta["valor"]= m_ESubtotal.Number;
	cuenta["saldo"]= m_ETotal.Number;
	m_DTFecha.GetTime(tiempo);
	cuenta["fecha"]= tiempo.GetFormatoMysql();
	tiempo+=COleDateTimeSpan(30, 0,0,0);
	cuenta["vencimiento"]= tiempo.GetFormatoMysql();

	if(nueva) {

		cuenta["concepto"]= "Cuenta de cobro " + m_ENumero.Text + " del contrato " + m_CBContrato.Text;
		cuenta["tipo"]= "1";
		cuenta["cuentadecobro"]= m_szCurrentID;
		m_pConector->Query(cuenta.GetInsert());
	} else {

		temp.Format("cuentadecobro='%s'", m_szCurrentID);
		m_pConector->Query(cuenta.GetUpdate(temp));
	}

	for(int i=0; i<m_LCConcepto.GetItemCount(); i++) {

		CQuery items("cuenta_de_cobro_items");
		items["concepto"]=m_LCConcepto.GetItemText(i, 0);
		items["valor"]=CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1));
		if(m_LCConcepto.GetItemData(i)) {
			temp.Format("id='%d'", m_LCConcepto.GetItemData(i));
			m_pConector->Query(items.GetUpdate(temp));
		} else {
			items["cuenta"]= m_szCurrentID;
			m_pConector->Query(items.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CCuentaDeCobroView::OnDestroy()
{
	m_ENumero.Text="";
	m_CBContrato.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CCuentaDeCobroView::OnLvnEndEditLabelLConcepto(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	int col= item->iSubItem;
	int row= item->iItem;
	if(col==1) {
		double total=0;
		for(int i=0; i<m_LCConcepto.GetItemCount(); i++) 
			total+=atof(CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1)));
		m_ESubtotal.Number=total;
		m_ETotal.Number= total;
	}
	*pResult=0;
}

void CCuentaDeCobroView::OnBnClickedBfiltro()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "cuentadecobro");
		return ;
	}

	CQuery query("cuenta_de_cobro");

	query["Número"]="cuenta_de_cobro.consecutivo";
	query["Fecha"]="cuenta_de_cobro.fecha";
	query["Contrato"]= "IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central')";
	query["Tipo"]= "cuenta_de_cobro.tipo";
	query["Total"]="cuenta_de_cobro.total";

	CString temp;
	temp.Format("cuenta_de_cobro.contrato='%d'", m_CBContrato.SelectedData);
	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(temp, "LEFT JOIN contratos ON (contratos.id=cuenta_de_cobro.contrato) LEFT JOIN shared ON (shared.id=contratos.unidad) \
			LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), "Nombre " + m_CBContrato.Text);
	if(dlg) {
		m_szCurrentNumero="";
		m_ETipo.Text= m_szOldTipo= dlg->GetSeleccion(3);
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CCuentaDeCobroView::OnLvnKeydownLconcepto(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}


void CCuentaDeCobroView::OnFilePrint() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\cuentadecobro.html"), m_pUsuario3->GetNombreCompleto());
}

void CCuentaDeCobroView::OnUpdateFilePrint(CCmdUI *pCmdUI) {

	pCmdUI->Enable(!m_szCurrentID.IsEmpty());
}

void CCuentaDeCobroView::OnFilePrintPreview() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrintPreview(this, CApplicacion::GetAppPath("impresion\\cuentadecobro.html"), m_pUsuario3->GetNombreCompleto());
}

void CCuentaDeCobroView::OnPrepareToPrint() {

	CString temp;

	m_pHtmlPrint["$numero"]=m_ENumero.Text;
	m_DTFecha.GetWindowText(temp);
	m_pHtmlPrint["$fecha"]=temp;
	m_pHtmlPrint["$cliente"]=m_szNombreCliente;
	m_pHtmlPrint["$nit"]=m_szNIT;
	m_pHtmlPrint["$tipo"]= m_ETipo.Text;
	m_pHtmlPrint["$observaciones"]= m_EObservaciones.Text;

	for(int i=0; i<m_LCConcepto.GetItemCount(); i++) {
		temp.Format("$concepto[%d]", i);
		m_pHtmlPrint[temp]=m_LCConcepto.GetItemText(i, 0);
		temp.Format("$valor[%d]", i);
		m_pHtmlPrint[temp]=m_LCConcepto.GetItemText(i, 1);
	}

	for(int i=m_LCConcepto.GetItemCount(); i<10; i++) {
		temp.Format("$concepto[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$valor[%d]", i);
		m_pHtmlPrint[temp]="";
	}

	m_pHtmlPrint["$total"]=m_ETotal.Text;
	temp=CNumberClass::ToLetras(atof(m_ETotal.Number));
	temp.MakeUpper();
	m_pHtmlPrint["$valorletras"]=temp;

	m_pHtmlPrint.SetFooter(" ");
	m_pHtmlPrint.SetHeader(" ");
	m_pHtmlPrint.SetMargins(20,20,20,20);
}


void CCuentaDeCobroView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CCuentaDeCobroView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CCuentaDeCobroView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}
void CCuentaDeCobroView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CCuentaDeCobroView::OnFileSendMailRange(UINT id) {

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

void CCuentaDeCobroView::OnCbnKillfocusCcontrato()
{
	if(m_CBContrato.SelectedIndex==-1)
		return;
	if(m_dwOldContrato==m_CBContrato.SelectedData && m_szOldTipo==m_ETipo.Text)
		return;
	m_dwOldContrato= m_CBContrato.SelectedData;
	m_szOldTipo= m_ETipo.Text;
	m_szCurrentNumero="";
	CString temp;
	temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM cuenta_de_cobro WHERE contrato='%d' AND tipo%s", m_dwOldContrato, m_szOldTipo.IsEmpty() ? " IS NULL" : "='" + m_szOldTipo + "'");
	m_pConector->Query(temp, query_numero, this);
}

void CCuentaDeCobroView::OnEnKillfocusEtipo()
{
	OnCbnKillfocusCcontrato();
}
