// VerificacionDeOpcionesDeContratacionView.cpp : implementation file
//

#include "stdafx.h"
# include "PropuestasyLicitaciones.h"
#include "VerificacionDeOpcionesDeContratacionView.h"
# include "../comun/comun.h"
# include <IOFile/IOFile.h>
// CVerificacionDeOpcionesDeContratacionView
# define TAMANO_DATECTRL	100

IMPLEMENT_DYNCREATE(CVerificacionDeOpcionesDeContratacionView, CFormViewOrganizationExample17)

CVerificacionDeOpcionesDeContratacionView::CVerificacionDeOpcionesDeContratacionView()
	: CFormViewOrganizationExample17(CVerificacionDeOpcionesDeContratacionView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MP-100A","1","06/21/2010");
}

CVerificacionDeOpcionesDeContratacionView::~CVerificacionDeOpcionesDeContratacionView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CVerificacionDeOpcionesDeContratacionView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EENTIDAD, m_EEntidad);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_EMEDIOCONSULTA, m_EMedio);
	DDX_Control(pDX, IDC_CCLASE, m_CBClase);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_LFECHAS, m_LCFechas);
	DDX_Control(pDX, IDC_LINSCRIPCIONES, m_LCRUP);
	DDX_Control(pDX, IDC_LINDICES, m_LCIndices);
	DDX_Control(pDX, IDC_LREQUISITOS, m_LCExperiencia);
	DDX_Control(pDX, IDC_LPERSONAL, m_LCPersonal);
	DDX_Control(pDX, IDC_EKCONTRATACION, m_EKContratacion);
	DDX_Control(pDX, IDC_EARQK, m_EKARQ);
	DDX_Control(pDX, IDC_EKRESIDUAL, m_EKResidual);
	DDX_Control(pDX, IDC_EARQRESIDUAL, m_EKResidualARQ);
	DDX_Control(pDX, IDC_BMASFECHAS, m_BMasFechas);
	DDX_Control(pDX, IDC_BADDRUP, m_BMasRUP);
	DDX_Control(pDX, IDC_BMASINDICES, m_BMasIndices);
	DDX_Control(pDX, IDC_BMASREQUISITOS, m_BMasExperiencia);
	DDX_Control(pDX, IDC_BMASPERSONAL, m_BMasPersonal);
	DDX_Control(pDX, IDC_BMENOSPERSONAL, m_BMenosPersonal);
	DDX_Control(pDX, IDC_BMENOSREQUISITOS, m_BMenosExperiencia);
	DDX_Control(pDX, IDC_BMENOSINDICES, m_BMenosIndices);
	DDX_Control(pDX, IDC_BMENOSRUP, m_BMenosRUP);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_SDATOSBASICOS, m_SDatosBasicos);
	DDX_Control(pDX, IDC_SVERIFICACION, m_SVerificaciones);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMASDOCUMENTOS, m_BMasDocumentos);
	DDX_Control(pDX, IDC_BMENOSDOCUMENTOS, m_BMenosDocumentos);
}

