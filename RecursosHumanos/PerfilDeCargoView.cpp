// PerfilDeCargoView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "PerfilDeCargoView.h"
# include "../comun/comun.h"

// CPerfilDeCargoView

IMPLEMENT_DYNCREATE(CPerfilDeCargoView, CConectorFormView)

CPerfilDeCargoView::CPerfilDeCargoView()
	: CConectorFormView(CPerfilDeCargoView::IDD)
{
	m_pFormViewPrint=NULL;
}

CPerfilDeCargoView::~CPerfilDeCargoView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CPerfilDeCargoView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EPERSONASACARGO, m_EPersonasACargo);
	DDX_Control(pDX, IDC_EREPORTAA, m_EReportaA);
	DDX_Control(pDX, IDC_ETIPODECONTRATO, m_ETipoDeContrato);
	DDX_Control(pDX, IDC_EVACANTES, m_EVacantes);
	DDX_Control(pDX, IDC_EMONTO, m_EMonto);
	DDX_Control(pDX, IDC_ETIPOSALARIO, m_ETipoSalario);
	DDX_Control(pDX, IDC_EPLAZOREQUERIMIENTO, m_EPlazo);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_EDescripcion);
	DDX_Control(pDX, IDC_CDISPONIBILIDADPARAVIAJAR, m_BDisponibilidadParaViajar);
	DDX_Control(pDX, IDC_ENIVELESTUDIO, m_ENivelDeEstudio);
	DDX_Control(pDX, IDC_EFORMACION, m_EFormacion);
	DDX_Control(pDX, IDC_EANOS, m_EAnos);
	DDX_Control(pDX, IDC_ECARGODE, m_ECargoDe);
	DDX_Control(pDX, IDC_EAREA, m_EArea);
	DDX_Control(pDX, IDC_EADICIONAL, m_EAdicional);
	DDX_Control(pDX, IDC_LHABILIDADES, m_LCHabilidades);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_CONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_EEJECUCION, m_ETiempoEjecucion);
	DDX_Control(pDX, IDC_CGENERO, m_CBGenero);
	DDX_Control(pDX, IDC_CDISPONIBILIDAD, m_CBDisponibilidad);
}

BEGIN_MESSAGE_MAP(CPerfilDeCargoView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CPerfilDeCargoView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CPerfilDeCargoView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CPerfilDeCargoView::OnBnClickedCancel)
	ON_NOTIFY(NM_RCLICK, IDC_LHABILIDADES, &CPerfilDeCargoView::OnNMRClickLhabilidades)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRO, &CPerfilDeCargoView::OnBnClickedBfiltro)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LHABILIDADES, OnLvnEndEditLabelLHabilidades)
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
END_MESSAGE_MAP()


// CPerfilDeCargoView diagnostics

#ifdef _DEBUG
void CPerfilDeCargoView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CPerfilDeCargoView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CPerfilDeCargoView message handlers

void CPerfilDeCargoView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Perfil de cargo");
	m_EDescripcion.InitMultiline();
	m_ENivelDeEstudio.InitMultiline();
	m_EFormacion.InitMultiline();
	m_EObservaciones.InitMultiline();

	m_LCHabilidades.AddColumn("Habilidad");
	m_LCHabilidades.SetEdit(m_LCHabilidades.AddColumn("Calificación", CListCtrlXP::tipocol_numero), CListCtrlXP::tipocol_numero);
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCHabilidades.SetImageList(&m_imageList2, LVSIL_SMALL);
	m_LCHabilidades.AutoSizeColumns();

	m_CBGenero.SetItemData(m_CBGenero.AddString("Masculino"), 1);
	m_CBGenero.SetItemData(m_CBGenero.AddString("Femenino"), 2);
	m_CBGenero.SetItemData(m_CBGenero.AddString("Indiferente"), 3);

	m_CBDisponibilidad.SetItemData(m_CBDisponibilidad.AddString("Completa"), 1);
	m_CBDisponibilidad.SetItemData(m_CBDisponibilidad.AddString("Medio tiempo"), 2);

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=17 AND (szReservado IS NULL OR szReservado!=-1)"), query_habilidades, this);

	OnUpdateContratos(0,0);	

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CPerfilDeCargoView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CPerfilDeCargoView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CPerfilDeCargoView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_ECargo.Text="";
	m_CBContrato.Text="";
	m_EPersonasACargo.Text="";
	m_EReportaA.Text="";
	m_ETipoDeContrato.Text="";
	m_EVacantes.Text="";
	m_EMonto.Text="";
	m_ETipoSalario.Text="";
	m_EPlazo.Text="";
	m_EDescripcion.Text="";
	m_CBDisponibilidad.Text="";
	m_BDisponibilidadParaViajar.SetCheck(0);
	m_CBGenero.Text="";
	m_ENivelDeEstudio.Text="";
	m_EFormacion.Text="";
	m_EAnos.Text="";
	m_ECargoDe.Text="";
	m_EArea.Text="";
	m_ETiempoEjecucion.Text="";
	m_EAdicional.Text="";
	m_LCHabilidades.DeleteAllItems();
	for(int i=0; i<m_saHabilidades.GetCount(); i++) {
		m_LCHabilidades.AddItem(m_saHabilidades[i]);
	}
	m_LCHabilidades.AutoSizeColumns();
	m_EObservaciones.Text="";
}

