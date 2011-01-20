// FacturaView.cpp : implementation file
//

#include "stdafx.h"
#include "financiero.h"
#include "FacturaView.h"
# include "../comun/comun.h"
# include <math.h>

// CFacturaView

IMPLEMENT_DYNCREATE(CFacturaView, CFormViewOrganizationExample17)

CFacturaView::CFacturaView()
	: CFormViewOrganizationExample17(CFacturaView::IDD)
{
	m_bEliminado=false;
}

CFacturaView::~CFacturaView()
{
}

void CFacturaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_LCONCEPTO, m_LCConcepto);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ESUBTOTAL, m_ESubtotal);
	DDX_Control(pDX, IDC_EIVA, m_EIVA);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_ERETENCION, m_ERetencion);
	DDX_Control(pDX, IDC_ERETEIVA, m_ERenteIVA);
	DDX_Control(pDX, IDC_ERETEICA, m_EReteICA);
	DDX_Control(pDX, IDC_CIVA, m_CBIVA);
	DDX_Control(pDX, IDC_DVENCIMIENTO, m_DTVencimiento);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_ENIT, m_ENIT);
	DDX_Control(pDX, IDC_ECLIENTE, m_ECliente);
}

BEGIN_MESSAGE_MAP(CFacturaView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CFacturaView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LCONCEPTO, &CFacturaView::OnNMRClickLconcepto)
	ON_BN_CLICKED(IDC_BMAS, &CFacturaView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CFacturaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDCANCEL, &CFacturaView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CFacturaView::OnBnClickedOk)
	ON_WM_DESTROY()
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_MESSAGE(WM_MYSQL,OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CFacturaView::OnBnClickedBfiltro)
	ON_EN_CHANGE(IDC_ERETENCION, &CFacturaView::OnEnChangeEretencion)
	ON_EN_CHANGE(IDC_ERETEIVA, &CFacturaView::OnEnChangeEretencion)
	ON_EN_CHANGE(IDC_ERETEICA, &CFacturaView::OnEnChangeEretencion)
	ON_COMMAND(ID_FILE_PRINT, &CFacturaView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CFacturaView::OnUpdateFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, &CFacturaView::OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CFacturaView::OnFilePrintPreview)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LCONCEPTO, &CFacturaView::OnLvnKeydownLconcepto)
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
	ON_CBN_SELCHANGE(IDC_CIVA, &CFacturaView::OnCbnSelchangeCiva)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_MESSAGE(WM_CHANGEFACTURAS, OnChangeFacturas)
	ON_CBN_SELCHANGE(IDC_CCONTRATO, &CFacturaView::OnCbnSelchangeCcontrato)
	ON_CBN_KILLFOCUS(IDC_CCONTRATO, &CFacturaView::OnCbnKillfocusCcontrato)
END_MESSAGE_MAP()


// CFacturaView diagnostics

#ifdef _DEBUG
void CFacturaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CFacturaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG

// CFacturaView message handlers
void CFacturaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Facturación");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCConcepto.SetEdit(m_LCConcepto.AddColumn("Concepto", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)*2), CListCtrlXP::tipocol_textomultiline);
	((CEditFloat *)m_LCConcepto.SetEdit(m_LCConcepto.AddColumn("Valor", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double))->EnableMinus();

	m_LCConcepto.Mensaje="No hay conceptos";
	m_LCConcepto.AutoSizeColumns();
	m_LCConcepto.SetImageList(&m_imageList2, LVSIL_SMALL);
	m_LCConcepto.Init();

	m_CBIVA.AddString("16%");
	m_CBIVA.AddString("10%");
	m_CBIVA.Text="16%";

	OnUpdateContratos(0,0);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CFacturaView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	contratos["consorcio"]= "contratos.consorcio";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CFacturaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("factura");
	CString szQuery;

	query["id"]= "factura.id";
	query["fecha"]="factura.fecha";
	query["contrato"]="factura.contrato";
	query["subtotal"]="factura.subtotal";
	query["iva"]="factura.iva";
	query["reteiva"]="factura.reteiva";
	query["retencion"]="factura.retencion";
	query["reteica"]="factura.reteica";
	query["total"]="factura.total";
	query["observaciones"]="factura.observaciones";
	query["vencimiento"]= "cuenta.vencimiento";
	query["cliente"]="factura.cliente";
	query["nit"]="factura.nit";

	if(EsConsorcio()) {
		szQuery.Format("factura.numero='%s' AND factura.contrato", temp, m_CBContrato.SelectedData);
		szQuery= query.GetSelect(szQuery, "LEFT JOIN cuenta ON (cuenta.idfactura=factura.id)");
		szQuery.Replace("factura", "factura_consorcio");
		szQuery.Replace("cuenta.idfactura_consorcio", "cuenta.idfacturaconsorcio");
	} else {
		szQuery= query.GetSelect("factura.id='" + temp + "'", "LEFT JOIN cuenta ON (cuenta.idfactura=factura.id)");
	}
	m_pConector->Query(szQuery, query_factura, this);
}

