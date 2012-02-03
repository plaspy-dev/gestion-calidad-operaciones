// IndicadoresDeGestionView.cpp : implementation file
//

#include "stdafx.h"
#include "calidadcomun.h"
#include "IndicadoresDeGestionView.h"
# include "../comun/comun.h"

# define TAMANO_DATECTRL	100
// CIndicadoresDeGestionView

IMPLEMENT_DYNCREATE(CIndicadoresDeGestionView, CFormViewOrganizationExample17)

CIndicadoresDeGestionView::CIndicadoresDeGestionView()
	: CFormViewOrganizationExample17(CIndicadoresDeGestionView::IDD)
{
	m_dwCurrentID=0;
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-015","4","03/02/2010");
}

CIndicadoresDeGestionView::~CIndicadoresDeGestionView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CIndicadoresDeGestionView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_ERESPONSABLE, m_EResponsable);
	DDX_Control(pDX, IDC_ECODIGO, m_ECodigo);
	DDX_Control(pDX, IDC_ETR, m_ETR);
	DDX_Control(pDX, IDC_EOBJETIVO, m_EObjetivo);
	DDX_Control(pDX, IDC_EMETA, m_EMeta);
	DDX_Control(pDX, IDC_EINDICADOR, m_EIndicador);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_EFORMULA, m_EFormula);
	DDX_Control(pDX, IDC_EUNIDAD, m_EUnidad);
	DDX_Control(pDX, IDC_EFRECUENCIA, m_EFrecuencia);
	DDX_Control(pDX, IDC_EPRODUCTO, m_EProducto);
	DDX_Control(pDX, IDC_EESTRATEGIA, m_EEstrategia);
	DDX_Control(pDX, IDC_ERESPONSABLEEJECUCION, m_EResponsableEjecucion);
	DDX_Control(pDX, IDC_ERESPONSABLESUPERVISION, m_EResponsableSupervision);
	DDX_Control(pDX, IDC_BAGREGAR, m_BAgregar);
	DDX_Control(pDX, IDC_LDEFINICIONES, m_LCDefiniciones);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelarObjetivo);
	DDX_Control(pDX, IDC_CPROCESO, m_CBProceso);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMASDOCUMENTOS, m_BMasDocumentos);
	DDX_Control(pDX, IDC_BMENOSDOCUMENTOS, m_BMenosDocumentos);
}

BEGIN_MESSAGE_MAP(CIndicadoresDeGestionView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDC_BAGREGAR, &CIndicadoresDeGestionView::OnBnClickedBagregar)
	ON_BN_CLICKED(IDOK, &CIndicadoresDeGestionView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CIndicadoresDeGestionView::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LDEFINICIONES, &CIndicadoresDeGestionView::OnNMDblclkLdefiniciones)
	ON_NOTIFY(NM_RCLICK, IDC_LDEFINICIONES, &CIndicadoresDeGestionView::OnNMRClickLdefiniciones)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BCANCELAR, &CIndicadoresDeGestionView::OnBnClickedBcancelar)
	ON_BN_CLICKED(IDC_BFILTRAR, &CIndicadoresDeGestionView::OnBnClickedBfiltrar)
	ON_CBN_KILLFOCUS(IDC_CCONTRATO, &CIndicadoresDeGestionView::OnCbnKillfocusCcontrato)
	ON_CBN_KILLFOCUS(IDC_CPROCESO, &CIndicadoresDeGestionView::OnCbnKillfocusCproceso)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LDEFINICIONES, &CIndicadoresDeGestionView::OnLvnKeydownLdefiniciones)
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
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CIndicadoresDeGestionView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CIndicadoresDeGestionView::OnNMDblclkLdocumentos)
	ON_BN_CLICKED(IDC_BMASDOCUMENTOS, &CIndicadoresDeGestionView::OnBnClickedBmasdocumentos)
	ON_BN_CLICKED(IDC_BMENOSDOCUMENTOS, &CIndicadoresDeGestionView::OnBnClickedBmenosdocumentos)
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenosdocumentos)
END_MESSAGE_MAP()


