// NovedadesAsalariales.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "NovedadesAsalariales.h"
# include "../comun/comun.h"

// CNovedadesAsalariales

IMPLEMENT_DYNCREATE(CNovedadesAsalariales, CFormViewOrganizationExample17)

CNovedadesAsalariales::CNovedadesAsalariales()
	: CFormViewOrganizationExample17(CNovedadesAsalariales::IDD)
{
	m_pFormViewPrint=NULL;
}

CNovedadesAsalariales::~CNovedadesAsalariales()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CNovedadesAsalariales::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CNOMBRE, m_CBNombre);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EPROYECTO, m_EProyecto);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_CAPROBADO, m_BAprobado);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltrar);
	DDX_Control(pDX, IDC_ESALARIO, m_ESalario);
	DDX_Control(pDX, IDC_LNOVEDADES, m_LCNovedades);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CNovedadesAsalariales, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CNovedadesAsalariales::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BFILTRO, &CNovedadesAsalariales::OnBnClickedBfiltro)
	ON_BN_CLICKED(IDOK, &CNovedadesAsalariales::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNovedadesAsalariales::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LNOVEDADES, &CNovedadesAsalariales::OnNMDblclkLnovedades)
	ON_NOTIFY(NM_RCLICK, IDC_LNOVEDADES, &CNovedadesAsalariales::OnNMRClickLnovedades)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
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
	ON_BN_CLICKED(IDC_CAPROBADO, &CNovedadesAsalariales::OnBnClickedCaprobado)
	ON_COMMAND(3000, OnEditar)
	ON_CBN_SELCHANGE(IDC_CNOMBRE, &CNovedadesAsalariales::OnCbnSelchangeCnombre)
END_MESSAGE_MAP()


// Diagnósticos de CNovedadesAsalariales

#ifdef _DEBUG
void CNovedadesAsalariales::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CNovedadesAsalariales::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CNovedadesAsalariales

void CNovedadesAsalariales::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());

	GetDocument()->SetTitle("Novedades saláriales");

	m_EObservaciones.InitMultiline();
	m_BAprobado.EnableWindow(m_pUsuario3->IsAdmin(this));

	m_pConector->Query("SELECT nombre FROM novedad_asalarial WHERE tipo!=3 GROUP BY nombre ORDER BY nombre", query_nombres, this);

	m_LCNovedades.AddColumn("Nombre");
	m_LCNovedades.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
	m_LCNovedades.AddColumn("Cargo");
	m_LCNovedades.AddColumn("Proyecto");
	m_LCNovedades.AddColumn("Salario", CListCtrlXP::tipocol_fechahora);

	m_CBTipo.SetItemData(m_CBTipo.AddString("Aumento"),1);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Disminución"),2);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Retiro"),3);

	m_LCNovedades.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCNovedades.Mensaje="Cargando novedades";
	m_LCNovedades.Init();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CNovedadesAsalariales::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CNovedadesAsalariales::Clean() {

	m_szCurrentID="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_CBNombre.Text="";
	m_ECargo.Text="";
	m_EProyecto.Text="";
	m_CBTipo.Text="";
	m_szAprobado="";
	m_ESalario.Text="";
	m_DTDesde.SetTime(tiempo);
	m_EObservaciones.Text="";
	m_BAprobado.SetCheck(0);
	OnBnClickedCaprobado();
}

void CNovedadesAsalariales::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("novedad_asalarial");

	query["fecha"]="novedad_asalarial.fecha";
	query["nombre"]="novedad_asalarial.nombre";
	query["cargo"]="novedad_asalarial.cargo";
	query["proyecto"]="novedad_asalarial.proyecto";
	query["observaciones"]="novedad_asalarial.observaciones";
	query["tipo"]="novedad_asalarial.tipo";
	query["desde"]="novedad_asalarial.desde";
	query["salario"]="novedad_asalarial.salario";
	query["aprobador"]="novedad_asalarial.aprobador";

	m_pConector->Query(query.GetSelect("novedad_asalarial.id='" + temp + "'"),query_novedades, this);
}

