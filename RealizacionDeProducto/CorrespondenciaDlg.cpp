// CorrespondenciaDlg.cpp : implementation file
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
#include "CorrespondenciaDlg.h"
# include <IOFile/IOFile.h>

// CCorrespondenciaDlg dialog

IMPLEMENT_DYNAMIC(CCorrespondenciaDlg, CDialog)

CCorrespondenciaDlg::CCorrespondenciaDlg(CConector *conector,CUsuario3 *usuario, CWnd* pParent,const CString &id/*=""*/,bool enviada/*=true*/, const CString  &respuesta/*=""*/)
	: CDialog(CCorrespondenciaDlg::IDD, pParent)
{
	m_bEnviada=enviada;
	m_pConector=conector;
	m_szIDRespuesta= respuesta;
	m_szID=id;
	m_pUsuario3= usuario;
	m_bEstado=true;
	m_pParent= (CConectorFormView *)pParent;
}

CCorrespondenciaDlg::~CCorrespondenciaDlg()
{
}

void CCorrespondenciaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EREGISTROCR, m_ERegistroCR);
	DDX_Control(pDX, IDC_EDEPARTAMENTO, m_EDepartamento);
	DDX_Control(pDX, IDC_EMUNICIPIO, m_EMunicipio);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_CRESPONSABLE, m_CBResponsable);
	DDX_Control(pDX, IDC_EDESTINATARIO, m_EDestinatario);
	DDX_Control(pDX, IDC_EANEXOS, m_EAnexos);
	DDX_Control(pDX, IDC_EASUNTOS, m_EAsunto);
	DDX_Control(pDX, IDC_ETEXTO, m_ETexto);
	DDX_Control(pDX, IDC_DFECHARESPUESTA, m_DTFechaRespuesta);
	DDX_Control(pDX, IDC_EREGISTROCE, m_ERegistroCE);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_SDESTINATARIO, m_SDestinatario);
	DDX_Control(pDX, IDC_SREGISTROCR, m_SRegistroCR);
	DDX_Control(pDX, IDC_SREGISTROCE, m_SRegistroCE);
	DDX_Control(pDX, IDC_SARCHIVO, m_SArchivo);
	DDX_Control(pDX, IDC_BEXAMINAR, m_BExaminar);
	DDX_Control(pDX, IDC_BELIMINAR, m_BEliminar);
	DDX_Control(pDX, IDC_CARCHIVADO, m_BArchivado);
	DDX_Control(pDX, IDC_DFECHAARCHIVO, m_DTFechaArchivo);
	DDX_Control(pDX, IDC_EUBICACION, m_EUbicacion);
	DDX_Control(pDX, IDC_SRESPUESTA, m_SRespuesta);
}


BEGIN_MESSAGE_MAP(CCorrespondenciaDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CCorrespondenciaDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCorrespondenciaDlg::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL,OnMySQLMessage)
	ON_BN_CLICKED(IDC_BEXAMINAR, &CCorrespondenciaDlg::OnBnClickedBexaminar)
	ON_BN_CLICKED(IDC_BELIMINAR, &CCorrespondenciaDlg::OnBnClickedBeliminar)
	ON_STN_CLICKED(IDC_SARCHIVO, &CCorrespondenciaDlg::OnStnClickedSarchivo)
	ON_CBN_SELCHANGE(IDC_CCONTRATO, &CCorrespondenciaDlg::OnCbnSelchangeCcontrato)
	ON_STN_CLICKED(IDC_SRESPUESTA, &CCorrespondenciaDlg::OnStnClickedSrespuesta)
END_MESSAGE_MAP()


// CCorrespondenciaDlg message handlers

