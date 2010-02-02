// MovimientoBancos.cpp : implementation file
//

#include "stdafx.h"
#include "financiero.h"
#include "MovimientoBancos.h"
# include "../comun/comun.h"

// CMovimientoBancos

IMPLEMENT_DYNCREATE(CMovimientoBancos, CConectorFormView)

CMovimientoBancos::CMovimientoBancos()
	: CConectorFormView(CMovimientoBancos::IDD)
{
	m_dwCurrentID=0;
	m_bChange=true;
	m_pListViewPrint=NULL;
	m_pFormViewPrint= NULL;
	m_nOldSeleccion=-1;
	m_bPrintFormView=false;
}

CMovimientoBancos::~CMovimientoBancos()
{
	if( m_pListViewPrint) 
		delete m_pListViewPrint;
	if(m_pFormViewPrint)
		delete m_pFormViewPrint;
}

void CMovimientoBancos::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CCUENTAS, m_CBCuenta);
	DDX_Control(pDX, IDC_ECHEQUE, m_ECheque);
	DDX_Control(pDX, IDC_ECONCEPTO, m_EConcepto);
	DDX_Control(pDX, IDC_EBENEFICIARIO, m_EBeneficiario);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_LCHEQUES, m_LCCheques);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_BIMPRESION, m_BImprimir);
}

BEGIN_MESSAGE_MAP(CMovimientoBancos, CConectorFormView)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDOK, &CMovimientoBancos::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CMovimientoBancos::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LCHEQUES, &CMovimientoBancos::OnNMDblclkLcheques)
	ON_NOTIFY(NM_RCLICK, IDC_LCHEQUES, &CMovimientoBancos::OnNMRClickLcheques)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000,OnEditar)
	ON_COMMAND(2001,OnEliminar)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LCHEQUES, &CMovimientoBancos::OnLvnKeydownLcheques)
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
	ON_MESSAGE(WM_CHANGEFACTURAS, OnChangeFacturas)
	ON_CBN_SELCHANGE(IDC_CCUENTAS, OnCbnSelChangeCuentas)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	ON_BN_CLICKED(IDC_BIMPRESION, &CMovimientoBancos::OnBnClickedBimpresion)
END_MESSAGE_MAP()


// CMovimientoBancos diagnostics

#ifdef _DEBUG
void CMovimientoBancos::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CMovimientoBancos::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CMovimientoBancos message handlers

void CMovimientoBancos::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Movimiento de bancos");

	m_LCCheques.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	m_LCCheques.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
	m_LCCheques.AddColumn("Cuenta");
	m_LCCheques.AddColumn("Contrato");
	m_LCCheques.AddColumn("Cheque");
	m_LCCheques.AddColumn("Concepto");
	m_LCCheques.AddColumn("Beneficiario");
	m_LCCheques.AddColumn("Tipo");
	m_LCCheques.AddColumn("Debito", CListCtrlXP::tipocol_double);
	m_LCCheques.AddColumn("Credito", CListCtrlXP::tipocol_double);
	m_LCCheques.AddColumn("Saldo", CListCtrlXP::tipocol_double);

	m_LCCheques.AutoSizeColumns();
	m_LCCheques.Mensaje="Cargando movimiento";
	m_LCCheques.SetOrdenable();

	m_CBTipo.SetItemData(m_CBTipo.AddString("Nota débito"), 1);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Nota crédito"), 2);

	CQuery query("shared");
	query+="id";
	query+="nombre";
	query+="descripcion";
	m_pConector->Query(query.GetSelect("nReservado=7 AND (szReservado IS NULL OR szReservado!=-1)"), query_cuentas, this);

	OnUpdateContratos(0,0);
	OnChangeFacturas(0, 0);

	m_BImprimir.EnableWindow(false);
	m_BImprimir.ShowWindow(m_pUsuario3->CanPrint(this) ? SW_SHOW : SW_HIDE);
	m_BAceptar.SetWindowText("&Agregar");
}

LRESULT CMovimientoBancos::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}


void CMovimientoBancos::OnDestroy()
{
	CConectorFormView::OnDestroy();
}

void CMovimientoBancos::OnSize(UINT nType, int cx, int cy)
{
	CConectorFormView::OnSize(nType, cx, cy);
	if( ::IsWindow(m_LCCheques)) {
		CRect rect;
		m_LCCheques.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.bottom= cy-5;
		rect.right= cx-5;
		m_LCCheques.MoveWindow(rect);
	}
}

