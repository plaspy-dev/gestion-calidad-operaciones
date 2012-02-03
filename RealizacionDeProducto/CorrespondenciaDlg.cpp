// CorrespondenciaDlg.cpp : implementation file
//

#include "stdafx.h"
#include "RealizacionDeProducto.h"
#include "CorrespondenciaDlg.h"
# include <IOFile/IOFile.h>
# define TAMANO_DATECTRL	100
// CCorrespondenciaDlg dialog

IMPLEMENT_DYNAMIC(CCorrespondenciaDlg, CDialog)

CCorrespondenciaDlg::CCorrespondenciaDlg(CConector *conector,CUsuario3 *usuario, CWnd* pParent,const CString &id/*=""*/,bool enviada/*=true*/, const CString  &respuesta/*=""*/, CRect rect/*=CRect(0,0,0,0)*/)
	: CDialog(CCorrespondenciaDlg::IDD, pParent)
{
	m_bEnviada=enviada;
	m_pConector=conector;
	m_szIDRespuesta= respuesta;
	m_szID=id;
	m_pUsuario3= usuario;
	m_bEstado=true;
	m_pParent= (CFormViewOrganizationExample17 *)pParent;
	m_bFecha=false;
	m_pRect=rect;
	m_dwContrato=-1;
	m_dwGrupo=-1;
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
	DDX_Control(pDX, IDC_SRESPUESTA, m_SRespuesta);
	DDX_Control(pDX, IDC_LARCHIVOS, m_LCArchivos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_CGRUPO, m_CBGrupo);
	DDX_Control(pDX, IDC_EREFERENCIA, m_EReferencia);
}