BEGIN_MESSAGE_MAP(CVerificacionDeOpcionesDeContratacionView, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CVerificacionDeOpcionesDeContratacionView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LFECHAS, &CVerificacionDeOpcionesDeContratacionView::OnNMRClickLfechas)
	ON_NOTIFY(NM_RCLICK, IDC_LINSCRIPCIONES, &CVerificacionDeOpcionesDeContratacionView::OnNMRClickLinscripciones)
	ON_NOTIFY(NM_RCLICK, IDC_LINDICES, &CVerificacionDeOpcionesDeContratacionView::OnNMRClickLindices)
	ON_NOTIFY(NM_RCLICK, IDC_LREQUISITOS, &CVerificacionDeOpcionesDeContratacionView::OnNMRClickLrequisitos)
	ON_NOTIFY(NM_RCLICK, IDC_LPERSONAL, &CVerificacionDeOpcionesDeContratacionView::OnNMRClickLpersonal)
	ON_BN_CLICKED(IDC_BMASFECHAS, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasfechas)
	ON_BN_CLICKED(IDC_BMENOSFECHAS, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosfechas)
	ON_BN_CLICKED(IDC_BADDRUP, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBaddrup)
	ON_BN_CLICKED(IDC_BMENOSRUP, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosrup)
	ON_BN_CLICKED(IDC_BMASINDICES, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasindices)
	ON_BN_CLICKED(IDC_BMENOSINDICES, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosindices)
	ON_BN_CLICKED(IDC_BMASREQUISITOS, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasrequisitos)
	ON_BN_CLICKED(IDC_BMENOSREQUISITOS, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosrequisitos)
	ON_BN_CLICKED(IDC_BMASPERSONAL, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmaspersonal)
	ON_BN_CLICKED(IDC_BMENOSPERSONAL, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenospersonal)
	ON_BN_CLICKED(IDCANCEL, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedOk)
	ON_WM_DESTROY()
	ON_COMMAND(2001, OnBnClickedBmenosfechas)
	ON_COMMAND(3001, OnBnClickedBmenosrup)
	ON_COMMAND(4001, OnBnClickedBmenosindices)
	ON_COMMAND(5001, OnBnClickedBmenosrequisitos)
	ON_COMMAND(6001, OnBnClickedBmenospersonal)
	ON_COMMAND(2000,OnEditarFechas)
	ON_COMMAND(3000,OnEditarRUP)
	ON_COMMAND(4000,OnEditarIndices)
	ON_COMMAND(5000,OnEditarExperiencia)
	ON_COMMAND(6000,OnEditarPersonal)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BFILTRAR, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBfiltrar)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LFECHAS, &CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLfechas)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LINDICES, &CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLindices)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LINSCRIPCIONES, &CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLinscripciones)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPERSONAL, &CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLpersonal)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LREQUISITOS, &CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLrequisitos)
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
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CVerificacionDeOpcionesDeContratacionView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CVerificacionDeOpcionesDeContratacionView::OnNMDblclkLdocumentos)
	ON_BN_CLICKED(IDC_BMASDOCUMENTOS, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasdocumentos)
	ON_BN_CLICKED(IDC_BMENOSDOCUMENTOS, &CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosdocumentos)
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenosdocumentos)
END_MESSAGE_MAP()

// CVerificacionDeOpcionesDeContratacionView diagnostics