// CIndicadoresDeGestionView diagnostics

#ifdef _DEBUG
void CIndicadoresDeGestionView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CIndicadoresDeGestionView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CIndicadoresDeGestionView message handlers

void CIndicadoresDeGestionView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BFiltrar.SetBitmap(::GetIconoFiltro());
	GetDocument()->SetTitle("Indicadores de gestión");

	m_ECodigo.InitMultiline();
	m_ETR.InitMultiline();
	m_EObjetivo.InitMultiline();
	m_EMeta.InitMultiline();
	m_EIndicador.InitMultiline();
	m_EProducto.InitMultiline();
	m_EEstrategia.InitMultiline();
	m_EResponsableEjecucion.InitMultiline();
	m_EResponsableSupervision.InitMultiline();
	m_ENombre.InitMultiline();
	m_EUnidad.InitMultiline();
	m_EFormula.InitMultiline();
	m_EFrecuencia.InitMultiline();

	m_CBProceso.AddString("Propuestas y licitaciones");
	m_CBProceso.AddString("Contratos");
	m_CBProceso.AddString("Realización de producto");
	m_CBProceso.AddString("Compras y servicios");
	m_CBProceso.AddString("Financiero");
	m_CBProceso.AddString("Gestión de recursos humanos");
	m_CBProceso.AddString("Planeación Estratégica");
	m_CBProceso.AddString("Calidad");

	m_LCDefiniciones.Init();
	m_LCDefiniciones.AddColumn("Código", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("T.R.", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("Objetivo estratégico", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("Meta", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("Indicador", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("Nombre");
	m_LCDefiniciones.AddColumn("Fórmula de cálculo");
	m_LCDefiniciones.AddColumn("unidad");
	m_LCDefiniciones.AddColumn("Frecuencia");
	m_LCDefiniciones.AddColumn("Producto", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("Estrategia", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("Responsable ejecución", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));
	m_LCDefiniciones.AddColumn("Responsable supervisión", CListCtrlXP::tipocol_texto, AfxGetApp()->GetProfileInt("listas", "ancho", 200));

	m_LCDefiniciones.AutoSizeColumns();
	m_LCDefiniciones.Mensaje="No hay objetivos";

	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha");
	m_LCDocumentos.AddColumn("Ubicación");

	m_LCDocumentos.Mensaje="No hay documentos";

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCDocumentos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	OnUpdateContratos(0,0);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

LRESULT CIndicadoresDeGestionView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("Oficina central");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CIndicadoresDeGestionView::OnCbnKillfocusCcontrato()
{
	CString temp;
	if(m_CBContrato.SelectedIndex==-1 || m_CBProceso.SelectedIndex==-1) 
		return;
	if(m_CBContrato.Text==m_szOldContrato && m_CBProceso.Text==m_szOldProceso)
		return;
	
	m_szOldContrato= m_CBContrato.Text;
	m_szOldProceso= m_CBProceso.Text;
	temp.Format("contrato='%d' AND proceso='%s'", m_CBContrato.SelectedData, m_CBProceso.Text);

	Clean();
	

	CQuery indicadores("indicadores_gestion");

	indicadores+="id";
	indicadores+="contrato";
	indicadores+="responsable";
	indicadores+="proceso";
	
	m_pConector->Query(indicadores.GetSelect(temp),query_indicadores, this);
}

void CIndicadoresDeGestionView::OnCbnKillfocusCproceso()
{
	OnCbnKillfocusCcontrato();
}

void CIndicadoresDeGestionView::OnEnKillfocusEnumero()
{
	Clean();

	CQuery indicadores("indicadores_gestion");

	indicadores+="id";
	indicadores+="contrato";
	indicadores+="responsable";
	indicadores+="proceso";
	
	m_pConector->Query(indicadores.GetSelect("id='" + m_szOldNumero + "'"),query_indicadores, this);
}

void CIndicadoresDeGestionView::OnBnClickedBagregar()
{
	int pos=-1;

	if(m_dwCurrentID) {
		for(int i=0; i<m_LCDefiniciones.GetItemCount(); i++) {
			if(m_LCDefiniciones.GetItemData(i)==m_dwCurrentID) {
				pos= i;
				break;
			}
		}
	}
	if(pos==-1)
		pos= m_LCDefiniciones.AddItem("");

	m_LCDefiniciones.SetItemText(pos, 0, m_ECodigo.Text);
	m_LCDefiniciones.SetItemText(pos, 1, m_ETR.Text);
	m_LCDefiniciones.SetItemText(pos, 2, m_EObjetivo.Text);
	m_LCDefiniciones.SetItemText(pos, 3, m_EMeta.Text);
	m_LCDefiniciones.SetItemText(pos, 4, m_EIndicador.Text);
	m_LCDefiniciones.SetItemText(pos, 5, m_ENombre.Text);
	m_LCDefiniciones.SetItemText(pos, 6, m_EFormula.Text);
	m_LCDefiniciones.SetItemText(pos, 7, m_EUnidad.Text);
	m_LCDefiniciones.SetItemText(pos, 8, m_EFrecuencia.Text);
	m_LCDefiniciones.SetItemText(pos, 9, m_EProducto.Text);
	m_LCDefiniciones.SetItemText(pos, 10, m_EEstrategia.Text);
	m_LCDefiniciones.SetItemText(pos, 11, m_EResponsableEjecucion.Text);
	m_LCDefiniciones.SetItemText(pos, 12, m_EResponsableSupervision.Text);
	
	OnBnClickedBcancelar();
}

void CIndicadoresDeGestionView::OnBnClickedOk()
{
	CString temp;
	CQuery indicadores("indicadores_gestion");

	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "indicadores de gestion");
		return;
	}
	if(m_CBProceso.SelectedIndex==-1) {
		SetErrorEx(&m_CBProceso, "Por favor seleccione un proceso", 2, "indicadores de gestion");
		return;
	}

	temp.Format("%d", m_CBContrato.SelectedData);
	indicadores["contrato"]=temp;
	indicadores["responsable"]=m_EResponsable.Text;
	indicadores["proceso"]= m_CBProceso.Text;
	
	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->QueryModal(indicadores.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(indicadores.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCDefiniciones.GetItemCount(); i++) {
	
		CQuery objetivos("objetivos_indicadores_gestion");

		objetivos["codigo"]=m_LCDefiniciones.GetItemText(i, 0);
		objetivos["tr"]=m_LCDefiniciones.GetItemText(i, 1);
		objetivos["objetivo"]=m_LCDefiniciones.GetItemText(i, 2);
		objetivos["meta"]=m_LCDefiniciones.GetItemText(i, 3);
		objetivos["indicador"]=m_LCDefiniciones.GetItemText(i, 4);
		objetivos["nombre"]=m_LCDefiniciones.GetItemText(i, 5);
		objetivos["formula"]=m_LCDefiniciones.GetItemText(i, 6);
		objetivos["unidad"]=m_LCDefiniciones.GetItemText(i, 7);
		objetivos["frecuencia"]=m_LCDefiniciones.GetItemText(i, 8);
		objetivos["producto"]=m_LCDefiniciones.GetItemText(i, 9);
		objetivos["estrategia"]=m_LCDefiniciones.GetItemText(i, 10);
		objetivos["responsablee"]=m_LCDefiniciones.GetItemText(i, 11);
		objetivos["responsables"]=m_LCDefiniciones.GetItemText(i, 12);

		if(m_LCDefiniciones.GetItemData(i)) {
			temp.Format("id='%d'", m_LCDefiniciones.GetItemData(i));
			m_pConector->Query(objetivos.GetUpdate(temp));
		} else {
			objetivos["indicador_gestion"]= m_szCurrentID;
			m_pConector->Query(objetivos.GetInsert());
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documentos_indicador");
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
				documentos["indicador"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["indicador"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}
	m_pConector->Query("COMMIT;");

	OnBnClickedCancel();
}

void CIndicadoresDeGestionView::Clean() {

	m_szCurrentID="";
	m_EResponsable.Text="";
	OnBnClickedBcancelar();
	m_LCDefiniciones.DeleteAllItems();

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

void CIndicadoresDeGestionView::OnBnClickedCancel()
{
	m_CBContrato.Text="";
	m_CBProceso.Text=m_szProceso;
	m_szCurrentID="";
	m_szOldContrato="";
	m_szOldProceso="";
	m_szOldNumero="";
	m_CBContrato.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	Clean();
}

void CIndicadoresDeGestionView::OnNMDblclkLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CIndicadoresDeGestionView::OnNMRClickLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult)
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

LRESULT CIndicadoresDeGestionView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_EMPTY:
			if(query.GetID()==query_indicadores) {
				m_CBContrato.Text=m_szOldContrato;
				m_CBProceso.Text= m_szOldProceso;
			}
			break;
		case QUERY_RESULT:
			if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_indicadores) {

				m_szCurrentID= query["id"];
				m_CBContrato.SelectedData=atoi(query["contrato"]);
				m_EResponsable.Text=query["responsable"];
				m_CBProceso.Text= query["proceso"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				m_LCDefiniciones.Mensaje="Cargando objetivos";

				CQuery objetivos("objetivos_indicadores_gestion");

				objetivos+="id";
				objetivos+="codigo";
				objetivos+="tr";
				objetivos+="objetivo";
				objetivos+="meta";
				objetivos+="indicador";
				objetivos+="nombre";
				objetivos+="formula";
				objetivos+="unidad";
				objetivos+="frecuencia";
				objetivos+="producto";
				objetivos+="estrategia";
				objetivos+="responsablee";
				objetivos+="responsables";

				m_pConector->Query(objetivos.GetSelect("indicador_gestion='" + m_szCurrentID + "'"), query_objetivos,this);

				CQuery documentos("documentos_indicador");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("indicador='" +  m_szCurrentID + "'"), query_documentos, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_objetivos) {

				int pos= m_LCDefiniciones.AddItem(query["codigo"]);
				m_LCDefiniciones.SetItemData(pos, atoi(query["id"]));
				m_LCDefiniciones.SetItemText(pos, 1, query["tr"]);
				m_LCDefiniciones.SetItemText(pos, 2, query["objetivo"]);
				m_LCDefiniciones.SetItemText(pos, 3, query["meta"]);
				m_LCDefiniciones.SetItemText(pos, 4, query["indicador"]);
				m_LCDefiniciones.SetItemText(pos, 5, query["nombre"]);
				m_LCDefiniciones.SetItemText(pos, 6, query["formula"]);
				m_LCDefiniciones.SetItemText(pos, 7, query["unidad"]);
				m_LCDefiniciones.SetItemText(pos, 8, query["frecuencia"]);
				m_LCDefiniciones.SetItemText(pos, 9, query["producto"]);
				m_LCDefiniciones.SetItemText(pos, 10, query["estrategia"]);
				m_LCDefiniciones.SetItemText(pos, 11, query["responsablee"]);
				m_LCDefiniciones.SetItemText(pos, 12, query["responsables"]);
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
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_objetivos) {
				m_LCDefiniciones.Mensaje="No se encontraron objetivos";
				m_LCDefiniciones.AutoSizeColumns();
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

void CIndicadoresDeGestionView::OnEditar() {

	if(m_LCDefiniciones.SelectedIndex==-1)
		return;

	int pos= m_LCDefiniciones.SelectedIndex;
	m_dwCurrentID=m_LCDefiniciones.GetItemData(pos);
	m_ECodigo.Text= m_LCDefiniciones.GetItemText(pos, 0);
	m_ETR.Text= m_LCDefiniciones.GetItemText(pos, 1);
	m_EObjetivo.Text= m_LCDefiniciones.GetItemText(pos, 2);
	m_EMeta.Text= m_LCDefiniciones.GetItemText(pos, 3);
	m_EIndicador.Text= m_LCDefiniciones.GetItemText(pos, 4);
	m_ENombre.Text= m_LCDefiniciones.GetItemText(pos, 5);
	m_EFormula.Text= m_LCDefiniciones.GetItemText(pos, 6);
	m_EUnidad.Text= m_LCDefiniciones.GetItemText(pos, 7);
	m_EFrecuencia.Text= m_LCDefiniciones.GetItemText(pos, 8);
	m_EProducto.Text= m_LCDefiniciones.GetItemText(pos, 9);
	m_EEstrategia.Text= m_LCDefiniciones.GetItemText(pos, 10);
	m_EResponsableEjecucion.Text= m_LCDefiniciones.GetItemText(pos, 11);
	m_EResponsableSupervision.Text = m_LCDefiniciones.GetItemText(pos, 12);
	m_BAgregar.SetWindowText("Editar");
}

void CIndicadoresDeGestionView::OnEliminar() {

	if(m_LCDefiniciones.SelectedIndex==-1)
		return;
	if(m_LCDefiniciones.GetItemData(m_LCDefiniciones.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM objetivos_indicadores_gestion WHERE id='%d'", m_LCDefiniciones.GetItemData(m_LCDefiniciones.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCDefiniciones.DeleteItem(m_LCDefiniciones.SelectedIndex);
}


void CIndicadoresDeGestionView::OnDestroy()
{
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}

void CIndicadoresDeGestionView::OnBnClickedBcancelar()
{
	m_ECodigo.Text="";
	m_ETR.Text="";
	m_EObjetivo.Text="";
	m_EMeta.Text="";
	m_EIndicador.Text="";
	m_ENombre.Text="";
	m_EFormula.Text="";
	m_EUnidad.Text="";
	m_EFrecuencia.Text="";
	m_EProducto.Text="";
	m_EEstrategia.Text="";
	m_EResponsableEjecucion.Text="";
	m_EResponsableSupervision.Text="";
	m_dwCurrentID=0;
	m_BAgregar.SetWindowText("Agregar");
}

void CIndicadoresDeGestionView::OnBnClickedBfiltrar()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "indicadores de gestion");
		return ;
	}

	CQuery query("indicadores_gestion");

	query["Número"]="indicadores_gestion.id";
	query["Contrato"]="IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central')";
	query["Responsable"]="indicadores_gestion.responsable";
	query["Proceso"]="indicadores_gestion.proceso";

	CString temp;
	temp.Format("%d", m_CBContrato.SelectedData);

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("indicadores_gestion.contrato='" + temp + "'", "LEFT JOIN contratos ON (contratos.id=indicadores_gestion.contrato) LEFT JOIN shared ON (shared.id=contratos.unidad) LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), "Contrato " + m_CBContrato.Text);
	if(dlg) {

		m_szOldNumero= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}
void CIndicadoresDeGestionView::OnLvnKeydownLdefiniciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnEliminar();
	*pResult = 0;
}

void CIndicadoresDeGestionView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CIndicadoresDeGestionView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CIndicadoresDeGestionView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CIndicadoresDeGestionView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CIndicadoresDeGestionView::OnFileSendMailRange(UINT id) {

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

BOOL CIndicadoresDeGestionView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CIndicadoresDeGestionView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CIndicadoresDeGestionView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CIndicadoresDeGestionView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CIndicadoresDeGestionView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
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

void CIndicadoresDeGestionView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CIndicadoresDeGestionView::OnBnClickedBmasdocumentos()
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

void CIndicadoresDeGestionView::OnBnClickedBmenosdocumentos()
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
		temp.Format("DELETE FROM documentos_indicador WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CIndicadoresDeGestionView::OnVerDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documentos_indicador WHERE id='%d'", info->GetID());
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

void CIndicadoresDeGestionView::OnEditarDocumento() {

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
