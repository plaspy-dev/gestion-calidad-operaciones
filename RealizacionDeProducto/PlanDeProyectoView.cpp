// PlanDeProyectoView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
#include "PlanDeProyectoView.h"
# include "../comun/comun.h"
# define TAMANO_DATECTRL	100
// CPlanDeProyectoView

IMPLEMENT_DYNCREATE(CPlanDeProyectoView, CFormViewOrganizationExample17)

CPlanDeProyectoView::CPlanDeProyectoView() : CFormViewOrganizationExample17(CPlanDeProyectoView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MP-103","2","08/03/2010");
}

CPlanDeProyectoView::~CPlanDeProyectoView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CPlanDeProyectoView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltro);
	DDX_Control(pDX, IDC_DFECHA, m_DTFEcha);
	DDX_Control(pDX, IDC_ECONTRATANTE, m_EContratante);
	DDX_Control(pDX, IDC_EGERENTE, m_EGerente);
	DDX_Control(pDX, IDC_ECORDINADOR, m_ECoordinador);
	DDX_Control(pDX, IDC_EJUSTIFICACION, m_EJustificacion);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_EDescripcion);
	DDX_Control(pDX, IDC_EPRODUCTOS, m_EProductos);
	DDX_Control(pDX, IDC_ECRITERIOS, m_ECriterios);
	DDX_Control(pDX, IDC_ERIESGOS, m_ERiesgos);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LOBJETIVOS, m_LCObjetivos);
	DDX_Control(pDX, IDC_LHITOS, m_LCHitos);
	DDX_Control(pDX, IDC_LPRESUPUESTO, m_LCPresupuesto);
	DDX_Control(pDX, IDC_LAUTORIDAD, m_LCAutoridad);
	DDX_Control(pDX, IDC_BMASOBJETIVOS, m_BMasObjetivos);
	DDX_Control(pDX, IDC_BMASHITOS, m_BMasHitos);
	DDX_Control(pDX, IDC_BMASPRESUPUESTO, m_BMasPresupuesto);
	DDX_Control(pDX, IDC_BMASAUTORIDAD, m_BMasAutoridad);
	DDX_Control(pDX, IDC_BMENOSOBJETIVOS, m_BMenosObjetivos);
	DDX_Control(pDX, IDC_BMENOSHITOS, m_BMenosHitos);
	DDX_Control(pDX, IDC_BMENOSPRESUPUESTO, m_BMenosPresupuesto);
	DDX_Control(pDX, IDC_BMENOSAUTORIDAD, m_BMenosAutoridad);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMASDOCUMENTOS, m_BMasDocumentos);
	DDX_Control(pDX, IDC_BMENOSDOCUMENTOS, m_BMenosDocumentos);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
}

