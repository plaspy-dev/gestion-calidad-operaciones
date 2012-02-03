// FichaTecnicaView.cpp : implementation file
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
#include "FichaTecnicaView.h"
# include "FiltroFichatecnicadlg.h"
# include "../comun/comun.h"
# include <IOFile/IOFile.h>

# define TAMANO_DATECTRL	100

// CFichaTecnicaView

IMPLEMENT_DYNCREATE(CFichaTecnicaView, CFormViewOrganizationExample17)

CFichaTecnicaView::CFichaTecnicaView()
	: CFormViewOrganizationExample17(CFichaTecnicaView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-214","3","03/03/2010");
}

CFichaTecnicaView::~CFichaTecnicaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CFichaTecnicaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ECONTRATO, m_ENumero);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_CUNIDAD, m_CBUnidad);
	DDX_Control(pDX, IDC_DINICIO, m_DTInicio);
	DDX_Control(pDX, IDC_DFINAL, m_DTFinal);
	DDX_Control(pDX, IDC_EPLAZO, m_EPlazo);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDC_EREPRESENTANTE, m_ERepresentante);
	DDX_Control(pDX, IDC_EDIRECTOR, m_EDirector);
	DDX_Control(pDX, IDC_EINTERVENTOR, m_EInterventor);
	DDX_Control(pDX, IDC_ETELEFONO, m_ETelefono);
	DDX_Control(pDX, IDC_EMAIL, m_EEmail);
	DDX_Control(pDX, IDC_ECELULAR, m_ECelular);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservacionesGeneral);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_DACTAINICIO, m_DTActaInicio);
	DDX_Control(pDX, IDC_DTERMINACIONINICIAL, m_DTTerminacionInicial);
	DDX_Control(pDX, IDC_DTERMINACIONFINAL, m_DTTerminacionFinal);
	DDX_Control(pDX, IDC_EOBSERVACIONESTIEMPOS, m_ETiemposObservaciones);
	DDX_Control(pDX, IDC_LPOLIZAS, m_LCPolizas);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_CCLIENTES, m_CBCliente);
	DDX_Control(pDX, IDC_EANO, m_EAno);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMENOSDOCUMENTOS, m_BMenosDocumentos);
	DDX_Control(pDX, IDC_BMASDOCUMENTOS, m_BMasDocumentos);
	DDX_Control(pDX, IDC_LADICIONES, m_LCAdiciones);
	DDX_Control(pDX, IDC_BMASADICIONES, m_BMasAdiciones);
	DDX_Control(pDX, IDC_BMENOSADICIONES, m_BMenosAdiciones);
	DDX_Control(pDX, IDC_LSUSPENCIONES, m_LCSuspenciones);
	DDX_Control(pDX, IDC_BMASSUSPENCIONES, m_BAddSuspenciones);
	DDX_Control(pDX, IDC_BMENOSSUSPENCIONES, m_BMenosSuspenciones);
	DDX_Control(pDX, IDC_EDIRECTORPROYECTO, m_EDirectorProyecto);
	DDX_Control(pDX, IDC_ENUMEROCONTRATO, m_ENumeroContrato);
	DDX_Control(pDX, IDC_EFACTIBILIDAD, m_EFactibilidad);
	DDX_Control(pDX, IDC_BFILTRARFACTIBILIADA, m_BFiltrarFactibilidad);
	DDX_Control(pDX, IDC_ECENTRODECOSTO, m_ECentroDeCosto);
	DDX_Control(pDX, IDC_CCONSORCIO, m_CBConsorcio);
	DDX_Control(pDX, IDC_COCULTAR, m_BOcultar);
}