void CMovimientoBancos::OnBnClickedOk()
{
	CMyTime tiempo;
	CString temp;

	if(m_CBCuenta.SelectedIndex==-1) {
		SetErrorEx(&m_CBCuenta, "Por favor seleccione una cuenta", 2, "movimientobancos");
		return;
	}
	if(m_CBContrato.SelectedIndex==-1) {
	
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "movimientobancos");
		return;
	}
	if(m_EConcepto.Text.IsEmpty()) {
		SetErrorEx(&m_EConcepto, "Por favor ingrese un concepto", 2, "movimientobancos");
		return;
	}
	if(atof(m_EValor.GetCleanNumero())==0) {
		SetErrorEx(&m_EValor, "Por favor ingrese un valor", 2, "movimientobancos");
		return;
	}
	if(m_EBeneficiario.Text.IsEmpty()) {
		SetErrorEx(&m_EBeneficiario, "Por favor ingrese un beneficiario", 2, "movimientobancos");
		return;
	}
	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo de movimiento", 2, "movimientobancos");
		return;
	}

	CQuery cheques("cheque");

	m_DTFecha.GetTime(tiempo);
	cheques["fecha"]=tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	cheques["contrato"]= temp;
	temp.Format("%d", m_CBCuenta.SelectedData);
	cheques["cuenta"]=temp;
	cheques["concepto"]=m_EConcepto.Text;
	cheques["cheque"]=m_ECheque.Text;
	cheques["beneficiario"]=m_EBeneficiario.Text;
	if(m_CBTipo.SelectedData==1) {
		cheques["debito"]= m_EValor.GetCleanNumero();
		cheques["credito"]="";
	} else {
		cheques["debito"]= "";
		cheques["credito"]=m_EValor.GetCleanNumero();
	}

	int pos=-1;

	double valor=0;

	if(m_dwCurrentID) {
		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(cheques.GetUpdate(temp));
		temp.Format("%d", m_dwCurrentID);
		m_pConector->Query(InsertModification(temp));
		for(int i=0; i<m_LCCheques.GetItemCount(); i++) {
			if(m_LCCheques.GetItemData(i)==m_dwCurrentID) {
				pos=i;
				break;
			}
		}
		valor+= atof(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos, 7)));
		valor-= atof(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos, 8)));
	} else {
		m_pConector->Query(cheques.GetInsert(), query_nuevo, this);
		pos= m_LCCheques.InsertItem(0, "");
	}

	if(m_LCCheques.GetItemCount()>pos+1)
		valor= atof(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos+1, 9)));

	m_LCCheques.Items[pos][0]=tiempo.GetFecha();
	m_LCCheques.Items[pos][1]=m_CBCuenta.Text;
	m_LCCheques.Items[pos][2]=m_CBContrato.Text;
	m_LCCheques.Items[pos][3]=m_ECheque.Text;
	m_LCCheques.Items[pos][4]=m_EConcepto.Text;
	m_LCCheques.Items[pos][5]=m_EBeneficiario.Text;
	m_LCCheques.Items[pos][6]=m_CBTipo.Text;
	
	if(m_CBTipo.SelectedData==1) {
		m_LCCheques.Items[pos][7]=m_EValor.Text;
		m_LCCheques.Items[pos][8]="";
		valor+= atof(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos, 9)));
	} else {
		m_LCCheques.Items[pos][7]="";
		m_LCCheques.Items[pos][8]=m_EValor.Text;
		valor-= atof(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos, 9)));
	}
	m_LCCheques.Items[pos][9]=CEditFloat::GetFormatNumber(valor);

	OnBnClickedCancel();
	((CMDIFrameWndXP *)AfxGetMainWnd())->SendMessageBroadCast(WM_CHANGEFACTURAS, NULL, (LPARAM)this);
}

void CMovimientoBancos::OnBnClickedCancel()
{
	m_EBeneficiario.Text="";
	m_ECheque.Text="";
	m_CBCuenta.Text="";
	m_CBTipo.Text="";
	m_EConcepto.Text="";
	m_EValor.Text="";
	m_CBContrato.Text="";

	m_BImprimir.EnableWindow(false);
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_dwCurrentID=0;
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_DTFecha.SetFocus();
}