BEGIN_MESSAGE_MAP(CCorrespondenciaDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CCorrespondenciaDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCorrespondenciaDlg::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL,OnMySQLMessage)
	ON_CBN_SELCHANGE(IDC_CCONTRATO, &CCorrespondenciaDlg::OnCbnSelchangeCcontrato)
	ON_STN_CLICKED(IDC_SRESPUESTA, &CCorrespondenciaDlg::OnStnClickedSrespuesta)
	ON_NOTIFY(NM_KILLFOCUS, IDC_DFECHARESPUESTA, &CCorrespondenciaDlg::OnNMKillfocusDfecharespuesta)
	ON_BN_CLICKED(IDC_BMAS, &CCorrespondenciaDlg::OnBnClickedBMas)
	ON_BN_CLICKED(IDC_BMENOS, &CCorrespondenciaDlg::OnBnClickedBMenos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LARCHIVOS, &CCorrespondenciaDlg::OnLvnKeydownLarchivos)
	ON_NOTIFY(NM_DBLCLK, IDC_LARCHIVOS, &CCorrespondenciaDlg::OnNMDblclkLarchivos)
	ON_NOTIFY(NM_RCLICK, IDC_LARCHIVOS, &CCorrespondenciaDlg::OnNMRClickLarchivos)
	ON_WM_DESTROY()
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBMenos)
	ON_CBN_SELCHANGE(IDC_CGRUPO, &CCorrespondenciaDlg::OnCbnSelchangeCgrupo)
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
	query["departamento"]= m_EDepartamento.Text;
	query["municipio"]= m_EMunicipio.Text;

	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato.", 2, "correspondencia");
		return;
	}
	if(m_CBGrupo.IsWindowEnabled() && m_CBGrupo.SelectedIndex==-1) {
		SetErrorEx(&m_CBGrupo, "Por favor seleccione un grupo.", 2, "correspondencia");
		return;
	}
	if(m_CBResponsable.SelectedIndex==-1) {
		SetErrorEx(&m_CBResponsable, "Por favor seleccione un responsable", 2, "correspondencia");
		return;
	}
	if(m_EAsunto.Text.IsEmpty()) {
		SetErrorEx(&m_EAsunto, "El asunto no puede estar en blanco.", 2, "correspondencia");
		return;
	}
	if(!m_szIDRespuesta.IsEmpty() && m_LCArchivos.GetItemCount()==0) {
		
		OnBnClickedBMas();
		if(m_LCArchivos.GetItemCount()==0) {
			SetErrorEx(&m_BMas, "Por favor adjunte un archivo.", 2, "correspondencia");
			return;
		}
	}

	temp.Format("%d", m_CBContrato.SelectedData);
	if(m_dwContrato!=-1 && m_dwContrato!=m_CBContrato.SelectedData) {
		// se cambio el contrato entonces se cambia el consecutivo para que no altere nada.
		m_szConsecutivo="";
		// query["consecutivo"]="0";
	} else if(m_dwGrupo!=-1 && m_dwGrupo!=m_CBGrupo.SelectedData) {
		// se cambio el contrato entonces se cambia el consecutivo para que no altere nada.
		m_szConsecutivo="";
		// query["consecutivo"]="0";
	}
	query["contrato"]= temp;
	if(m_CBGrupo.IsWindowEnabled()) {
		CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBGrupo.SelectedData;
		temp.Format("%d", info->GetData());
	}
	else temp="";
	query["grupo"]= temp;
	query["responsable"]= m_CBResponsable.Text;
	query["destinatario"]= m_EDestinatario.Text;
	query["anexos"]= m_EAnexos.Text;
	query["titulo"]= m_EAsunto.Text;
	query["asunto"]= m_ETexto.Text;
	query["referencia"]= m_EReferencia.Text;
	m_DTFechaRespuesta.GetTime(tiempo);
	query["fechar"]= tiempo.GetFormatoMysql();
	query["registroce"]= m_ERegistroCE.Text;
	query["modificacion"]="SYSDATE()";
	
	m_pConector->Query("START TRANSACTION;");

	if(!m_szConsecutivo.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->QueryModal(GetQueryConsecutivo(), &valores)==-1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		query["consecutivo"]= valores[0];
	}

	if(m_szID.IsEmpty()) {
		if(m_bEnviada)
			query["enviada"]= "1";
		if(!m_szIDRespuesta.IsEmpty()) 
			query["respuesta"]=m_szIDRespuesta;

		CStringArray valores;
		if(m_pConector->QueryModal(query.GetInsert(), &valores)<0) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szID=valores[0];
	} else {
		m_pConector->Query(query.GetUpdate("id='" +m_szID + "'"));
	}

	// actualizamos la fecha y el codigo de la respuesta
	m_DTFecha.GetTime(tiempo);
	m_pConector->Query("UPDATE correspondencia SET fechar='" + tiempo.GetFormatoMysql()  + "',registroce='" + m_ERegistroCR.Text + "' WHERE respuesta='" + m_szID + "'");

	// insertamos los documentos
	for(int i=0; i<m_LCArchivos.GetItemCount(); i++) {

		CArchivosID *info= (CArchivosID *)m_LCArchivos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery archivo("documento_correspondencia");
		if(info->m_szDocumento.IsEmpty()) {
			if(temp.IsEmpty())
				continue;
		}
		ASSERT(info);
		archivo["documento"]=info->m_szDocumento;
		archivo["ubicacion"]=info->m_szUbicacion;
		archivo["fecha"]= info->m_dtFecha.GetFormatoMysql();
		archivo["nombre"]= info->m_szArchivo;

		if(info->HasFile()) {
			if(!info->GetID()) 
				archivo["correspondencia"]=m_szID;
			GetUploadDlg(&archivo, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(info->GetID()) {
				temp.Format("id='%d'", info->GetID());
				m_pConector->Query(archivo.GetUpdate(temp));
			} else {
				archivo["correspondencia"]=m_szID;
				m_pConector->Query(archivo.GetInsert());
			}
		}
	}
	m_pConector->Query(m_pParent->InsertModification(m_szID));
	m_pConector->Query("COMMIT;");
	OnOK();
}

void CCorrespondenciaDlg::OnBnClickedCancel()
{
	OnCancel();
}

