// HojaDeVidaView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "HojaDeVidaView.h"
# include "../comun/comun.h"

# define TAMANO_DATECTRL	100
// CHojaDeVidaView

IMPLEMENT_DYNCREATE(CHojaDeVidaView, CFormViewOrganizationExample17)

CHojaDeVidaView::CHojaDeVidaView()
	: CFormViewOrganizationExample17(CHojaDeVidaView::IDD)
{
	m_dwCurrentID=0;
	m_pFormViewPrint=NULL;
	SetParametros("RG-EB-MA-221","3","08/30/2010");
}

CHojaDeVidaView::~CHojaDeVidaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CHojaDeVidaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_ENOMBRE, m_ENombre);
	DDX_Control(pDX, IDC_EIDENTIFICACION, m_EIdentificacion);
	DDX_Control(pDX, IDC_DNACIMIENTO, m_DTNacimiento);
	DDX_Control(pDX, IDC_EDIRECCION, m_EDireccion);
	DDX_Control(pDX, IDC_ETELEFONO, m_ETelefono);
	DDX_Control(pDX, IDC_CESTADOCIVIL, m_CBEstadoCivil);
	DDX_Control(pDX, IDC_ECORREO, m_ECorreo);
	DDX_Control(pDX, IDC_ETITULO, m_ETitulo);
	DDX_Control(pDX, IDC_EMATRICULA, m_EMatricula);
	DDX_Control(pDX, IDC_EUNIVERSIDAD, m_EUniversidad);
	DDX_Control(pDX, IDC_DGRADO, m_DTGrado);
	DDX_Control(pDX, IDC_EOTROSESTUDIOS, m_EOtrosEstudios);
	DDX_Control(pDX, IDC_EIDIOMAS, m_EIdiomas);
	DDX_Control(pDX, IDC_ESISTEMAS, m_ESistemas);
	DDX_Control(pDX, IDC_EOTROS, m_EOtros);
	DDX_Control(pDX, IDC_EPERFIL, m_EPerfil);
	DDX_Control(pDX, IDC_ECONTRATANTE, m_EContratante);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EPERIODO, m_EPeriodo);
	DDX_Control(pDX, IDC_EOTROSEXPERIENCIA, m_EOtrosExperiencia);
	DDX_Control(pDX, IDC_BAGREGAR, m_BAgregar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelarExperiencia);
	DDX_Control(pDX, IDC_LEXPERIENCIA, m_LCExperiencia);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltrar);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CHojaDeVidaView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BAGREGAR, &CHojaDeVidaView::OnBnClickedBagregar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CHojaDeVidaView::OnBnClickedBcancelar)
	ON_BN_CLICKED(IDOK, &CHojaDeVidaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CHojaDeVidaView::OnBnClickedCancel)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CHojaDeVidaView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_DBLCLK, IDC_LEXPERIENCIA, &CHojaDeVidaView::OnNMDblclkLexperiencia)
	ON_NOTIFY(NM_RCLICK, IDC_LEXPERIENCIA, &CHojaDeVidaView::OnNMRClickLexperiencia)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_BN_CLICKED(IDC_BFILTRO, &CHojaDeVidaView::OnBnClickedBfiltro)
	ON_BN_CLICKED(IDC_BMAS, &CHojaDeVidaView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CHojaDeVidaView::OnBnClickedBmenos)
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CHojaDeVidaView::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CHojaDeVidaView::OnNMDblclkLdocumentos)
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LDOCUMENTOS, &CHojaDeVidaView::OnLvnKeydownLdocumentos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LEXPERIENCIA, &CHojaDeVidaView::OnLvnKeydownLexperiencia)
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


// CHojaDeVidaView diagnostics

#ifdef _DEBUG
void CHojaDeVidaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CHojaDeVidaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CHojaDeVidaView message handlers

void CHojaDeVidaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());

	GetDocument()->SetTitle("Hoja de vida");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	m_LCExperiencia.AddColumn("Contratante");
	m_LCExperiencia.AddColumn("Objeto");
	m_LCExperiencia.AddColumn("Cargo");
	m_LCExperiencia.AddColumn("Periodo");
	m_LCExperiencia.AddColumn("Otros");

	m_LCExperiencia.AutoSizeColumns();
	m_LCExperiencia.Init();


	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha");
	m_LCDocumentos.AddColumn("Ubicación");

	m_LCDocumentos.Mensaje="No hay documentos";
	m_LCDocumentos.Init();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCDocumentos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=16 AND (szReservado IS NULL OR szReservado!=-1)"), query_estados, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CHojaDeVidaView::OnDestroy()
{
	m_ENumero.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}

