// EncuestaDeSatisfaccionDelClienteView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Calidad.h"
#include "EncuestaDeSatisfaccionDelClienteView.h"
# include "../comun/comun.h"

// CEncuestaDeSatisfaccionDelClienteView

IMPLEMENT_DYNCREATE(CEncuestaDeSatisfaccionDelClienteView, CFormViewOrganizationExample17)

CEncuestaDeSatisfaccionDelClienteView::CEncuestaDeSatisfaccionDelClienteView()
	: CFormViewOrganizationExample17(CEncuestaDeSatisfaccionDelClienteView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MG-016","1","06/1572010");
}

CEncuestaDeSatisfaccionDelClienteView::~CEncuestaDeSatisfaccionDelClienteView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CEncuestaDeSatisfaccionDelClienteView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EENCUESTADOR, m_EEncuestador);
	DDX_Control(pDX, IDC_EENTIDAD, m_EEntidad);
	DDX_Control(pDX, IDC_EFUNCIONARIO, m_EFuncionario);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_LASPECTOS, m_LCAspectos);
	DDX_Control(pDX, IDC_BMAS, m_BMAs);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EFORTALEZAS, m_EFortalezas);
	DDX_Control(pDX, IDC_EDEBIILDADES, m_EDebilidades);
	DDX_Control(pDX, IDC_ESUGERENCIAS, m_ESugerencias);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
	DDX_Control(pDX, IDC_BUTTON6, m_BIr);
}

BEGIN_MESSAGE_MAP(CEncuestaDeSatisfaccionDelClienteView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CEncuestaDeSatisfaccionDelClienteView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BFILTRAR, &CEncuestaDeSatisfaccionDelClienteView::OnBnClickedBfiltrar)
	ON_BN_CLICKED(IDC_BMAS, &CEncuestaDeSatisfaccionDelClienteView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CEncuestaDeSatisfaccionDelClienteView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDCANCEL, &CEncuestaDeSatisfaccionDelClienteView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CEncuestaDeSatisfaccionDelClienteView::OnBnClickedOk)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LASPECTOS, &CEncuestaDeSatisfaccionDelClienteView::OnLvnKeydownLaspectos)
	ON_NOTIFY(NM_RCLICK, IDC_LASPECTOS, &CEncuestaDeSatisfaccionDelClienteView::OnNMRClickLaspectos)
	ON_WM_DESTROY()
	ON_COMMAND(2000,OnEditar)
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
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// Diagnósticos de CEncuestaDeSatisfaccionDelClienteView

#ifdef _DEBUG
void CEncuestaDeSatisfaccionDelClienteView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CEncuestaDeSatisfaccionDelClienteView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG

void CEncuestaDeSatisfaccionDelClienteView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Encuesta de Satisfacción al cliente interno");
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());

	m_EFortalezas.InitMultiline();
	m_EDebilidades.InitMultiline();
	m_ESugerencias.InitMultiline();

	m_LCAspectos.SetEdit(m_LCAspectos.AddColumn("Aspecto"));
	CEdit *edit= m_LCAspectos.SetEdit(m_LCAspectos.AddColumn("Calificación", CListCtrlXP::tipocol_numero), CListCtrlXP::tipocol_numero);
	edit->SetLimitText(1);

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCAspectos.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCAspectos.AutoSizeColumns();
	m_LCAspectos.Init();

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));

	CQuery query("shared");
	query+="nombre";
	query+="descripcion";
	m_pConector->Query(query.GetSelect("nReservado=29 AND (szReservado IS NULL OR szReservado!=-1)"), query_aspectosevaluacion, this);

	OnBnClickedCancel();
}

void CEncuestaDeSatisfaccionDelClienteView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EEncuestador.Text="";
	m_EEntidad.Text="";
	m_EFuncionario.Text="";
	m_ECargo.Text="";
	m_LCAspectos.DeleteAllItems();
	for(int i=0; i<m_saAspectos.GetCount(); i++) {
		m_LCAspectos.AddItem(m_saAspectos[i]);
	}
	m_EFortalezas.Text="";
	m_EDebilidades.Text="";
	m_ESugerencias.Text="";
}

void CEncuestaDeSatisfaccionDelClienteView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery encuesta("encuesta_cliente");

	encuesta+="fecha";
	encuesta+="encuestador";
	encuesta+="entidad";
	encuesta+="funcionario";
	encuesta+="cargo";
	encuesta+="fortalezas";
	encuesta+="debilidades";
	encuesta+="sugerencias";

	m_pConector->Query(encuesta.GetSelect("id='" + temp + "'"),query_encuesta, this);
}

