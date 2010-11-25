// ActaComiteView.cpp : implementation file
//

#include "stdafx.h"
#include "calidadcomun.h"
#include "ActaComiteView.h"
#include "EditarAgendaDlg.h"
# include "../comun/comun.h"
// CActaComiteView

# define TAMANO_DATECTRL	100
IMPLEMENT_DYNCREATE(CActaComiteView, CFormViewOrganizationExample17)

CActaComiteView::CActaComiteView()
	: CFormViewOrganizationExample17(CActaComiteView::IDD)
{
	m_dwOldContrato=-1;
	m_dwOldGrupo=-1;
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MG-013","5","03/10/2010");
}

CActaComiteView::~CActaComiteView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CActaComiteView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_LPARTICIPANTES, m_LCParticipante);
	DDX_Control(pDX, IDC_LAGENDA, m_LCAgenda);
	DDX_Control(pDX, IDC_LDESARROLLO, m_LCDesarrollo);
	DDX_Control(pDX, IDC_BADDPARTICIPANTE, m_BAddParticipante);
	DDX_Control(pDX, IDC_BDELPARTICIPANTE, m_BDelParticipante);
	DDX_Control(pDX, IDC_BADDAGENDA, m_BAddAgenda);
	DDX_Control(pDX, IDC_BDELAGENDA, m_BDelAgenda);
	DDX_Control(pDX, IDC_BADDDESARROLLO, m_BAddDesarrollo);
	DDX_Control(pDX, IDC_BDELDESARROLLO, m_BDelDesarrollo);
	DDX_Control(pDX, IDC_ECORRECTIVAS, m_ECorrectivas);
	DDX_Control(pDX, IDC_EPREVENTIVAS, m_EPreventivas);
	DDX_Control(pDX, IDC_DPROXIMAREUNION, m_DTProxima);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
	DDX_Control(pDX, IDC_CGRUPO, m_CBGrupo);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMASDOCUMENTOS, m_BMasDocumentos);
	DDX_Control(pDX, IDC_BMENOSDOCUMENTOS, m_BMenosDocumentos);
}

BEGIN_MESSAGE_MAP(CActaComiteView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDC_BADDPARTICIPANTE, &CActaComiteView::OnBnClickedBaddparticipante)
	ON_BN_CLICKED(IDC_BDELPARTICIPANTE, &CActaComiteView::OnBnClickedBdelparticipante)
	ON_BN_CLICKED(IDC_BADDAGENDA, &CActaComiteView::OnBnClickedBaddagenda)
	ON_BN_CLICKED(IDC_BDELAGENDA, &CActaComiteView::OnBnClickedBdelagenda)
	ON_BN_CLICKED(IDC_BADDDESARROLLO, &CActaComiteView::OnBnClickedBadddesarrollo)
	ON_BN_CLICKED(IDC_BDELDESARROLLO, &CActaComiteView::OnBnClickedBdeldesarrollo)
	ON_BN_CLICKED(IDCANCEL, &CActaComiteView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CActaComiteView::OnBnClickedOk)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CActaComiteView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LPARTICIPANTES, &CActaComiteView::OnNMRClickLparticipantes)
	ON_NOTIFY(NM_DBLCLK, IDC_LAGENDA, &CActaComiteView::OnNMDblclkLagenda)
	ON_NOTIFY(NM_RCLICK, IDC_LAGENDA, &CActaComiteView::OnNMRClickLagenda)
	ON_NOTIFY(NM_RCLICK, IDC_LDESARROLLO, &CActaComiteView::OnNMRClickLDesarrollo)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
	ON_COMMAND(2000,OnEditarParticipante)
	ON_COMMAND(3000,OnEditarAgenda)
	ON_COMMAND(4000,OnEditarDesarrollo)
	ON_COMMAND(2001,OnBnClickedBdelparticipante)
	ON_COMMAND(3002,OnBnClickedBdelagenda)
	ON_COMMAND(4003,OnBnClickedBdeldesarrollo)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LAGENDA, &CActaComiteView::OnLvnKeydownLagenda)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LDESARROLLO, &CActaComiteView::OnLvnKeydownLdesarrollo)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPARTICIPANTES, &CActaComiteView::OnLvnKeydownLparticipantes)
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
	ON_CBN_KILLFOCUS(IDC_CCONTRATO, &CActaComiteView::OnCbnKillfocusCcontrato)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	ON_BN_CLICKED(IDC_BFILTRAR, &CActaComiteView::OnBnClickedBfiltrar)
	ON_CBN_SELCHANGE(IDC_CGRUPO, &CActaComiteView::OnCbnSelchangeCgrupo)
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CActaComiteView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CActaComiteView::OnNMDblclkLdocumentos)
	ON_BN_CLICKED(IDC_BMASDOCUMENTOS, &CActaComiteView::OnBnClickedBmasdocumentos)
	ON_BN_CLICKED(IDC_BMENOSDOCUMENTOS, &CActaComiteView::OnBnClickedBmenosdocumentos)
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenosdocumentos)
END_MESSAGE_MAP()


