// FormadePagoView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Financiero.h"
#include "FormadePagoView.h"
# include "../comun/comun.h"

// CFormadePagoView

IMPLEMENT_DYNCREATE(CFormadePagoView, CFormViewOrganizationExample17)

CFormadePagoView::CFormadePagoView()
	: CFormViewOrganizationExample17(CFormadePagoView::IDD)
{
	m_dwCurrentID=0;
	m_dwOldID=0;
	m_pFormViewPrint=NULL;
	m_pCurrentContrato=NULL;
}

CFormadePagoView::~CFormadePagoView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CFormadePagoView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_LPAGOS, m_LCPagos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ETOTALCONTRATO, m_ETotalContrato);
	DDX_Control(pDX, IDC_ETOTALPAGADO, m_ETotalPagado);
	DDX_Control(pDX, IDC_ETOTALSINIVA, m_ETotalSinIVA);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BMAS, m_BAgregar);
	DDX_Control(pDX, IDC_BMENOS, m_BEliminar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CFormadePagoView, CFormViewOrganizationExample17)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
	ON_CBN_KILLFOCUS(IDC_CCONTRATO, &CFormadePagoView::OnCbnKillfocusCcontrato)
	ON_BN_CLICKED(IDOK, &CFormadePagoView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFormadePagoView::OnBnClickedCancel)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LPAGOS, &CFormadePagoView::OnLvnEndlabeleditLpagos)
	ON_NOTIFY(NM_RCLICK, IDC_LPAGOS, &CFormadePagoView::OnNMRClickLpagos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPAGOS, &CFormadePagoView::OnLvnKeydownLpagos)
	ON_BN_CLICKED(IDC_BMAS, &CFormadePagoView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CFormadePagoView::OnBnClickedBmenos)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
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


// Diagnósticos de CFormadePagoView

#ifdef _DEBUG
void CFormadePagoView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CFormadePagoView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CFormadePagoView

