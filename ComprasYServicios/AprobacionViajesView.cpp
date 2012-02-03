// AprobacionViajesView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "AprobacionViajesView.h"
# include "../comun/comun.h"

// CAprobacionViajesView

IMPLEMENT_DYNCREATE(CAprobacionViajesView, CFormViewOrganizationExample17)

CAprobacionViajesView::CAprobacionViajesView()
	: CFormViewOrganizationExample17(CAprobacionViajesView::IDD)
{
	m_pFormViewPrint=NULL;
	m_nAprobado=0;
}

CAprobacionViajesView::~CAprobacionViajesView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CAprobacionViajesView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_EDESTINO, m_EDestino);
	DDX_Control(pDX, IDC_EVIAJERO, m_EViajero);
	DDX_Control(pDX, IDC_ECEDULA, m_ECedula);
	DDX_Control(pDX, IDC_EDURACION, m_EDuracion);
	DDX_Control(pDX, IDC_LTRANSPORTE, m_LCTransporte);
	DDX_Control(pDX, IDC_BADD, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EDIARIO, m_EViaticoDiario);
	DDX_Control(pDX, IDC_ETOTALVIATICOS, m_ETotalViaticos);
	DDX_Control(pDX, IDC_ETOTALVIAJE, m_ETotalViaje);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_CAPROBADO, m_BAprobado);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CAprobacionViajesView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CAprobacionViajesView::OnEnKillfocusEnumero)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LTRANSPORTE, &CAprobacionViajesView::OnLvnKeydownLtransporte)
	ON_NOTIFY(NM_RCLICK, IDC_LTRANSPORTE, &CAprobacionViajesView::OnNMRClickLtransporte)
	ON_BN_CLICKED(IDC_BADD, &CAprobacionViajesView::OnBnClickedBadd)
	ON_BN_CLICKED(IDC_BMENOS, &CAprobacionViajesView::OnBnClickedBmenos)
	ON_EN_CHANGE(IDC_EDIARIO, &CAprobacionViajesView::OnEnChangeEdiario)
	ON_BN_CLICKED(IDOK, &CAprobacionViajesView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAprobacionViajesView::OnBnClickedCancel)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_COMMAND(4001, OnEditar)
	ON_COMMAND(4002, &CAprobacionViajesView::OnBnClickedBmenos)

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
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LTRANSPORTE, &CAprobacionViajesView::OnLvnEndlabeleditLtransporte)
	ON_EN_CHANGE(IDC_EDURACION, &CAprobacionViajesView::OnEnChangeEduracion)
	ON_BN_CLICKED(IDC_BFILTRAR, &CAprobacionViajesView::OnBnClickedBfiltrar)
	ON_BN_CLICKED(IDC_CAPROBADO, &CAprobacionViajesView::OnBnClickedCaprobado)
END_MESSAGE_MAP()


// Diagnósticos de CAprobacionViajesView

#ifdef _DEBUG
void CAprobacionViajesView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CAprobacionViajesView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CAprobacionViajesView

void CAprobacionViajesView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());

	GetDocument()->SetTitle("Aprobación de viajes");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";
	m_EObjeto.InitMultiline();
	
	m_LCTransporte.Init();
	m_LCTransporte.Mensaje="No hay transporte";
	CComboBoxXP *combo= m_LCTransporte.SetCombo(m_LCTransporte.AddColumn("Tipo         "));
	combo->AddString("Aéreo");
	combo->AddString("Terrestre");
	m_LCTransporte.SetEdit(m_LCTransporte.AddColumn("Trayecto"));
	m_LCTransporte.SetEdit(m_LCTransporte.AddColumn("Fecha salida"));
	m_LCTransporte.SetEdit(m_LCTransporte.AddColumn("valor", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCTransporte.AutoSizeColumns();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCTransporte.SetImageList(&m_imageList2,LVSIL_SMALL);

	OnUpdateContratos(0,0);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_BAprobado.EnableWindow(m_pUsuario3->IsAdmin(this));
	OnBnClickedCancel();
}

void CAprobacionViajesView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("aprobacion_viaje");

	query+="fecha";
	query+="contrato";
	query+="objeto";
	query+="destino";
	query+="viajero";
	query+="cedula";
	query+="duracion";
	query+="viatico_diario";
	query+="observaciones";
	query+="aprobado";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_viajes, this);
}