BOOL CCorrespondenciaDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_LCArchivos.AddColumn("Documento");
	m_LCArchivos.AddColumn("Archivo");
	m_LCArchivos.AddColumn("Fecha");
	m_LCArchivos.AddColumn("Ubicación");

	m_LCArchivos.Mensaje="No hay archivos";

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCArchivos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCArchivos.AutoSizeColumns();

	if(m_LCArchivos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCArchivos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCArchivos.GetColumnWidth(2));
		m_LCArchivos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCArchivos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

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
	m_SRespuesta.m_bDefaultClickProcess=true;
	
	m_CBContrato.AddString("Oficina central");
	m_pConector->Query("SELECT contratos.id AS id,CONCAT(LPAD(contratos.id, 3, '0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano) AS codigo FROM contratos \
					   LEFT JOIN shared ON (shared.id=contratos.unidad) \
					   LEFT JOIN entidades ON (entidades.id=contratos.cliente) WHERE contratos.estado IS NULL", query_contratos, this);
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
		query+="grupo";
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
		query+="referencia";
		query+="registroce";
		query+="respuesta";
		m_pConector->Query(query.GetSelect("id='" + m_szID +"'"), query_correspondencia, this);

		m_LCArchivos.Mensaje="Cargando archivos...";

		CQuery archivo("documento_correspondencia");
		archivo+="id";
		archivo+="ubicacion";
		archivo+="fecha";
		archivo+="nombre";
		archivo+="documento";
		m_pConector->Query(archivo.GetSelect("correspondencia='" + m_szID + "'"), query_documentacion, this);
		m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(m_pParent));

	} else if(!m_szIDRespuesta.IsEmpty()) {

		m_BAceptar.EnableWindow(false);
		CQuery query("correspondencia");
		query+="contrato";
		query+="grupo";
		query+="titulo";
		query+="departamento";
		query+="municipio";
		query+="destinatario";
		query+="referencia";
		query+="responsable";
		query+="respuesta";
		m_pConector->Query(query.GetSelect("id='" + m_szIDRespuesta +"'"), query_respuesta, this);

		m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(m_pParent));
		
		CMyTime tiempo(true);
		COleDateTime ocho_dias= tiempo-COleDateTimeSpan(8,0,0,0);
		m_DTFecha.SetRange(&ocho_dias, &tiempo);
	} else {
		CMyTime tiempo(true);
		COleDateTime ocho_dias= tiempo-COleDateTimeSpan(8,0,0,0);
		m_DTFecha.SetRange(&ocho_dias, &tiempo);
		m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(m_pParent));
	}

	if(!m_pRect.IsRectEmpty()) {

		m_pRect.MoveToXY(m_pRect.left+20, m_pRect.top+20);
		MoveWindow(m_pRect);
	}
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
				m_EReferencia.Text=query["referencia"];
				m_CBContrato.SelectedData=m_dwContrato=atoi(query["contrato"]);
				m_CBResponsable.SelectedData=atoi(query["responsable"]); // solo por compatibilidad con versiones anteriores donde se guardaba el ID
				if(m_CBResponsable.SelectedIndex==-1)
					m_CBResponsable.Text= query["responsable"];
				m_EDestinatario.Text=query["destinatario"];
				m_EAnexos.Text=query["anexos"];
				m_EAsunto.Text=query["titulo"];
				m_ETexto.Text=query["asunto"];
				tiempo.SetStringDateTime(query["fechar"]);
				m_bFecha= tiempo.EsValido();
				m_DTFechaRespuesta.SetTime(tiempo);
				m_ERegistroCE.Text=query["registroce"];
				m_szLinkRespuesta= query["respuesta"];
				m_dwGrupo= atof(query["grupo"]);
				if(!query["grupo"].IsEmpty()) {	
					m_pConector->Query("SELECT " + query["grupo"], query_grupo, this);
				}
				if(!m_szLinkRespuesta.IsEmpty()) {
					m_SRespuesta.SetWindowText("Ver correspondencia recibida");
				} else {
					m_pConector->Query("SELECT id FROM correspondencia WHERE respuesta='" + m_szID + "'", query_respondido,this);
				}
				m_pParent->SetModificacion(m_szID);
			} else if(query.GetID()==query_respuesta) {

				m_CBContrato.SelectedData=m_dwContrato= atoi(query["contrato"]);
				m_EAsunto.Text="RE: " + query["titulo"];
				m_EDepartamento.Text=query["departamento"];
				m_EReferencia.Text=query["referencia"];
				m_EMunicipio.Text=query["municipio"];
				m_EDestinatario.Text=query["destinatario"];
				m_CBResponsable.SelectedData=atoi(query["responsable"]);
				if(m_CBResponsable.SelectedIndex==-1)
					m_CBResponsable.Text= query["responsable"];
				m_szLinkRespuesta= query["respuesta"];
				m_dwGrupo= atof(query["grupo"]);
				if(!query["grupo"].IsEmpty())
					m_pConector->Query("SELECT " + query["grupo"], query_grupo, this);
				if(!m_szLinkRespuesta.IsEmpty()) 
					m_SRespuesta.SetWindowText("Ver correspondencia recibida");
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(m_pParent));
				m_pParent->SetModificacion(m_szID);
			} else if(query.GetID()==query_grupo) {
				for(int i=0; i<m_CBGrupo.GetCount(); i++) {
					CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBGrupo.GetItemData(i);
					if(info->GetData()==atoi(query[0])) {
						m_CBGrupo.SelectedIndex=i;
						break;
					}
				}
			} else if(query.GetID()==query_archivo) {
				
				CArchivosID *info= (CArchivosID *)m_LCArchivos.GetItemData(m_LCArchivos.SelectedIndex);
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

				int pos= m_LCArchivos.AddItem(query["documento"]);
				CArchivosID *info= new CArchivosID(atoi(query["id"]));
				info->m_szDocumento=query["documento"];
				info->m_szArchivo= query["nombre"];
				info->m_dtFecha= CMyTime(query["fecha"]);
				info->m_szUbicacion= query["ubicacion"];

				m_LCArchivos.SetItemData(pos, ( DWORD_PTR) info);
				m_LCArchivos.SetItemText(pos, 1, query["nombre"]);
				m_LCArchivos.SetItemText(pos, 2, CMyTime(query["fecha"]).GetFecha());
				m_LCArchivos.SetItemText(pos, 3, query["ubicacion"]);
			} else if(query.GetID()==query_consecutivo) { // este es el consecutivo
				m_ERegistroCR.Text="";
				m_szConsecutivo= query[0];
				if(m_CBGrupo.SelectedIndex!=-1) {
					CMiscelaneosEx *info=(CMiscelaneosEx *)m_CBGrupo.SelectedData;
					if(info) {
						CString temp= info->GetExtra();
						if(!temp.IsEmpty()) {
							if(temp.Replace("$1", m_szConsecutivo)==0)
								m_ERegistroCR.Text= temp + m_szConsecutivo;
							else m_ERegistroCR.Text= temp;
						}
					}
				}
				if(m_ERegistroCR.Text.IsEmpty()) {
					m_ERegistroCR.Text= m_szConsecutivo;
				}
			} else if(query.GetID()==query_respondido) {
				m_szLinkRespuesta= query[0];
				if(!m_szLinkRespuesta.IsEmpty()) 
					m_SRespuesta.SetWindowText("Ver respuesta");
			} else if(query.GetID()==query_respuestainsertada) {
				
				m_ERegistroCE.Text= query["registrocr"];
				m_szLinkRespuesta= query["id"];
				if(!m_szLinkRespuesta.IsEmpty()) 
					m_SRespuesta.SetWindowText("Ver respuesta");
			} else if(query.GetID()==query_grupos) {
				CMiscelaneosEx *info= m_pGruposCorrespondencia.Add(query["nombre"], atoi(query["id"]), query["descripcion"]);
				m_CBGrupo.SetItemData(m_CBGrupo.AddString(info->GetNombre()), (DWORD_PTR)info);
			}
			break;
		case THREAD_END:
			if(query.GetID()==query_documentacion) {
				m_LCArchivos.AutoSizeColumns();
				if(m_LCArchivos.GetColumnWidth(2)<TAMANO_DATECTRL) {
					int tamano= m_LCArchivos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCArchivos.GetColumnWidth(2));
					m_LCArchivos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
					m_LCArchivos.SetColumnWidth(2,TAMANO_DATECTRL);
				}
				m_LCArchivos.Mensaje="No se encontraron archivos.";
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(m_pParent));
			} else if(query.GetID()==query_grupos) {
				m_CBGrupo.EnableWindow(m_CBGrupo.GetCount()>0);
				if(m_CBGrupo.GetCount()>0)
					m_CBGrupo.Text= m_CBGrupo.Text;
			}
			break;
	}
	return 0;
}