#ifdef _DEBUG
void CVerificacionDeOpcionesDeContratacionView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CVerificacionDeOpcionesDeContratacionView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CVerificacionDeOpcionesDeContratacionView message handlers
void CVerificacionDeOpcionesDeContratacionView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());

	GetDocument()->SetTitle("Verificación de opciones de contratación");
	m_EObjeto.InitMultiline();
	m_EObservaciones.InitMultiline();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCFechas.Init();
	m_LCFechas.SetEdit(m_LCFechas.AddColumn("Etapa del proceso"));
	m_LCFechas.SetDateTimePicker(m_LCFechas.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora));
	m_LCFechas.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCFechas.AutoSizeColumns();
	m_LCFechas.Mensaje="No hay Fechas";

	m_LCRUP.SetEdit(m_LCRUP.AddColumn("Actividad", CListCtrlXP::tipocol_numero), CListCtrlXP::tipocol_numero);
	m_LCRUP.SetEdit(m_LCRUP.AddColumn("Especialidad", CListCtrlXP::tipocol_numero), CListCtrlXP::tipocol_numero);
	m_LCRUP.SetEdit(m_LCRUP.AddColumn("Cumple"));
	m_LCRUP.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCRUP.AutoSizeColumns();
	m_LCRUP.Mensaje="No hay inscripciones";

	m_LCIndices.SetEdit(m_LCIndices.AddColumn("Solicitado"));
	m_LCIndices.SetEdit(m_LCIndices.AddColumn("Valor"));
	m_LCIndices.SetEdit(m_LCIndices.AddColumn("Estado Financiero Obra"));
	m_LCIndices.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCIndices.AutoSizeColumns();
	m_LCIndices.Mensaje="No hay indices";

	m_LCExperiencia.SetEdit(m_LCExperiencia.AddColumn("Requisito", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)) , CListCtrlXP::tipocol_textomultiline);
	m_LCExperiencia.SetEdit(m_LCExperiencia.AddColumn("Cumple"));
	m_LCExperiencia.SetEdit(m_LCExperiencia.AddColumn("Observaciones", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCExperiencia.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCExperiencia.AutoSizeColumns();
	m_LCExperiencia.Mensaje="No hay experiencias";


	m_LCPersonal.SetEdit(m_LCPersonal.AddColumn("Cargo"));
	m_LCPersonal.SetEdit(m_LCPersonal.AddColumn("Profesión y experiencia", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCPersonal.SetEdit(m_LCPersonal.AddColumn("Nombre"));
	m_LCPersonal.SetEdit(m_LCPersonal.AddColumn("Observaciones", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200)), CListCtrlXP::tipocol_textomultiline);
	m_LCPersonal.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCPersonal.AutoSizeColumns();
	m_LCPersonal.Mensaje="No hay personal";


	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
	m_LCDocumentos.AddColumn("Ubicación");

	m_LCDocumentos.Mensaje="No hay documentos";

	m_LCDocumentos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}


	m_LCExperiencia.Init();
	m_LCPersonal.Init();

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=21 AND (szReservado IS NULL OR szReservado!=-1)"), query_clases, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));

	OnBnClickedCancel();
}

void CVerificacionDeOpcionesDeContratacionView::OnDestroy()
{
	m_ENumero.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}

void CVerificacionDeOpcionesDeContratacionView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EEntidad.Text="";
	m_EValor.Text="";
	m_EMedio.Text="";
	m_CBClase.Text="";
	m_EObjeto.Text="";
	m_LCFechas.DeleteAllItems();
	m_LCRUP.DeleteAllItems();
	m_LCIndices.DeleteAllItems();
	m_LCExperiencia.DeleteAllItems();
	m_LCPersonal.DeleteAllItems();
	m_EKContratacion.Text="";
	m_EKARQ.Text="";
	m_EKResidual.Text="";
	m_EKResidualARQ.Text="";
	m_EObservaciones.Text="";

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

LRESULT CVerificacionDeOpcionesDeContratacionView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_clases) {
				m_CBClase.SetItemData(m_CBClase.AddString(query["nombre"]),atoi(query["id"]));
			} else if(query.GetID()==query_verificacion) {
				
				m_szCurrentID= m_szCurrentNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EEntidad.Text=query["entidad"];
				m_EValor.SetNumero(query["valor"]);
				m_EMedio.Text=query["medio"];
				m_CBClase.SelectedData= atoi(query["clase"]);
				m_EObjeto.Text=query["objeto"];
				m_EKContratacion.SetNumero(query["kcontratacion"]);
				m_EKARQ.SetNumero(query["karq"]);
				m_EKResidual.SetNumero(query["kresidual"]);
				m_EKResidualARQ.SetNumero(query["kresidualarq"]);
				m_EObservaciones.Text=query["observaciones"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				CString temp;
				temp.Format("'%s'", m_szCurrentID);

				CQuery fechas("fechas_verifiacion_opciones_contratacion");
				fechas+="id";
				fechas+="etapa";
				fechas+="fecha";
				m_LCFechas.Mensaje="Cargando fechas";
				m_pConector->Query(fechas.GetSelect("verificacion=" + temp), query_fechas, this);

				CQuery rup("rup_verifiacion_opciones_contratacion");
				rup+="id";
				rup+="actividad";
				rup+="especialidad";
				rup+="cumple";
				m_LCRUP.Mensaje="Cargando incripciones";
				m_pConector->Query(rup.GetSelect("verificacion=" + temp), query_rup, this);

				CQuery indices("indices_verifiacion_opciones_contratacion");
				indices+="id";
				indices+="solicitado";
				indices+="valor";
				indices+="estados";
				m_LCIndices.Mensaje="Cargando indices";
				m_pConector->Query(indices.GetSelect("verificacion=" + temp), query_indices, this);

				CQuery experiencia("experiencia_verifiacion_opciones_contratacion");
				experiencia+="id";
				experiencia+="requisito";
				experiencia+="cumple";
				experiencia+="observaciones";
				m_LCExperiencia.Mensaje="Cargando experiencia";
				m_pConector->Query(experiencia.GetSelect("verificacion=" + temp), query_experiencia, this);

				CQuery personal("personal_verifiacion_opciones_contratacion");
				personal+="id";
				personal+="cargo";
				personal+="profesion";
				personal+="nombre";
				personal+="observaciones";
				m_LCPersonal.Mensaje="Cargando personal";
				m_pConector->Query(personal.GetSelect("verificacion=" + temp), query_personal, this);


				CQuery documentos("documento_verificacion_opciones_contratacion");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("verificacion='" +  m_szCurrentID + "'"), query_documentacion, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_fechas) {

				int pos= m_LCFechas.AddItem(query["etapa"]);
				m_LCFechas.SetItemData(pos, atoi(query["id"]));
				m_LCFechas.SetItemText(pos, 1, query["fecha"]);
			} else if(query.GetID()==query_rup) {

				int pos= m_LCRUP.AddItem(query["actividad"]);
				m_LCRUP.SetItemText(pos, 1, query["especialidad"]);
				m_LCRUP.SetItemText(pos, 2, query["cumple"]);
				m_LCRUP.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_indices) {
				
				int pos= m_LCIndices.AddItem(query["solicitado"]);
				m_LCIndices.SetItemText(pos, 1, query["valor"]);
				m_LCIndices.SetItemText(pos, 2, query["estados"]);
				m_LCIndices.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_experiencia) {
				
				int pos= m_LCExperiencia.AddItem(query["requisito"]);
				m_LCExperiencia.SetItemText(pos, 1, query["cumple"]);
				m_LCExperiencia.SetItemText(pos, 2, query["observaciones"]);
				m_LCExperiencia.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_personal) {

				int pos= m_LCPersonal.AddItem(query["cargo"]);
				m_LCPersonal.SetItemText(pos, 1, query["profesion"]);
				m_LCPersonal.SetItemText(pos, 2, query["nombre"]);
				m_LCPersonal.SetItemText(pos, 3, query["observaciones"]);
				m_LCPersonal.SetItemData(pos, atoi(query["id"]));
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
			}  else if(query.GetID()==query_file) {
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
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_fechas) {

				m_LCFechas.AutoSizeColumns();
				m_LCFechas.Mensaje="No hay fechas";
			} else if(query.GetID()==query_rup) {

				m_LCRUP.AutoSizeColumns();
				m_LCRUP.Mensaje="No hay inscripciones";
			} else if(query.GetID()==query_indices) {

				m_LCIndices.AutoSizeColumns();
				m_LCIndices.Mensaje="No hay indices";
			} else if(query.GetID()==query_experiencia) {

				m_LCExperiencia.AutoSizeColumns();
				m_LCExperiencia.Mensaje="No hay experiencias";
			} else if(query.GetID()==query_personal) {

				m_LCPersonal.AutoSizeColumns();
				m_LCPersonal.Mensaje="No hay personal";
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

void CVerificacionDeOpcionesDeContratacionView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("verificacion_opciones_contratacion");

	query+="fecha";
	query+="entidad";
	query+="valor";
	query+="medio";
	query+="clase";
	query+="objeto";
	query+="kcontratacion";
	query+="karq";
	query+="kresidual";
	query+="kresidualarq";
	query+="observaciones";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_verificacion, this);
}

