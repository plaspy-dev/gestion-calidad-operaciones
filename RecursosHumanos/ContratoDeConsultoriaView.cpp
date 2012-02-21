// ContratoDeConsultoriaView.cpp : implementation file
//

#include "stdafx.h"
#include "RecursosHumanos.h"
#include "ContratoDeConsultoriaView.h"

// CContratoDeConsultoriaView

IMPLEMENT_DYNCREATE(CContratoDeConsultoriaView, CFormViewOrganizationExample17)

CContratoDeConsultoriaView::CContratoDeConsultoriaView()
	: CFormViewOrganizationExample17(CContratoDeConsultoriaView::IDD)
{
	m_pFormViewPrint=NULL;
}

CContratoDeConsultoriaView::~CContratoDeConsultoriaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CContratoDeConsultoriaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_EPROYECTOS, m_EProyectos);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ECONTRATANTE, m_EContratante);
	DDX_Control(pDX, IDC_ECCCONTRATANTE, m_ECCContratante);
	DDX_Control(pDX, IDC_ECALIDADCONTRATANTE, m_ECalidadContratante);
	DDX_Control(pDX, IDC_ENITCONTRATANTE, m_ENIT);
	DDX_Control(pDX, IDC_ECONSULTOR, m_EConsultor);
	DDX_Control(pDX, IDC_BCONSULTOR, m_EBuscarConsultor);
	DDX_Control(pDX, IDC_ECCCONSULTOR, m_ECCConsultor);
	DDX_Control(pDX, IDC_ECALIDADCONSULTOR, m_ECalidadConsultor);
	DDX_Control(pDX, IDC_LCLAUSULAS, m_LCClausulas);
	DDX_Control(pDX, IDC_BADDCLAUSULA, m_BAddClausula);
	DDX_Control(pDX, IDC_BDELCLAUSULA, m_BMenosClausula);
	DDX_Control(pDX, IDC_SARCHIVOLINK, m_SArchivo);
	DDX_Control(pDX, IDC_BEXPLORAR, m_BExplorar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BQuitarArchivo);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CContratoDeConsultoriaView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CContratoDeConsultoriaView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BCONSULTOR, &CContratoDeConsultoriaView::OnBnClickedBconsultor)
	ON_BN_CLICKED(IDC_BADDCLAUSULA, &CContratoDeConsultoriaView::OnBnClickedBaddclausula)
	ON_BN_CLICKED(IDC_BDELCLAUSULA, &CContratoDeConsultoriaView::OnBnClickedBdelclausula)
	ON_BN_CLICKED(IDC_BCANCELAR, &CContratoDeConsultoriaView::OnBnClickedBcancelar)
	ON_BN_CLICKED(IDC_BEXPLORAR, &CContratoDeConsultoriaView::OnBnClickedBexplorar)
	ON_BN_CLICKED(IDOK, &CContratoDeConsultoriaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CContratoDeConsultoriaView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
	ON_NOTIFY(LVN_KEYDOWN, IDC_LCLAUSULAS, &CContratoDeConsultoriaView::OnLvnKeydownLclausulas)
	ON_STN_CLICKED(IDC_SARCHIVOLINK, &CContratoDeConsultoriaView::OnStnClickedSarchivo)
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


// CContratoDeConsultoriaView diagnostics

#ifdef _DEBUG
void CContratoDeConsultoriaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CContratoDeConsultoriaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CContratoDeConsultoriaView message handlers

void CContratoDeConsultoriaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_EBuscarConsultor.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Contrato de consultoria");	
	m_EObservaciones.Mensaje="Observaciones";
	m_EObservaciones.InitMultiline();
	m_EProyectos.InitMultiline();
	m_SArchivo.m_bDefaultClickProcess=true;

	m_LCClausulas.Init();
	m_LCClausulas.SetEdit(m_LCClausulas.AddColumn("Número"));
	m_LCClausulas.SetEdit(m_LCClausulas.AddColumn("Texto", CListCtrlXP::tipocol_textomultiline, AfxGetApp()->GetProfileInt("listas", "anchocontrato", 400)), CListCtrlXP::tipocol_textomultiline);

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCClausulas.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCClausulas.AutoSizeColumns();
	m_LCClausulas.Mensaje="No hay clausulas";
	// m_LCEvaluacion.Init();

	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");

	CQuery shared("shared");
	shared+="id";
	shared+="nombre";
	shared+="descripcion";
	m_pConector->Query(shared.GetSelect("nReservado=27 AND (szReservado IS NULL OR szReservado!=-1)"), query_clausulas_predeterminadas, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CContratoDeConsultoriaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	CMySQLMessage query(lParam);

	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text = m_szOldNumero= query[0];
			} else if(query.GetID()==query_contrato) {
				m_szCurrentID= m_szOldNumero;

				m_EProyectos.Text=query["proyectos"];
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EContratante.Text= query["contratante"];
				m_ECCContratante.Text= query["cccontratante"];
				m_ECalidadContratante.Text= query["calidadcontratante"];
				m_ENIT.Text= query["nit"];
				m_EConsultor.Text= query["consultor"];
				m_ECCConsultor.Text= query["ccconsultor"];
				m_ECalidadConsultor.Text= query["calidadconsultor"];
				m_EObservaciones.Text=query["observaciones"];

				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCClausulas.DeleteAllItems();
				m_LCClausulas.Mensaje="Cargando clausulas";
				CQuery clausulas("contrato_consultoria_clausulas");

				clausulas+="id";
				clausulas+="tipo";
				clausulas+="texto";

				m_pConector->Query(clausulas.GetSelect("contrato='" + m_szCurrentID + "'"), query_clausulas, this);

				CQuery archivo("contrato_consultoria_archivo");

				archivo+="nombre";
				m_pConector->Query(archivo.GetSelect("contrato='" + m_szCurrentID + "'"), query_nombrearchivo, this);
				m_pArchivos.SetID(atoi(m_szCurrentID));

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_clausulas) {

				int pos=m_LCClausulas.AddItem(query["tipo"]);
				m_LCClausulas.SetItemText(pos, 1, query["texto"]);
				m_LCClausulas.SetItemData(pos, atoi(query["id"]));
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
			} else if(query.GetID()==query_clausulas_predeterminadas) {
				CMiscelaneosEx *clausula= m_pClausulas.Add(query["nombre"], atoi(query["id"]), query["descripcion"]);
				int pos= m_LCClausulas.AddItem(clausula->GetNombre());
				m_LCClausulas.SetItemText(pos, 1, clausula->GetExtra());
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_clausulas) {
	
				m_LCClausulas.AutoSizeColumns();
				m_LCClausulas.Mensaje="No hay clausulas";
			}
			break;
	}
	return 0;
}