void CCorrespondenciaDlg::OnCbnSelchangeCcontrato()
{
	if(m_CBContrato.SelectedIndex!=-1) {
		
		m_pConector->KillQuery(query_grupos, this);
		m_CBGrupo.ResetContent(false);
		m_CBGrupo.EnableWindow(false);
		m_pGruposCorrespondencia.DeleteAll();

		CQuery query("grupo_correspondencia");

		query+="id";
		query+="nombre";
		query+="descripcion";

		CString temp;
		temp.Format("contrato='%d' AND (estado IS NULL OR estado!=-1)", m_CBContrato.SelectedData);
		m_pConector->Query(query.GetSelect(temp), query_grupos, this);

		OnCbnSelchangeCgrupo();
	}
}

void CCorrespondenciaDlg::OnStnClickedSrespuesta()
{
	if(!m_szLinkRespuesta.IsEmpty()) {
		
		CRect rect;
		GetWindowRect(rect);
		CCorrespondenciaDlg dlg(m_pConector,m_pUsuario3, m_pParent, m_szLinkRespuesta, !m_bEnviada, "", rect);
		dlg.DoModal();
	}
}

void CCorrespondenciaDlg::OnNMKillfocusDfecharespuesta(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMyTime tiempo;
	m_DTFechaRespuesta.GetTime(tiempo);
	if(tiempo.EsValido() && !m_szID.IsEmpty() && !m_bFecha) {

		CRect rect;
		GetWindowRect(rect);
		CCorrespondenciaDlg dlg(m_pConector, m_pUsuario3,m_pParent, "", !m_bEnviada, m_szID, rect);
		if(dlg.DoModal()==IDOK) {

			m_pConector->Query("SELECT registrocr,id FROM correspondencia where respuesta='" + m_szID + "'", query_respuestainsertada, this);
			m_bFecha=true;
		}
	}
	*pResult = 0;
}