BEGIN_MESSAGE_MAP(CPlanDeProyectoView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDC_BIR, &CPlanDeProyectoView::OnBnClickedBir)
	ON_BN_CLICKED(IDC_BFILTRO, &CPlanDeProyectoView::OnBnClickedBfiltro)
	ON_BN_CLICKED(IDOK, &CPlanDeProyectoView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CPlanDeProyectoView::OnBnClickedCancel)
	ON_WM_DESTROY()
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
	ON_NOTIFY(LVN_KEYDOWN, IDC_LOBJETIVOS, &CPlanDeProyectoView::OnLvnKeydownLobjetivos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LHITOS, &CPlanDeProyectoView::OnLvnKeydownLhitos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPRESUPUESTO, &CPlanDeProyectoView::OnLvnKeydownLpresupuesto)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LAUTORIDAD, &CPlanDeProyectoView::OnLvnKeydownLautoridad)
	ON_NOTIFY(NM_RCLICK, IDC_LOBJETIVOS, &CPlanDeProyectoView::OnNMRClickLobjetivos)
	ON_NOTIFY(NM_RCLICK, IDC_LHITOS, &CPlanDeProyectoView::OnNMRClickLhitos)
	ON_NOTIFY(NM_RCLICK, IDC_LPRESUPUESTO, &CPlanDeProyectoView::OnNMRClickLpresupuesto)
	ON_NOTIFY(NM_RCLICK, IDC_LAUTORIDAD, &CPlanDeProyectoView::OnNMRClickLautoridad)
	ON_BN_CLICKED(IDC_BMASOBJETIVOS, &CPlanDeProyectoView::OnBnClickedBmasobjetivos)
	ON_BN_CLICKED(IDC_BMASHITOS, &CPlanDeProyectoView::OnBnClickedBmashitos)
	ON_BN_CLICKED(IDC_BMASPRESUPUESTO, &CPlanDeProyectoView::OnBnClickedBmaspresupuesto)
	ON_BN_CLICKED(IDC_BMASAUTORIDAD, &CPlanDeProyectoView::OnBnClickedBmasautoridad)
	ON_BN_CLICKED(IDC_BMENOSOBJETIVOS, &CPlanDeProyectoView::OnBnClickedBmenosobjetivos)
	ON_BN_CLICKED(IDC_BMENOSHITOS, &CPlanDeProyectoView::OnBnClickedBmenoshitos)
	ON_BN_CLICKED(IDC_BMENOSPRESUPUESTO, &CPlanDeProyectoView::OnBnClickedBmenospresupuesto)
	ON_BN_CLICKED(IDC_BMENOSAUTORIDAD, &CPlanDeProyectoView::OnBnClickedBmenosautoridad)
	ON_COMMAND(2001, OnEditarObjetivos)
	ON_COMMAND(3001, OnEditarHitos)
	ON_COMMAND(4001, OnEditarPresupuesto)
	ON_COMMAND(5001, OnEditarAutoridad)
	ON_COMMAND(2002, OnBnClickedBmenosobjetivos)
	ON_COMMAND(3002, OnBnClickedBmenoshitos)
	ON_COMMAND(4002, OnBnClickedBmenospresupuesto)
	ON_COMMAND(5002, OnBnClickedBmenosautoridad)
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CPlanDeProyectoView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CPlanDeProyectoView::OnNMDblclkLdocumentos)
	ON_BN_CLICKED(IDC_BMASDOCUMENTOS, &CPlanDeProyectoView::OnBnClickedBmasdocumentos)
	ON_BN_CLICKED(IDC_BMENOSDOCUMENTOS, &CPlanDeProyectoView::OnBnClickedBmenosdocumentos)
	ON_COMMAND(6000, OnVerDocumento)
	ON_COMMAND(6001, OnEditarDocumento)
	ON_COMMAND(6002, OnBnClickedBmenosdocumentos)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_CBN_KILLFOCUS(IDC_CCONTRATO, &CPlanDeProyectoView::OnCbnKillfocusCcontrato)
END_MESSAGE_MAP()


// Diagnósticos de CPlanDeProyectoView

#ifdef _DEBUG
void CPlanDeProyectoView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CPlanDeProyectoView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CPlanDeProyectoView