LRESULT CPerfilDeCargoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_habilidades) {
				m_saHabilidades.Add(query["nombre"]);
				m_LCHabilidades.AddItem(query["nombre"]);
			} else if(query.GetID()==query_perfil) {

				m_szCurrentID= m_szOldNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_ECargo.Text=query["cargo"];
				m_CBContrato.SelectedData=atoi(query["contrato"]);
				m_EPersonasACargo.Text=query["personasacargo"];
				m_EReportaA.Text=query["reportaa"];
				m_ETipoDeContrato.Text=query["tipocontrato"];
				m_EMonto.Number=query["monto"];
				m_ETiempoEjecucion.Text=query["tejecucion"];
				m_EVacantes.Text=query["vacantes"];
				m_ETipoSalario.Text=query["tiposalario"];
				m_EPlazo.Text=query["plazo"];
				m_EDescripcion.Text=query["descripcion"];
				m_CBDisponibilidad.SelectedData= atoi(query["disponibilidadcompleta"]);
				m_BDisponibilidadParaViajar.SetCheck(atoi(query["disponibilidadparaviajar"]));
				m_CBGenero.Text=query["genero"];
				m_ENivelDeEstudio.Text=query["niveleducacional"];
				m_EFormacion.Text=query["formacion"];
				m_EAnos.Text=query["anos"];
				m_EArea.Text=query["area"];
				m_ECargoDe.Text=query["experienciacargo"];
				m_EAdicional.Text=query["adicional"];
				m_EObservaciones.Text=query["observaciones"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				CQuery habilidades("habilidad");

				habilidades+="id";
				habilidades+="habilidad";
				habilidades+="importancia";

				m_pConector->Query(habilidades.GetSelect("perfil='" + m_szCurrentID + "'"), query_habilidades_perfil, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_habilidades_perfil) {
				
				int pos=-1;
				for(int i=0; i<m_LCHabilidades.GetItemCount(); i++) {
					if(m_LCHabilidades.GetItemText(i, 0)==query["habilidad"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCHabilidades.AddItem(query["habilidad"]);
				m_LCHabilidades.SetItemText(pos, 1, query["importancia"]);
				m_LCHabilidades.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_habilidades) {
				m_LCHabilidades.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CPerfilDeCargoView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("perfil");

	query["fecha"]="perfil.fecha";
	query["contrato"]="perfil.contrato";
	query["cargo"]="perfil.cargo";
	query["personasacargo"]="perfil.personasacargo";
	query["reportaa"]="perfil.reportaa";
	query["tipocontrato"]="perfil.tipocontrato";
	query["monto"]="perfil.monto";
	query["vacantes"]="perfil.vacantes";
	query["tiposalario"]="perfil.tiposalario";
	query["plazo"]="perfil.plazo";
	query["tejecucion"]="perfil.tejecucion";
	query["descripcion"]="perfil.descripcion";
	query["disponibilidadcompleta"]="perfil.disponibilidadcompleta";
	query["disponibilidadparaviajar"]="perfil.disponibilidadparaviajar";
	query["genero"]="perfil.genero";
	query["niveleducacional"]="perfil.niveleducacional";
	query["formacion"]="perfil.formacion";
	query["anos"]="perfil.anos";
	query["area"]="perfil.area";
	query["experienciacargo"]="perfil.experienciacargo";
	query["adicional"]="perfil.adicional";
	query["observaciones"]="perfil.observaciones";


	if(m_pUsuario3->IsAdmin(this)) {
		m_pConector->Query(query.GetSelect("perfil.id='" + temp + "'"),query_perfil, this);
	} else {
		CString join, condicion;
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=perfil.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("perfil.id='%s' AND modificaciones.usuario='%d' GROUP BY perfil.id", temp, m_pUsuario3->GetID());
		m_pConector->Query(query.GetSelect(condicion, join),query_perfil, this);
	}	
}

void CPerfilDeCargoView::OnBnClickedOk()
{
	CQuery query("perfil");
	CString temp;
	CMyTime tiempo;

	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "perfildecargo");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "perfildecargo");
		return;
	}
	if(m_ETipoDeContrato.Text.IsEmpty()) {
		SetErrorEx(&m_ETipoDeContrato, "Por favor ingrese un tipo de contrato", 2, "perfildecargo");
		return;
	}
	if(m_EVacantes.Text.IsEmpty()) {
		SetErrorEx(&m_EVacantes, "Por favor ingrese un numero de vacantes", 2, "perfildecargo");
		return;
	}
	if(m_EDescripcion.Text.IsEmpty()) {
		SetErrorEx(&m_EDescripcion, "Por favor ingrese una descripción", 2, "perfildecargo");
		return;
	}
	if(m_CBDisponibilidad.SelectedIndex==-1) {
		SetErrorEx(&m_CBDisponibilidad, "Por favor seleccione una disponibilidad", 2, "perfildecargo");
		return;
	}
	if(m_CBGenero.SelectedIndex==-1) {
		SetErrorEx(&m_CBGenero, "Por favor seleccione un genero", 2, "perfildecargo");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]=temp;
	query["cargo"]=m_ECargo.Text;
	query["personasacargo"]=m_EPersonasACargo.Text;
	query["reportaa"]=m_EReportaA.Text;
	query["tipocontrato"]=m_ETipoDeContrato.Text;
	query["monto"]=m_EMonto.Number;
	query["tejecucion"]= m_ETiempoEjecucion.Text;
	query["vacantes"]=m_EVacantes.Text;
	query["tiposalario"]=m_ETipoSalario.Text;
	query["plazo"]=m_EPlazo.Text;
	query["descripcion"]=m_EDescripcion.Text;
	temp.Format("%d",m_CBDisponibilidad.SelectedData);
	query["disponibilidadcompleta"]= temp;
	temp.Format("%d", m_BDisponibilidadParaViajar.GetCheck());
	query["disponibilidadparaviajar"]=temp;
	query["genero"]=m_CBGenero.Text;
	query["niveleducacional"]=m_ENivelDeEstudio.Text;
	query["formacion"]=m_EFormacion.Text;
	query["anos"]=m_EAnos.Text;
	query["area"]=m_EArea.Text;
	query["experienciacargo"]=m_ECargoDe.Text;
	query["adicional"]=m_EAdicional.Text;
	query["observaciones"]=m_EObservaciones.Text;

	if(m_szCurrentID.IsEmpty()) {
		
		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCHabilidades.GetItemCount(); i++) {

		CQuery habilidades("habilidad");

		habilidades["habilidad"]=m_LCHabilidades.GetItemText(i, 0);
		habilidades["importancia"]= m_LCHabilidades.GetItemText(i, 1);

		if(m_LCHabilidades.GetItemData(i)) {
			temp.Format("id='%d'", m_LCHabilidades.GetItemData(i));
			m_pConector->Query(habilidades.GetUpdate(temp));
		} else {
			habilidades["perfil"]= m_szCurrentID;
			m_pConector->Query(habilidades.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CPerfilDeCargoView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM perfil", query_numero, this);
}

void CPerfilDeCargoView::OnNMRClickLhabilidades(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	*pResult = 0;
}

void CPerfilDeCargoView::OnBnClickedBfiltro()
{
	if(m_ECargo.Text.IsEmpty() && m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor ingrese un cargo o un seleccione un contrato", 2, "CPerfilDeCargoView");
		return ;
	}

	CQuery query("perfil");

	query["Número"]="perfil.id";
	query["Cargo"]="perfil.cargo";
	query["Contrato"]="IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central')";
	query["Fecha"]="DATE_FORMAT(perfil.fecha,'%d/%m/%Y')";	
	
	CString temp, titulo;
	if(m_CBContrato.SelectedIndex!=-1) {
		temp.Format("perfil.contrato='%d'", m_CBContrato.SelectedData);
		titulo="Contrato " + m_CBContrato.Text + " ";
	}

	if(!m_ECargo.Text.IsEmpty()) {
		if(!temp.IsEmpty())
			temp+=" AND ";
		temp= "perfil.cargo LIKE '%" + m_ECargo.Text + "%' ";
		titulo+="Cargo " + m_ECargo.Text;
	}

	CString join;
	join= "LEFT JOIN contratos ON (contratos.id=perfil.contrato) LEFT JOIN shared ON (shared.id=contratos.unidad) LEFT JOIN entidades ON (entidades.id=contratos.cliente) ";
	if(m_pUsuario3->IsAdmin(this)) {
	} else {
		join.Format(join + "LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=perfil.id)", GetRuntimeClass()->m_lpszClassName);
		CString condicion;
		condicion.Format("AND modificaciones.usuario='%d'", m_pUsuario3->GetID());
		temp+=condicion;
	}

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(temp, join), titulo);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}	
}

void CPerfilDeCargoView::OnLvnEndEditLabelLHabilidades(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;

	if(item->iItem!=-1) {
		if(item->iSubItem==1) {
			CString temp;
			temp= m_LCHabilidades.GetItemText(item->iItem, item->iSubItem);
			if(atoi(temp)>10) {
				SetErrorEx(NULL, "Por favor ingrese un valor menor o igual a 10", 2, "perfildecargo");
				m_LCHabilidades.SetItemText(item->iItem, item->iSubItem, "10");
				m_LCHabilidades.EditCampo(item->iSubItem,item->iItem);
				return ;
			}
		}
	}
	*pResult=0;
}


void CPerfilDeCargoView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CPerfilDeCargoView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CPerfilDeCargoView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CPerfilDeCargoView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CPerfilDeCargoView::OnFileSendMailRange(UINT id) {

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

BOOL CPerfilDeCargoView::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pFormViewPrint)
		delete m_pFormViewPrint;
	m_pFormViewPrint= new CPrintFormView();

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

void CPerfilDeCargoView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CPerfilDeCargoView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CPerfilDeCargoView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