void CContratoDeConsultoriaView::Clean() {

	m_szCurrentID="";
	m_EProyectos.Text="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EContratante.Text="";
	m_ECCContratante.Text="";
	m_ECalidadContratante.Text="";
	m_ENIT.Text="";
	m_EConsultor.Text="";
	m_ECCConsultor.Text="";
	m_ECalidadConsultor.Text="";
	m_LCClausulas.DeleteAllItems();
	m_SArchivo.SetWindowText("");
	m_EObservaciones.Text="";
	m_BQuitarArchivo.EnableWindow(false);
	m_pArchivos.Clean();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BQuitarArchivo.EnableWindow(false);

	for(int i=0; i<m_pClausulas.GetCount(); i++) {

		CMiscelaneosEx *clausula= m_pClausulas[i];
		int pos= m_LCClausulas.AddItem(clausula->GetNombre());
		m_LCClausulas.SetItemText(pos, 1, clausula->GetExtra());
	}
}

void CContratoDeConsultoriaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("contrato_consultoria");

	query+="proyectos";
	query+="fecha";
	query+="contratante";
	query+="cccontratante";
	query+="calidadcontratante";
	query+="nit";
	query+="consultor";
	query+="ccconsultor";
	query+="calidadconsultor";
	query+="observaciones";
	
	m_pConector->Query(query.GetSelect("id='" + temp + "'"),query_contrato, this);
}