LRESULT CEncuestaDeSatisfaccionDelClienteView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szOldNumero= query[0];
			} else if(query.GetID()==query_encuesta) {
				m_szCurrentID= m_szOldNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EEncuestador.Text=query["encuestador"];
				m_EEntidad.Text=query["entidad"];
				m_EFuncionario.Text=query["funcionario"];
				m_ECargo.Text=query["cargo"];
				m_EFortalezas.Text=query["fortalezas"];
				m_EDebilidades.Text=query["debilidades"];
				m_ESugerencias.Text=query["sugerencias"];

				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCAspectos.DeleteAllItems();
				m_LCAspectos.Mensaje="Cargando aspectos";
				CQuery aspectos("encuesta_cliente_aspectos");
				aspectos+="id";
				aspectos+="aspecto";
				aspectos+="calificacion";

				m_pConector->Query(aspectos.GetSelect("encuesta='" + m_szCurrentID + "'"), query_aspectos, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_aspectos) {

				int pos= m_LCAspectos.AddItem(query["aspecto"]);
				m_LCAspectos.SetItemText(pos, 1, query["calificacion"]);
				m_LCAspectos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_aspectosevaluacion) {
				m_saAspectos.Add(query["nombre"]);
				m_LCAspectos.AddItem(query["nombre"]);
			}
		case QUERY_END:
			if(query.GetID()==query_encuesta) {
				m_LCAspectos.Mensaje="No se encontraron aspectos";
				m_LCAspectos.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CEncuestaDeSatisfaccionDelClienteView::OnBnClickedBfiltrar()
{
	if(m_EEntidad.Text.IsEmpty()) {
		SetError("Por favor inserte una entidad", &m_EEntidad, 2);
		return;
	}

	CQuery query("encuesta_cliente");

	query["Número"]="id";
	query["Fecha"]="DATE_FORMAT(fecha, '%d/%m/%Y')";
	query["Entidad"]="entidad";
	query["Funcionario"]="funcionario";

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("entidad LIKE '%" + m_EEntidad.Text + "%'"), "Entidad encuestada" + m_EEntidad.Text);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CEncuestaDeSatisfaccionDelClienteView::OnBnClickedBmas()
{
	m_LCAspectos.EditCampo(0, m_LCAspectos.AddItem("Aspecto"));
}

void CEncuestaDeSatisfaccionDelClienteView::OnBnClickedBmenos()
{
	if(m_LCAspectos.SelectedIndex==-1)
		return;
	if(m_LCAspectos.GetItemData(m_LCAspectos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM encuesta_cliente_aspectos WHERE id='%d'", m_LCAspectos.GetItemData(m_LCAspectos.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCAspectos.DeleteItem(m_LCAspectos.SelectedIndex);
}

void CEncuestaDeSatisfaccionDelClienteView::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM encuesta_cliente", query_numero, this);
	Clean();
}

void CEncuestaDeSatisfaccionDelClienteView::OnBnClickedOk()
{
	if(m_EEncuestador.Text.IsEmpty()) {
		SetError("Por favor ingrese un encuestador", &m_EEncuestador, 2);
		return;
	}
	if(m_EEntidad.Text.IsEmpty()) {
		SetError("Por favor ingrese una entidad", &m_EEntidad, 2);
		return;
	}
	if(m_EFuncionario.Text.IsEmpty()) {
		SetError("Por favor ingrese un funcionario", &m_EFuncionario, 2);
		return;
	}

	CQuery encuesta("encuesta_cliente");
	CMyTime tiempo;

	m_DTFecha.GetTime(tiempo);
	encuesta["fecha"]=tiempo.GetFormatoMysql();
	encuesta["encuestador"]= m_EEncuestador.Text;
	encuesta["entidad"]= m_EEntidad.Text;
	encuesta["funcionario"]= m_EFuncionario.Text;
	encuesta["cargo"]= m_ECargo.Text;
	encuesta["fortalezas"]= m_EFortalezas.Text;
	encuesta["debilidades"]= m_EDebilidades.Text;
	encuesta["sugerencias"]= m_ESugerencias.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->QueryModal(encuesta.GetInsert(),&valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(encuesta.GetUpdate("id='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCAspectos.GetItemCount(); i++) {

		CQuery aspectos("encuesta_cliente_aspectos");

		aspectos["aspecto"]=m_LCAspectos.GetItemText(i, 0);
		aspectos["calificacion"]=m_LCAspectos.GetItemText(i, 1);

		if(m_LCAspectos.GetItemData(i)) {
			CString temp;
			temp.Format("id='%d'", m_LCAspectos.GetItemData(i));
			m_pConector->Query(aspectos.GetUpdate(temp));
		} else {
			aspectos["encuesta"]= m_szCurrentID;
			m_pConector->Query(aspectos.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CEncuestaDeSatisfaccionDelClienteView::OnLvnKeydownLaspectos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE)
		OnBnClickedBmenos();
	*pResult = 0;
}

void CEncuestaDeSatisfaccionDelClienteView::OnEditar() {

	if(m_LCAspectos.SelectedIndex==-1)
		return;
	m_LCAspectos.EditCampo(0, m_LCAspectos.SelectedIndex);
}

void CEncuestaDeSatisfaccionDelClienteView::OnNMRClickLaspectos(NMHDR *pNMHDR, LRESULT *pResult)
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

void CEncuestaDeSatisfaccionDelClienteView::OnDestroy()
{
	m_ENumero.Text="";
	CFormViewOrganizationExample17::OnDestroy();
}


void CEncuestaDeSatisfaccionDelClienteView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CEncuestaDeSatisfaccionDelClienteView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CEncuestaDeSatisfaccionDelClienteView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CEncuestaDeSatisfaccionDelClienteView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CEncuestaDeSatisfaccionDelClienteView::OnFileSendMailRange(UINT id) {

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


BOOL CEncuestaDeSatisfaccionDelClienteView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CEncuestaDeSatisfaccionDelClienteView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CEncuestaDeSatisfaccionDelClienteView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CEncuestaDeSatisfaccionDelClienteView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
