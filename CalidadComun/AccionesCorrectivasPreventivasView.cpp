// AccionesCorrectivasPreventivasView.cpp : implementation file
//

#include "stdafx.h"
#include "calidadcomun.h"
#include "AccionesCorrectivasPreventivasView.h"
# include "../comun/comun.h"
# include "../comun/FichaTecnicaDocumentoDlg.h"

# define TAMANO_DATECTRL	100
// CAccionesCorrectivasPreventivasView

IMPLEMENT_DYNCREATE(CAccionesCorrectivasPreventivasView, CFormViewOrganizationExample17)

CAccionesCorrectivasPreventivasView::CAccionesCorrectivasPreventivasView()
	: CFormViewOrganizationExample17(CAccionesCorrectivasPreventivasView::IDD)
{
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-010","4","07/02/2010");
}

CAccionesCorrectivasPreventivasView::~CAccionesCorrectivasPreventivasView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CAccionesCorrectivasPreventivasView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_CFUENTE, m_CBFuente);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_EDescripcion);
	DDX_Control(pDX, IDC_EANALISIS, m_EAnalisis);
	DDX_Control(pDX, IDC_EREALIZADOPOR, m_ERealizadoPor);
	DDX_Control(pDX, IDC_LPLANES, m_LCPlanes);
	DDX_Control(pDX, IDC_EPROPUESTOPOR, m_EPropuestoPor);
	DDX_Control(pDX, IDC_BADD, m_BMas);
	DDX_Control(pDX, IDC_BDEL, m_BMenos);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_CPROCESO, m_CBProceso);
	DDX_Control(pDX, IDC_CESTADO, m_CBEstado);
	DDX_Control(pDX, IDC_ECIERRE, m_ECierre);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMASDOCUMENTOS, m_BMasDocumentos);
	DDX_Control(pDX, IDC_BMENOSDOCUMENTOS, m_BMenosDocumentos);
	DDX_Control(pDX, IDC_CACCIONEFICAZ, m_CBAccionEficaz);
	DDX_Control(pDX, IDC_ENUEVACCION, m_ENuevaAccion);
	DDX_Control(pDX, IDC_EPLAZO, m_EPlazo);
	DDX_Control(pDX, IDC_DCUMPLIMIENTO, m_DTCumplimiento);
	DDX_Control(pDX, IDC_EVERIFICADOPOR, m_EVerificadoPor);
	DDX_Control(pDX, IDC_ESEGUIMIENTO, m_ESeguimiento);
}

BEGIN_MESSAGE_MAP(CAccionesCorrectivasPreventivasView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CAccionesCorrectivasPreventivasView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LPLANES, &CAccionesCorrectivasPreventivasView::OnNMRClickLplanes)
	ON_BN_CLICKED(IDOK, &CAccionesCorrectivasPreventivasView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAccionesCorrectivasPreventivasView::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BDEL, &CAccionesCorrectivasPreventivasView::OnBnClickedBdel)
	ON_BN_CLICKED(IDC_BADD, &CAccionesCorrectivasPreventivasView::OnBnClickedBadd)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBdel)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPLANES, &CAccionesCorrectivasPreventivasView::OnLvnKeydownLplanes)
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
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CAccionesCorrectivasPreventivasView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CAccionesCorrectivasPreventivasView::OnNMDblclkLdocumentos)
	ON_BN_CLICKED(IDC_BMASDOCUMENTOS, &CAccionesCorrectivasPreventivasView::OnBnClickedBmasdocumentos)
	ON_BN_CLICKED(IDC_BMENOSDOCUMENTOS, &CAccionesCorrectivasPreventivasView::OnBnClickedBmenosdocumentos)
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenosdocumentos)
	ON_MESSAGE(WM_ACCIONESCORRECTIVAS, OnAccionCorrectiva)
	ON_BN_CLICKED(IDC_CACCIONEFICAZ, &CAccionesCorrectivasPreventivasView::OnBnClickedCaccioneficaz)
END_MESSAGE_MAP()


// CAccionesCorrectivasPreventivasView diagnostics