void CAprobacionViajesView::OnLvnKeydownLtransporte(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CAprobacionViajesView::OnEditar() {

	if(m_LCTransporte.SelectedIndex==-1)
		return;
	m_LCTransporte.EditCampo(0, m_LCTransporte.SelectedIndex);
}

void CAprobacionViajesView::OnNMRClickLtransporte(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;

		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 4001, "&Editar");
		menu.AppendMenu(MF_STRING, 4002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CAprobacionViajesView::OnBnClickedBadd()
{
	int pos= m_LCTransporte.AddItem("Aéreo");
	m_LCTransporte.EditCampo(0, pos);
}

void CAprobacionViajesView::OnBnClickedBmenos()
{
	if(m_LCTransporte.SelectedIndex==-1)
		return;
	if(m_LCTransporte.GetItemData(m_LCTransporte.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM aprobacion_viaje_transporte WHERE id='%d'", m_LCTransporte.GetItemData(m_LCTransporte.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCTransporte.DeleteItem(m_LCTransporte.SelectedIndex);
}

void CAprobacionViajesView::OnEnChangeEdiario()
{
	double total=0, viaticos=0;
	for(int i=0; i<m_LCTransporte.GetItemCount(); i++) {

		total+= atof(CEditFloat::GetNormal(m_LCTransporte.GetItemText(i, 3)));
	}
	viaticos= atof(m_EDuracion.Number)*atof(m_EViaticoDiario.Number);
	m_ETotalViaticos.SetNumero(viaticos);
	m_ETotalViaje.SetNumero(viaticos+total);
}

void CAprobacionViajesView::OnBnClickedOk()
{
	CQuery query("aprobacion_viaje");
	CMyTime tiempo;
	CString temp;

	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Debe seleccionar un contrato.", &m_CBContrato, 2);
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]= temp;
	query["objeto"]= m_EObjeto.Text;
	query["destino"]= m_EDestino.Text;
	query["viajero"]= m_EViajero.Text;
	query["cedula"]=m_ECedula.Text;
	query["duracion"]= m_EDuracion.Number;
	query["viatico_diario"]= m_EViaticoDiario.Number;
	query["observaciones"]= m_EObservaciones.Text;
	if(m_nAprobado && m_BAprobado.GetCheck()) {
		// no se hace nada
	} else {
		temp.Format("%d", m_BAprobado.GetCheck() ? m_pUsuario3->GetID() : 0);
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

	for(int i=0; i<m_LCTransporte.GetItemCount(); i++) {

		CQuery transporte("aprobacion_viaje_transporte");

		transporte["tipo"]=m_LCTransporte.GetItemText(i, 0);
		transporte["trayecto"]=m_LCTransporte.GetItemText(i, 1);
		transporte["fecha"]=m_LCTransporte.GetItemText(i, 2);
		transporte["valor"]=CEditFloat::GetNormal(m_LCTransporte.GetItemText(i, 3));

		if(m_LCTransporte.GetItemData(i)) {
			temp.Format("id='%d'", m_LCTransporte.GetItemData(i));
			m_pConector->Query(transporte.GetUpdate(temp));
		} else {
			transporte["aprobacion_viaje"]= m_szCurrentID;
			m_pConector->Query(transporte.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CAprobacionViajesView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM aprobacion_viaje", query_numero, this);
}

void CAprobacionViajesView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CAprobacionViajesView::Clean() {

	m_szCurrentID="";
	m_CBContrato.Text="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EObjeto.Text="";
	m_EDestino.Text="";
	m_EViajero.Text="";
	m_ECedula.Text="";
	m_EDuracion.Text="";
	m_LCTransporte.DeleteAllItems();
	m_EViaticoDiario.Text="";
	m_ETotalViaticos.Text="";
	m_ETotalViaje.Text="";
	m_EObservaciones.Text="";
	m_nAprobado=0;
	m_BAprobado.SetCheck(false);
	OnBnClickedCaprobado();
}

LRESULT CAprobacionViajesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_viajes) {
				m_szCurrentID= m_szCurrentNumero;
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				m_EObjeto.Text= query["objeto"];
				m_EDestino.Text= query["destino"];
				m_EViajero.Text= query["viajero"];
				m_ECedula.Text= query["cedula"];
				m_EDuracion.Number= atof(query["duracion"]);
				m_EViaticoDiario.Number= atof(query["viatico_diario"]);
				m_EObservaciones.Text= query["observaciones"];
				m_BAprobado.SetCheck(atoi(query["aprobado"]));
				m_nAprobado= atoi(query["aprobado"]);
				if(m_BAprobado.GetCheck()) 
					m_pConector->Query("SELECT nombre FROM usuario WHERE id='" + query["aprobado"] + "'", query_aprobador, this);

				m_LCTransporte.Mensaje="Cargando transporte";
				CQuery requisicion("aprobacion_viaje_transporte");

				requisicion+="id";
				requisicion+="tipo";
				requisicion+="trayecto";
				requisicion+="fecha";
				requisicion+="valor";

				m_pConector->Query(requisicion.GetSelect("aprobacion_viaje='" + m_szCurrentNumero + "'"), query_transporte, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_transporte) {

				int pos = m_LCTransporte.AddItem(query["tipo"]);
				m_LCTransporte.SetItemText(pos, 1, query["trayecto"]);
				m_LCTransporte.SetItemText(pos, 2, query["fecha"]);
				m_LCTransporte.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCTransporte.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_aprobador) {
				m_BAprobado.SetWindowText("Aprobado por " + query[0]);
			}
		case QUERY_END:
			if(query.GetID()==query_transporte) {
				m_LCTransporte.Mensaje="No se encontraron transportes";
				m_LCTransporte.AutoSizeColumns();
				OnEnChangeEdiario();
			}
			break;
	}
	return 0;
}

LRESULT CAprobacionViajesView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);

	return 0;
}


void CAprobacionViajesView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CAprobacionViajesView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CAprobacionViajesView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}
void CAprobacionViajesView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CAprobacionViajesView::OnFileSendMailRange(UINT id) {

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


BOOL CAprobacionViajesView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CAprobacionViajesView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CAprobacionViajesView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CAprobacionViajesView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CAprobacionViajesView::OnLvnEndlabeleditLtransporte(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	if(item->iSubItem==3) 
		OnEnChangeEdiario();
	*pResult = 0;
}

void CAprobacionViajesView::OnEnChangeEduracion()
{
	OnEnChangeEdiario();
}

void CAprobacionViajesView::OnBnClickedBfiltrar()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return ;
	}

	CQuery query("aprobacion_viaje");

	query["Número"]="id";
	query["Fecha"]="DATE_FORMAT(fecha, '%d/%m/%Y')";
	query["Viajero"]="viajero";

	CString temp;
	temp.Format("%d", m_CBContrato.SelectedData);

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("contrato='" + temp + "'"), "Contrato " + m_CBContrato.Text);
	if(dlg) {
		m_szCurrentNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
	}
}

void CAprobacionViajesView::OnBnClickedCaprobado()
{
	m_BAprobado.SetWindowText(m_BAprobado.GetCheck() ? ("Aprobado por " + m_pUsuario3->GetNombreCompleto()) : "Sin aprobar");
}