// CActaComiteView diagnostics

#ifdef _DEBUG
void CActaComiteView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CActaComiteView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CActaComiteView message handlers

void CActaComiteView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Acta de comité");

	m_ECorrectivas.InitMultiline();
	m_EPreventivas.InitMultiline();
	m_EObjeto.InitMultiline();

	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
	m_LCDocumentos.AddColumn("Ubicación");

	m_LCDocumentos.Mensaje="No hay documentos";

	CImageList m_imageList;
	m_imageList.Create(1,20,ILC_COLOR4,1,1);

	m_LCDocumentos.SetImageList(&m_imageList,LVSIL_SMALL);
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	m_LCParticipante.SetEdit(m_LCParticipante.AddColumn("Participante"));	
	m_LCParticipante.SetEdit(m_LCParticipante.AddColumn("Entidad"));

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCParticipante.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCParticipante.AutoSizeColumns();
	m_LCParticipante.Mensaje="No hay participantes";
	m_LCParticipante.Init();

	m_LCAgenda.AddColumn("Actividades", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCAgenda.AddColumn("Hora inicio");
	m_LCAgenda.AddColumn("Hora terminación");
	m_LCAgenda.AutoSizeColumns();
	m_LCAgenda.Mensaje="No hay actividades";
	m_LCAgenda.Init();

	CImageList m_imageList3;
	m_imageList3.Create(1,20,ILC_COLOR4,1,1);
	m_LCDesarrollo.SetImageList(&m_imageList3,LVSIL_SMALL);
	m_LCDesarrollo.SetEdit(m_LCDesarrollo.AddColumn("Temas tratados", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCDesarrollo.SetEdit(m_LCDesarrollo.AddColumn("Compromisos pactados", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCDesarrollo.SetEdit(m_LCDesarrollo.AddColumn("Responsable"));
	m_LCDesarrollo.SetDateTimePicker(m_LCDesarrollo.AddColumn("Fecha cumplimiento", CListCtrlXP::tipocol_fechahora), true);
	m_LCDesarrollo.AutoSizeColumns();
	m_LCDesarrollo.Mensaje="No hay temas";
	m_LCDesarrollo.Init();
	
	OnUpdateContratos(0,0);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CActaComiteView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

LRESULT CActaComiteView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero=query[0];
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_acta) {
				
				m_szCurrentID= query["id"];
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				m_CBGrupo.SelectedData= atof(query["tipo"]);
				m_EObjeto.Text =query["objeto"];
				m_ECorrectivas.Text= query["correctivas"];
				m_EPreventivas.Text= query["preventivas"];
				tiempo.SetStringDateTime(query["proxima"]);
				m_DTProxima.SetTime(tiempo);

				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCParticipante.Mensaje="Cargando participantes";
				CQuery participantes("participantes_acta_comite_" + m_szProceso);
				participantes+="id";
				participantes+="nombre";
				participantes+="entidad";
				m_pConector->Query(participantes.GetSelect("actacomite='" + m_szCurrentID +"'"), query_participantes, this);

				m_LCAgenda.Mensaje="Cargando actividades";
				CQuery agenda("actividades_acta_comite_" + m_szProceso);
				agenda+="id";
				agenda+="actividad";
				agenda+="inicio";
				agenda+="fin";
				m_pConector->Query(agenda.GetSelect("actacomite='" + m_szCurrentID +"'"), query_agenda, this);

				m_LCDesarrollo.Mensaje="Cargando temas";
				CQuery desarrollo("desarrollo_acta_comite_" + m_szProceso);
				desarrollo+="id";
				desarrollo+="tema";
				desarrollo+="compromisos";
				desarrollo+="responsable";
				desarrollo+="fechacumplimiento";
				m_pConector->Query(desarrollo.GetSelect("actacomite='" + m_szCurrentID +"'"), query_desarrollo, this);

				CQuery documentos("documento_acta_comite_" + m_szProceso);

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("acta_comite='" + m_szCurrentID + "'"), query_documentacion, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_participantes) {
				int pos=m_LCParticipante.AddItem(query["nombre"]);
				m_LCParticipante.SetItemData(pos, atoi(query["id"]));
				m_LCParticipante.SetItemText(pos, 1, query["entidad"]);
			} else if(query.GetID()==query_agenda) {
				int pos= m_LCAgenda.AddItem(query["actividad"]);
				CMyTime tiempo;
				CString temp= query["inicio"];
				if(!temp.IsEmpty()) {
					tiempo.SetTime(atoi(temp.Mid(0,2)), atoi(temp.Mid(3,2)),atoi(temp.Mid(6,2)));
					m_LCAgenda.SetItemText(pos, 1, tiempo.GetHora());
				}
				temp= query["fin"];
				if(!temp.IsEmpty()) {
					tiempo.SetTime(atoi(temp.Mid(0,2)), atoi(temp.Mid(3,2)),atoi(temp.Mid(6,2)));
					m_LCAgenda.SetItemText(pos, 2, tiempo.GetHora());
				}
				m_LCAgenda.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_desarrollo) {
				int pos= m_LCDesarrollo.AddItem(query["tema"]);
				m_LCDesarrollo.SetItemText(pos, 1, query["compromisos"]);
				m_LCDesarrollo.SetItemText(pos, 2, query["responsable"]);
				m_LCDesarrollo.SetItemText(pos, 3, CMyTime(query["fechacumplimiento"]).GetFecha());
				m_LCDesarrollo.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_archivo) {
				CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
				ASSERT(info);
				if(info) {
					info->SetFile(query.GetBinaryData());
					AfxGetApp()->EndWaitCursor();
					if(info->HasFile())
						OnVerDocumento();
				} else {
					AfxGetApp()->EndWaitCursor();
				}
			} else if(query.GetID()==query_documentacion) {

				int pos= m_LCDocumentos.AddItem(query["documento"]);
				CArchivosID *info= new CArchivosID(atoi(query["id"]));
				info->m_szDocumento=query["documento"];
				info->m_szArchivo= query["nombre"];
				info->m_dtFecha= CMyTime(query["fecha"]);
				info->m_szUbicacion= query["ubicacion"];

				m_LCDocumentos.SetItemData(pos, ( DWORD_PTR) info);
				m_LCDocumentos.SetItemText(pos, 1, query["nombre"]);
				m_LCDocumentos.SetItemText(pos, 2, CMyTime(query["fecha"]).GetFecha());
				m_LCDocumentos.SetItemText(pos, 3, query["ubicacion"]);
			} else if(query.GetID()==query_grupos) {
				m_CBGrupo.SetItemData(m_CBGrupo.AddString(query["nombre"]), atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_participantes) {
				m_LCParticipante.Mensaje="No se encontraron participantes";
				m_LCParticipante.AutoSizeColumns();
			} else if(query.GetID()==query_agenda) {
				m_LCAgenda.Mensaje="No se encontraron actividades";
				m_LCAgenda.AutoSizeColumns();
			} else if(query.GetID()==query_desarrollo) {
				m_LCDesarrollo.Mensaje="No se encontraron temas";
				m_LCDesarrollo.AutoSizeColumns();
			} else if(query.GetID()==query_grupos) {
				m_CBGrupo.EnableWindow(m_CBGrupo.GetCount()>0);
				if(m_CBGrupo.GetCount()>0)
					m_CBGrupo.Text= m_CBGrupo.Text;
			} else if(query.GetID()==query_documentacion) {
				m_LCDocumentos.AutoSizeColumns();
				if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
					int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
					m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
					m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
				}
				m_LCDocumentos.Mensaje="No se encontraron documentos.";
			}
			break;
	}
	return 0;
}

void CActaComiteView::OnBnClickedBaddparticipante()
{
	m_LCParticipante.EditCampo(0, m_LCParticipante.AddItem("Nuevo"));
}

void CActaComiteView::OnBnClickedBdelparticipante()
{
	if(m_LCParticipante.SelectedIndex==-1)
		return;
	if(m_LCParticipante.GetItemData(m_LCParticipante.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM participantes_acta_comite_" + m_szProceso + " WHERE id='%d'", m_LCParticipante.GetItemData(m_LCParticipante.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCParticipante.DeleteItem(m_LCParticipante.SelectedIndex);
}

void CActaComiteView::OnBnClickedBaddagenda()
{
	CEditarAgendaDlg dlg;
	if(dlg.DoModal()==IDOK) {
		int pos= m_LCAgenda.AddItem(dlg.m_szActividades);
		m_LCAgenda.SetItemText(pos, 1, dlg.m_dtInicio.GetHora());
		m_LCAgenda.SetItemText(pos, 2, dlg.m_dtTerminacion.GetHora());
	}
}

void CActaComiteView::OnBnClickedBdelagenda()
{
	if(m_LCAgenda.SelectedIndex==-1)
		return;
	if(m_LCAgenda.GetItemData(m_LCAgenda.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM actividades_acta_comite_" + m_szProceso + "  WHERE id='%d'", m_LCAgenda.GetItemData(m_LCAgenda.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCAgenda.DeleteItem(m_LCAgenda.SelectedIndex);
}

void CActaComiteView::OnBnClickedBadddesarrollo()
{
	m_LCDesarrollo.EditCampo(0, m_LCDesarrollo.AddItem("Nuevo"));
}

void CActaComiteView::OnBnClickedBdeldesarrollo()
{
	if(m_LCDesarrollo.SelectedIndex==-1)
		return;
	if(m_LCDesarrollo.GetItemData(m_LCDesarrollo.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM desarrollo_acta_comite_" + m_szProceso + " WHERE id='%d'", m_LCDesarrollo.GetItemData(m_LCDesarrollo.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCDesarrollo.DeleteItem(m_LCDesarrollo.SelectedIndex);
}

void CActaComiteView::Clean() {

	m_pConector->KillQuery(query_numero, this);
	m_szCurrentID="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_EObjeto.Text="";
	m_LCParticipante.DeleteAllItems();
	m_LCAgenda.DeleteAllItems();
	m_LCDesarrollo.DeleteAllItems();
	m_ECorrectivas.Text="";;
	m_EPreventivas.Text="";
	tiempo.m_status=COleDateTime::error;
	m_DTProxima.SetTime(tiempo);
	
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}
}

void CActaComiteView::OnBnClickedCancel()
{
	Clean();
	m_CBGrupo.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_dwOldContrato=-1;
	m_dwOldGrupo=-1;
	m_ENumero.Text="";
	m_CBContrato.Text="";
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_CBContrato.SetFocus();
}

void CActaComiteView::OnBnClickedOk()
{
	CQuery query("acta_comite_" + m_szProceso);
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	CString temp;

	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "actacomite");
		return;
	}
	if(m_CBGrupo.IsWindowEnabled() && m_CBGrupo.SelectedIndex==-1) {

		SetErrorEx(&m_CBGrupo, "Por favor seleccione un grupo", 2, "actacomite");
		return;
	}

	query["fecha"]=tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]=temp;
	if(m_CBGrupo.SelectedIndex!=-1)
		temp.Format("%d", m_CBGrupo.SelectedData);	
	else temp="";
	query["tipo"]=temp;
	query["objeto"]= m_EObjeto.Text;
	query["correctivas"]=m_ECorrectivas.Text;
	query["preventivas"]= m_EPreventivas.Text;
	m_DTProxima.GetTime(tiempo);
	query["proxima"]=tiempo.GetFormatoMysql();

	if(m_szCurrentID.IsEmpty()) {
		
		CStringArray valores;
		CString grupo;
		if(m_CBGrupo.SelectedIndex==-1) {
			grupo=" AND tipo IS NULL";
		} else {
			grupo.Format(" AND tipo='%d'", m_CBGrupo.SelectedData);
		}		
		temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM acta_comite_%s WHERE contrato='%d'", m_szProceso, m_CBContrato.SelectedData);
		temp+=grupo;
		if(m_pConector->Find(temp, this, &valores)<1) {
			SetErrorEx(NULL, "Error obteniendo el consecutivo", 3, "actacomite");
			return;
		}
		query["consecutivo"]=valores[0];

		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, "Error conectando a la base de datos", 3, "actacomite");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		query["consecutivo"]= m_ENumero.Text;
		m_pConector->Query(query.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCParticipante.GetItemCount(); i++) {

		CQuery participantes("participantes_acta_comite_" + m_szProceso);	
		participantes["nombre"]=m_LCParticipante.GetItemText(i, 0);
		participantes["entidad"]= m_LCParticipante.GetItemText(i, 1);
		if(!m_LCParticipante.GetItemData(i)) {
			participantes["actacomite"]= m_szCurrentID;
			m_pConector->Query(participantes.GetInsert());
		} else {
			temp.Format("id='%d'", m_LCParticipante.GetItemData(i));
			m_pConector->Query(participantes.GetUpdate(temp));
		}
	}

	for(int i=0; i<m_LCAgenda.GetItemCount(); i++) {

		CQuery agenda("actividades_acta_comite_" + m_szProceso);
		agenda["actividad"]=m_LCAgenda.GetItemText(i, 0);
		CMyTime tiempo;
		tiempo.ParseDateTime(m_LCAgenda.GetItemText(i, 1));
		agenda["inicio"]=tiempo.Format("%H:%M:%S");
		tiempo.ParseDateTime(m_LCAgenda.GetItemText(i, 2));
		agenda["fin"]=tiempo.Format("%H:%M:%S");
		
		if(!m_LCAgenda.GetItemData(i)) {
			agenda["actacomite"]= m_szCurrentID;
			m_pConector->Query(agenda.GetInsert());
		} else {
			temp.Format("id='%d'", m_LCAgenda.GetItemData(i));
			m_pConector->Query(agenda.GetUpdate(temp));
		}
	}

	for(int i=0; i<m_LCDesarrollo.GetItemCount(); i++) {

		CQuery desarrollo("desarrollo_acta_comite_" + m_szProceso);
		desarrollo["tema"]=m_LCDesarrollo.GetItemText(i, 0);
		desarrollo["compromisos"]=m_LCDesarrollo.GetItemText(i, 1);
		desarrollo["responsable"]=m_LCDesarrollo.GetItemText(i, 2);
		CMyTime tiempo;
		tiempo.ParseDateTime(m_LCDesarrollo.GetItemText(i, 3));
		desarrollo["fechacumplimiento"]= tiempo.GetFormatoMysql();
		
		if(!m_LCDesarrollo.GetItemData(i)) {
			desarrollo["actacomite"]= m_szCurrentID;
			m_pConector->Query(desarrollo.GetInsert());
		} else {
			temp.Format("id='%d'", m_LCDesarrollo.GetItemData(i));
			m_pConector->Query(desarrollo.GetUpdate(temp));
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documento_acta_comite_" + m_szProceso);
		if(info->m_szDocumento.IsEmpty()) {
			if(temp.IsEmpty())
				continue;
		}
		ASSERT(info);
		documentos["documento"]=info->m_szDocumento;
		documentos["nombre"]=info->m_szArchivo;
		documentos["fecha"]= info->m_dtFecha.GetFormatoMysql();
		documentos["ubicacion"]= info->m_szUbicacion;
		if(info->m_szArchivo.IsEmpty()) { // limpiamos el archivo.
			documentos["archivo"]="";
			info->GetArchivo()->RemoveAll();
		}
		if(info->HasFile()) {
			if(temp.IsEmpty()) 
				documentos["acta_comite"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["acta_comite"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}

	OnBnClickedCancel();
}

void CActaComiteView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || (temp==m_szOldNumero && m_dwOldContrato==m_CBContrato.SelectedData && m_dwOldGrupo==m_CBGrupo.SelectedData )|| m_CBContrato.SelectedIndex==-1) 
		return;
	m_szOldNumero=temp;
	m_dwOldGrupo= m_CBGrupo.SelectedIndex==-1 ? 0 : m_CBGrupo.SelectedData;
	Clean();
	CQuery query("acta_comite_" + m_szProceso);

	query+="id";
	query+="fecha";
	query+="contrato";
	query+="tipo";
	query+="objeto";
	query+="correctivas";
	query+="preventivas";
	query+="proxima";

	CString grupo;

	if(m_CBGrupo.SelectedIndex==-1) {
		grupo=" AND tipo IS NULL";
	} else {
		grupo.Format(" AND tipo='%d'", m_CBGrupo.SelectedData);
	}

	temp.Format("consecutivo='" + temp + "' AND contrato='%d'", m_CBContrato.SelectedData); // este es el consecutivo
	temp+=grupo;
	m_pConector->Query(query.GetSelect(temp), query_acta, this);
	TRACE(query.GetSelect(temp) + "\n");
}

void CActaComiteView::OnNMRClickLparticipantes(NMHDR *pNMHDR, LRESULT *pResult)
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

void CActaComiteView::OnNMRClickLagenda(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 3000, "&Editar");
		menu.AppendMenu(MF_STRING, 3001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CActaComiteView::OnNMRClickLDesarrollo(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 4000, "&Editar");
		menu.AppendMenu(MF_STRING, 4001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CActaComiteView::OnDestroy()
{
	m_ENumero.Text="";
	m_CBContrato.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}

void CActaComiteView::OnEditarParticipante() {
	
	if( m_LCParticipante.SelectedIndex!=-1) {
		m_LCParticipante.EditCampo(0, m_LCParticipante.SelectedIndex);
	}
}

void CActaComiteView::OnEditarAgenda() {

	if( m_LCAgenda.SelectedIndex!=-1) {
		CEditarAgendaDlg dlg;
		int pos= m_LCAgenda.SelectedIndex;
		dlg.m_szActividades= m_LCAgenda.GetItemText(pos, 0);
		dlg.m_dtInicio.ParseDateTime(m_LCAgenda.GetItemText(pos, 1));
		dlg.m_dtTerminacion.ParseDateTime(m_LCAgenda.GetItemText(pos, 2));

		if(dlg.DoModal()==IDOK) {
			m_LCAgenda.SetItemText(pos, 0, dlg.m_szActividades);
			m_LCAgenda.SetItemText(pos, 1, dlg.m_dtInicio.GetHora());
			m_LCAgenda.SetItemText(pos, 2, dlg.m_dtTerminacion.GetHora());
		}
	}
}

void CActaComiteView::OnEditarDesarrollo() {
	if( m_LCDesarrollo.SelectedIndex!=-1) {
		m_LCDesarrollo.EditCampo(0, m_LCDesarrollo.SelectedIndex);
	}
}

void CActaComiteView::OnNMDblclkLagenda(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditarAgenda();
	*pResult = 0;
}

void CActaComiteView::OnLvnKeydownLagenda(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBdelagenda();
	*pResult = 0;
}

void CActaComiteView::OnLvnKeydownLdesarrollo(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBdeldesarrollo();
	*pResult = 0;
}

void CActaComiteView::OnLvnKeydownLparticipantes(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBdelparticipante();
	*pResult = 0;
}

void CActaComiteView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CActaComiteView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CActaComiteView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CActaComiteView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CActaComiteView::OnFileSendMailRange(UINT id) {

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


void CActaComiteView::OnCbnKillfocusCcontrato()
{
	if(m_CBContrato.SelectedIndex==-1 || m_dwOldContrato==m_CBContrato.SelectedData)
		return;
	m_dwOldContrato= m_CBContrato.SelectedData;
	m_szOldNumero="";

	m_pConector->KillQuery(query_grupos, this);
	m_CBGrupo.ResetContent(false);
	m_CBGrupo.EnableWindow(false);

	CQuery query("grupo_actas");

	query+="id";
	query+="nombre";

	CString temp;
	temp.Format("contrato='%d' AND (estado IS NULL OR estado!=-1)", m_CBContrato.SelectedData);
	m_pConector->Query(query.GetSelect(temp), query_grupos, this);

	OnCbnSelchangeCgrupo();
}

BOOL CActaComiteView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CActaComiteView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CActaComiteView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CActaComiteView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CActaComiteView::OnBnClickedBfiltrar()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "indicadores de gestion");
		return ;
	}

	CQuery query("acta_comite_" + m_szProceso);

	query["Número"]="acta_comite_" + m_szProceso + ".consecutivo";
	if(m_CBGrupo.SelectedIndex==-1) 
		query["Grupo"]="grupo_actas.nombre";
	query["Fecha"]="acta_comite_" + m_szProceso + ".fecha";
	query["Objeto"]="acta_comite_" + m_szProceso + ".objeto";

	CString temp;
	temp.Format("%d", m_CBContrato.SelectedData);
	CString grupo;
	if(m_CBGrupo.SelectedIndex!=-1) 
		grupo.Format(" AND acta_comite_" + m_szProceso + ".tipo='%d'", m_CBGrupo.SelectedData);

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("acta_comite_" + m_szProceso + ".contrato='" + temp + "'" + grupo, "LEFT JOIN grupo_actas ON (grupo_actas.id=acta_comite_" + m_szProceso + ".tipo)"), "Contrato " + m_CBContrato.Text);
	if(dlg) {

		if(m_CBGrupo.SelectedIndex==-1) {
			m_CBGrupo.Text= dlg->GetSeleccion(1);
		}
		m_szOldNumero.Empty();
		m_ENumero.Text= dlg->GetSeleccion();
		PostMessage(WM_COMMAND, MAKEWPARAM(m_ENumero.GetDlgCtrlID(), EN_KILLFOCUS), (LPARAM)m_ENumero.GetSafeHwnd());
		// OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CActaComiteView::OnCbnSelchangeCgrupo()
{
	if(m_szCurrentID.IsEmpty() && m_CBContrato.SelectedIndex!=-1) {
		CString grupo;
		if(m_CBGrupo.SelectedIndex==-1) {
			grupo=" AND tipo IS NULL";
		} else {
			grupo.Format(" AND tipo='%d'", m_CBGrupo.SelectedData);
		}
		CString temp;
		temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM acta_comite_%s WHERE contrato='%d'", m_szProceso, m_dwOldContrato);
		temp+=grupo;
		m_pConector->Query(temp, query_numero, this);
	}
}

void CActaComiteView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
			menu.AppendMenu(MF_STRING, 4000, "&Ver archivo");
		menu.AppendMenu(MF_STRING, 4001, "&Editar");
		menu.AppendMenu(MF_STRING, 4002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CActaComiteView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CActaComiteView::OnBnClickedBmasdocumentos()
{
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector);
	if(dlg) {

		CArchivosID *info= new CArchivosID();
		*info= dlg->m_pArchivo;
		int pos= m_LCDocumentos.AddItem(info->m_szDocumento);
		m_LCDocumentos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCDocumentos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCDocumentos.SetItemText(pos, 3, info->m_szUbicacion);
		m_LCDocumentos.SetItemData(pos, (DWORD_PTR) info);
		delete dlg;
	}	
}

void CActaComiteView::OnBnClickedBmenosdocumentos()
{
	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	if(m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
		temp.Format("DELETE FROM documento_acta_comite_" + m_szProceso + " WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CActaComiteView::OnVerDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documento_acta_comite_" + m_szProceso + " WHERE id='%d'", info->GetID());
		m_pConector->QueryBinary(temp, query_archivo, this);
		return;
	}
	if(!info->HasFile())
		return;
	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(info->m_szArchivo);
	if(info->SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);
}

void CActaComiteView::OnEditarDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	int pos= m_LCDocumentos.SelectedIndex;

	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(pos);
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector, info);
	if(dlg) {

		*info= dlg->m_pArchivo;
		m_LCDocumentos.SetItemText(pos, 0, info->m_szDocumento);
		m_LCDocumentos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCDocumentos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCDocumentos.SetItemText(pos, 3, info->m_szUbicacion);
		delete dlg;
	}
}