void CFacturaView::Clean() {

	m_szCurrentID="";
	m_dwContrato=0;
	m_CBIVA.Text="16%";
	m_ERenteIVA.Number="";
	m_EReteICA.Number="";
	m_ERetencion.Number="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	tiempo+=COleDateTimeSpan(30,0,0,0);
	m_DTVencimiento.SetTime(tiempo);
	m_LCConcepto.DeleteAllItems();
	m_EObservaciones.Text="";
	m_ESubtotal.Number="";
	m_EIVA.Number="";
	m_ETotal.Number="";
	m_ENIT.Text="";
	m_ECliente.Text="";
	m_bEliminado=false;
}

bool CFacturaView::EsConsorcio(DWORD_PTR valor/*=-1*/) {

	if(valor==-1) {
		if(m_CBContrato.SelectedIndex==-1)
			return false;
		valor= m_CBContrato.SelectedData;
	}
	for(int i=0; i<m_uaConsorcios.GetCount(); i++)
		if(m_uaConsorcios[i]==valor)
			return true;
	return false;
}

LRESULT CFacturaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);

	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_factura) {

				CString temp;
				m_szCurrentID=query["id"];
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_ENIT.Text= query["nit"];
				m_ECliente.Text= query["cliente"];
				m_CBContrato.SelectedData= m_dwContrato= atoi(query["contrato"]);

				if(!m_ENIT.Text.IsEmpty() && !m_ECliente.Text.IsEmpty())
					m_pConector->KillQuery(query_cliente, this);

				m_ESubtotal.Number= query["subtotal"];
				m_EIVA.Number= query["iva"];
				double iva= atof(query["iva"])*100/atof(query["subtotal"]);
				temp.Format("%d",(int)floor(iva+0.5));
				m_CBIVA.Text=temp;
				m_ERetencion.Number=query["retencion"];
				m_ERenteIVA.Number=query["reteiva"];
				m_EReteICA.Number=query["reteica"];
				m_ETotal.Number= query["total"];
				m_EObservaciones.Text= query["observaciones"];
				m_DTVencimiento.SetTime(CMyTime(query["vencimiento"]));

				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));			

				m_LCConcepto.Mensaje="Cargando conceptos";

				CQuery items(EsConsorcio() ? "factura_consorcio_items" : "facturaitems");

				items+="id";
				items+="concepto";
				items+="valor";

				m_pConector->Query(items.GetSelect("factura='" + m_szCurrentID + "'"), query_conceptos, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_conceptos) {

				int pos= m_LCConcepto.AddItem(query["concepto"]);
				m_LCConcepto.SetItemText(pos, 1, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCConcepto.SetItemData(pos, atoi(query["id"]));

			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
				if(query["consorcio"]=="1") 
					m_uaConsorcios.Add(atoi(query["id"]));
			} else if(query.GetID()==query_cliente) {

				m_ECliente.Text= query["nombre"];
				m_ENIT.Text=query["nit"];
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_conceptos) {
				m_LCConcepto.AutoSizeColumns();
				m_LCConcepto.Mensaje="No hay conceptos";
				OnEnChangeEretencion();
			}
			break;
	}
	return 0;
}

void CFacturaView::OnEditar() {

	if(m_LCConcepto.SelectedIndex==-1)
		return;
	m_LCConcepto.EditCampo(0, m_LCConcepto.SelectedIndex);
}

void CFacturaView::OnEliminar() {

	OnBnClickedBmenos();
}

void CFacturaView::OnNMRClickLconcepto(NMHDR *pNMHDR, LRESULT *pResult)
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

void CFacturaView::OnBnClickedBmas()
{
	m_LCConcepto.EditCampo(0, m_LCConcepto.AddItem(""));
}