void CContratoDeConsultoriaView::OnBnClickedBconsultor()
{
	if(m_EConsultor.Text.IsEmpty()) {
		SetError("Por favor ingrese un consultor",&m_EConsultor, 2);
		return ;
	}

	CQuery query("contrato_consultoria");

	query["Número"]="id";
	query["Fecha"]="DATE_FORMAT(fecha,'%d/%m/%Y')";
	query["consultor"]="consultor";

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("consultor LIKE '%" + m_EConsultor.Text + "%'"), "Consultor " + m_EConsultor.Text);
	if(dlg) {
		m_ENumero.Text = dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CContratoDeConsultoriaView::OnBnClickedBaddclausula()
{
	int pos= m_LCClausulas.AddItem("Nuevo");
	m_LCClausulas.EditCampo(0, pos);
}

void CContratoDeConsultoriaView::OnBnClickedBdelclausula()
{
	if(m_LCClausulas.SelectedIndex==-1)
		return;
	if(m_LCClausulas.GetItemData(m_LCClausulas.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM contrato_consultoria_clausulas WHERE id='%d'", m_LCClausulas.GetItemData(m_LCClausulas.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCClausulas.DeleteItem(m_LCClausulas.SelectedIndex);
}

// este es el de eliminar el archivo
void CContratoDeConsultoriaView::OnBnClickedBcancelar()
{
	m_pArchivos.m_szArchivo="";
	m_pArchivos.GetArchivo()->RemoveAll();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BQuitarArchivo.EnableWindow(false);
}

void CContratoDeConsultoriaView::OnBnClickedBexplorar()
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

void CContratoDeConsultoriaView::OnBnClickedOk()
{
	CQuery query("contrato_consultoria");
	CMyTime tiempo;
	CString temp;

	query["proyectos"]=m_EProyectos.Text;
	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["contratante"]= m_EContratante.Text;
	query["cccontratante"] = m_ECCContratante.Text;
	query["calidadcontratante"] = m_ECalidadContratante.Text;
	query["nit"] = m_ENIT.Text;
	query["consultor"]= m_EConsultor.Text;
	query["ccconsultor"]= m_ECCConsultor.Text;
	query["calidadconsultor"] = m_ECalidadConsultor.Text;
	query["observaciones"]= m_EObservaciones.Text;

	m_pConector->Query("START TRANSACTION;");
	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(query.GetUpdate("id='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));
	for(int i=0; i<m_LCClausulas.GetItemCount(); i++) {
		
		CQuery clausula("contrato_consultoria_clausulas");

		clausula["tipo"]=m_LCClausulas.GetItemText(i, 0);
		clausula["texto"]= m_LCClausulas.GetItemText(i, 1);

		if(m_LCClausulas.GetItemData(i)) {
			temp.Format("id='%d'", m_LCClausulas.GetItemData(i));
			m_pConector->Query(clausula.GetUpdate(temp));
		} else {
			clausula["contrato"]= m_szCurrentID;
			m_pConector->Query(clausula.GetInsert());
		}
	}
	
	CQuery archivo("contrato_consultoria_archivo");

	archivo["nombre"]= m_pArchivos.m_szArchivo;
	if(m_pArchivos.HasFile())  {
		if(!m_pArchivos.GetID()) 
			archivo["contrato"]= m_szCurrentID;
		GetUploadDlg(&archivo, &m_pArchivos, "Subiendo " + m_pArchivos.m_szArchivo, "contrato", m_szCurrentID);
	} else {
		if(m_pArchivos.GetID())
			m_pConector->Query(archivo.GetUpdate("contrato='" + m_szCurrentID + "'"));
		else {
			archivo["contrato"]= m_szCurrentID;
			m_pConector->Query(archivo.GetInsert());
		}
	}	
	m_pConector->Query("COMMIT;");

	OnBnClickedCancel();
}

void CContratoDeConsultoriaView::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szOldNumero="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM contrato_consultoria", query_numero, this);	
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	Clean();
}

void CContratoDeConsultoriaView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}

void CContratoDeConsultoriaView::OnLvnKeydownLclausulas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBdelclausula();
	*pResult = 0;
}

void CContratoDeConsultoriaView::OnStnClickedSarchivo()
{
	if(m_pArchivos.GetID() && !m_pArchivos.m_szArchivo.IsEmpty() && !m_pArchivos.HasFile() ) { // cargamos el archivo de la base de datos

		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM contrato_consultoria_archivo WHERE contrato='%d'", m_pArchivos.GetID());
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

void CContratoDeConsultoriaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CContratoDeConsultoriaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CContratoDeConsultoriaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CContratoDeConsultoriaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CContratoDeConsultoriaView::OnFileSendMailRange(UINT id) {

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

BOOL CContratoDeConsultoriaView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CContratoDeConsultoriaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CContratoDeConsultoriaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CContratoDeConsultoriaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