void CVerificacionDeOpcionesDeContratacionView::OnNMRClickLfechas(NMHDR *pNMHDR, LRESULT *pResult)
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

void CVerificacionDeOpcionesDeContratacionView::OnNMRClickLinscripciones(NMHDR *pNMHDR, LRESULT *pResult)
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

void CVerificacionDeOpcionesDeContratacionView::OnNMRClickLindices(NMHDR *pNMHDR, LRESULT *pResult)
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

void CVerificacionDeOpcionesDeContratacionView::OnNMRClickLrequisitos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 5000, "&Editar");
		menu.AppendMenu(MF_STRING, 5001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnNMRClickLpersonal(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 6000, "&Editar");
		menu.AppendMenu(MF_STRING, 6001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasfechas()
{
	m_LCFechas.EditCampo(0, m_LCFechas.AddItem(""));
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosfechas()
{
	if(m_LCFechas.SelectedIndex==-1)
		return;
	if(m_LCFechas.GetItemData(m_LCFechas.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM fechas_verifiacion_opciones_contratacion WHERE id='%d'", m_LCFechas.GetItemData(m_LCFechas.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCFechas.DeleteItem(m_LCFechas.SelectedIndex);
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBaddrup()
{
	m_LCRUP.EditCampo(0, m_LCRUP.AddItem(""));
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosrup()
{
	if(m_LCRUP.SelectedIndex==-1)
		return;
	if(m_LCRUP.GetItemData(m_LCRUP.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM rup_verifiacion_opciones_contratacion WHERE id='%d'", m_LCRUP.GetItemData(m_LCRUP.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCRUP.DeleteItem(m_LCRUP.SelectedIndex);
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasindices()
{
	m_LCIndices.EditCampo(0, m_LCIndices.AddItem(""));
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosindices()
{
	if(m_LCIndices.SelectedIndex==-1)
		return;
	if(m_LCIndices.GetItemData(m_LCIndices.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM indices_verifiacion_opciones_contratacion WHERE id='%d'", m_LCIndices.GetItemData(m_LCIndices.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCIndices.DeleteItem(m_LCIndices.SelectedIndex);
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasrequisitos()
{
	m_LCExperiencia.EditCampo(0, m_LCExperiencia.AddItem(""));
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosrequisitos()
{
	if(m_LCExperiencia.SelectedIndex==-1)
		return;
	if(m_LCExperiencia.GetItemData(m_LCExperiencia.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM experiencia_verifiacion_opciones_contratacion WHERE id='%d'", m_LCExperiencia.GetItemData(m_LCExperiencia.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCExperiencia.DeleteItem(m_LCExperiencia.SelectedIndex);
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmaspersonal()
{
	m_LCPersonal.EditCampo(0, m_LCPersonal.AddItem(""));
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenospersonal()
{
	if(m_LCPersonal.SelectedIndex==-1)
		return;
	if(m_LCPersonal.GetItemData(m_LCPersonal.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM personal_verifiacion_opciones_contratacion WHERE id='%d'", m_LCPersonal.GetItemData(m_LCPersonal.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCPersonal.DeleteItem(m_LCPersonal.SelectedIndex);
}

void CVerificacionDeOpcionesDeContratacionView::OnEditarFechas() {

	int pos= m_LCFechas.SelectedIndex;
	if(pos==-1)
		return;
	m_LCFechas.EditCampo(0, pos);
}

void CVerificacionDeOpcionesDeContratacionView::OnEditarRUP()  {

	int pos= m_LCRUP.SelectedIndex;
	if(pos==-1)
		return;
	m_LCRUP.EditCampo(0, pos);
}

void CVerificacionDeOpcionesDeContratacionView::OnEditarIndices() {

	int pos= m_LCIndices.SelectedIndex;
	if(pos==-1)
		return;
	m_LCIndices.EditCampo(0, pos);
}

void CVerificacionDeOpcionesDeContratacionView::OnEditarExperiencia() {

	int pos= m_LCExperiencia.SelectedIndex;
	if(pos==-1)
		return;
	m_LCExperiencia.EditCampo(0, pos);
}

void CVerificacionDeOpcionesDeContratacionView::OnEditarPersonal() {

	int pos= m_LCPersonal.SelectedIndex;
	if(pos==-1)
		return;
	m_LCPersonal.EditCampo(0, pos);
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM verificacion_opciones_contratacion", query_numero, this);
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedOk()
{
	CQuery query("verificacion_opciones_contratacion");
	CMyTime tiempo;
	CString temp;

	if(m_CBClase.SelectedIndex==-1) {
		SetErrorEx(&m_CBClase, "Por favor seleccione una clase", 2, "CVerificacionDeOpcionesDeContratacionView");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();

	query["entidad"]= m_EEntidad.Text;
	query["valor"]= m_EValor.GetNumero();
	query["medio"]= m_EMedio.Text;
	temp.Format("%d", m_CBClase.SelectedData);
	query["clase"]=temp;
	query["objeto"]= m_EObjeto.Text;
	query["kcontratacion"]= m_EKContratacion.GetNumero();
	query["karq"]= m_EKARQ.GetNumero();
	query["kresidual"]= m_EKResidual.GetNumero();
	query["kresidualarq"]= m_EKResidualARQ.GetNumero();
	query["observaciones"]= m_EObservaciones.Text;
	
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

	for(int i=0; i<m_LCFechas.GetItemCount(); i++) {

		CQuery temporal("fechas_verifiacion_opciones_contratacion");
		temporal["etapa"]=m_LCFechas.GetItemText(i, 0);
		tiempo.ParseDateTime(m_LCFechas.GetItemText(i, 1));
		temporal["fecha"]=tiempo.GetFormatoMysql();

		if(m_LCFechas.GetItemData(i)) {
			temp.Format("id='%d'", m_LCFechas.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["verificacion"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCRUP.GetItemCount(); i++) {

		CQuery temporal("rup_verifiacion_opciones_contratacion");
		temporal["actividad"]=m_LCRUP.GetItemText(i, 0);
		temporal["especialidad"]=m_LCRUP.GetItemText(i, 1);
		temporal["cumple"]=m_LCRUP.GetItemText(i, 2);

		if(m_LCRUP.GetItemData(i)) {
			temp.Format("id='%d'", m_LCRUP.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["verificacion"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCIndices.GetItemCount(); i++) {

		CQuery temporal("indices_verifiacion_opciones_contratacion");
		temporal["solicitado"]=m_LCIndices.GetItemText(i, 0);
		temporal["valor"]=m_LCIndices.GetItemText(i, 1);
		temporal["estados"]=m_LCIndices.GetItemText(i, 2);

		if(m_LCIndices.GetItemData(i)) {
			temp.Format("id='%d'", m_LCIndices.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["verificacion"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCExperiencia.GetItemCount(); i++) {

		CQuery temporal("experiencia_verifiacion_opciones_contratacion");
		temporal["requisito"]=m_LCExperiencia.GetItemText(i, 0);
		temporal["cumple"]=m_LCExperiencia.GetItemText(i, 1);
		temporal["observaciones"]=m_LCExperiencia.GetItemText(i, 2);

		if(m_LCExperiencia.GetItemData(i)) {
			temp.Format("id='%d'", m_LCExperiencia.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["verificacion"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCPersonal.GetItemCount(); i++) {

		CQuery temporal("personal_verifiacion_opciones_contratacion");
		temporal["cargo"]=m_LCPersonal.GetItemText(i, 0);
		temporal["profesion"]=m_LCPersonal.GetItemText(i, 1);
		temporal["nombre"]=m_LCPersonal.GetItemText(i, 2);
		temporal["observaciones"]=m_LCPersonal.GetItemText(i, 3);

		if(m_LCPersonal.GetItemData(i)) {
			temp.Format("id='%d'", m_LCPersonal.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["verificacion"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documento_verificacion_opciones_contratacion");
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
				documentos["verificacion"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["verificacion"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}
	m_pConector->Query("COMMIT;");

	OnBnClickedCancel();
}


void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBfiltrar()
{
	if(m_EEntidad.Text.IsEmpty()) {
		SetErrorEx(&m_EEntidad, "Por favor ingrese una entidad", 2, "verificacionopcionescontratacion");
		return ;
	}
	CQuery query("verificacion_opciones_contratacion");

	query["Número"]="id";
	query["Entidad"]="entidad";
	query["Fecha"]="DATE_FORMAT(fecha, '%d/%m/%Y')";

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("entidad LIKE '%" + m_EEntidad.Text + "%'"), "Entidad " + m_EEntidad.Text);
	if(dlg) {
		m_szCurrentNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLfechas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosfechas();
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLindices(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosindices();
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLinscripciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosrup();
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLpersonal(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenospersonal();
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnLvnKeydownLrequisitos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosrequisitos();
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CVerificacionDeOpcionesDeContratacionView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CVerificacionDeOpcionesDeContratacionView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CVerificacionDeOpcionesDeContratacionView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CVerificacionDeOpcionesDeContratacionView::OnFileSendMailRange(UINT id) {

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


BOOL CVerificacionDeOpcionesDeContratacionView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CVerificacionDeOpcionesDeContratacionView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CVerificacionDeOpcionesDeContratacionView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CVerificacionDeOpcionesDeContratacionView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CVerificacionDeOpcionesDeContratacionView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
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

void CVerificacionDeOpcionesDeContratacionView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmasdocumentos()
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

void CVerificacionDeOpcionesDeContratacionView::OnBnClickedBmenosdocumentos()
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
		temp.Format("DELETE FROM documento_verificacion_opciones_contratacion WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CVerificacionDeOpcionesDeContratacionView::OnVerDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documento_verificacion_opciones_contratacion WHERE id='%d'", info->GetID());
		m_pConector->QueryBinary(temp, query_file, this);
		return;
	}
	if(!info->HasFile())
		return;
	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(info->m_szArchivo);
	if(info->SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);
}

void CVerificacionDeOpcionesDeContratacionView::OnEditarDocumento() {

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