BEGIN_MESSAGE_MAP(CFichaTecnicaView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDOK, &CFichaTecnicaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFichaTecnicaView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ECONTRATO, &CFichaTecnicaView::OnEnKillfocusEcontrato)
	ON_BN_CLICKED(IDC_BMENOS, &CFichaTecnicaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDC_BMAS, &CFichaTecnicaView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BFILTRAR, &CFichaTecnicaView::OnBnClickedBfiltrar)
	ON_BN_CLICKED(IDC_BMENOSDOCUMENTOS, &CFichaTecnicaView::OnBnClickedBmenosdocumentos)
	ON_BN_CLICKED(IDC_BMASDOCUMENTOS, &CFichaTecnicaView::OnBnClickedBmasdocumentos)
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CFichaTecnicaView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CFichaTecnicaView::OnNMDblclkLdocumentos)
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenosdocumentos)
	ON_NOTIFY(NM_RCLICK, IDC_LADICIONES, &CFichaTecnicaView::OnNMRClickLadiciones)
	ON_BN_CLICKED(IDC_BMASADICIONES, &CFichaTecnicaView::OnBnClickedBmasadiciones)
	ON_BN_CLICKED(IDC_BMENOSADICIONES, &CFichaTecnicaView::OnBnClickedBmenosadiciones)
	ON_BN_CLICKED(IDC_BMASSUSPENCIONES, &CFichaTecnicaView::OnBnClickedBmassuspenciones)
	ON_BN_CLICKED(IDC_BMENOSSUSPENCIONES, &CFichaTecnicaView::OnBnClickedBmenossuspenciones)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LADICIONES, &CFichaTecnicaView::OnLvnKeydownLadiciones)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LDOCUMENTOS, &CFichaTecnicaView::OnLvnKeydownLdocumentos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPOLIZAS, &CFichaTecnicaView::OnLvnKeydownLpolizas)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LSUSPENCIONES, &CFichaTecnicaView::OnLvnKeydownLsuspenciones)
	ON_EN_CHANGE(IDC_EPLAZO, OnEnChangePlazo)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DFINAL, OnDTNTimeChangeTerminacion)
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
	ON_EN_CHANGE(IDC_EVALOR, &CFichaTecnicaView::OnEnChangeEvalor)
	ON_EN_CHANGE(IDC_ETOTAL, &CFichaTecnicaView::OnEnChangeEtotal)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LADICIONES, &CFichaTecnicaView::OnLvnEndlabeleditLadiciones)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	ON_EN_KILLFOCUS(IDC_EFACTIBILIDAD, &CFichaTecnicaView::OnEnKillfocusEfactibilidad)
	ON_BN_CLICKED(IDC_BFILTRARFACTIBILIADA, &CFichaTecnicaView::OnBnClickedBfiltrarfactibiliada)
END_MESSAGE_MAP()


// CFichaTecnicaView diagnostics