#ifdef _DEBUG
void CAccionesCorrectivasPreventivasView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CAccionesCorrectivasPreventivasView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CAccionesCorrectivasPreventivasView message handlers
void CAccionesCorrectivasPreventivasView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Acciones correctivas y preventivas");
	
	m_EDescripcion.InitMultiline();
	m_EDescripcion.Mensaje="de la no conformidad";
	m_EAnalisis.InitMultiline();
	m_EAnalisis.Mensaje="de causas";
	m_ECierre.InitMultiline();
	m_ECierre.Mensaje="a la no conformidad";
	m_ESeguimiento.InitMultiline();
	m_ESeguimiento.Mensaje="a las acciones tomadas";

	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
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
	
	m_LCPlanes.Init();

	m_LCPlanes.SetEdit(m_LCPlanes.AddColumn("Acción"));
	m_LCPlanes.SetEdit(m_LCPlanes.AddColumn("Responsable"));
	m_LCPlanes.SetEdit(m_LCPlanes.AddColumn("Plazo"));
	m_LCPlanes.SetEdit(m_LCPlanes.AddColumn("Cumplimiento"));
	m_LCPlanes.SetEdit(m_LCPlanes.AddColumn("Verificado por"));
	
	m_LCPlanes.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCPlanes.AutoSizeColumns();
	m_LCPlanes.Mensaje="No hay planes";

	m_CBProceso.AddString("Propuestas y licitaciones");
	m_CBProceso.AddString("Contratos");
	m_CBProceso.AddString("Realización de producto");
	m_CBProceso.AddString("Compras y servicios");
	m_CBProceso.AddString("Financiero");
	m_CBProceso.AddString("Gestión de recursos humanos");
	m_CBProceso.AddString("Planeación Estratégica");
	m_CBProceso.AddString("Calidad");

	m_CBEstado.SetItemData(m_CBEstado.AddString("Abierta"), 1);
	m_CBEstado.SetItemData(m_CBEstado.AddString("Cerrada"), 2);

	m_CBAccionEficaz.SetNextSectionCtrl(m_BAceptar);
	m_CBAccionEficaz.SetEnable(false);
	m_CBAccionEficaz.AddControlledDlgItem(m_EVerificadoPor.GetDlgCtrlID());
	OnBnClickedCaccioneficaz();
	m_CBAccionEficaz.UpdateControlledDlgItems();

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=13 AND (szReservado IS NULL OR szReservado!=-1)"), query_tipo, this);
	m_pConector->Query(query.GetSelect("nReservado=14 AND (szReservado IS NULL OR szReservado!=-1)"), query_fuente, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CAccionesCorrectivasPreventivasView::OnDestroy()
{
	m_ENumero.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}

void CAccionesCorrectivasPreventivasView::Clean()
{
	CMyTime tiempo= CMyTime(true);
	m_szCurrentID="";
	m_CBProceso.Text=m_szProceso;
	m_ECierre.Text="";
	m_ESeguimiento.Text="";
	m_DTFecha.SetTime(tiempo);
	m_CBTipo.Text="";
	m_CBFuente.Text="";
	m_EDescripcion.Text="";
	m_EAnalisis.Text="";
	m_ERealizadoPor.Text="";
	m_CBEstado.Text="";
	m_LCPlanes.DeleteAllItems();
	m_EPropuestoPor.Text="";

	m_CBAccionEficaz.SetCheck(0);
	OnBnClickedCaccioneficaz();
	m_CBAccionEficaz.UpdateControlledDlgItems();
	m_ENuevaAccion.Text="";
	m_EPlazo.Text="";
	tiempo.m_status= tiempo.error;
	m_DTCumplimiento.SetTime(tiempo);
	m_EVerificadoPor.Text="";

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

void CAccionesCorrectivasPreventivasView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery accion("accion");

	accion+="fecha";
	accion+="tipo";
	accion+="fuente";
	accion+="descripcion";
	accion+="formuladapor";
	accion+="analisis";
	accion+="analisispor";
	accion+="proceso";
	accion+="estado";
	accion+="cierre";
	accion+="fueeficaz";
	accion+="nuevaccion";
	accion+="plazo";
	accion+="cumplimiento";
	accion+="verificadopor";
	accion+="seguimiento";

	m_pConector->Query(accion.GetSelect("id='" + temp + "'"),query_accion, this);
}

void CAccionesCorrectivasPreventivasView::OnNMRClickLplanes(NMHDR *pNMHDR, LRESULT *pResult)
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

void CAccionesCorrectivasPreventivasView::OnBnClickedOk()
{
	CQuery accion("accion");
	CMyTime tiempo;
	CString temp;

	if(m_CBProceso.SelectedIndex==-1) {
		SetErrorEx(&m_CBProceso, "Por favor seleccione un proceso", 2, "accionescorrectivas");
		return;
	}
	if(m_CBFuente.SelectedIndex==-1) {
		SetErrorEx(&m_CBFuente, "Por favor seleccione una fuente", 2, "accionescorrectivas");
		return;
	}

	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo", 2, "accionescorrectivas");
		return;
	}
	if(m_CBEstado.SelectedIndex==-1) {

		SetErrorEx(&m_CBEstado, "Por favor seleccione un estado", 2, "accionescorrectivas");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	accion["fecha"]=tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBTipo.SelectedData);
	accion["tipo"]=temp;
	temp.Format("%d", m_CBFuente.SelectedData);
	accion["fuente"]=temp;
	accion["descripcion"]=m_EDescripcion.Text;
	accion["formuladapor"]=m_EPropuestoPor.Text;
	accion["analisis"]=m_EAnalisis.Text;
	accion["analisispor"]=m_ERealizadoPor.Text;
	accion["proceso"]= m_CBProceso.Text;
	temp.Format("%d", m_CBEstado.SelectedData);
	accion["estado"]=temp;
	accion["cierre"]=m_ECierre.Text;
	accion["seguimiento"]=m_ESeguimiento.Text;

	temp.Format("%d", m_CBAccionEficaz.GetCheck());
	accion["fueeficaz"]= temp;
	accion["nuevaccion"]= m_ENuevaAccion.Text;
	accion["plazo"]= m_EPlazo.Text;
	m_DTCumplimiento.GetTime(tiempo);
	accion["cumplimiento"]= tiempo.GetFormatoMysql();
	accion["verificadopor"]= m_EVerificadoPor.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;

		if(m_pConector->QueryModal(accion.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(accion.GetUpdate("id='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCPlanes.GetItemCount(); i++) {

		CQuery acciones("acciones");

		acciones["szaccion"]= m_LCPlanes.GetItemText(i, 0);
		acciones["responsable"]= m_LCPlanes.GetItemText(i, 1);
		acciones["plazo"]= m_LCPlanes.GetItemText(i, 2);
		acciones["cumplimiento"]= m_LCPlanes.GetItemText(i, 3);
		acciones["verificadopor"]= m_LCPlanes.GetItemText(i, 4);

		if(m_LCPlanes.GetItemData(i)) {
			temp.Format("id='%d'", m_LCPlanes.GetItemData(i));
			m_pConector->Query(acciones.GetUpdate(temp));
		} else {
			acciones["accion"]= m_szCurrentID;
			m_pConector->Query(acciones.GetInsert());
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documentos_acciones");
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
				documentos["accion"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["accion"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}
	m_pConector->Query("COMMIT;");

	OnBnClickedCancel();
}

void CAccionesCorrectivasPreventivasView::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szCurrentID="";
	m_szOldNumero="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM accion", query_numero, this);
	Clean();
}

void CAccionesCorrectivasPreventivasView::OnBnClickedBdel()
{
	if(m_LCPlanes.SelectedIndex==-1)
		return;
	if(m_LCPlanes.GetItemData(m_LCPlanes.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)) {
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM acciones WHERE id='%d'", m_LCPlanes.GetItemData(m_LCPlanes.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCPlanes.DeleteItem(m_LCPlanes.SelectedIndex);	
}

void CAccionesCorrectivasPreventivasView::OnEditar() {

	if(m_LCPlanes.SelectedIndex==-1)
		return;
	m_LCPlanes.EditCampo(0, m_LCPlanes.SelectedIndex);
}

void CAccionesCorrectivasPreventivasView::OnBnClickedBadd()
{
	m_LCPlanes.EditCampo(0,m_LCPlanes.AddItem("Nuevo"));
}

LRESULT CAccionesCorrectivasPreventivasView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_accion) {
				
				m_szCurrentID= m_szOldNumero;
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_CBTipo.SelectedData= atoi(query["tipo"]);
				m_CBFuente.SelectedData= atoi(query["fuente"]);
				m_EDescripcion.Text= query["descripcion"];
				m_EPropuestoPor.Text= query["formuladapor"];
				m_EAnalisis.Text= query["analisis"];
				m_ERealizadoPor.Text= query["analisispor"];
				m_CBProceso.Text=query["proceso"];
				m_CBEstado.SelectedData=atoi(query["estado"]);
				m_ECierre.Text= query["cierre"];
				m_ESeguimiento.Text=query["seguimiento"];

				m_CBAccionEficaz.SetCheck(atoi(query["fueeficaz"]));
				OnBnClickedCaccioneficaz();
				m_CBAccionEficaz.UpdateControlledDlgItems();
				m_ENuevaAccion.Text= query["nuevaccion"];
				m_EPlazo.Text= query["plazo"];
				m_DTCumplimiento.SetTime(CMyTime(query["cumplimiento"]));
				m_EVerificadoPor.Text= query["verificadopor"];

				m_LCPlanes.Mensaje="Cargando acciones";

				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
				
				CQuery acciones("acciones");

				acciones+="id";
				acciones+="szaccion";
				acciones+="responsable";
				acciones+="plazo";
				acciones+="cumplimiento";
				acciones+="verificadopor";

				m_pConector->Query(acciones.GetSelect("accion='" + m_szCurrentID + "'"), query_acciones,this);

				CQuery documentos("documentos_acciones");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("accion='" +  m_szCurrentID + "'"), query_documentos, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_acciones) {
				int pos= m_LCPlanes.AddItem(query["szaccion"]);
				m_LCPlanes.SetItemData(pos, atoi(query["id"]));
				m_LCPlanes.SetItemText(pos, 1, query["responsable"]);
				m_LCPlanes.SetItemText(pos, 2, query["plazo"]);
				m_LCPlanes.SetItemText(pos, 3, query["cumplimiento"]);
				m_LCPlanes.SetItemText(pos, 4, query["verificadopor"]);
			} else if(query.GetID()==query_fuente) {
				m_CBFuente.SetItemData(m_CBFuente.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_tipo) {
				m_CBTipo.SetItemData(m_CBTipo.AddString(query["nombre"]), atoi(query["id"]));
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
			if(query.GetID()==query_acciones) {
				m_LCPlanes.Mensaje="No se encontraron acciones";
				m_LCPlanes.AutoSizeColumns();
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

void CAccionesCorrectivasPreventivasView::OnLvnKeydownLplanes(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBdel();
	*pResult = 0;
}

void CAccionesCorrectivasPreventivasView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CAccionesCorrectivasPreventivasView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CAccionesCorrectivasPreventivasView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CAccionesCorrectivasPreventivasView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CAccionesCorrectivasPreventivasView::OnFileSendMailRange(UINT id) {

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



BOOL CAccionesCorrectivasPreventivasView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CAccionesCorrectivasPreventivasView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CAccionesCorrectivasPreventivasView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CAccionesCorrectivasPreventivasView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CAccionesCorrectivasPreventivasView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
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

void CAccionesCorrectivasPreventivasView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CAccionesCorrectivasPreventivasView::OnBnClickedBmasdocumentos()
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

void CAccionesCorrectivasPreventivasView::OnBnClickedBmenosdocumentos()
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
		temp.Format("DELETE FROM documentos_acciones WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CAccionesCorrectivasPreventivasView::OnVerDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documentos_acciones WHERE id='%d'", info->GetID());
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

void CAccionesCorrectivasPreventivasView::OnEditarDocumento() {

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

LRESULT CAccionesCorrectivasPreventivasView::OnAccionCorrectiva(WPARAM wParam, LPARAM lParam) {

	CString temp= (const char *)lParam;
	m_ENumero.Text= temp;
	m_szOldNumero="";
	OnEnKillfocusEnumero();
	return 0;
}

void CAccionesCorrectivasPreventivasView::OnBnClickedCaccioneficaz()
{
	m_CBAccionEficaz.SetWindowText(m_CBAccionEficaz.GetCheck() ? "La acción fué eficaz" : "La acción no fué eficaz");
}