void CFacturaView::OnBnClickedBmenos()
{
	if(m_LCConcepto.SelectedIndex==-1)
		return;
	if(m_LCConcepto.GetItemData(m_LCConcepto.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}

		CString temp;
		if(EsConsorcio())
			temp.Format("DELETE FROM factura_consorcio_items WHERE id='%d'", m_LCConcepto.GetItemData(m_LCConcepto.SelectedIndex));
		else temp.Format("DELETE FROM facturaitems WHERE id='%d'", m_LCConcepto.GetItemData(m_LCConcepto.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		m_bEliminado=true;
	}
	m_LCConcepto.DeleteItem(m_LCConcepto.SelectedIndex);
	if(m_bEliminado) {
		OnBnClickedOk();
	}
	
	NMITEMACTIVATE item;
	item.iItem= 0;
	item.iSubItem= 1;
	LRESULT result;
	OnLvnEndEditLabelLConcepto((NMHDR *)&item, &result);
}

void CFacturaView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_CBContrato.Text="";
	m_CBContrato.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM factura", query_numero, this);
}

void CFacturaView::OnBnClickedOk()
{
	CQuery query("factura");
	CMyTime tiempo;
	CString temp;
	CString numero;
	bool nueva= m_szCurrentID.IsEmpty();
	
	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return;
	}
	if(m_ENIT.Text.IsEmpty()) {

		SetError("Por favor ingrese un NIT", &m_ENIT, 2);
		return;
	}
	if(m_ECliente.Text.IsEmpty()) {

		SetError("Por favor ingrese un cliente", &m_ECliente, 2);
		return;
	}

	if(EsConsorcio())
		query.SetTabla("factura_consorcio");

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["subtotal"]= m_ESubtotal.Number;
	query["iva"]= m_EIVA.Number;
	query["reteiva"]= m_ERenteIVA.Number;
	query["retencion"]= m_ERetencion.Number;
	query["reteica"]= m_EReteICA.Number;
	query["total"]= m_ETotal.Number;
	query["observaciones"]= m_EObservaciones.Text;
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]= temp;
	query["nit"]=m_ENIT.Text;
	query["cliente"]=m_ECliente.Text;

	if(m_szCurrentID.IsEmpty()) {
		
		CStringArray valores;
		if(EsConsorcio()) {

			temp.Format("SELECT IFNULL(MAX(numero)+1,1) FROM factura_consorcio WHERE contrato='%d'", m_CBContrato.SelectedData);
			if(m_pConector->Find(temp, this, &valores)<1)
				return ;
			query["numero"]=numero= valores[0];
		}
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1)
			return ;
		m_szCurrentID=valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	m_pConector->Query(InsertModification(m_szCurrentID));

	CQuery cuenta("cuenta");

	temp.Format("%d", m_CBContrato.SelectedData);
	cuenta["contrato"]= temp;
	cuenta["beneficiario"]= m_ECliente.Text;
	cuenta["factura"]= m_szCurrentID;
	cuenta["valor"]= m_ESubtotal.Number;
	cuenta["saldo"]= m_ETotal.Number;
	cuenta["iva"]= m_EIVA.Number;
	cuenta["reteiva"]=m_ERenteIVA.Number;
	cuenta["reteica"]=m_EReteICA.Number;
	cuenta["retefuente"]=m_ERetencion.Number;
	temp.Format("%lf", (atof(m_ESubtotal.Number)+atof(m_EIVA.Number)-atof(m_ERenteIVA.Number)-atof(m_EReteICA.Number)-atof(m_ERetencion.Number))-atof(m_ETotal.Number));
	cuenta["amortizacion"]=temp;
	m_DTFecha.GetTime(tiempo);
	cuenta["fecha"]= tiempo.GetFormatoMysql();
	m_DTVencimiento.GetTime(tiempo);
	cuenta["vencimiento"]= tiempo.GetFormatoMysql();

	if(nueva) {

		cuenta["tipo"]= "1";
		if(EsConsorcio()) {
			cuenta["idfacturaconsorcio"]= m_szCurrentID;
			cuenta["concepto"]= "Cobro factura " + numero;
		} else {
			cuenta["idfactura"]= m_szCurrentID;
			cuenta["concepto"]= "Cobro factura " + m_szCurrentID;
		}
		m_pConector->Query(cuenta.GetInsert());
	} else {

		if(EsConsorcio()) {
			temp.Format("idfacturaconsorcio='%s'", m_szCurrentID);
		} else temp.Format("idfactura='%s'", m_szCurrentID);
		m_pConector->Query(cuenta.GetUpdate(temp));
	}

	for(int i=0; i<m_LCConcepto.GetItemCount(); i++) {
		
		CQuery items(EsConsorcio() ? "factura_consorcio_items" : "facturaitems");

		items["concepto"]=m_LCConcepto.GetItemText(i, 0);
		items["valor"]=CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1));
		if(m_LCConcepto.GetItemData(i)) {
			temp.Format("id='%d'", m_LCConcepto.GetItemData(i));
			m_pConector->Query(items.GetUpdate(temp));
		} else {
			items["factura"]= m_szCurrentID;
			m_pConector->Query(items.GetInsert());
		}
	}

	((CMDIFrameWndXP *)AfxGetMainWnd())->SendMessageBroadCast(WM_CHANGEFACTURAS, NULL, (LPARAM)this);
	if(!m_bEliminado)
		OnBnClickedCancel();
	m_bEliminado=false;
}