void CCorrespondenciaDlg::OnBnClickedBMas()
{
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector);
	if(dlg) {

		CArchivosID *info= new CArchivosID();
		*info= dlg->m_pArchivo;
		int pos= m_LCArchivos.AddItem(info->m_szDocumento);
		m_LCArchivos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCArchivos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCArchivos.SetItemText(pos, 3, info->m_szUbicacion);
		m_LCArchivos.SetItemData(pos, (DWORD_PTR) info);
		delete dlg;
	}
}

void CCorrespondenciaDlg::OnBnClickedBMenos()
{
	if(m_LCArchivos.SelectedIndex==-1)
		return;
	if(m_LCArchivos.GetItemData(m_LCArchivos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(m_pParent)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		CArchivosID *info= (CArchivosID *)m_LCArchivos.GetItemData(m_LCArchivos.SelectedIndex);
		temp.Format("DELETE FROM documento_correspondencia WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(m_pParent->InsertModification(m_szID));
		delete info;
	}
	m_LCArchivos.DeleteItem(m_LCArchivos.SelectedIndex);
}

void CCorrespondenciaDlg::OnLvnKeydownLarchivos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBMenos();
	*pResult = 0;
}

void CCorrespondenciaDlg::OnNMDblclkLarchivos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(!m_LCArchivos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CCorrespondenciaDlg::OnNMRClickLarchivos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		if(!m_LCArchivos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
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

void CCorrespondenciaDlg::OnDestroy()
{
	for(int i=0; i<m_LCArchivos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCArchivos.GetItemData(i);
		delete info;
	}
	m_LCArchivos.DeleteAllItems();
	CDialog::OnDestroy();
}

void CCorrespondenciaDlg::OnEditarDocumento() {

	if(m_LCArchivos.SelectedIndex==-1)
		return;
	int pos= m_LCArchivos.SelectedIndex;

	CArchivosID *info= (CArchivosID *)m_LCArchivos.GetItemData(pos);
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector, info);
	if(dlg) {

		*info= dlg->m_pArchivo;
		m_LCArchivos.SetItemText(pos, 0, info->m_szDocumento);
		m_LCArchivos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCArchivos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCArchivos.SetItemText(pos, 3, info->m_szUbicacion);
		delete dlg;
	}
}

void CCorrespondenciaDlg::OnVerDocumento() {

	if(m_LCArchivos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCArchivos.GetItemData(m_LCArchivos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documento_correspondencia WHERE id='%d'", info->GetID());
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

CString CCorrespondenciaDlg::GetQueryConsecutivo() {

	CString temp,grupo;
	if(m_CBGrupo.SelectedIndex==-1) {
		grupo=" AND grupo IS NULL";
	} else {
		CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBGrupo.SelectedData;
		grupo.Format(" AND grupo='%d'", info->GetData());
	}

	if(m_bEnviada)
		temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM correspondencia WHERE enviada=1 AND contrato='%d' AND YEAR(fecha)=YEAR(SYSDATE())", m_CBContrato.SelectedData);
	else 
		temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM correspondencia WHERE enviada IS NULL AND contrato='%d' AND YEAR(fecha)=YEAR(SYSDATE())", m_CBContrato.SelectedData);
	temp+=grupo;
	return temp;
}

void CCorrespondenciaDlg::OnCbnSelchangeCgrupo()
{
	if(m_szID.IsEmpty()) {
		m_pConector->Query(GetQueryConsecutivo(), query_consecutivo, this);
	}
}
