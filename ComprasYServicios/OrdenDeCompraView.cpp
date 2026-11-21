// OrdenDeCompraView.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "OrdenDeCompraView.h"
# include "../comun/comun.h"

// COrdenDeCompraView

IMPLEMENT_DYNCREATE(COrdenDeCompraView, CFormViewOrganizationExample17)

COrdenDeCompraView::COrdenDeCompraView()
	: CFormViewOrganizationExample17(COrdenDeCompraView::IDD)
{
	m_nAprobado=0;
	SetParametros("RG-EB-MA-209","3","03/03/2010");
}

COrdenDeCompraView::~COrdenDeCompraView()
{
}

void COrdenDeCompraView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CPROVEEDOR, m_CBProveedor);
	DDX_Control(pDX, IDC_EDIRECCION, m_EDireccion);
	DDX_Control(pDX, IDC_ECOTIZACION, m_ENoCotizacion);
	DDX_Control(pDX, IDC_LCOMPRA, m_LCCompra);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ESUBTOTAL, m_ESubTotal);
	DDX_Control(pDX, IDC_EDESCUENTO, m_EDescuento);
	DDX_Control(pDX, IDC_EIVA, m_EIVA);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EGARANTIA, m_EGarantia);
	DDX_Control(pDX, IDC_DENTREGA, m_DTEntrega);
	DDX_Control(pDX, IDC_CAPROBADO, m_CAprobado);
	DDX_Control(pDX, IDC_SARCHIVOLINK, m_SArchivo);
	DDX_Control(pDX, IDC_BEXPLORAR, m_BExplorar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BQuitarArchivo);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(COrdenDeCompraView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &COrdenDeCompraView::OnEnKillfocusEnumero)
	ON_CBN_SELCHANGE(IDC_CPROVEEDOR, &COrdenDeCompraView::OnCbnSelchangeCproveedor)
	ON_EN_KILLFOCUS(IDC_EDESCUENTO, &COrdenDeCompraView::OnEnChangeEdescuento)
	ON_EN_KILLFOCUS(IDC_EIVA, &COrdenDeCompraView::OnEnChangeEiva)
	ON_MESSAGE(WM_MYSQL,OnMySQLMessage)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDOK, &COrdenDeCompraView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &COrdenDeCompraView::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BMAS, &COrdenDeCompraView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &COrdenDeCompraView::OnBnClickedBmenos)
	ON_EN_CHANGE(IDC_EDESCUENTO, &COrdenDeCompraView::OnEnChangeEdescuento)
	ON_EN_CHANGE(IDC_EIVA, &COrdenDeCompraView::OnEnChangeEiva)
	ON_COMMAND(ID_FILE_PRINT, &COrdenDeCompraView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &COrdenDeCompraView::OnUpdateFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, &COrdenDeCompraView::OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &COrdenDeCompraView::OnFilePrintPreview)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LCOMPRA, &COrdenDeCompraView::OnLvnKeydownLcompra)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LCOMPRA, OnLvnEndEditLabelLCompra)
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
	ON_BN_CLICKED(IDC_BCANCELAR, &COrdenDeCompraView::OnBnClickedBcancelar)
	ON_BN_CLICKED(IDC_BEXPLORAR, &COrdenDeCompraView::OnBnClickedBexplorar)
	ON_STN_CLICKED(IDC_SARCHIVOLINK, &COrdenDeCompraView::OnStnClickedSarchivo)
	ON_BN_CLICKED(IDC_CAPROBADO, &COrdenDeCompraView::OnBnClickedCaprobado)
END_MESSAGE_MAP()


// COrdenDeCompraView diagnostics

#ifdef _DEBUG
void COrdenDeCompraView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void COrdenDeCompraView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG

// COrdenDeCompraView message handlers