LRESULT CFacturaView::OnChangeFacturas(WPARAM wParam, LPARAM lParam) {

	if(lParam!=(LPARAM)this) {

	}
	return 0;
}

void CFacturaView::OnDestroy()
{
	m_ENumero.Text="";
	m_CBContrato.SelectedIndex=-1;
	CFormViewOrganizationExample17::OnDestroy();
}

void CFacturaView::OnLvnEndEditLabelLConcepto(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	int col= item->iSubItem;
	int row= item->iItem;
	if(col==1) {
		double total=0;
		double adelantos=0;
		for(int i=0; i<m_LCConcepto.GetItemCount(); i++) {
			double numero=atof(CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1)));
			if(numero>0)
				total+=numero;
			else adelantos+=numero;
		}
		m_ESubtotal.Number=total;
		m_EIVA.Number= floor((total*atof(m_CBIVA.Text)/100) + 0.5);
		
		total= floor(((total+(total*atof(m_CBIVA.Text)/100))+adelantos) + 0.5);
		total-=atof(m_ERetencion.Number);
		total-=atof(m_ERenteIVA.Number);
		total-=atof(m_EReteICA.Number);
		m_ETotal.Number= total;
	}
	*pResult=0;
}

void CFacturaView::OnBnClickedBfiltro()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "factura");
		return ;
	}

	CQuery query("factura");

	query["Número"]="factura.id";
	query["Fecha"]="factura.fecha";
	query["Contrato"]= "IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central')";
	query["Total"]="factura.total";

	CString temp;
	temp.Format("factura.contrato='%d'", m_CBContrato.SelectedData);

	CString szQuery= query.GetSelect(temp, "LEFT JOIN contratos ON (contratos.id=factura.contrato) LEFT JOIN shared ON (shared.id=contratos.unidad) \
										   LEFT JOIN entidades ON (entidades.id=contratos.cliente) ");
	if(EsConsorcio())
		szQuery.Replace("factura", "factura_consorcio");
	// szQuery.Replace("cuenta.idfactura_consorcio", "cuenta.idfacturaconsorcio");

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, szQuery, "Nombre " + m_CBContrato.Text);

	if(dlg) {
		m_szCurrentNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CFacturaView::OnEnChangeEretencion()
{
	CString text;
	double subtotal= floor((atof(m_ESubtotal.Number)*atof(m_CBIVA.Text)/100)+0.5); // redondeamos
	text.Format("%lf", subtotal);
	m_EIVA.Number= text;
	subtotal+=atof(m_ESubtotal.Number);
	subtotal-=atof(m_ERetencion.Number);
	subtotal-=atof(m_ERenteIVA.Number);
	subtotal-=atof(m_EReteICA.Number);

	double adelantos=0;
	for(int i=0; i<m_LCConcepto.GetItemCount(); i++) {
		double numero=atof(CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1)));
		if(numero<0)
			adelantos+=numero;
	}
	m_ETotal.Number= subtotal+adelantos;
}

CString CFacturaView::GetFile() {

	if(EsConsorcio()) {
		CString temp;
		temp.Format("impresion\\factura%d.html", m_CBContrato.SelectedData);
		temp= CApplicacion::GetAppPath(temp);
		CFile file;
		if(!file.Open(temp, CFile::modeRead)) {
			if(MessageBox("No se puede tener acceso al archivo '" + temp + "',\ncompruebe que el archivo exista o no este siendo usado por otro proceso.\n¿Desea usar el archivo de factura por defecto?", NULL, MB_ICONQUESTION | MB_YESNOCANCEL)!=IDYES) {
				return "";
			}
			return CApplicacion::GetAppPath("impresion\\factura.html");
		}
		file.Close();
		return temp;
	}
	return CApplicacion::GetAppPath("impresion\\factura.html");
}