void CMovimientoBancos::OnEditar() {

	if(m_LCCheques.SelectedIndex==-1)
		return;

	int pos= m_LCCheques.SelectedIndex;
	m_dwCurrentID= m_LCCheques.GetItemData(pos);
	CMyTime tiempo;
	tiempo.ParseDateTime(m_LCCheques.GetItemText(pos, 0));
	m_DTFecha.SetTime(tiempo);
	m_CBCuenta.Text= m_LCCheques.GetItemText(pos, 1);
	m_CBContrato.Text=m_LCCheques.GetItemText(pos, 2);
	m_ECheque.Text=m_LCCheques.GetItemText(pos, 3);
	m_EConcepto.Text=m_LCCheques.GetItemText(pos, 4);
	m_EBeneficiario.Text=m_LCCheques.GetItemText(pos, 5);
	m_CBTipo.Text= m_LCCheques.GetItemText(pos, 6);

	if(m_CBTipo.SelectedData==1)
		m_EValor.SetNumero(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos, 7)));
	else m_EValor.SetNumero(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos, 8)));

	m_BImprimir.EnableWindow(true);
	m_BAceptar.SetWindowText("&Editar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
	CString temp;
	temp.Format("%d", m_dwCurrentID);
	SetModificacion(temp);
}

void CMovimientoBancos::OnEliminar() {

	if(m_LCCheques.SelectedIndex==-1)
		return;

	if(m_LCCheques.GetItemData(m_LCCheques.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM cheque WHERE id='%d'", m_LCCheques.GetItemData(m_LCCheques.SelectedIndex));
		m_pConector->Query(temp);
		temp.Format("%d", m_LCCheques.GetItemData(m_LCCheques.SelectedIndex));
		m_pConector->Query(InsertModification(temp));
	}
	m_LCCheques.DeleteItem(m_LCCheques.SelectedIndex);
}

void CMovimientoBancos::OnNMDblclkLcheques(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CMovimientoBancos::OnNMRClickLcheques(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 2000, "&Editar");
	menu.AppendMenu(MF_STRING, 2001, "&Eliminar");

	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	*pResult = 0;
}

LRESULT CMovimientoBancos::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_cheques) {

				CWaitCursor wait;

				CMyTime tiempo(query["fecha"]);
				int pos= m_LCCheques.InsertItem(0, tiempo.GetFecha());
				m_LCCheques.SetItemData(pos, atoi(query["id"]));

				m_bChange=false;

				int sel= m_CBCuenta.SelectedIndex;
				m_CBCuenta.SelectedData= atoi(query["cuenta"]);
				if(m_CBCuenta.SelectedIndex!=-1)
					m_LCCheques.SetItemText(pos, 1, m_CBCuenta.Text);
				m_CBCuenta.SelectedIndex=sel;
				
				m_bChange=true;

				sel= m_CBContrato.SelectedIndex;
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				if(m_CBContrato.SelectedIndex!=-1)
					m_LCCheques.SetItemText(pos, 2, m_CBContrato.Text);
				m_CBContrato.SelectedIndex=sel;

				m_LCCheques.SetItemText(pos, 3, query["cheque"]);
				m_LCCheques.SetItemText(pos, 4, query["concepto"]);
				m_LCCheques.SetItemText(pos, 5, query["beneficiario"]);
				m_LCCheques.SetItemText(pos, 6, query["credito"].IsEmpty() ? "Nota débito" : "Nota crédito");
				
				double valor=0;
				if(m_LCCheques.GetItemCount()>1)
					valor= atof(CEditFloat::GetNormal(m_LCCheques.GetItemText(pos+1, 9)));

				if(query["credito"].IsEmpty()) {
					m_LCCheques.SetItemText(pos, 7, CEditFloat::GetFormatNumber(query["debito"]));
					valor+= atof(query["debito"]);
					m_LCCheques.SetItemText(pos, 9, CEditFloat::GetFormatNumber(valor));
				} else {
					m_LCCheques.SetItemText(pos, 8, CEditFloat::GetFormatNumber(query["credito"]));
					valor-= atof(query["credito"]);
					m_LCCheques.SetItemText(pos, 9, CEditFloat::GetFormatNumber(valor));
				}
				
			} else if(query.GetID()==query_nuevo) {
				m_pConector->Query(InsertModification(query[0]));
				for(int i=0; i<m_LCCheques.GetItemCount(); i++) {
					if(!m_LCCheques.GetItemData(i)) {
						m_LCCheques.SetItemData(i, atoi(query[0]));
						break;
					}
				}
			} else if(query.GetID()==query_cuentas) {
				m_CBCuenta.SetItemData(m_CBCuenta.AddString(query["nombre"] + " - " + query["descripcion"]),atoi(query["id"]));
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]),atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_cheques) {

				m_LCCheques.AutoSizeColumns();
				m_LCCheques.Mensaje="No se encontraron movimientos";
			}
			break;
	}
	return 0;
}

void CMovimientoBancos::OnLvnKeydownLcheques(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnEliminar();
	*pResult = 0;
}