void CFormadePagoView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Forma de pago contratos");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	m_LCPagos.Init();
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCPagos.SetEdit(m_LCPagos.AddColumn("Documento"));
	m_LCPagos.SetDateTimePicker(m_LCPagos.AddColumn("Fecha facturación", CListCtrlXP::tipocol_fechahora), true);
	m_LCPagos.SetEdit(m_LCPagos.AddColumn("Desviación radiciación"));
	m_LCPagos.SetEdit(m_LCPagos.AddColumn("Valor bruto", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCPagos.SetEdit(m_LCPagos.AddColumn("Valor neto", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCPagos.AddColumn("Valor bruto - Facturado", CListCtrlXP::tipocol_double);
	m_LCPagos.AddColumn("Valor neto - Facturado", CListCtrlXP::tipocol_double);
	m_LCPagos.AddColumn("Fecha radicación", CListCtrlXP::tipocol_fechahora);
	m_LCPagos.AddColumn("Fecha de pago", CListCtrlXP::tipocol_fechahora);
	m_LCPagos.AddColumn("Desviación", CListCtrlXP::tipocol_numero);
	m_LCPagos.AddColumn("Factura", CListCtrlXP::tipocol_numero);

	m_LCPagos.AutoSizeColumns();
	m_LCPagos.SetImageList(&m_imageList2, LVSIL_SMALL);
	m_LCPagos.Mensaje="No hay pagos";

	OnUpdateContratos(0,0);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CFormadePagoView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_pContratos.DeleteAll();
	m_CBContrato.ResetContent(false);

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	contratos["consorcio"]="contratos.consorcio";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

LRESULT CFormadePagoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), 
					(DWORD_PTR) m_pContratos.Add(query["codigo"],atoi(query["id"]),query["consorcio"]));
				
			} else if(query.GetID()==query_forma_de_pago) {
				
				m_dwCurrentID= atoi(query["id"]);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
				m_EObservaciones.Text=query["observaciones"];
				m_ETotalContrato.Number= query["total"];
				m_ETotalSinIVA.SetNumero(atof(query["total"])*100/116);

				m_LCPagos.Mensaje="Cargando pagos";

				CQuery pagos("forma_de_pago_pagos");
				CString temp;

				if(m_pCurrentContrato->GetExtra().IsEmpty()) {

					pagos["id"]="forma_de_pago_pagos.id";
					pagos["documento"]="forma_de_pago_pagos.documento";
					pagos["desviacion_radicacion"]="forma_de_pago_pagos.desviacion_radicacion";
					pagos["valor_bruto"]="forma_de_pago_pagos.valor_bruto";
					pagos["valor_neto"]="forma_de_pago_pagos.valor_neto";
					pagos["fecha_radicacion"]="forma_de_pago_pagos.fecha_radicacion";
					pagos["totalneto"]="factura.subtotal-IFNULL(factura.retencion,0)";
					pagos["fecha"]="factura.fecha";
					pagos["totalbruto"]="factura.subtotal+factura.iva";
					pagos["factura"]="factura.id";
					pagos["numero"]="factura.id";
					pagos["fechapago"]="(SELECT cheque.fecha FROM cuenta LEFT JOIN cheque ON (cheque.cuentaporpagar=cuenta.id) WHERE cuenta.factura=factura.id ORDER BY cheque.fecha DESC LIMIT 1) ";
				} else {

					pagos["id"]="forma_de_pago_pagos.id";
					pagos["documento"]="forma_de_pago_pagos.documento";
					pagos["desviacion_radicacion"]="forma_de_pago_pagos.desviacion_radicacion";
					pagos["valor_bruto"]="forma_de_pago_pagos.valor_bruto";
					pagos["valor_neto"]="forma_de_pago_pagos.valor_neto";
					pagos["fecha_radicacion"]="forma_de_pago_pagos.fecha_radicacion";
					pagos["totalneto"]="factura_consorcio.subtotal-IFNULL(factura_consorcio.retencion,0)";
					pagos["fecha"]="factura_consorcio.fecha";
					pagos["totalbruto"]="factura_consorcio.subtotal+factura_consorcio.iva";
					pagos["factura"]="factura_consorcio.id";
					pagos["numero"]="factura_consorcio.numero";
					pagos["fechapago"]="(SELECT cheque.fecha FROM cuenta LEFT JOIN cheque ON (cheque.cuentaporpagar=cuenta.id) WHERE cuenta.idfacturaconsorcio=factura_consorcio.id ORDER BY cheque.fecha DESC LIMIT 1) ";
				}

				temp.Format("forma_de_pago_pagos.contrato='%d' ORDER BY fecha_radicacion", m_dwCurrentID);
				if(m_pCurrentContrato->GetExtra().IsEmpty()) {
					m_pConector->Query(pagos.GetSelect(temp, "LEFT JOIN factura ON (factura.id=forma_de_pago_pagos.factura)"), query_pagos, this);
				} else {
					m_pConector->Query(pagos.GetSelect(temp, "LEFT JOIN factura_consorcio ON (factura_consorcio.id=forma_de_pago_pagos.factura)"), query_pagos, this);
				}

				CQuery facturas("factura");

				if(m_pCurrentContrato->GetExtra().IsEmpty()) {

					facturas["totalneto"]="factura.subtotal-IFNULL(factura.retencion,0)";
					facturas["fecha"]="factura.fecha";
					facturas["totalbruto"]="factura.subtotal+factura.iva";
					facturas["factura"]="factura.id";
					facturas["numero"]="factura.id";
					facturas["fechapago"]="(SELECT cheque.fecha FROM cuenta LEFT JOIN cheque ON (cheque.cuentaporpagar=cuenta.id) WHERE cuenta.factura=factura.id ORDER BY cheque.fecha DESC LIMIT 1) ";

					temp.Format("factura.contrato='%d'", m_dwCurrentID);
				} else {

					facturas.SetTabla("factura_consorcio");

					facturas["totalneto"]="factura_consorcio.subtotal-IFNULL(factura_consorcio.retencion,0)";
					facturas["fecha"]="factura_consorcio.fecha";
					facturas["totalbruto"]="factura_consorcio.subtotal+factura_consorcio.iva";
					facturas["factura"]="factura_consorcio.id";
					facturas["numero"]="factura_consorcio.numero";
					facturas["fechapago"]="(SELECT cheque.fecha FROM cuenta LEFT JOIN cheque ON (cheque.cuentaporpagar=cuenta.id) WHERE cuenta.idfacturaconsorcio=factura_consorcio.id ORDER BY cheque.fecha DESC LIMIT 1) ";

					temp.Format("factura_consorcio.contrato='%d'", m_dwCurrentID);
				}
				m_pConector->Query(facturas.GetSelect(temp), query_facturas, this);

				SetModificacion(query["id"]);
			} else if(query.GetID()==query_facturas) {

				int pos=-1;
				CString factura= query["numero"];
				for(int i=0; i<m_LCPagos.GetItemCount(); i++) {
					if(m_LCPagos.GetItemText(i, 10).IsEmpty() || m_LCPagos.GetItemText(i, 10)==factura) {
						pos=i;
						break;
					}
				}
				if(pos==-1) { // no se encontro nada
					pos= m_LCPagos.AddItem("");
					m_LCPagos.SetItemData(pos, (DWORD_PTR) m_pFacturas.Add(" ", 0));
				}
				CMyTime radicacion(query["fecha"]);

				m_LCPagos.SetItemText(pos, 5, CEditFloat::GetFormatNumber(query["totalbruto"]));
				m_LCPagos.SetItemText(pos, 6, CEditFloat::GetFormatNumber(query["totalneto"]));
				m_LCPagos.SetItemText(pos, 7, radicacion.GetFecha());
				m_LCPagos.SetItemText(pos, 8, CMyTime(query["fechapago"]).GetFecha()); // fecha de pago
				m_LCPagos.SetItemText(pos, 10, query["numero"]);
				CMiscelaneosEx *info= (CMiscelaneosEx *)m_LCPagos.GetItemData(pos);
				ASSERT(info);
				if(info) 
					info->SetExtra(query["factura"]);
			} else if(query.GetID()==query_pagos) {

				CMyTime facturacion(query["fecha_radicacion"]), radicacion(query["fecha"]);
				int pos= m_LCPagos.AddItem(query["documento"]);
				m_LCPagos.SetItemText(pos, 1, facturacion.GetFecha());
				m_LCPagos.SetItemText(pos, 2, query["desviacion_radicacion"]);
				m_LCPagos.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["valor_bruto"]));
				m_LCPagos.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["valor_neto"]));
				m_LCPagos.SetItemText(pos, 5, CEditFloat::GetFormatNumber(query["totalbruto"]));
				m_LCPagos.SetItemText(pos, 6, CEditFloat::GetFormatNumber(query["totalneto"]));
				m_LCPagos.SetItemText(pos, 7, radicacion.GetFecha());
				m_LCPagos.SetItemText(pos, 8, CMyTime(query["fechapago"]).GetFecha()); // fecha de pago
				
				if(facturacion.EsValido() && radicacion.EsValido()) {

					CString temp;
					COleDateTimeSpan diferencia= facturacion-radicacion;
					temp.Format("%d", (int)diferencia.GetTotalDays());
					m_LCPagos.SetItemText(pos, 9, temp); // desviacion
				}
				m_LCPagos.SetItemText(pos, 10, query["numero"]);
				m_LCPagos.SetItemData(pos, (DWORD_PTR) m_pFacturas.Add(" ",atoi(query["id"]), query["factura"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_pagos || query.GetID()==query_facturas) {
				m_LCPagos.AutoSizeColumns();
				m_LCPagos.Mensaje="No hay pagos";
				double total=0;
				for(int i=0; i<m_LCPagos.GetItemCount(); i++) {
					total+= atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(i,5)));
				}
				m_ETotalPagado.SetNumero(total);
			}
			break;
	}
	return 0;
}