#ifdef _DEBUG
void CFichaTecnicaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CFichaTecnicaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CFichaTecnicaView message handlers
void CFichaTecnicaView::OnInitialUpdate() {

	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Ficha técnica contratos");
	m_BFiltrarFactibilidad.SetBitmap(::GetIconoFiltro());

	m_EObjeto.InitMultiline();
	m_EObservacionesGeneral.InitMultiline();
	m_ETiemposObservaciones.InitMultiline();
	m_EAno.SetLimitText(4);

	m_LCPolizas.AddColumn("Tipo");
	m_LCPolizas.AddColumn("Aseguradora");
	m_LCPolizas.AddColumn("Desde", CMyListCtrl::tipocol_fechahora);
	m_LCPolizas.AddColumn("Hasta", CMyListCtrl::tipocol_fechahora);

	m_LCPolizas.SetEdit(0);
	m_LCPolizas.SetEdit(1);
	m_LCPolizas.SetDateTimePicker(2, true);
	m_LCPolizas.SetDateTimePicker(3, true);
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCPolizas.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCPolizas.AutoSizeColumns();

	if(m_LCPolizas.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCPolizas.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCPolizas.GetColumnWidth(2));
		m_LCPolizas.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCPolizas.SetColumnWidth(2,TAMANO_DATECTRL);
	}
	if(m_LCPolizas.GetColumnWidth(3)<TAMANO_DATECTRL) 
		m_LCPolizas.SetColumnWidth(3,TAMANO_DATECTRL);


	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha");
	m_LCDocumentos.AddColumn("Ubicación");

	m_LCDocumentos.Mensaje="No hay documentos";

	m_LCDocumentos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	m_LCAdiciones.Init();
	m_LCAdiciones.SetEdit(m_LCAdiciones.AddColumn("Valor", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCAdiciones.SetEdit(m_LCAdiciones.AddColumn("Tiempo", CListCtrlXP::tipocol_numero), CListCtrlXP::tipocol_numero);
	m_LCAdiciones.SetDateTimePicker(m_LCAdiciones.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora));

	m_LCAdiciones.Mensaje="No hay adiciones";
	m_LCAdiciones.AutoSizeColumns();

	m_LCAdiciones.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCAdiciones.AutoSizeColumns();

	m_LCSuspenciones.Init();
	m_LCSuspenciones.SetDateTimePicker(m_LCSuspenciones.AddColumn("Suspensión"));
	m_LCSuspenciones.SetDateTimePicker(m_LCSuspenciones.AddColumn("Tiempo"), true);

	m_LCSuspenciones.Mensaje="No hay suspensiones";
	m_LCSuspenciones.AutoSizeColumns();

	m_LCSuspenciones.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCSuspenciones.AutoSizeColumns();

	m_CBConsorcio.AddString("(Ninguno)");

	CQuery query("shared");
	query+="id";
	query+="nombre";

	m_pConector->Query(query.GetSelect("nReservado='3' AND (szReservado IS NULL OR szReservado!=-1)"), query_unidades, this);
	m_pConector->Query(query.GetSelect("nReservado='36' AND (szReservado IS NULL OR szReservado!=-1)"), query_consorcios, this);

	query.SetTabla("entidades");
	m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_clientes, this);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CFichaTecnicaView::OnBnClickedOk()
{
	CQuery contrato("contratos");
	CString temp;
	CMyTime tiempo;

	if(m_CBUnidad.SelectedIndex==-1) {
		SetErrorEx(&m_CBUnidad, "Debe selecccionar una unidad.", 2, "ficha tecnica");
		return;
	}
	temp.Format("%d",m_CBUnidad.SelectedData);
	contrato["unidad"]=temp;
	if(m_CBCliente.SelectedIndex==-1) {
		SetErrorEx(&m_CBCliente, "Debe selecccionar un cliente.", 2, "ficha tecnica");
		return;
	}
	temp.Format("%d",m_CBCliente.SelectedData);
	contrato["cliente"]= temp;
	if(m_EAno.Text.IsEmpty()) {
		SetErrorEx(&m_EAno, "Debe ingresar un año.", 2, "ficha tecnica");
		return;
	}
	if(m_CBConsorcio.SelectedIndex==-1) {
		SetErrorEx(&m_CBConsorcio, "Por favor seleccione un consorcio.", 2, "ficha tecnica");
		return;
	}
	contrato["ano"]= m_EAno.Text;
	contrato["numero"]=m_ENumeroContrato.Text;
	contrato["objeto"]=m_EObjeto.Text;
	m_DTInicio.GetTime(tiempo);
	contrato["inicial"]= tiempo.GetFormatoMysql();
	m_DTFinal.GetTime(tiempo);
	contrato["final"]= tiempo.GetFormatoMysql();
	contrato["valor"]= m_EValor.Number;
	contrato["director"]= m_EDirectorProyecto.Text;
	contrato["factibilidad"]= m_EFactibilidad.Text;
	contrato["centrodecosto"]= m_ECentroDeCosto.Text;
	contrato["estado"]= m_BOcultar.GetCheck() ? "-1" : "";
	temp="";
	if(m_CBConsorcio.SelectedData!=0) {
		
		temp.Format("%d", m_CBConsorcio.SelectedData);
	}
	contrato["consorcio"]= temp;
	m_pConector->Query("START TRANSACTION;");

	if(m_szID.IsEmpty()) { // nuevo
		CStringArray valores;
		if(m_pConector->QueryModal(contrato.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szID=valores[0];
	} else {
		m_pConector->Query(contrato.GetUpdate("id='" +  m_szID + "'"));
	}
	m_pConector->Query(InsertModification(m_szID));

	CQuery detalle("datos_generales_contrato");

	detalle["plazo"]=m_EPlazo.Text;
	detalle["total"]=m_ETotal.Number;
	detalle["representante_legal"]=m_ERepresentante.Text;
	detalle["director"]=m_EDirector.Text;
	detalle["interventor"]=m_EInterventor.Text;
	detalle["telefono"]=m_ETelefono.Text;
	detalle["email"]=m_EEmail.Text;
	detalle["celular"]=m_ECelular.Text;
	detalle["observaciones"]=m_EObservacionesGeneral.Text;

	if(m_szDetalleID.IsEmpty()) {
		detalle["contrato"]= m_szID;
		m_pConector->Query(detalle.GetInsert());
	} else {
		m_pConector->Query(detalle.GetUpdate("contrato='" + m_szID + "'"));
	}
	// insertamos los tiempos
	CQuery tiempos("tiempo_contrato");

	tiempos["observaciones"]= m_ETiemposObservaciones.Text;
	m_DTActaInicio.GetTime(tiempo);
	tiempos["acta_inicio"]=tiempo.GetFormatoMysql();
	m_DTTerminacionInicial.GetTime(tiempo);
	tiempos["terminacion_inicial"]= tiempo.GetFormatoMysql();
	m_DTTerminacionFinal.GetTime(tiempo);
	tiempos["terminacion_final"]= tiempo.GetFormatoMysql();
	
	if(m_szTiemposID.IsEmpty()) {
		tiempos["contrato"]= m_szID;
		m_pConector->Query(tiempos.GetInsert());
	} else {
		m_pConector->Query(tiempos.GetUpdate("contrato='" + m_szID + "'"));
	}

	// insertamos las polizas
	for(int i=0; i<m_LCPolizas.GetItemCount(); i++) {
		temp.Empty();
		if(m_LCPolizas.GetItemData(i))
			temp.Format("id='%d'", m_LCPolizas.GetItemData(i));

		CQuery polizas("poliza_contrato");
		if(m_LCPolizas.GetItemText(i,0).IsEmpty() || m_LCPolizas.GetItemText(i,1).IsEmpty()) {
			if(temp.IsEmpty())
				continue;
		}

		polizas["tipo"]=m_LCPolizas.GetItemText(i,0);
		polizas["aseguradora"]=m_LCPolizas.GetItemText(i,1);
		CMyTime tiempo;
		tiempo.ParseDateTime(m_LCPolizas.GetItemText(i,2));
		polizas["desde"]=tiempo.GetFormatoMysql();
		tiempo.ParseDateTime(m_LCPolizas.GetItemText(i,3));
		polizas["hasta"]=tiempo.GetFormatoMysql();
		if(temp.IsEmpty()) {
			polizas["contrato"]= m_szID;
			m_pConector->Query(polizas.GetInsert());
		} else {
			m_pConector->Query(polizas.GetUpdate(temp));
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documentos_contrato");
		if(info->m_szDocumento.IsEmpty()) {
			if(temp.IsEmpty())
				continue;
		}
		ASSERT(info);
		documentos["documento"]=info->m_szDocumento;
		documentos["nombre"]=info->m_szArchivo;
		documentos["fecha"]= info->m_dtFecha.GetFormatoMysql();
		documentos["ubicacion"]= info->m_szUbicacion;
		if(info->HasFile()) {
			if(temp.IsEmpty()) 
				documentos["contrato"]= m_szID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["contrato"]= m_szID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}
	
	for(int i=0; i<m_LCAdiciones.GetItemCount(); i++) {

		CQuery adiciones("adiciones_contrato");

		adiciones["valor"]=CEditFloat::GetNormal(m_LCAdiciones.Text[i][0]);
		adiciones["tiempo"]= m_LCAdiciones.Text[i][1];
		CMyTime tiempo;
		tiempo.ParseDateTime(m_LCAdiciones.Text[i][2]);
		adiciones["fecha"]=tiempo.GetFormatoMysql();

		if(m_LCAdiciones.GetItemData(i)) {
			
			temp.Format("id='%d'", m_LCAdiciones.GetItemData(i));
			m_pConector->Query(adiciones.GetUpdate(temp));
		} else {

			adiciones["contrato"]=m_szID;
			m_pConector->Query(adiciones.GetInsert());
		}
	}

	for(int i=0; i<m_LCSuspenciones.GetItemCount(); i++) {

		CQuery suspenciones("supenciones_contrato");

		CMyTime tiempo;
		tiempo.ParseDateTime(m_LCSuspenciones.Text[i][0]);
		suspenciones["suspencion"]=tiempo.GetFormatoMysql();
		tiempo.ParseDateTime(m_LCSuspenciones.Text[i][1]);
		suspenciones["reinicio"]= tiempo.GetFormatoMysql();

		if(m_LCSuspenciones.GetItemData(i)) {

			temp.Format("id='%d'", m_LCSuspenciones.GetItemData(i));
			m_pConector->Query(suspenciones.GetUpdate(temp));
		} else {

			suspenciones["contrato"]=m_szID;
			m_pConector->Query(suspenciones.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	((CMDIFrameWndXP *) AfxGetMainWnd())->SendMessageBroadCast(WM_CHANGECONTRATOS);
	OnBnClickedCancel();
}

void CFichaTecnicaView::OnBnClickedCancel()
{
	Clean();
	m_szID="";
	m_szDetalleID="";
	m_szTiemposID="";
	m_szNumero="";
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM contratos",query_maxcontrato, this);
	m_LCPolizas.AddItem("Anticipo");
	m_LCPolizas.AddItem("Cumplimiento");
	m_LCPolizas.AddItem("Salarios y Prestaciones");
	m_LCPolizas.AddItem("Calidad");
	m_LCPolizas.AutoSizeColumns();
	if(m_LCPolizas.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCPolizas.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCPolizas.GetColumnWidth(2));
		m_LCPolizas.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCPolizas.SetColumnWidth(2,TAMANO_DATECTRL);
	}
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	SetError("Listo", &m_ENumero);
}

void CFichaTecnicaView::Clean() {

	m_szID="";
	m_szOldFactibilidad="";
	m_szDetalleID="";
	m_szTiemposID="";
	m_EObjeto.Text="";
	m_CBUnidad.Text="";
	m_ENumeroContrato.Text="";
	m_EDirectorProyecto.Text="";

	CMyTime tiempo(true);
	m_DTInicio.SetTime(tiempo);
	tiempo.m_status= COleDateTime::error;
	m_DTFinal.SetTime(tiempo);

	m_EPlazo.Text="";
	m_EValor.Text="";
	m_ETotal.Text="";
	m_ERepresentante.Text="";
	m_EDirector.Text="";
	m_EInterventor.Text="";
	m_ETelefono.Text="";
	m_EEmail.Text="";
	m_ECelular.Text="";
	m_EObservacionesGeneral.Text="";
	m_CBCliente.Text="";
	m_EAno.Text="";
	m_EFactibilidad.Text="";
	m_ECentroDeCosto.Text="";
	m_BOcultar.SetCheck(0);
	m_CBConsorcio.SelectedData=0;

	// tiempos
	m_DTActaInicio.SetTime(tiempo);
	m_DTTerminacionInicial.SetTime(tiempo);
	m_DTTerminacionFinal.SetTime(tiempo);
	m_ETiemposObservaciones.Text="";

	// polizas
	m_LCPolizas.DeleteAllItems();

	// documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	m_LCDocumentos.AutoSizeColumns();
	m_LCAdiciones.DeleteAllItems();
	m_LCAdiciones.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}
}

LRESULT CFichaTecnicaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contrato) {

				m_szID=query["id"];
				m_CBUnidad.SelectedData= atoi(query["unidad"]);
				m_CBCliente.SelectedData= atoi(query["cliente"]);
				m_EAno.Text=query["ano"];

				m_EObjeto.Text= query["objeto"];
				CMyTime tiempo(query["inicial"]);
				m_DTInicio.SetTime(tiempo);
				tiempo.SetStringDateTime(query["final"]);
				m_DTFinal.SetTime(tiempo);
				m_EValor.Number= query["valor"];
				m_EDirectorProyecto.Text= query["director"];
				m_ENumeroContrato.Text=query["numero"];
				m_EFactibilidad.Text=query["factibilidad"];
				m_ECentroDeCosto.Text=query["centrodecosto"];
				m_BOcultar.SetCheck(query["estado"]=="-1");
				m_CBConsorcio.SelectedData=atoi(query["consorcio"]);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				if(m_EObjeto.Text.IsEmpty())
					OnEnKillfocusEfactibilidad();
				else m_szOldFactibilidad= m_EFactibilidad.Text;
				
				CQuery detalle("datos_generales_contrato");
				detalle+="plazo";
				detalle+="adicion";
				detalle+="adicion2";
				detalle+="total";
				detalle+="representante_legal";
				detalle+="director";
				detalle+="interventor";
				detalle+="telefono";
				detalle+="email";
				detalle+="celular";
				detalle+="observaciones";
				
				m_pConector->Query(detalle.GetSelect("contrato='" +  m_szID + "'"), query_detalle, this);
				CQuery tiempos("tiempo_contrato");

				tiempos+="tiempos";
				tiempos+="acta_inicio";
				tiempos+="terminacion_inicial";
				tiempos+="adicion1";
				tiempos+="adicion2";
				tiempos+="terminacion_final";
				tiempos+="observaciones";

				m_pConector->Query(tiempos.GetSelect("contrato='" +  m_szID + "'"), query_tiempos, this);

				CQuery adiciones("adiciones_contrato");
				
				adiciones+="id";
				adiciones+="valor";
				adiciones+="tiempo";
				adiciones+="fecha";

				m_pConector->Query(adiciones.GetSelect("contrato='" +  m_szID + "'"), query_adiciones, this);
				m_LCAdiciones.Mensaje="Cargando adiciones";
				
				CQuery suspenciones("supenciones_contrato");

				suspenciones+="id";
				suspenciones+="suspencion";
				suspenciones+="reinicio";

				m_pConector->Query(suspenciones.GetSelect("contrato='" +  m_szID + "'"), query_suspenciones, this);
				m_LCAdiciones.Mensaje="Cargando suspensiones";

				CQuery polizas("poliza_contrato");

				polizas+="id";
				polizas+="tipo";
				polizas+="aseguradora";
				polizas+="desde";
				polizas+="hasta";

				m_LCPolizas.DeleteAllItems();
				m_LCPolizas.Mensaje="Cargando pólizas";

				m_pConector->Query(polizas.GetSelect("contrato='" +  m_szID + "'"), query_polizas, this);

				// documentos
				CQuery documentos("documentos_contrato");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("contrato='" +  m_szID + "'"), query_documentos, this);

				SetModificacion(m_szID);

			} else if(query.GetID()==query_maxcontrato) {
				m_szDetalleID="";
				m_szTiemposID="";
				m_szID="";
				m_ENumero.Text=m_szNumero=query[0];
				m_ENumero.SetSel(0,-1);
			} else if(query.GetID()==query_unidades) {
				m_CBUnidad.SetItemData(m_CBUnidad.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_consorcios) {
				m_CBConsorcio.SetItemData(m_CBConsorcio.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_clientes) {
				m_CBCliente.SetItemData(m_CBCliente.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_detalle) {

				m_szDetalleID= m_szID;
				m_EPlazo.Text=query["plazo"];
				m_ETotal.Number=query["total"];
				m_ERepresentante.Text=query["representante_legal"];
				m_EDirector.Text=query["director"];
				m_EInterventor.Text=query["interventor"];
				m_ETelefono.Text=query["telefono"];
				m_EEmail.Text= query["email"];
				m_ECelular.Text= query["celular"];
				m_EObservacionesGeneral.Text= query["observaciones"];
			} else if(query.GetID()==query_tiempos) {
				
				m_szTiemposID= m_szID;

				m_ETiemposObservaciones.Text=query["observaciones"];

				CMyTime tiempo(query["acta_inicio"]);

				m_DTActaInicio.SetTime(tiempo);
				tiempo.SetStringDateTime(query["terminacion_inicial"]);
				m_DTTerminacionInicial.SetTime(tiempo);
				tiempo.SetStringDateTime(query["terminacion_final"]);
				m_DTTerminacionFinal.SetTime(tiempo);
			} else if(query.GetID()==query_polizas) {

				int pos= m_LCPolizas.AddItem(query["tipo"]);
				m_LCPolizas.SetItemData(pos, atoi(query["id"]));
				m_LCPolizas.SetItemText(pos, 1, query["aseguradora"]);
				CMyTime tiempo(query["desde"]);
				m_LCPolizas.SetItemText(pos, 2, tiempo.GetFecha());
				tiempo.SetStringDateTime(query["hasta"]);
				m_LCPolizas.SetItemText(pos, 3, tiempo.GetFecha());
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
			} else if(query.GetID()==query_adiciones) {

				int pos= m_LCAdiciones.AddItem(CEditFloat::GetFormatNumber(query["valor"]));
				m_LCAdiciones.SetItemData(pos, atoi(query["id"]));
				m_LCAdiciones.SetItemText(pos, 1, query["tiempo"]);
				m_LCAdiciones.SetItemText(pos, 2, CMyTime(query["fecha"]).GetFecha());
			} else if(query.GetID()==query_suspenciones) {

				CMyTime tiempo(query["suspencion"]);
				int pos= m_LCSuspenciones.AddItem(tiempo.GetFecha());
				tiempo.SetStringDateTime(query["reinicio"]);
				m_LCSuspenciones.SetItemText(pos, 1, tiempo.GetFecha());
				m_LCSuspenciones.SetItemData(pos, atoi(query["id"]));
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
			} else if(query.GetID()==query_factibilidad) {
				m_EObjeto.Text=query["objeto"];
			}
			break;
		case QUERY_EMPTY:
			if(query.GetID()==query_contrato) {
				OnBnClickedCancel();
			}
			break;
		case THREAD_END:
			if(query.GetID()==query_polizas) {
				m_LCPolizas.AutoSizeColumns();
				if(m_LCPolizas.GetColumnWidth(2)<TAMANO_DATECTRL) {
					int tamano= m_LCPolizas.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCPolizas.GetColumnWidth(2));
					m_LCPolizas.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
					m_LCPolizas.SetColumnWidth(2,TAMANO_DATECTRL);
				}
				m_LCPolizas.Mensaje="No se encontraron pólizas.";
			} else if(query.GetID()==query_documentos) {
				m_LCDocumentos.AutoSizeColumns();
				if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
					int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
					m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
					m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
				}
				m_LCDocumentos.Mensaje="No se encontraron documentos.";
			} else if(query.GetID()==query_adiciones) {
				m_LCAdiciones.AutoSizeColumns();
				m_LCAdiciones.Mensaje="No se encontraron adiciones";
				OnEnChangeEvalor();
			}
			break;
	}
	return 0;
}
void CFichaTecnicaView::OnDestroy()
{
	m_ENumero.Text="";
	m_EFactibilidad.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}

void CFichaTecnicaView::OnEnKillfocusEcontrato()
{
	CString temp= m_ENumero.Text;
	if(temp==m_szNumero || temp.IsEmpty())
		return;
	m_szNumero= temp;

	CQuery query("contratos");

	query+="id";
	query+="unidad";
	query+="objeto";
	query+="inicial";
	query+="final";
	query+="valor";
	query+="cliente";
	query+="ano";
	query+="director";
	query+="numero";
	query+="factibilidad";
	query+="centrodecosto";
	query+="estado";
	query+="consorcio";

	m_pConector->Query(query.GetSelect("id='" + m_szNumero + "'"), query_contrato, this);
}

void CFichaTecnicaView::OnBnClickedBmenos()
{
	if(m_LCPolizas.SelectedIndex==-1)
		return;
	if(m_LCPolizas.GetItemData(m_LCPolizas.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM poliza_contrato WHERE id='%d'", m_LCPolizas.GetItemData(m_LCPolizas.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szID));
	}
	m_LCPolizas.DeleteItem(m_LCPolizas.SelectedIndex);
}

void CFichaTecnicaView::OnBnClickedBmas()
{
	int pos= m_LCPolizas.AddItem("Nuevo");
	m_LCPolizas.EditCampo(0, pos);
}

void CFichaTecnicaView::OnBnClickedBfiltrar()
{
	if(m_CBUnidad.SelectedIndex==-1 && 
		m_CBCliente.SelectedIndex==-1 && 
		m_EAno.GetWindowTextLength()==0) {
			SetErrorEx(&m_CBUnidad, "Debe seleccionar un criterio para el filtro", 2, "filtrofichatecnica");
			return;
	}

	CString query,temp;
	if(m_CBUnidad.SelectedIndex!=-1) 
		query.Format(" unidad='%d' ", m_CBUnidad.SelectedData);
	if(m_CBCliente.SelectedIndex!=-1) {
		if(!query.IsEmpty())
			query+=" AND ";
		temp.Format(" cliente='%d' ", m_CBCliente.SelectedData);
		query+=temp;
	}
	if(m_EAno.GetWindowTextLength()) {
		if(!query.IsEmpty())
			query+=" AND ";
		temp.Format(" ano='%s' ", m_EAno.Text);
		query+=temp;
	}
	CFiltroFichaTecnicaDlg dlg(m_pConector, query);
	if(dlg.DoModal()==IDOK) {
		OnBnClickedCancel();
		m_pConector->KillQuery(query_maxcontrato,this);
		m_ENumero.Text=dlg.m_szSeleccion;
		OnEnKillfocusEcontrato();
	}
}

void CFichaTecnicaView::OnBnClickedBmenosdocumentos()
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
		temp.Format("DELETE FROM documentos_contrato WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CFichaTecnicaView::OnBnClickedBmasdocumentos()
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

void CFichaTecnicaView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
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

void CFichaTecnicaView::OnEditarDocumento() {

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

void CFichaTecnicaView::OnVerDocumento() {
	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documentos_contrato WHERE id='%d'", info->GetID());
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

void CFichaTecnicaView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
			OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CFichaTecnicaView::OnNMRClickLadiciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	*pResult = 0;
}

void CFichaTecnicaView::OnBnClickedBmasadiciones()
{
	int pos= m_LCAdiciones.AddItem("");
	m_LCAdiciones.EditCampo(0, pos);
}

void CFichaTecnicaView::OnBnClickedBmenosadiciones()
{
	if(m_LCAdiciones.SelectedIndex==-1)
		return;
	if(m_LCAdiciones.GetItemData(m_LCAdiciones.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM adiciones_contrato WHERE id='%d'", m_LCAdiciones.GetItemData(m_LCAdiciones.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szID));
	}
	m_LCAdiciones.DeleteItem(m_LCAdiciones.SelectedIndex);
}

void CFichaTecnicaView::OnBnClickedBmassuspenciones()
{
	int pos= m_LCSuspenciones.AddItem("");
	m_LCSuspenciones.EditCampo(0, pos);
}

void CFichaTecnicaView::OnBnClickedBmenossuspenciones()
{
	if(m_LCSuspenciones.SelectedIndex==-1)
		return;
	if(m_LCSuspenciones.GetItemData(m_LCSuspenciones.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM supenciones_contrato WHERE id='%d'", m_LCSuspenciones.GetItemData(m_LCSuspenciones.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szID));
	}
	m_LCSuspenciones.DeleteItem(m_LCSuspenciones.SelectedIndex);
}

void CFichaTecnicaView::OnLvnKeydownLadiciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosadiciones();
	*pResult = 0;
}

void CFichaTecnicaView::OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosdocumentos();
	*pResult = 0;
}

void CFichaTecnicaView::OnLvnKeydownLpolizas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CFichaTecnicaView::OnLvnKeydownLsuspenciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenossuspenciones();
	*pResult = 0;
}

void CFichaTecnicaView::OnEnChangePlazo() {

	if(atoi(m_EPlazo.Text)) {
		
		CMyTime inicio;
		COleDateTimeSpan span(atoi(m_EPlazo.Text),0,0,0);
		m_DTInicio.GetTime(inicio);
		if(inicio.EsValido()) {
			inicio= inicio+span;
			m_DTFinal.SetTime(inicio);
		}
	} else {
		CMyTime tiempo;
		tiempo.m_status= COleDateTime::error;
		m_DTFinal.SetTime(tiempo);
	}
}

void CFichaTecnicaView::OnDTNTimeChangeTerminacion(NMHDR *pNMHDR, LRESULT *pResult) {

	CMyTime inicio, final;
	m_DTInicio.GetTime(inicio);
	m_DTFinal.GetTime(final);
	VERIFY(final.EsValido());
	VERIFY(inicio.EsValido());
	if(inicio.EsValido() && final.EsValido()) {

		COleDateTimeSpan span;
		span= final-inicio;
		CString temp;
		temp.Format("%d", span.GetDays());
		m_EPlazo.Text= temp;
	} else m_EPlazo.Text="";
	*pResult= 0;
}

void CFichaTecnicaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CFichaTecnicaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CFichaTecnicaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szID.IsEmpty());
}
void CFichaTecnicaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CFichaTecnicaView::OnFileSendMailRange(UINT id) {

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


void CFichaTecnicaView::OnEnChangeEvalor()
{
	double total= atof(m_EValor.Number);
	for(int i=0; i<m_LCAdiciones.GetItemCount(); i++) 
		total+=atof(CEditFloat::GetNormal(m_LCAdiciones.GetItemText(i, 0)));
	m_ETotal.SetNumero(total);
}

void CFichaTecnicaView::OnEnChangeEtotal()
{
	
}

void CFichaTecnicaView::OnLvnEndlabeleditLadiciones(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMITEMACTIVATE *pDispInfo = reinterpret_cast<NMITEMACTIVATE*>(pNMHDR);
	if(pDispInfo->iSubItem==0) 
		OnEnChangeEvalor();
	*pResult = 0;
}



BOOL CFichaTecnicaView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CFichaTecnicaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CFichaTecnicaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CFichaTecnicaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CFichaTecnicaView::OnEnKillfocusEfactibilidad()
{
	CString temp= m_EFactibilidad.Text;
	if(temp==m_szOldFactibilidad || temp.IsEmpty())
		return;
	m_szOldFactibilidad= temp;

	CQuery query("factibilidad");

	query["objeto"]="factibilidad.objeto";
	// query["entidad"]=".entidad";
	
	m_pConector->Query(query.GetSelect("factibilidad.id='" + m_szOldFactibilidad+ "'"), query_factibilidad, this);
}

void CFichaTecnicaView::OnBnClickedBfiltrarfactibiliada()
{

	if(m_EObjeto.Text.IsEmpty()) {
		this->SetError("Por favor ingrese una parte del objeto", &m_EObjeto, 2);
		return;
	}
	CQuery query("factibilidad");

	query["Número"]="id";
	query["Objeto"]="objeto";

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("objeto LIKE '%" + m_EObjeto.Text + "%'"), "Objeto " + m_EObjeto.Text);
	if(dlg) {
		m_szOldFactibilidad="";
		m_EFactibilidad.Text= dlg->GetSeleccion();
		OnEnKillfocusEfactibilidad();
		delete dlg;
	}
}