void CCorrespondenciaDlg::OnBnClickedOk()
{
	CMyTime tiempo;
	CString temp;
	CQuery query("correspondencia");
	m_DTFecha.GetTime(tiempo);

	query["fecha"]= tiempo.GetFormatoMysql();
	query["registrocr"]= m_ERegistroCR.Text;
	if(!m_szConsecutivo.IsEmpty())
		query["consecutivo"]= m_szConsecutivo;
	query["departamento"]= m_EDepartamento.Text;
	query["municipio"]= m_EMunicipio.Text;

	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Debe seleccionar un contrato.", 2, "correspondencia");
		return;
	}
	if(m_EAsunto.Text.IsEmpty()) {
		SetErrorEx(&m_EAsunto, "El asunto no puede estar en blanco.", 2, "correspondencia");
		return;
	}
	if(!m_szIDRespuesta.IsEmpty() && !m_pArchivos.HasFile()) {
		
		OnBnClickedBexaminar();
		if(!m_pArchivos.HasFile()) {
			SetErrorEx(NULL, "Por favor adjunte un archivo.", 2, "correspondencia");
			return;
		}
	}

	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]= temp;
	query["responsable"]= m_CBResponsable.Text;
	query["destinatario"]= m_EDestinatario.Text;
	query["anexos"]= m_EAnexos.Text;
	query["titulo"]= m_EAsunto.Text;
	query["asunto"]= m_ETexto.Text;
	m_DTFechaRespuesta.GetTime(tiempo);
	query["fechar"]= tiempo.GetFormatoMysql();
	query["registroce"]= m_ERegistroCE.Text;
	query["modificacion"]="SYSDATE()";
	
	if(m_szID.IsEmpty()) {
		if(m_bEnviada)
			query["enviada"]= "1";
		if(!m_szIDRespuesta.IsEmpty()) 
			query["respuesta"]=m_szIDRespuesta;

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<0)
			return;
		m_szID=valores[0];
	} else {
		m_pConector->Query(query.GetUpdate("id='" +m_szID + "'"));
	}

	m_DTFecha.GetTime(m_pArchivos.m_dtFecha);
	if(!m_BArchivado.GetCheck())
		m_pArchivos.m_dtFecha.m_status= COleDateTime::error;
	m_pArchivos.m_szUbicacion=m_EUbicacion.Text;

	CQuery archivo("documento_correspondencia");
	archivo["ubicacion"]=m_pArchivos.m_szUbicacion;
	archivo["fecha"]= m_pArchivos.m_dtFecha.GetFormatoMysql();
	archivo["nombre"]= m_pArchivos.m_szArchivo;
	if(m_pArchivos.HasFile())
		archivo.SetBinario("archivo", *m_pArchivos.GetArchivo());

	if(m_pArchivos.GetID()) {
		temp.Format("id='%d'", m_pArchivos.GetID());
		m_pConector->Query(archivo.GetUpdate(temp));
	} else {
		archivo["correspondencia"]=m_szID;
		m_pConector->Query(archivo.GetInsert());
	}
	m_pConector->Query(m_pParent->InsertModification(m_szID));
	OnOK();
}

void CCorrespondenciaDlg::OnBnClickedCancel()
{
	OnCancel();
}