void CFacturaView::OnFilePrint() {

	OnPrepareToPrint();
	CString temp=GetFile();
	if(!temp.IsEmpty())
		m_pHtmlPrint.OnPrint(this, temp, m_pUsuario3->GetNombreCompleto());
}

void CFacturaView::OnUpdateFilePrint(CCmdUI *pCmdUI) {

	pCmdUI->Enable(!m_szCurrentID.IsEmpty());
}

void CFacturaView::OnFilePrintPreview() {

	OnPrepareToPrint();
	CString temp=GetFile();
	if(!temp.IsEmpty())
		m_pHtmlPrint.OnPrintPreview(this, temp, m_pUsuario3->GetNombreCompleto());
}

void CFacturaView::OnPrepareToPrint() {

	CString temp;
	CMyTime fecha;

	m_pHtmlPrint["$numero"]=m_ENumero.Text;
	m_DTFecha.GetTime(fecha);
	m_pHtmlPrint["$fecha"]=fecha.GetFecha(true);
	m_pHtmlPrint["$cliente"]=m_ECliente.Text;
	m_pHtmlPrint["$nit"]=m_ENIT.Text;
	m_pHtmlPrint["$observaciones"]=m_EObservaciones.Text;
	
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
	
	m_pHtmlPrint["$iva"]=m_EIVA.Text;
	double total= atof(m_ESubtotal.Number);
	total+=atof(m_EIVA.Number);
	// quitamos las amortizaciones
	for(int i=0; i<m_LCConcepto.GetItemCount(); i++) {
		double numero=atof(CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1)));
		if(numero<0)
			total+=numero;
	}
	m_pHtmlPrint["$subtotal"]=CEditFloat::GetFormatNumber(total);
	temp= CNumberClass::ToLetras(total);
	temp.MakeUpper();
	m_pHtmlPrint["$valorletras"]= temp;

	total-=atof(m_ERetencion.Number);

	m_pHtmlPrint["$total"]=CEditFloat::GetFormatNumber(total);
	m_pHtmlPrint["$retencion"]=m_ERetencion.Text;
	m_pHtmlPrint["$porcentajeretencion"]=atof(m_ESubtotal.Text) ? CEditFloat::GetFormatNumber(atof(m_ERetencion.Text)*100/atof(m_ESubtotal.Text)) : "0";

	m_pHtmlPrint.SetFooter(" ");
	m_pHtmlPrint.SetHeader(" ");
	m_pHtmlPrint.SetMargins(20,20,20,20);
}

void CFacturaView::OnLvnKeydownLconcepto(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}


void CFacturaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CFacturaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CFacturaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CFacturaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CFacturaView::OnFileSendMailRange(UINT id) {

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


void CFacturaView::OnCbnSelchangeCiva()
{
	OnEnChangeEretencion();
}

void CFacturaView::OnCbnSelchangeCcontrato()
{
	if(m_CBContrato.SelectedIndex==-1)
		return;

	CString temp;
	CQuery cliente("contratos");

	cliente["nit"]="entidades.nit";
	cliente["nombre"]="entidades.nombre";

	temp.Format("contratos.id='%d'",m_CBContrato.SelectedData);
	m_pConector->Query(cliente.GetSelect(temp, "LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_cliente, this);	
}

void CFacturaView::OnCbnKillfocusCcontrato()
{
	if(m_CBContrato.SelectedIndex==-1)
		return;
	if(!m_szCurrentID.IsEmpty()) {
		if(EsConsorcio()!=EsConsorcio(m_dwContrato)) { // cambiamos uno que es consorcio a uno que no lo es.
			int index= m_CBContrato.SelectedIndex;
			OnBnClickedCancel();
			m_CBContrato.SelectedIndex=index;
			m_ENumero.SetFocus();
		} else {
			return;
		}
	}
	CString temp;

	if(EsConsorcio()) {
		temp.Format("SELECT IFNULL(MAX(numero)+1,1) FROM factura_consorcio WHERE contrato='%d'", m_CBContrato.SelectedData);
		m_pConector->Query(temp, query_numero, this);
	} else {
		m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM factura", query_numero, this);
	}
}