void CMovimientoBancos::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName(), true, true);
}

void CMovimientoBancos::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CMovimientoBancos::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this));
}
void CMovimientoBancos::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CMovimientoBancos::OnFileSendMailRange(UINT id) {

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

LRESULT CMovimientoBancos::OnChangeFacturas(WPARAM wParam, LPARAM lParam) {

	if(lParam!=(LPARAM)this) {

		m_LCCheques.DeleteAllItems();

		CQuery cheques("cheque");

		cheques+="id";
		cheques+="contrato";
		cheques+="fecha";
		cheques+="cuenta";
		cheques+="concepto";
		cheques+="cheque";
		cheques+="beneficiario";
		cheques+="credito";
		cheques+="debito";

		CString condicion;
		CString order;
		if(m_CBCuenta.SelectedIndex!=-1) {
			condicion.Format("cuenta='%d' ORDER BY fecha ASC", m_CBCuenta.SelectedData);
		} else {
			order="ORDER BY fecha ASC";
		}

		m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
		m_pConector->Query(cheques.GetSelect(condicion, order), query_cheques, this);
	}
	return 0;
}

void CMovimientoBancos::OnCbnSelChangeCuentas() {

	if(m_nOldSeleccion==m_CBCuenta.SelectedIndex)
		return;
	m_nOldSeleccion= m_CBCuenta.SelectedIndex;
	if(m_bChange)
		OnChangeFacturas(0,0);
}


BOOL CMovimientoBancos::OnPreparePrinting(CPrintInfo* pInfo)
{
	if(m_bPrintFormView) {
		
		if( m_pFormViewPrint)
				delete m_pFormViewPrint;
		m_pFormViewPrint= new CPrintFormView();

		m_pFormViewPrint->SetFormView(this);
		m_pFormViewPrint->OmitirCWnd(&m_LCCheques);
		m_pFormViewPrint->SetAppName(CApplicacion::GetAppName());
		m_pFormViewPrint->SetDocTitle(m_CBTipo.Text);
		m_pFormViewPrint->SetFooterIzq(m_pUsuario3->GetNombreCompleto());

		m_pFormViewPrint->OnPreparePrinting(pInfo);

		m_pFormViewPrint->SetMarginBottomPix(AfxGetApp()->GetProfileInt("printer", "cy", 10));
		m_pFormViewPrint->SetMarginLeftPix(AfxGetApp()->GetProfileInt("printer", "x", 10));
		m_pFormViewPrint->SetMarginRightPix(AfxGetApp()->GetProfileInt("printer", "cx", 10));
		m_pFormViewPrint->SetMarginTopPix(AfxGetApp()->GetProfileInt("printer", "y", 10));
	} else {
		if( m_pListViewPrint)
			delete m_pListViewPrint;
		m_pListViewPrint= new CListDemoViewPrint();

		m_pListViewPrint->SetListCtrl(&m_LCCheques);
		m_pListViewPrint->SetAppName(CApplicacion::GetAppName());
		m_pListViewPrint->SetDocTitle(GetDocument()->GetTitle());
		m_pListViewPrint->SetFooterIzq(m_pUsuario3->GetNombreCompleto());

		m_pListViewPrint->OnPreparePrinting(pInfo);

		m_pListViewPrint->SetMarginBottomPix(AfxGetApp()->GetProfileInt("printer", "cy", 10));
		m_pListViewPrint->SetMarginLeftPix(AfxGetApp()->GetProfileInt("printer", "x", 10));
		m_pListViewPrint->SetMarginRightPix(AfxGetApp()->GetProfileInt("printer", "cx", 10));
		m_pListViewPrint->SetMarginTopPix(AfxGetApp()->GetProfileInt("printer", "y", 10));
	}
	return DoPreparePrinting(pInfo);
}

void CMovimientoBancos::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	if(m_pFormViewPrint)
		m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
	else m_pListViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CMovimientoBancos::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	if(m_pFormViewPrint)
		m_pFormViewPrint->OnPrint(pDC, pInfo);
	else m_pListViewPrint->OnPrint(pDC, pInfo);
}

void CMovimientoBancos::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	if(m_pFormViewPrint) {

		m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
		delete m_pFormViewPrint;
		m_pFormViewPrint=NULL;
		m_bPrintFormView=false;
	} else {
		m_pListViewPrint->OnEndPrinting(pDC, pInfo);
		delete m_pListViewPrint;
		m_pListViewPrint= NULL;
	}
}

void CMovimientoBancos::OnBnClickedBimpresion()
{
	m_bPrintFormView=true;
	OnFilePrint();
}