void CFormadePagoView::OnDestroy()
{
	m_CBContrato.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CFormadePagoView::OnCbnKillfocusCcontrato()
{
	if(m_CBContrato.SelectedIndex==-1)
		return;
	m_pCurrentContrato= (CMiscelaneosEx *)m_CBContrato.SelectedData;
	DWORD id= m_pCurrentContrato->GetData();
	if(!id || m_dwOldID==id) 
		return;
	m_dwOldID=id;

	CString temp;
	Clean();
	CQuery query("datos_generales_contrato");

	query["id"]="forma_de_pago.id";
	query["observaciones"]="forma_de_pago.observaciones";
	query["total"]="datos_generales_contrato.total";

	temp.Format("datos_generales_contrato.contrato='%d'", m_dwOldID);

	m_pConector->Query(query.GetSelect(temp, "LEFT JOIN forma_de_pago ON (datos_generales_contrato.contrato=forma_de_pago.id)"), query_forma_de_pago, this);
}

void CFormadePagoView::OnBnClickedOk()
{
	CQuery query("forma_de_pago");
	CString temp;

	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return;
	}

	query["observaciones"]= m_EObservaciones.Text;
	
	m_pConector->Query("START TRANSACTION;");
	if(!m_dwCurrentID) {
		temp.Format("%d", m_dwOldID);
		query["id"]= temp;
		m_pConector->QueryModal(query.GetInsert());
		m_dwCurrentID=m_dwOldID;
	} else {
		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	temp.Format("%d",m_dwCurrentID);
	m_pConector->Query(InsertModification(temp));

	for(int i=0; i<m_LCPagos.GetItemCount(); i++) {

		CQuery pagos("forma_de_pago_pagos");
		CMyTime tiempo;

		pagos["documento"]= m_LCPagos.GetItemText(i, 0);
		tiempo.ParseDateTime(m_LCPagos.GetItemText(i, 1));
		pagos["fecha_radicacion"]= tiempo.GetFormatoMysql();
		pagos["desviacion_radicacion"]= m_LCPagos.GetItemText(i, 2);
		pagos["valor_bruto"]= CEditFloat::GetNormal(m_LCPagos.GetItemText(i, 3));
		pagos["valor_neto"]= CEditFloat::GetNormal(m_LCPagos.GetItemText(i, 4));
		CMiscelaneosEx *info=(CMiscelaneosEx *) m_LCPagos.GetItemData(i);

		if(info && info->GetData()) {

			temp.Format("id='%d'", info->GetData());
			m_pConector->Query(pagos.GetUpdate(temp));
		} else {
			temp.Format("%d", m_dwCurrentID);
			pagos["contrato"]= temp;
			pagos["factura"]= info ? info->GetExtra() : m_LCPagos.GetItemText(i, 10);
			m_pConector->Query(pagos.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");

	OnBnClickedCancel();
}

void CFormadePagoView::Clean() {

	m_pConector->KillQuery(query_forma_de_pago, this);
	m_pConector->KillQuery(query_pagos, this);
	m_dwCurrentID=0;
	m_EObservaciones.Text="";
	m_ETotalContrato.Text="";
	m_ETotalPagado.Text="";
	m_ETotalSinIVA.Text="";
	m_pFacturas.DeleteAll();
	m_LCPagos.DeleteAllItems();
}

void CFormadePagoView::OnBnClickedCancel()
{
	Clean();
	m_dwOldID=0;
	m_CBContrato.Text="";
	SetError("Listo", &m_CBContrato);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

void CFormadePagoView::OnLvnEndlabeleditLpagos(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMITEMACTIVATE *pDispInfo = reinterpret_cast<NMITEMACTIVATE*>(pNMHDR);
	if(pDispInfo->iSubItem==1) {

		CMyTime facturacion, radicacion;
		if(facturacion.ParseDateTime(m_LCPagos.GetItemText(pDispInfo->iItem, 1)) && radicacion.ParseDateTime(m_LCPagos.GetItemText(pDispInfo->iItem, 7))) {
			
			CString temp;
			COleDateTimeSpan diferencia= facturacion-radicacion;
			temp.Format("%d", (int)diferencia.GetTotalDays());
			m_LCPagos.SetItemText(pDispInfo->iItem, 9, temp); // desviacion
		} else {
			m_LCPagos.SetItemText(pDispInfo->iItem, 9, "");
		}
	}
	*pResult = 0;
}

void CFormadePagoView::OnNMRClickLpagos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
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

void CFormadePagoView::OnLvnKeydownLpagos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CFormadePagoView::OnBnClickedBmas()
{
	m_LCPagos.EditCampo(0,m_LCPagos.AddItem("Nuevo"));
}

void CFormadePagoView::OnBnClickedBmenos()
{
	if(m_LCPagos.SelectedIndex==-1)
		return;
	CMiscelaneosEx *info=(CMiscelaneosEx *)m_LCPagos.GetItemData(m_LCPagos.SelectedIndex);
	if(info && info->GetData()) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}

		CString temp;
		temp.Format("DELETE FROM forma_de_pago_pagos WHERE id='%d'", info->GetData());
		m_pConector->Query(temp);
		temp.Format("%d", m_dwCurrentID);
		m_pConector->Query(InsertModification(temp));
	}
	m_LCPagos.DeleteItem(m_LCPagos.SelectedIndex);
}

void CFormadePagoView::OnEditar() {

	if(m_LCPagos.SelectedIndex==-1)
		return;
	m_LCPagos.EditCampo(0, m_LCPagos.SelectedIndex);
}

BOOL CFormadePagoView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CFormadePagoView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CFormadePagoView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CFormadePagoView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}


void CFormadePagoView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName(), true, true);
}

void CFormadePagoView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CFormadePagoView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && m_dwCurrentID);
}

void CFormadePagoView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CFormadePagoView::OnFileSendMailRange(UINT id) {

	if(id==ID_FILE_SEND_MAIL_EXCEL) {
		if(SaveToExcel(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
		}
	} else {
		if(SaveToPDF(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"), false, true)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"));
		}
	}
}