BOOL CCorrespondenciaDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	COleDateTime tiempo;
	tiempo.m_status= COleDateTime::error;
	m_DTFechaRespuesta.SetTime(tiempo);
	if(!m_bEnviada) {
		m_SDestinatario.SetWindowText("De");
		SetWindowText("Correspondencia recibida");
	} else {
		SetWindowText("Correspondencia enviada");
		m_SRegistroCR.SetWindowText("Registro CE");
		m_SRegistroCE.SetWindowText("Registro CR");
	}
	m_SArchivo.m_bDefaultClickProcess=true;
	m_SRespuesta.m_bDefaultClickProcess=true;
	
	m_CBContrato.AddString("Oficina central");
	m_pConector->Query("SELECT contratos.id AS id,CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano) AS codigo FROM contratos \
					   LEFT JOIN shared ON (shared.id=contratos.unidad) \
					   LEFT JOIN entidades ON (entidades.id=contratos.cliente)", query_contratos, this);
	m_pConector->Query("SELECT id,nombre FROM usuario WHERE estado IS NULL OR estado!=-1", query_responsables, this);

	if(!m_szID.IsEmpty()) {

		m_BAceptar.EnableWindow(false);

		if(!m_bEstado) {
			CQuery marcar("correspondencia");
			marcar["estado"]="1";
			marcar["modificacion"]="SYSDATE()";
			m_pConector->Query(marcar.GetUpdate("id='" + m_szID + "'"));
		}

		CQuery query("correspondencia");
		query+="contrato";
		query+="titulo";
		query+="fecha";
		query+="registrocr";
		query+="anexos";
		query+="departamento";
		query+="municipio";
		query+="destinatario";
		query+="asunto";
		query+="responsable";
		query+="fechar";
		query+="registroce";
		query+="respuesta";
		m_pConector->Query(query.GetSelect("id='" + m_szID +"'"), query_correspondencia, this);

		CQuery archivo("documento_correspondencia");
		archivo+="id";
		archivo+="ubicacion";
		archivo+="fecha";
		archivo+="nombre";
		m_pConector->Query(archivo.GetSelect("correspondencia='" + m_szID + "'"), query_documentacion, this);
		m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate("CCorrespondenciaRecibidaView"));

	} else if(!m_szIDRespuesta.IsEmpty()) {

		m_BAceptar.EnableWindow(false);
		CQuery query("correspondencia");
		query+="contrato";
		query+="titulo";
		query+="departamento";
		query+="municipio";
		query+="destinatario";
		query+="responsable";
		query+="respuesta";
		m_pConector->Query(query.GetSelect("id='" + m_szIDRespuesta +"'"), query_respuesta, this);

		m_BAceptar.EnableWindow(m_pUsuario3->CanInsert("CCorrespondenciaRecibidaView"));
		
		CMyTime tiempo(true);
		COleDateTime ocho_dias= tiempo-COleDateTimeSpan(8,0,0,0);
		m_DTFecha.SetRange(&ocho_dias, &tiempo);
	} else {
		CMyTime tiempo(true);
		COleDateTime ocho_dias= tiempo-COleDateTimeSpan(8,0,0,0);
		m_DTFecha.SetRange(&ocho_dias, &tiempo);
		if(m_bEnviada)
			m_pConector->Query("SELECT IFNULL(MAX(consecutivo)+1,1) FROM correspondencia WHERE enviada=1",query_consecutivo,this);
		else 
			m_pConector->Query("SELECT IFNULL(MAX(consecutivo)+1,1) FROM correspondencia WHERE enviada IS NULL",query_consecutivo,this);
		m_BAceptar.EnableWindow(m_pUsuario3->CanInsert("CCorrespondenciaRecibidaView"));
	}
	
	m_BEliminar.EnableWindow(false);

	m_BArchivado.SetNextSectionCtrl(m_BAceptar);
	m_BArchivado.AddControlledDlgItem(IDC_SUBICACION);
	m_BArchivado.SetCheck(false);
	m_BArchivado.UpdateControlledDlgItems();


	return TRUE;
}