void COrdenDeCompraView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Orden de compra");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	m_SArchivo.m_bDefaultClickProcess=true;
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");

	m_LCCompra.AddColumn("Cantidad", CListCtrlXP::tipocol_numero);
	m_LCCompra.AddColumn("Concepto", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCCompra.AddColumn("Valor unitario", CListCtrlXP::tipocol_double);
	m_LCCompra.AddColumn("Valor total", CListCtrlXP::tipocol_double);
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCCompra.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCCompra.SetEdit(0, CListCtrlXP::tipocol_numero);
	m_LCCompra.SetEdit(1, CListCtrlXP::tipocol_textomultiline);
	m_LCCompra.SetEdit(2, CListCtrlXP::tipocol_double);

	m_LCCompra.AutoSizeColumns();
	m_LCCompra.Mensaje="No hay objetos";

	m_LCCompra.Init();

	m_CAprobado.EnableWindow(m_pUsuario3->IsAdmin(this));

	CQuery query("proveedores");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_proveedores, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void COrdenDeCompraView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("orden_de_compra");
	
	query+="id";
	query+="fecha";
	query+="proveedor";
	query+="cotizacion";
	query+="observaciones";
	query+="subtotal";
	query+="descuento";
	query+="iva";
	query+="total";
	query+="garantia";
	query+="entrega";
	query+="aprobado";
	
	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_orden, this);
}

void COrdenDeCompraView::OnCbnSelchangeCproveedor()
{
	m_pConector->KillQuery(query_proveedor, this);
	if(m_CBProveedor.SelectedIndex!=-1) {
		m_szTelefono= m_szDireccion="";
		CString temp;
		temp.Format("SELECT telefono,direccion FROM proveedores WHERE id='%d'", m_CBProveedor.SelectedData);
		m_pConector->Query(temp, query_proveedor, this);
	} else {
	}
}