void CNovedadesAsalariales::OnBnClickedBfiltro()
{
	if(m_CBNombre.Text.IsEmpty()) {
		SetErrorEx(&m_CBNombre, "Por favor ingrese un nombre", 2, "novedadespersonal");
		return ;
	}

	CQuery query("novedad_asalarial");

	query["Número"]="novedad_asalarial.id";
	query["Nombre"]="novedad_asalarial.nombre";
	query["Cargo"]="novedad_asalarial.cargo";
	query["Fecha"]="DATE_FORMAT(novedad_asalarial.fecha, '%Y/%m/%d')";

	CString join, condicion;

	condicion.Format("novedad_asalarial.nombre LIKE '%%%s%%'", m_CBNombre.Text);

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(condicion, join), "Nombre " + m_CBNombre.Text);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}	
}

void CNovedadesAsalariales::OnBnClickedOk()
{
	CQuery query("novedad_asalarial");
	CMyTime tiempo;
	CString temp;

	if(m_CBNombre.Text.IsEmpty()) {
		SetErrorEx(&m_CBNombre, "Por favor ingrese un nombre", 2, "novedades");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "novedades");
		return;
	}
	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo", 2, "novedades");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["nombre"]= m_CBNombre.Text;
	query["cargo"]= m_ECargo.Text;
	query["proyecto"]= m_EProyecto.Text;
	query["observaciones"]= m_EObservaciones.Text;
	query["salario"]= m_ESalario.Number;
	temp.Format("%d", m_CBTipo.SelectedData);
	query["tipo"]= temp;
	m_DTDesde.GetTime(tiempo);
	query["desde"]= tiempo.GetFormatoMysql();
	if(m_pUsuario3->IsAdmin(this)) {
		if(m_szAprobado.IsEmpty()==m_BAprobado.GetCheck()) {
			query["aprobador"]= m_BAprobado.GetCheck() ? m_pUsuario3->GetNombreCompleto() : "";
		}
	}

	temp= m_CBNombre.Text;
	int pos=-1;
	for(int i=0; i<m_LCNovedades.GetItemCount(); i++) {
		if(m_LCNovedades.GetItemText(i, 0)==temp) {
			pos=i;
			break;
		}
	}
	if(pos==-1) {
		pos= m_LCNovedades.AddItem(temp);
		
		CMiscelaneosEx *info=m_pPersonal.Add(m_ECargo.Text, 1,m_EProyecto.Text);
		int npos= m_CBNombre.AddString(m_CBNombre.Text);
		m_CBNombre.SetItemData(npos, (DWORD_PTR)info);
	} else {

		int npos= m_CBNombre.FindStringExact(-1, m_CBNombre.Text);
		if(npos!=-1) {
			CMiscelaneosEx *info= (CMiscelaneosEx *) m_CBNombre.GetItemData(npos);
			info->SetNombre(m_ECargo.Text);
			info->SetExtra(m_EProyecto.Text);
		}
	}

	m_DTFecha.GetTime(tiempo);
	m_LCNovedades.SetItemText(pos, 1, tiempo.GetFecha());
	m_LCNovedades.SetItemText(pos, 2, m_ECargo.Text);
	m_LCNovedades.SetItemText(pos, 3, m_EProyecto.Text);
	m_LCNovedades.SetItemText(pos, 4, m_ESalario.Text);

	m_LCNovedades.SetItemData(pos, atoi(m_szCurrentID));

	if(m_szCurrentID.IsEmpty()) {
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		m_pConector->Query(InsertModification(m_szCurrentID));
	}

	OnBnClickedCancel();
}

void CNovedadesAsalariales::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM novedad_asalarial", query_numero, this);
}

void CNovedadesAsalariales::OnNMDblclkLnovedades(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CNovedadesAsalariales::OnEditar() {

	if(m_LCNovedades.SelectedIndex==-1)
		return;
	CString temp;
	temp.Format("%d", m_LCNovedades.GetItemData(m_LCNovedades.SelectedIndex));
	
	m_szOldNumero="";
	m_ENumero.Text= temp;
	OnEnKillfocusEnumero();
}


void CNovedadesAsalariales::OnNMRClickLnovedades(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem==-1)
		return;
	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 3000, "Ver última novedad");
	menu.SetDefaultItem(3000, FALSE);

	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu( TPM_LEFTALIGN|TPM_RIGHTBUTTON, point.x, point.y, this);
	*pResult = 0;
}