LRESULT CCorrespondenciaDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_responsables) {
				m_CBResponsable.SetItemData(m_CBResponsable.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_correspondencia) {
				
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				m_ERegistroCR.Text=query["registrocr"];
				m_EDepartamento.Text=query["departamento"];
				m_EMunicipio.Text=query["municipio"];
				m_CBContrato.SelectedData=atoi(query["contrato"]);
				m_CBResponsable.SelectedData=atoi(query["responsable"]); // solo por compatibilidad con versiones anteriores donde se guardaba el ID
				if(m_CBResponsable.SelectedIndex==-1)
					m_CBResponsable.Text= query["responsable"];
				m_EDestinatario.Text=query["destinatario"];
				m_EAnexos.Text=query["anexos"];
				m_EAsunto.Text=query["titulo"];
				m_ETexto.Text=query["asunto"];
				tiempo.SetStringDateTime(query["fechar"]);
				m_DTFechaRespuesta.SetTime(tiempo);
				m_ERegistroCE.Text=query["registroce"];
				m_szLinkRespuesta= query["respuesta"];
				if(!m_szLinkRespuesta.IsEmpty()) {
					m_SRespuesta.SetWindowText("Ver correspondencia recibida");
				} else {
					m_pConector->Query("SELECT id FROM correspondencia WHERE respuesta='" + m_szID + "'", query_respondido,this);
				}
				m_pParent->SetModificacion(m_szID);
			} else if(query.GetID()==query_respuesta) {

				m_CBContrato.SelectedData=atoi(query["contrato"]);
				m_EAsunto.Text="RE: " + query["titulo"];
				m_EDepartamento.Text=query["departamento"];
				m_EMunicipio.Text=query["municipio"];
				m_EDestinatario.Text=query["destinatario"];
				m_CBResponsable.SelectedData=atoi(query["responsable"]);
				if(m_CBResponsable.SelectedIndex==-1)
					m_CBResponsable.Text= query["responsable"];
				m_szLinkRespuesta= query["respuesta"];
				if(!m_szLinkRespuesta.IsEmpty()) 
					m_SRespuesta.SetWindowText("Ver correspondencia recibida");
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate("CCorrespondenciaRecibidaView"));
				m_pParent->SetModificacion(m_szID);
			} else if(query.GetID()==query_archivo) {
				m_pArchivos.SetFile(query.GetBinaryData());
				AfxGetApp()->EndWaitCursor();
				if(m_pArchivos.HasFile())
					OnStnClickedSarchivo();
			} else if(query.GetID()==query_documentacion) {

				m_pArchivos.SetID(atoi(query["id"]));
				m_pArchivos.m_szArchivo= query["nombre"];
				m_pArchivos.m_szUbicacion= query["ubicacion"];
				m_pArchivos.m_dtFecha.SetStringDateTime(query["fecha"]);

				m_EUbicacion.Text=m_pArchivos.m_szUbicacion;
				m_DTFechaArchivo.SetTime(m_pArchivos.m_dtFecha);
				m_SArchivo.SetWindowText(m_pArchivos.m_szArchivo);
				m_SArchivo.SetURL("");
				m_BEliminar.EnableWindow(!m_pArchivos.m_szArchivo.IsEmpty());

				m_BArchivado.SetCheck(m_pArchivos.m_dtFecha.EsValido());
				m_BArchivado.UpdateControlledDlgItems();
			} else if(query.GetID()==query_consecutivo) { // este es el consecutivo
				m_ERegistroCR.Text= m_szConsecutivo= query[0];
			} else if(query.GetID()==query_respondido) {
				m_szLinkRespuesta= query[0];
				if(!m_szLinkRespuesta.IsEmpty()) 
					m_SRespuesta.SetWindowText("Ver respuesta");
			}
			break;
		case THREAD_END:
			if(query.GetID()==query_documentacion) {
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate("CCorrespondenciaRecibidaView"));
			}
			break;
	}
	return 0;
}

void CCorrespondenciaDlg::OnBnClickedBexaminar()
{
	CFileDialog dlg(true);
	if(dlg.DoModal()==IDOK) {
		m_pArchivos.m_szArchivo= dlg.GetFileName();
		m_pArchivos.SetFile(dlg.GetPathName());
		m_SArchivo.SetWindowText(m_pArchivos.m_szArchivo);
		m_SArchivo.SetURL("");
		m_BEliminar.EnableWindow(!m_pArchivos.m_szArchivo.IsEmpty());
	}
}

void CCorrespondenciaDlg::OnBnClickedBeliminar()
{
	m_pArchivos.m_szArchivo="";
	m_pArchivos.GetArchivo()->RemoveAll();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BEliminar.EnableWindow(false);
}

void CCorrespondenciaDlg::OnStnClickedSarchivo()
{
	if(m_pArchivos.GetID() && !m_pArchivos.m_szArchivo.IsEmpty() && !m_pArchivos.HasFile() ) { // cargamos el archivo de la base de datos
		
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documento_correspondencia WHERE id='%d'", m_pArchivos.GetID());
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

void CCorrespondenciaDlg::OnCbnSelchangeCcontrato()
{
	if(m_CBContrato.SelectedIndex!=-1) {
		if(m_ERegistroCE.Text.IsEmpty())
			m_ERegistroCE.Text=m_CBContrato.Text;
		if(m_ERegistroCR.Text.IsEmpty())
			m_ERegistroCR.Text=m_CBContrato.Text;
	}
}

void CCorrespondenciaDlg::OnStnClickedSrespuesta()
{
	if(!m_szLinkRespuesta.IsEmpty()) {
		
		CCorrespondenciaDlg dlg(m_pConector,m_pUsuario3, m_pParent, m_szLinkRespuesta, !m_bEnviada);
		dlg.DoModal();
	}
}