void CPlanDeProyectoView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Plan de proyecto");

	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());

	m_ENombre.InitMultiline();
	m_EContratante.InitMultiline();
	m_EGerente.InitMultiline();
	m_ECoordinador.InitMultiline();
	m_EJustificacion.InitMultiline();
	m_EDescripcion.InitMultiline();
	m_EProductos.InitMultiline();
	m_ECriterios.InitMultiline();
	m_ERiesgos.InitMultiline();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCObjetivos.SetEdit(m_LCObjetivos.AddColumn("Tipo"));
	m_LCObjetivos.SetEdit(m_LCObjetivos.AddColumn("Objetivo", CListCtrlXP::tipocol_textomultiline, 300), CListCtrlXP::tipocol_textomultiline);
	m_LCObjetivos.SetEdit(m_LCObjetivos.AddColumn("Criterios de éxito", CListCtrlXP::tipocol_textomultiline, 300), CListCtrlXP::tipocol_textomultiline);
	m_LCObjetivos.SetEdit(m_LCObjetivos.AddColumn("Persona que aprueba", CListCtrlXP::tipocol_textomultiline, 300), CListCtrlXP::tipocol_textomultiline);
	m_LCObjetivos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCObjetivos.Init();
	m_LCObjetivos.AutoSizeColumns();
	m_LCObjetivos.Mensaje="No hay objetivos";

	m_LCHitos.SetEdit(m_LCHitos.AddColumn("Resumen"));
	m_LCHitos.SetDateTimePicker(m_LCHitos.AddColumn("Fecha vencimiento", CListCtrlXP::tipocol_fechahora), true);
	m_LCHitos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCHitos.Init();
	m_LCHitos.AutoSizeColumns();
	m_LCHitos.Mensaje="No hay hitos";

	if(m_LCHitos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCHitos.GetColumnWidth(1)-(TAMANO_DATECTRL-m_LCHitos.GetColumnWidth(2));
		m_LCHitos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCHitos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Presupuesto"));
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("valor"));
	m_LCPresupuesto.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCPresupuesto.Init();
	m_LCPresupuesto.AutoSizeColumns();
	m_LCPresupuesto.Mensaje="No hay presupuestos";

	m_LCAutoridad.SetEdit(m_LCAutoridad.AddColumn("Tipo"));
	m_LCAutoridad.SetEdit(m_LCAutoridad.AddColumn("Nivel de autoridad", CListCtrlXP::tipocol_textomultiline, 300), CListCtrlXP::tipocol_textomultiline);
	m_LCAutoridad.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCAutoridad.Init();
	m_LCAutoridad.AutoSizeColumns();
	m_LCAutoridad.Mensaje="No hay niveles de autoridad";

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

	CQuery shared("shared");

	shared+="nombre";

	m_pConector->Query(shared.GetSelect("nReservado=32 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedobjetivos, this);
	m_pConector->Query(shared.GetSelect("nReservado=33 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedhitos, this);
	m_pConector->Query(shared.GetSelect("nReservado=34 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedpresupuesto, this);
	m_pConector->Query(shared.GetSelect("nReservado=35 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedautoridad, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnUpdateContratos(0,0);
	OnBnClickedCancel();
}

LRESULT CPlanDeProyectoView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CPlanDeProyectoView::Clean() {

	m_szCurrentID="";
	m_ENombre.Text="";
	m_DTFEcha.SetTime(CMyTime(true));
	m_EContratante.Text="";
	m_EGerente.Text="";
	m_ECoordinador.Text="";
	m_EJustificacion.Text="";
	m_EDescripcion.Text="";
	m_EProductos.Text="";
	m_ECriterios.Text="";
	m_ERiesgos.Text="";
	m_LCObjetivos.DeleteAllItems();
	m_LCHitos.DeleteAllItems();
	m_LCPresupuesto.DeleteAllItems();
	m_LCAutoridad.DeleteAllItems();

	for(int i=0; i<m_saPresupuesto.GetCount(); i++)
		m_LCPresupuesto.AddItem(m_saPresupuesto[i]);

	for(int i=0; i<m_saHitos.GetCount(); i++)
		m_LCHitos.AddItem(m_saHitos[i]);

	for(int i=0; i<m_saObjetivos.GetCount(); i++)
		m_LCObjetivos.AddItem(m_saObjetivos[i]);

	for(int i=0; i<m_saAutoridad.GetCount(); i++)
		m_LCAutoridad.AddItem(m_saAutoridad[i]);

	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	m_LCDocumentos.AutoSizeColumns();
	m_LCHitos.AutoSizeColumns();
	
	if(m_LCHitos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCHitos.GetColumnWidth(1)-(TAMANO_DATECTRL-m_LCHitos.GetColumnWidth(2));
		m_LCHitos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCHitos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}
}

void CPlanDeProyectoView::OnBnClickedBir()
{
	
}

void CPlanDeProyectoView::OnBnClickedBfiltro()
{
	if(m_ENombre.Text.IsEmpty()) {
		SetError("Por favor ingrese un nombre",&m_ENombre, 2);
		return ;
	}

	CQuery query("plan_proyecto");

	query["Número"]="id";
	query["Fecha"]="DATE_FORMAT(fecha, '%d/%m/%Y')";
	query["Nombre"]="nombre";

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("nombre LIKE '%" + m_ENombre.Text + "%'"), "Nombre " + m_ENombre.Text);
	if(dlg) {
		m_szCurrentNumero="";
		m_CBContrato.SelectedData= atoi(dlg->GetSeleccion());
		OnCbnKillfocusCcontrato();
		delete dlg;
	}
}

void CPlanDeProyectoView::OnBnClickedOk()
{
	CQuery query("plan_proyecto");
	CMyTime tiempo;
	CString temp;

	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato.", &m_CBContrato, 2);
		return;
	}

	if(m_ENombre.Text.IsEmpty()) {
		SetError("Por favor ingrese un nombre de proyecto.", &m_ENombre, 2);
		return;
	}

	if(m_EContratante.Text.IsEmpty()) {
		SetError("Por favor ingrese un contratante.", &m_EContratante, 2);
		return;
	}

	if(m_EDescripcion.Text.IsEmpty()) {
		SetError("Por favor ingrese una descripción.", &m_EDescripcion, 2);
		return;
	}


	m_DTFEcha.GetTime(tiempo);

	query["fecha"]= tiempo.GetFormatoMysql();
	query["nombre"]= m_ENombre.Text;
	query["contratante"]= m_EContratante.Text;
	query["gerente"]= m_EGerente.Text;
	query["coordinador"]= m_ECoordinador.Text;
	query["justificacion"]= m_EJustificacion.Text;
	query["descripcion"]= m_EDescripcion.Text;
	query["productos"]= m_EProductos.Text;
	query["criterios"]= m_ECriterios.Text;
	query["riesgos"]= m_ERiesgos.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		temp.Format("%d", m_CBContrato.SelectedData);
		query["id"]= temp;

		if(m_pConector->QueryModal(query.GetInsert())<0) {
			m_pConector->Query("ROLLBACK;");
			return ;
		}
		m_szCurrentID=temp;
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCObjetivos.GetItemCount(); i++) {
		
		CQuery objetivos("plan_proyecto_objetivos");
		objetivos["tipo"]=m_LCObjetivos.GetItemText(i, 0);
		objetivos["alcance"]=m_LCObjetivos.GetItemText(i, 1);
		objetivos["criterios"]=m_LCObjetivos.GetItemText(i, 2);
		objetivos["aprueba"]=m_LCObjetivos.GetItemText(i, 3);

		if(m_LCObjetivos.GetItemData(i)) {
			temp.Format("id='%d'", m_LCObjetivos.GetItemData(i));
			m_pConector->Query(objetivos.GetUpdate(temp));
		} else {
			objetivos["plan_proyecto"]= m_szCurrentID;
			m_pConector->Query(objetivos.GetInsert());
		}
	}

	for(int i=0; i<m_LCHitos.GetItemCount(); i++) {

		CQuery hitos("plan_proyecto_hitos");
		hitos["resumen"]=m_LCHitos.GetItemText(i, 0);
		CMyTime tiempo;
		tiempo.ParseDateTime(m_LCHitos.GetItemText(i, 1));
		hitos["vencimiento"]=tiempo.GetFormatoMysql();
		
		if(m_LCHitos.GetItemData(i)) {
			temp.Format("id='%d'", m_LCHitos.GetItemData(i));
			m_pConector->Query(hitos.GetUpdate(temp));
		} else {
			hitos["plan_proyecto"]= m_szCurrentID;
			m_pConector->Query(hitos.GetInsert());
		}
	}

	for(int i=0; i<m_LCPresupuesto.GetItemCount(); i++) {

		CQuery presupuesto("plan_proyecto_presupuesto");
		presupuesto["presupuesto"]=m_LCPresupuesto.GetItemText(i, 0);
		presupuesto["valor"]=m_LCPresupuesto.GetItemText(i, 1);
		
		if(m_LCPresupuesto.GetItemData(i)) {
			temp.Format("id='%d'", m_LCPresupuesto.GetItemData(i));
			m_pConector->Query(presupuesto.GetUpdate(temp));
		} else {
			presupuesto["plan_proyecto"]= m_szCurrentID;
			m_pConector->Query(presupuesto.GetInsert());
		}
	}

	for(int i=0; i<m_LCAutoridad.GetItemCount(); i++) {

		CQuery autoridad("plan_proyecto_autoridad");
		autoridad["autoridad"]=m_LCAutoridad.GetItemText(i, 0);
		autoridad["nivel"]=m_LCAutoridad.GetItemText(i, 1);
		
		if(m_LCAutoridad.GetItemData(i)) {
			temp.Format("id='%d'", m_LCAutoridad.GetItemData(i));
			m_pConector->Query(autoridad.GetUpdate(temp));
		} else {
			autoridad["plan_proyecto"]= m_szCurrentID;
			m_pConector->Query(autoridad.GetInsert());
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documentos_plan_proyecto");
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
				documentos["plan_proyecto"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["plan_proyecto"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}

	m_pConector->Query("COMMIT;");

	OnBnClickedCancel();
}

void CPlanDeProyectoView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_CBContrato.Text="";
	m_CBContrato.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

LRESULT CPlanDeProyectoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_plan) {

				m_szCurrentID= m_szCurrentNumero;
				
				m_DTFEcha.SetTime(CMyTime(query["fecha"]));
				m_ENombre.Text= query["nombre"];
				m_EContratante.Text= query["contratante"];
				m_EGerente.Text= query["gerente"];
				m_ECoordinador.Text= query["coordinador"];
				m_EJustificacion.Text= query["justificacion"];
				m_EDescripcion.Text= query["descripcion"];
				m_EProductos.Text= query["productos"];
				m_ECriterios.Text= query["criterios"];
				m_ERiesgos.Text= query["riesgos"];

				m_LCObjetivos.Mensaje="Cargando objetivos";
				m_LCObjetivos.DeleteAllItems();

				CQuery objetivos("plan_proyecto_objetivos");

				objetivos+="id";
				objetivos+="tipo";
				objetivos+="alcance";
				objetivos+="criterios";
				objetivos+="aprueba";

				m_pConector->Query(objetivos.GetSelect("plan_proyecto='" + m_szCurrentID + "'"), query_objetivos, this);

				m_LCHitos.Mensaje="Cargando hitos";
				m_LCHitos.DeleteAllItems();

				CQuery hitos("plan_proyecto_hitos");

				hitos+="id";
				hitos+="resumen";
				hitos+="vencimiento";
				
				m_pConector->Query(hitos.GetSelect("plan_proyecto='" + m_szCurrentID + "'"), query_hitos, this);

				m_LCPresupuesto.Mensaje="Cargando presupuesto";
				m_LCPresupuesto.DeleteAllItems();

				CQuery presupuesto("plan_proyecto_presupuesto");

				presupuesto+="id";
				presupuesto+="presupuesto";
				presupuesto+="valor";

				m_pConector->Query(presupuesto.GetSelect("plan_proyecto='" + m_szCurrentID + "'"), query_presupuesto, this);


				m_LCAutoridad.Mensaje="Cargando niveles de autoridad";
				m_LCAutoridad.DeleteAllItems();

				CQuery autoridad("plan_proyecto_autoridad");

				autoridad+="id";
				autoridad+="autoridad";
				autoridad+="nivel";

				m_pConector->Query(autoridad.GetSelect("plan_proyecto='" + m_szCurrentID + "'"), query_autoridad, this);
				
				CQuery documentos("documentos_plan_proyecto");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("plan_proyecto='" +  m_szCurrentID + "'"), query_documentos, this);

				SetModificacion(m_szCurrentID);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
			} else if(query.GetID()==query_sharedobjetivos) {

				int pos=m_saObjetivos.Add(query["nombre"]);
				m_LCObjetivos.AddItem(m_saObjetivos[pos]);
			} else if(query.GetID()==query_sharedpresupuesto) {

				int pos=m_saPresupuesto.Add(query["nombre"]);
				m_LCPresupuesto.AddItem(m_saPresupuesto[pos]);
			} else if(query.GetID()==query_sharedhitos) {

				int pos=m_saHitos.Add(query["nombre"]);
				m_LCHitos.AddItem(m_saHitos[pos]);
			} else if(query.GetID()==query_sharedautoridad) {

				int pos=m_saAutoridad.Add(query["nombre"]);
				m_LCAutoridad.AddItem(m_saAutoridad[pos]);
			} else if(query.GetID()==query_objetivos) {

				int pos= m_LCObjetivos.AddItem(query["tipo"]);
				m_LCObjetivos.SetItemText(pos, 1, query["alcance"]);
				m_LCObjetivos.SetItemText(pos, 2, query["criterios"]);
				m_LCObjetivos.SetItemText(pos, 3, query["aprueba"]);
				m_LCObjetivos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_hitos) {

				int pos= m_LCHitos.AddItem(query["resumen"]);
				CMyTime tiempo(query["vencimiento"]);
				m_LCHitos.SetItemText(pos, 1, tiempo.GetFecha());
				m_LCHitos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_presupuesto) {

				int pos= m_LCPresupuesto.AddItem(query["presupuesto"]);
				m_LCPresupuesto.SetItemText(pos, 1, query["valor"]);
				m_LCPresupuesto.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_autoridad) {

				int pos= m_LCAutoridad.AddItem(query["autoridad"]);
				m_LCAutoridad.SetItemText(pos, 1, query["nivel"]);
				m_LCAutoridad.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_documentos) {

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
			} else if(query.GetID()==query_file) {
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
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), 
						(DWORD_PTR)atoi(query["id"])
						);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_objetivos) {

				m_LCObjetivos.AutoSizeColumns();
				m_LCObjetivos.Mensaje="No se encontraron objetivos";				
			} else if(query.GetID()==query_hitos) {

				m_LCHitos.AutoSizeColumns();
				m_LCHitos.Mensaje="No se encontraron hitos";
				if(m_LCHitos.GetColumnWidth(2)<TAMANO_DATECTRL) {
					int tamano= m_LCHitos.GetColumnWidth(1)-(TAMANO_DATECTRL-m_LCHitos.GetColumnWidth(2));
					m_LCHitos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
					m_LCHitos.SetColumnWidth(2,TAMANO_DATECTRL);
				}
			} else if(query.GetID()==query_presupuesto) {

				m_LCHitos.AutoSizeColumns();
				m_LCHitos.Mensaje="No se encontraron presupuestos";
			} else if(query.GetID()==query_autoridad) {

				m_LCHitos.AutoSizeColumns();
				m_LCHitos.Mensaje="No se encontraron niveles de autoridad";
			} else if(query.GetID()==query_documentos) {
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

void CPlanDeProyectoView::OnDestroy()
{
	m_CBContrato.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}


void CPlanDeProyectoView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CPlanDeProyectoView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CPlanDeProyectoView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CPlanDeProyectoView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CPlanDeProyectoView::OnFileSendMailRange(UINT id) {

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


BOOL CPlanDeProyectoView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CPlanDeProyectoView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CPlanDeProyectoView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CPlanDeProyectoView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CPlanDeProyectoView::OnLvnKeydownLobjetivos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosobjetivos();
	*pResult = 0;
}

void CPlanDeProyectoView::OnLvnKeydownLhitos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenoshitos();
	*pResult = 0;
}

void CPlanDeProyectoView::OnLvnKeydownLpresupuesto(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenospresupuesto();
	*pResult = 0;
}

void CPlanDeProyectoView::OnLvnKeydownLautoridad(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosautoridad();
	*pResult = 0;
}

void CPlanDeProyectoView::OnNMRClickLobjetivos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		
		CMenu menu;

		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 2001, "&Editar");
		menu.AppendMenu(MF_STRING, 2002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CPlanDeProyectoView::OnNMRClickLhitos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {

		CMenu menu;

		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 3001, "&Editar");
		menu.AppendMenu(MF_STRING, 3002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}

	*pResult = 0;
}

void CPlanDeProyectoView::OnNMRClickLpresupuesto(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {

		CMenu menu;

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

void CPlanDeProyectoView::OnNMRClickLautoridad(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {

		CMenu menu;

		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 5001, "&Editar");
		menu.AppendMenu(MF_STRING, 5002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CPlanDeProyectoView::OnBnClickedBmasobjetivos()
{
	m_LCObjetivos.EditCampo(0,m_LCObjetivos.AddItem(""));
}

void CPlanDeProyectoView::OnBnClickedBmashitos()
{
	m_LCHitos.EditCampo(0,m_LCHitos.AddItem(""));
}

void CPlanDeProyectoView::OnBnClickedBmaspresupuesto()
{
	m_LCPresupuesto.EditCampo(0,m_LCPresupuesto.AddItem(""));
}

void CPlanDeProyectoView::OnBnClickedBmasautoridad()
{
	m_LCAutoridad.EditCampo(0,m_LCAutoridad.AddItem(""));
}

void CPlanDeProyectoView::OnBnClickedBmenosobjetivos()
{
	if(m_LCObjetivos.SelectedIndex==-1)
		return;
	if(m_LCObjetivos.GetItemData(m_LCObjetivos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM plan_proyecto_objetivos WHERE id='%d'", m_LCObjetivos.GetItemData(m_LCObjetivos.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCObjetivos.DeleteItem(m_LCObjetivos.SelectedIndex);
}

void CPlanDeProyectoView::OnBnClickedBmenoshitos()
{
	if(m_LCHitos.SelectedIndex==-1)
		return;
	if(m_LCHitos.GetItemData(m_LCHitos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM plan_proyecto_hitos WHERE id='%d'", m_LCHitos.GetItemData(m_LCHitos.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCHitos.DeleteItem(m_LCHitos.SelectedIndex);
}

void CPlanDeProyectoView::OnBnClickedBmenospresupuesto()
{
	if(m_LCPresupuesto.SelectedIndex==-1)
		return;
	if(m_LCPresupuesto.GetItemData(m_LCPresupuesto.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM plan_proyecto_presupuesto WHERE id='%d'", m_LCPresupuesto.GetItemData(m_LCPresupuesto.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCPresupuesto.DeleteItem(m_LCPresupuesto.SelectedIndex);
}

void CPlanDeProyectoView::OnBnClickedBmenosautoridad()
{
	if(m_LCAutoridad.SelectedIndex==-1)
		return;
	if(m_LCAutoridad.GetItemData(m_LCAutoridad.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM plan_proyecto_autoridad WHERE id='%d'", m_LCAutoridad.GetItemData(m_LCAutoridad.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCAutoridad.DeleteItem(m_LCAutoridad.SelectedIndex);
}

void CPlanDeProyectoView::OnEditarObjetivos() {

	if(m_LCObjetivos.SelectedIndex==-1)
		return;
	m_LCObjetivos.EditCampo(0, m_LCObjetivos.SelectedIndex);
}

void CPlanDeProyectoView::OnEditarHitos() {

	if(m_LCHitos.SelectedIndex==-1)
		return;
	m_LCHitos.EditCampo(0, m_LCHitos.SelectedIndex);
}

void CPlanDeProyectoView::OnEditarPresupuesto() {

	if(m_LCPresupuesto.SelectedIndex==-1)
		return;
	m_LCPresupuesto.EditCampo(0, m_LCPresupuesto.SelectedIndex);
}

void CPlanDeProyectoView::OnEditarAutoridad() {

	if(m_LCAutoridad.SelectedIndex==-1)
		return;
	m_LCAutoridad.EditCampo(0, m_LCAutoridad.SelectedIndex);
}

void CPlanDeProyectoView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
			menu.AppendMenu(MF_STRING, 6000, "&Ver archivo");
		menu.AppendMenu(MF_STRING, 6001, "&Editar");
		menu.AppendMenu(MF_STRING, 6002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CPlanDeProyectoView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CPlanDeProyectoView::OnBnClickedBmasdocumentos()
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

void CPlanDeProyectoView::OnBnClickedBmenosdocumentos()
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
		temp.Format("DELETE FROM documentos_plan_proyecto WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CPlanDeProyectoView::OnVerDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documentos_plan_proyecto WHERE id='%d'", info->GetID());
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

void CPlanDeProyectoView::OnEditarDocumento() {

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

void CPlanDeProyectoView::OnCbnKillfocusCcontrato()
{
	CString temp= m_CBContrato.Text;
	if(m_CBContrato.SelectedIndex==-1)
		return;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("plan_proyecto");

	query+="fecha";
	query+="nombre";
	query+="contratante";
	query+="gerente";
	query+="coordinador";
	query+="justificacion";
	query+="descripcion";
	query+="productos";
	query+="criterios";
	query+="riesgos";

	temp.Format("id='%d'", m_CBContrato.SelectedData);
	m_pConector->Query(query.GetSelect(temp), query_plan, this);
}