LRESULT COrdenDeCompraView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);

	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_orden) {

				m_szCurrentID= query["id"];
				m_ENumero.Text= m_szCurrentNumero= m_szCurrentID;

				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_CBProveedor.SelectedData= atoi(query["proveedor"]);
				m_ENoCotizacion.Text= query["cotizacion"];
				m_EObservaciones.Text= query["observaciones"];
				m_ESubTotal.SetNumero(query["subtotal"]);
				m_EDescuento.SetNumero(query["descuento"]);
				m_EIVA.SetNumero(query["iva"]);
				m_ETotal.SetNumero(query["total"]);
				m_EGarantia.Text= query["garantia"];
				m_DTEntrega.SetTime(CMyTime(query["entrega"]));
				m_CAprobado.SetCheck(atoi(query["aprobado"]));
				m_nAprobado= atoi(query["aprobado"]);
				if(m_CAprobado.GetCheck()) 
					m_pConector->Query("SELECT nombre FROM usuario WHERE id='" + query["aprobado"] + "'", query_aprobador, this);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCCompra.Mensaje="Cargando objetos";
				CQuery descripcion("descripcion_orden_de_compra");
				descripcion+="id";
				descripcion+="cantidad";
				descripcion+="concepto";
				descripcion+="vrunitario";
				
				m_pConector->Query(descripcion.GetSelect("orden_de_compra='" + m_szCurrentNumero + "'"), query_descripcion, this);

				CQuery archivo("orden_de_compra_archivo");

				archivo+="nombre";
				m_pConector->Query(archivo.GetSelect("orden_de_compra='" + m_szCurrentNumero + "'"), query_nombrearchivo, this);
				m_pArchivos.SetID(atoi(m_szCurrentID));

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_descripcion) {
				int pos= m_LCCompra.AddItem(query["cantidad"]);
				m_LCCompra.SetItemData(pos, atoi(query["id"]));
				m_LCCompra.SetItemText(pos, 1, query["concepto"]);
				m_LCCompra.SetItemText(pos, 2, CEditFloat::GetFormatNumber(query["vrunitario"]));
				m_LCCompra.SetItemText(pos, 3, CEditFloat::GetFormatNumber(atof(query["cantidad"])*atof(query["vrunitario"])));
			} else if(query.GetID()==query_proveedor) {
				CString temp;
				m_szDireccion= query["direccion"];
				temp= query["direccion"];
				if(!query["telefono"].IsEmpty()) 
					temp+=" Teléfono(s): " + query["telefono"];
				m_szTelefono= query["telefono"];
				m_EDireccion.Text=  temp;
			} else if(query.GetID()==query_proveedores) {
				m_CBProveedor.SetItemData(m_CBProveedor.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_nombrearchivo) {

				m_pArchivos.m_szArchivo= query["nombre"];
				m_SArchivo.SetWindowText(query["nombre"]);
				m_SArchivo.SetURL("");
				m_SArchivo.SizeToContent();
				m_BQuitarArchivo.EnableWindow(!m_pArchivos.m_szArchivo.IsEmpty());
			} else if(query.GetID()==query_archivo) {
				m_pArchivos.SetFile(query.GetBinaryData());
				AfxGetApp()->EndWaitCursor();
				if(m_pArchivos.HasFile())
					OnStnClickedSarchivo();
			} else if(query.GetID()==query_aprobador) {
				m_CAprobado.SetWindowText("Por " + query[0]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_descripcion) {
				m_LCCompra.Mensaje="No se encontraron objetos";
				m_LCCompra.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void COrdenDeCompraView::Clean() {

	m_szCurrentID="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_CBProveedor.Text="";
	m_EDireccion.Text="";
	m_ENoCotizacion.Text="";
	m_EObservaciones.Text="";
	m_ESubTotal.Text="";
	m_EDescuento.Text="";
	m_EIVA.Text="";
	m_ETotal.Text="";
	m_BQuitarArchivo.EnableWindow(false);
	m_pArchivos.Clean();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BQuitarArchivo.EnableWindow(false);
	m_EGarantia.Text="";
	m_CAprobado.SetCheck(0);
	m_nAprobado=0;
	OnBnClickedCaprobado();
	tiempo.m_status= COleDateTime::error;
	m_DTEntrega.SetTime(tiempo);
	m_szCurrentID="";

	m_LCCompra.DeleteAllItems();
}

void COrdenDeCompraView::OnDestroy()
{
	m_ENumero.Text="";
	m_CBProveedor.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void COrdenDeCompraView::OnBnClickedOk()
{
	CQuery query("orden_de_compra");
	CString temp;
	CMyTime tiempo;

	if(m_CBProveedor.SelectedIndex==-1) {
		SetErrorEx(&m_CBProveedor, "Debe seleccionar un proveedor.", 2, "ordendecompra");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBProveedor.SelectedData);
	query["proveedor"]= temp;
	query["cotizacion"]= m_ENoCotizacion.Text;
	query["observaciones"]= m_EObservaciones.Text;
	query["subtotal"]= m_ESubTotal.GetCleanNumero();
	query["descuento"]= m_EDescuento.GetCleanNumero();
	query["iva"]= m_EIVA.GetCleanNumero();
	query["total"]= m_ETotal.GetCleanNumero();
	query["garantia"]=m_EGarantia.Text;
	m_DTEntrega.GetTime(tiempo);
	query["entrega"]= tiempo.GetFormatoMysql();
	if(m_nAprobado && m_CAprobado.GetCheck()) {
		// no se hace nada
	} else {
		temp.Format("%d", m_CAprobado.GetCheck() ? m_pUsuario3->GetID() : 0);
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

	for(int i=0; i<m_LCCompra.GetItemCount(); i++) {

		CQuery descripcion("descripcion_orden_de_compra");
		
		descripcion["cantidad"]=m_LCCompra.GetItemText(i, 0);
		descripcion["concepto"]=m_LCCompra.GetItemText(i, 1);
		descripcion["vrunitario"]= CEditFloat::GetNormal(m_LCCompra.GetItemText(i, 2));

		if(m_LCCompra.GetItemData(i)) {
			temp.Format("id='%d'", m_LCCompra.GetItemData(i));
			m_pConector->Query(descripcion.GetUpdate(temp));
		} else {
			descripcion["orden_de_compra"]= m_szCurrentID;
			m_pConector->Query(descripcion.GetInsert());
		}
	}

	CQuery archivo("orden_de_compra_archivo");

	archivo["nombre"]= m_pArchivos.m_szArchivo;
	if(m_pArchivos.HasFile()) 
	{
		if(!m_pArchivos.GetID()) {
			archivo["orden_de_compra"]= m_szCurrentID;
		}
		GetUploadDlg(&archivo, &m_pArchivos, "Subiendo " + m_pArchivos.m_szArchivo, "orden_de_compra", m_szCurrentID);
	} else {
		if(m_pArchivos.GetID())
			m_pConector->Query(archivo.GetUpdate("orden_de_compra='" + m_szCurrentID + "'"));
		else {
			archivo["orden_de_compra"]= m_szCurrentID;
			m_pConector->Query(archivo.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void COrdenDeCompraView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM orden_de_compra", query_numero, this);
}

void COrdenDeCompraView::OnLvnEndEditLabelLCompra(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	
	if(item->iSubItem==0 || item->iSubItem==2) {
		m_LCCompra.SetItemText(item->iItem, 3, CEditFloat::GetFormatNumber(
			atof(m_LCCompra.GetItemText(item->iItem, 0))*atof(CEditFloat::GetNormal(m_LCCompra.GetItemText(item->iItem, 2)))));

		double total=0;
		for(int i=0; i<m_LCCompra.GetItemCount(); i++) {
			total+= atof(m_LCCompra.GetItemText(i, 0))*atof(CEditFloat::GetNormal(m_LCCompra.GetItemText(i, 2)));
		}
		m_ESubTotal.SetNumero(total);
		total-=atof(m_EDescuento.GetCleanNumero());
		m_EIVA.SetNumero(total*0.16);
		m_ETotal.SetNumero(total*1.16);
	}
	*pResult=0;
}

void COrdenDeCompraView::OnBnClickedBmas() {

	int pos= m_LCCompra.AddItem("");
	m_LCCompra.SetItemText(pos, 1, "Nuevo");
	m_LCCompra.EditCampo(0, pos);
}

void COrdenDeCompraView::OnBnClickedBmenos() {

	if(m_LCCompra.SelectedIndex==-1)
		return;
	if(m_LCCompra.GetItemData(m_LCCompra.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM descripcion_orden_de_compra WHERE id='%d'", m_LCCompra.GetItemData(m_LCCompra.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCCompra.DeleteItem(m_LCCompra.SelectedIndex);

	NMITEMACTIVATE item;
	item.iSubItem=0;
	item.iItem=0;
	LRESULT resultado;

	OnLvnEndEditLabelLCompra((NMHDR *)&item, &resultado);
}

void COrdenDeCompraView::OnEnChangeEdescuento()
{
	double total= atof(m_ESubTotal.GetCleanNumero());
	total-=atof(m_EDescuento.GetCleanNumero());
	m_EIVA.SetNumero(total*0.16);
	m_ETotal.SetNumero(total*1.16);
}

void COrdenDeCompraView::OnEnChangeEiva()
{
	double total= atof(m_ESubTotal.GetCleanNumero());
	total-=atof(m_EDescuento.GetCleanNumero());
	total+=atof(m_EIVA.GetCleanNumero());
	m_ETotal.SetNumero(total);
}

void COrdenDeCompraView::OnPrepareToPrint() {

	CString temp;

	m_pHtmlPrint["$numero"]=m_ENumero.Text;
	m_DTFecha.GetWindowText(temp);
	m_pHtmlPrint["$fecha"]=temp;
	m_pHtmlPrint["$proveedor"]=m_CBProveedor.Text;
	m_pHtmlPrint["$direccion"]=m_szDireccion;
	m_pHtmlPrint["$telefono"]=m_szTelefono;
	m_pHtmlPrint["$cotizacion"]=m_ENoCotizacion.Text;

	m_pHtmlPrint.AddLista("ordendecompra", &m_LCCompra);

	m_pHtmlPrint["$garantia"]=m_EGarantia.Text;
	m_DTEntrega.GetWindowText(temp);
	m_pHtmlPrint["$entrega"]=temp;
	m_CAprobado.GetWindowText(temp);
	// temp= m_CAprobado.GetCheck() ? "Si" : "No";
	m_pHtmlPrint["$aprobado"]=temp;
	m_pHtmlPrint["$observaciones"]=m_EObservaciones.Text;
	m_pHtmlPrint["$subtotal"]=m_ESubTotal.Text;
	m_pHtmlPrint["$descuento"]=m_EDescuento.Text;
	m_pHtmlPrint["$iva"]=m_EIVA.Text;
	m_pHtmlPrint["$total"]=m_ETotal.Text;
}

void COrdenDeCompraView::OnFilePrint()
{
	OnPrepareToPrint();
	m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\ordendecompra.html"), m_pUsuario3->GetNombreCompleto());
}

void COrdenDeCompraView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(!m_szCurrentID.IsEmpty());
}

void COrdenDeCompraView::OnFilePrintPreview()
{
	OnPrepareToPrint();
	m_pHtmlPrint.OnPrintPreview(this, CApplicacion::GetAppPath("impresion\\ordendecompra.html"), m_pUsuario3->GetNombreCompleto());
}

void COrdenDeCompraView::OnLvnKeydownLcompra(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void COrdenDeCompraView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void COrdenDeCompraView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void COrdenDeCompraView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}
void COrdenDeCompraView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void COrdenDeCompraView::OnFileSendMailRange(UINT id) {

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

void COrdenDeCompraView::OnBnClickedBcancelar()
{
	m_pArchivos.m_szArchivo="";
	m_pArchivos.GetArchivo()->RemoveAll();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BQuitarArchivo.EnableWindow(false);
}

void COrdenDeCompraView::OnBnClickedBexplorar()
{
	CFileDialog dlg(true);
	TCHAR nombrearchivo[MAX_PATH];
	dlg.GetOFN().lpstrFileTitle= nombrearchivo;
	dlg.GetOFN().nMaxFileTitle= MAX_PATH;

	if(dlg.DoModal()==IDOK) {
		if(!m_pArchivos.SetFile(dlg.GetPathName())) {
			AfxMessageBox("No se puede tener acceso al archivo '" + dlg.GetPathName() + "'.\nCompruebe que el archivo no este siendo usado por otra aplicación.", MB_ICONERROR);
			return;
		}
		m_pArchivos.m_szArchivo= dlg.GetFileName();
		m_SArchivo.SetWindowText(m_pArchivos.m_szArchivo);
		m_SArchivo.SetURL("");
		m_SArchivo.SizeToContent();
		m_BQuitarArchivo.EnableWindow(!m_pArchivos.m_szArchivo.IsEmpty());
	}
}

void COrdenDeCompraView::OnStnClickedSarchivo()
{
	if(m_pArchivos.GetID() && !m_pArchivos.m_szArchivo.IsEmpty() && !m_pArchivos.HasFile() ) { // cargamos el archivo de la base de datos

		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM orden_de_compra_archivo WHERE orden_de_compra='%d'", m_pArchivos.GetID());
		m_pConector->QueryBinary(temp, query_archivo, this);
		return;
	}
	if(!m_pArchivos.HasFile())
		return;
	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(m_pArchivos.m_szArchivo);
	if(m_pArchivos.SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);	
}

void COrdenDeCompraView::OnBnClickedCaprobado()
{
	m_CAprobado.SetWindowText(m_CAprobado.GetCheck() ? ("Por " + m_pUsuario3->GetNombreCompleto()) : "No");
}
