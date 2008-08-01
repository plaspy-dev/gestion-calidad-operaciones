// HojaDeVidaView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "HojaDeVidaView.h"


// CHojaDeVidaView

IMPLEMENT_DYNCREATE(CHojaDeVidaView, CConectorFormView)

CHojaDeVidaView::CHojaDeVidaView()
	: CConectorFormView(CHojaDeVidaView::IDD)
{
	m_dwCurrentID=0;
}

CHojaDeVidaView::~CHojaDeVidaView()
{
}

void CHojaDeVidaView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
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
}

BEGIN_MESSAGE_MAP(CHojaDeVidaView, CConectorFormView)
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
END_MESSAGE_MAP()


// CHojaDeVidaView diagnostics

#ifdef _DEBUG
void CHojaDeVidaView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CHojaDeVidaView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CHojaDeVidaView message handlers

void CHojaDeVidaView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Hoja de vida");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	m_LCExperiencia.AddColumn("Contratante");
	m_LCExperiencia.AddColumn("Objeto");
	m_LCExperiencia.AddColumn("Cargo");
	m_LCExperiencia.AddColumn("Periodo");
	m_LCExperiencia.AddColumn("Otros");

	m_LCExperiencia.AutoSizeColumns();

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=16 AND (szReservado IS NULL OR szReservado!=-1)"), query_estados, this);

	OnBnClickedCancel();
}

void CHojaDeVidaView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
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
	m_DTGrado.SetTime(CMyTime(true));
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
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_experiencia) {
				m_LCExperiencia.AutoSizeColumns();
				m_LCExperiencia.Mensaje="No hay experiencia";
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

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		temp.Format("id='%s'",m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}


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

	query+="nombre";
	query+="identificacion";
	query+="nacimiento";
	query+="direccion";
	query+="telefono";
	query+="estadocivil";
	query+="email";
	query+="observaciones";
	
	m_pConector->Query(query.GetSelect("id='" + temp + "'"),query_hojadevida, this);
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
		CString temp;
		temp.Format("DELETE FROM experiencia WHERE id='%d'", m_LCExperiencia.GetItemData(m_LCExperiencia.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCExperiencia.DeleteItem(m_LCExperiencia.SelectedIndex);
}