void CHojaDeVidaView::Clean() {
	
	m_dwCurrentID=0;
	m_szCurrentID="";
	m_ENombre.Text="";
	m_EIdentificacion.Text="";
	m_DTNacimiento.SetTime(CMyTime(true));
	m_EDireccion.Text="";
	m_ETelefono.Text="";
	m_CBEstadoCivil.Text="";
	m_ECorreo.Text="";
	m_ETitulo.Text="";
	m_EMatricula.Text="";
	m_EUniversidad.Text="";
	m_DTGrado.SetTime(CMyTime());
	m_EOtrosEstudios.Text="";
	m_EIdiomas.Text="";
	m_ESistemas.Text="";
	m_EOtros.Text="";
	m_EPerfil.Text="";
	m_EContratante.Text="";
	m_EObjeto.Text="";
	m_ECargo.Text="";
	m_EPeriodo.Text="";
	m_EOtrosExperiencia.Text="";
	m_LCExperiencia.DeleteAllItems();
	m_EObservaciones.Text="";
	m_BAgregar.SetWindowText("Agregar");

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

LRESULT CHojaDeVidaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_estados) {
				m_CBEstadoCivil.SetItemData(m_CBEstadoCivil.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_hojadevida) {
				m_szCurrentID= m_szOldNumero;
				m_ENombre.Text=query["nombre"];
				m_EIdentificacion.Text=query["identificacion"];
				m_DTNacimiento.SetTime(CMyTime(query["nacimiento"]));
				m_EDireccion.Text=query["direccion"];
				m_ETelefono.Text=query["telefono"];
				m_CBEstadoCivil.SelectedData=atoi(query["estadocivil"]);
				m_ECorreo.Text=query["email"];
				m_EObservaciones.Text=query["observaciones"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				CQuery datos("datos_profesionales");

				datos+="titulo";
				datos+="matricula";
				datos+="universidad";
				datos+="fechagrado";
				datos+="otrosestudios";
				datos+="idiomas";
				datos+="manejosistemas";
				datos+="otros";
				datos+="perfil";

				m_pConector->Query(datos.GetSelect("id='" +m_szCurrentID + "'"), query_estudios, this);

				CQuery experiencia("experiencia");

				experiencia+="id";
				experiencia+="contratante";
				experiencia+="objeto";
				experiencia+="cargo";
				experiencia+="periodo";
				experiencia+="otros";

				m_pConector->Query(experiencia.GetSelect("hoja_de_vida='" +m_szCurrentID + "'"), query_experiencia, this);

				// documentos
				CQuery documentos("documentos_hoja_de_vida");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("hoja_de_vida='" +  m_szCurrentID + "'"), query_documentos, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_estudios) {

				m_ETitulo.Text=query["titulo"];
				m_EMatricula.Text=query["matricula"];
				m_EUniversidad.Text=query["universidad"];
				m_DTGrado.SetTime(CMyTime(query["fechagrado"]));
				m_EOtrosEstudios.Text=query["otrosestudios"];
				m_EIdiomas.Text=query["idiomas"];
				m_ESistemas.Text=query["manejosistemas"];
				m_EOtros.Text=query["otros"];
				m_EPerfil.Text=query["perfil"];
			} else if(query.GetID()==query_experiencia) {

				int pos= m_LCExperiencia.AddItem(query["contratante"]);
				m_LCExperiencia.SetItemData(pos, atoi(query["id"]));
				m_LCExperiencia.SetItemText(pos, 1, query["objeto"]);
				m_LCExperiencia.SetItemText(pos, 2, query["cargo"]);
				m_LCExperiencia.SetItemText(pos, 3, query["periodo"]);
				m_LCExperiencia.SetItemText(pos, 4, query["otros"]);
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
			if(query.GetID()==query_experiencia) {
				m_LCExperiencia.AutoSizeColumns();
				m_LCExperiencia.Mensaje="No hay experiencia";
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

void CHojaDeVidaView::OnBnClickedBagregar()
{
	if(m_EContratante.Text.IsEmpty()) {
		SetErrorEx(&m_EContratante, "Por favor ingrese un contratante", 2, "agregarhojadevida");
		return;
	}
	if(m_EObjeto.Text.IsEmpty()) {
		SetErrorEx(&m_EObjeto, "Por favor ingrese un objeto", 2, "agregarhojadevida");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "agregarhojadevida");
		return;
	}
	int pos= -1;
	if(m_dwCurrentID) {
		for(int i=0; i<m_LCExperiencia.GetItemCount(); i++) {
			if(m_LCExperiencia.GetItemData(i)==m_dwCurrentID) {
				pos= i;
				break;
			}
		}
	} else {
		pos= m_LCExperiencia.AddItem("");
	}
	if(pos==-1)
		return;

	m_LCExperiencia.SetItemText(pos, 0, m_EContratante.Text);
	m_LCExperiencia.SetItemText(pos, 1,m_EObjeto.Text);
	m_LCExperiencia.SetItemText(pos, 2,m_ECargo.Text);
	m_LCExperiencia.SetItemText(pos, 3,m_EPeriodo.Text);
	m_LCExperiencia.SetItemText(pos, 4,m_EOtrosExperiencia.Text);
	
	OnBnClickedBcancelar();
	m_EContratante.SetFocus();
}

void CHojaDeVidaView::OnBnClickedBcancelar()
{
	m_dwCurrentID=0;
	m_EContratante.Text="";
	m_EObjeto.Text="";
	m_ECargo.Text="";
	m_EPeriodo.Text="";
	m_EOtrosExperiencia.Text="";
	m_BAgregar.SetWindowText("Agregar");
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

void CHojaDeVidaView::OnBnClickedOk()
{
	CMyTime tiempo;
	CString temp;
	CQuery query("hoja_de_vida");

	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre", 2, "hojadevida");
		return;
	}
	if(m_EIdentificacion.Text.IsEmpty()) {
		SetErrorEx(&m_EIdentificacion, "Por favor ingrese una identificación", 2, "hojadevida");
		return;
	}
	if(m_ETelefono.Text.IsEmpty()) {
		SetErrorEx(&m_ETelefono, "Por favor ingrese un teléfono", 2, "hojadevida");
		return;
	}
	if(m_CBEstadoCivil.SelectedIndex==-1) {
		SetErrorEx(&m_CBEstadoCivil, "Por favor seleccione un estado civil", 2, "hojadevida");
		return;
	}

	query["nombre"]=m_ENombre.Text;
	query["identificacion"]=m_EIdentificacion.Text;
	m_DTNacimiento.GetTime(tiempo);
	query["nacimiento"]= tiempo.GetFormatoMysql();
	query["direccion"]= m_EDireccion.Text;
	query["telefono"]= m_ETelefono.Text;
	temp.Format("%d", m_CBEstadoCivil.SelectedData);
	query["estadocivil"]= temp;
	query["email"]= m_ECorreo.Text;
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
		temp.Format("id='%s'",m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	CQuery datos("datos_profesionales");

	datos["titulo"]= m_ETitulo.Text;
	datos["matricula"]= m_EMatricula.Text;
	datos["universidad"]= m_EUniversidad.Text;
	m_DTGrado.GetTime(tiempo);
	datos["fechagrado"]= tiempo.GetFormatoMysql();
	datos["otrosestudios"]= m_EOtrosEstudios.Text;
	datos["idiomas"]= m_EIdiomas.Text;
	datos["manejosistemas"]= m_ESistemas.Text;
	datos["otros"]= m_EOtros.Text;
	datos["perfil"]= m_EPerfil.Text;

	temp.Format("id='%s'",m_szCurrentID);
	m_pConector->Query(datos.GetUpdate(temp));
	datos["id"]=m_szCurrentID;
	temp=datos.GetInsert();
	temp.Replace("INSERT INTO ", "INSERT IGNORE INTO ");
	m_pConector->Query(temp);


	for(int i=0; i<m_LCExperiencia.GetItemCount(); i++) {
		
		CQuery experiencia("experiencia");

		experiencia["hoja_de_vida"]= m_szCurrentID;
		experiencia["contratante"]= m_LCExperiencia.GetItemText(i, 0);
		experiencia["objeto"]= m_LCExperiencia.GetItemText(i, 1);
		experiencia["cargo"]= m_LCExperiencia.GetItemText(i, 2);
		experiencia["periodo"]= m_LCExperiencia.GetItemText(i, 3);
		experiencia["otros"]= m_LCExperiencia.GetItemText(i, 4);

		if(m_LCExperiencia.GetItemData(i)) {
			
			temp.Format("id='%d'", m_LCExperiencia.GetItemData(i));
			m_pConector->Query(experiencia.GetUpdate(temp));
		} else {
			m_pConector->Query(experiencia.GetInsert());
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documentos_hoja_de_vida");
		if(info->m_szDocumento.IsEmpty()) {
			if(temp.IsEmpty())
				continue;
		}
		ASSERT(info);
		documentos["documento"]=info->m_szDocumento;
		documentos["nombre"]=info->m_szArchivo;
		documentos["fecha"]= info->m_dtFecha.GetFormatoMysql();
		documentos["ubicacion"]= info->m_szUbicacion;
		if(info->HasFile())
		{
			if(temp.IsEmpty()) 
				documentos["hoja_de_vida"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["hoja_de_vida"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CHojaDeVidaView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM hoja_de_vida", query_numero, this);	
}

void CHojaDeVidaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("hoja_de_vida");

	query["nombre"]="hoja_de_vida.nombre";
	query["identificacion"]="hoja_de_vida.identificacion";
	query["nacimiento"]="hoja_de_vida.nacimiento";
	query["direccion"]="hoja_de_vida.direccion";
	query["telefono"]="hoja_de_vida.telefono";
	query["estadocivil"]="hoja_de_vida.estadocivil";
	query["email"]="hoja_de_vida.email";
	query["observaciones"]="hoja_de_vida.observaciones";
	
	if(m_pUsuario3->IsAdmin(this)) {
		m_pConector->Query(query.GetSelect("hoja_de_vida.id='" + temp + "'"),query_hojadevida, this);
	} else {
		CString join, condicion;
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=hoja_de_vida.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("hoja_de_vida.id='%s' AND modificaciones.usuario='%d' GROUP BY hoja_de_vida.id", temp, m_pUsuario3->GetID());
		m_pConector->Query(query.GetSelect(condicion, join),query_hojadevida, this);
	}	
}

void CHojaDeVidaView::OnNMDblclkLexperiencia(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();	
	*pResult = 0;
}

void CHojaDeVidaView::OnNMRClickLexperiencia(NMHDR *pNMHDR, LRESULT *pResult)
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

void CHojaDeVidaView::OnEditar() {

	if(m_LCExperiencia.SelectedIndex==-1) 
		return;
	int pos= m_LCExperiencia.SelectedIndex;
	m_dwCurrentID= m_LCExperiencia.GetItemData(pos);
	m_EContratante.Text= m_LCExperiencia.GetItemText(pos, 0);
	m_EObjeto.Text= m_LCExperiencia.GetItemText(pos, 1);
	m_ECargo.Text= m_LCExperiencia.GetItemText(pos, 2);
	m_EPeriodo.Text= m_LCExperiencia.GetItemText(pos, 3);
	m_EOtrosExperiencia.Text= m_LCExperiencia.GetItemText(pos, 4);
	m_BAgregar.SetWindowText("Editar");
	m_EContratante.SetFocus();
}

void CHojaDeVidaView::OnEliminar() {

	if(m_LCExperiencia.SelectedIndex==-1) 
		return;
	if(m_LCExperiencia.GetItemData(m_LCExperiencia.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM experiencia WHERE id='%d'", m_LCExperiencia.GetItemData(m_LCExperiencia.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCExperiencia.DeleteItem(m_LCExperiencia.SelectedIndex);
}

void CHojaDeVidaView::OnBnClickedBfiltro()
{
	if(m_ENombre.Text.IsEmpty()) {
		SetErrorEx(&m_ENombre, "Por favor ingrese un nombre", 2, "hojadevida");
		return ;
	}

	CQuery query("hoja_de_vida");

	query["Número"]="hoja_de_vida.id";
	query["Nombre"]="hoja_de_vida.nombre";
	query["Identificación"]="hoja_de_vida.identificacion";

	CString join, condicion;

	if(m_pUsuario3->IsAdmin(this)) {
		condicion.Format("hoja_de_vida.nombre LIKE '%%%s%%'", m_ENombre.Text);
	} else {
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=hoja_de_vida.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("modificaciones.usuario='%d' AND hoja_de_vida.nombre LIKE '%%%s%%' GROUP BY hoja_de_vida.id", m_pUsuario3->GetID(), m_ENombre.Text);
	}

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(condicion, join), "Nombre " + m_ENombre.Text);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}
}

void CHojaDeVidaView::OnBnClickedBmas()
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

void CHojaDeVidaView::OnBnClickedBmenos()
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
		temp.Format("DELETE FROM documentos_hoja_de_vida WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CHojaDeVidaView::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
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


void CHojaDeVidaView::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CHojaDeVidaView::OnEditarDocumento() {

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

void CHojaDeVidaView::OnVerDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documentos_hoja_de_vida WHERE id='%d'", info->GetID());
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

void CHojaDeVidaView::OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CHojaDeVidaView::OnLvnKeydownLexperiencia(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnEliminar();
	*pResult = 0;
}

void CHojaDeVidaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CHojaDeVidaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CHojaDeVidaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CHojaDeVidaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CHojaDeVidaView::OnFileSendMailRange(UINT id) {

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


BOOL CHojaDeVidaView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CHojaDeVidaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CHojaDeVidaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CHojaDeVidaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