LRESULT CNovedadesAsalariales::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szOldNumero=query[0];
			} else if(query.GetID()==query_novedades) {

				m_szCurrentID= m_szOldNumero;
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_CBNombre.Text= query["nombre"];
				m_ECargo.Text= query["cargo"];
				m_EProyecto.Text= query["proyecto"];
				m_ESalario.Number= query["salario"];
				m_EObservaciones.Text= query["observaciones"];
				m_CBTipo.SelectedData= atoi(query["tipo"]);
				tiempo.SetStringDateTime(query["desde"]);
				m_DTDesde.SetTime(tiempo);
				m_szAprobado= query["aprobador"];
				m_BAprobado.SetCheck(!query["aprobador"].IsEmpty());
				if(!query["aprobador"].IsEmpty())
					m_BAprobado.SetWindowText("Aprobado por: " + query["aprobador"]);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_nombres) {
				m_CBNombre.AddString(query[0]);

				CQuery resumen("novedad_asalarial");

				resumen+="id";
				resumen+="nombre";
				resumen+="fecha";
				resumen+="cargo";
				resumen+="proyecto";
				resumen+="salario";

				m_pConector->Query(resumen.GetSelect("nombre='" + query[0] + "' ORDER BY fecha DESC LIMIT 1"), query_resumen, this);
			} else if(query.GetID()==query_insertar) {

				m_pConector->Query(InsertModification(query[0]));
				for(int i=0; i<m_LCNovedades.GetItemCount(); i++) {
					if(m_LCNovedades.GetItemData(i)==0) {
						m_LCNovedades.SetItemData(i, atoi(query[0]));
						break;
					}
				}
			} else if(query.GetID()==query_resumen) {
				
				CMiscelaneosEx *info=m_pPersonal.Add(query["cargo"], atoi(query["id"]),query["proyecto"]);
				int pos= m_CBNombre.FindStringExact(-1, query["nombre"]);
				if(pos!=-1) {
					m_CBNombre.SetItemData(pos, (DWORD_PTR)info);
				}

				pos= m_LCNovedades.AddItem(query["nombre"]);
				m_LCNovedades.SetItemText(pos, 1, CMyTime(query["fecha"]).GetFecha());
				m_LCNovedades.SetItemText(pos, 2, query["cargo"]);
				m_LCNovedades.SetItemText(pos, 3, query["proyecto"]);
				m_LCNovedades.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["salario"]));
				m_LCNovedades.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

void CNovedadesAsalariales::OnBnClickedCaprobado()
{
	m_BAprobado.SetWindowText(m_BAprobado.GetCheck() ? ("Aprobado por: " + m_pUsuario3->GetNombreCompleto()) : "Sin aprobar");
}

void CNovedadesAsalariales::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	CPtrArray omitir;
	omitir.Add(&m_LCNovedades);
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName(), true, &omitir);
	else 
		SaveToPDF(this, dlg.GetPathName(), true, &omitir);
}

void CNovedadesAsalariales::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CNovedadesAsalariales::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CNovedadesAsalariales::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CNovedadesAsalariales::OnFileSendMailRange(UINT id) {

	CPtrArray omitir;
	omitir.Add(&m_LCNovedades);

	if(id==ID_FILE_SEND_MAIL_EXCEL) {
		if(SaveToExcel(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false, &omitir)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
		}
	} else {
		if(SaveToPDF(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"), false, &omitir)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"));
		}
	}
}


BOOL CNovedadesAsalariales::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pFormViewPrint)
		delete m_pFormViewPrint;
	m_pFormViewPrint= new CCalidadPrint();

	m_pFormViewPrint->SetFormView(this);
	m_pFormViewPrint->OmitirCWnd(&m_LCNovedades);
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

void CNovedadesAsalariales::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CNovedadesAsalariales::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CNovedadesAsalariales::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CNovedadesAsalariales::OnCbnSelchangeCnombre()
{
	CString cargo, proyecto;

	if(m_CBNombre.SelectedIndex==-1) {

	} else {
		CMiscelaneosEx *info= (CMiscelaneosEx *) m_CBNombre.SelectedData;
		if(info) {
			cargo= info->GetNombre();
			proyecto= info->GetExtra();
		}
	}
	m_ECargo.Text= cargo;
	m_EProyecto.Text= proyecto;
}
