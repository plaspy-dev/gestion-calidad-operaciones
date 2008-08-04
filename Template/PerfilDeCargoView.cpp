// PerfilDeCargoView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "PerfilDeCargoView.h"


// CPerfilDeCargoView

IMPLEMENT_DYNCREATE(CPerfilDeCargoView, CConectorFormView)

CPerfilDeCargoView::CPerfilDeCargoView()
	: CConectorFormView(CPerfilDeCargoView::IDD)
{

}

CPerfilDeCargoView::~CPerfilDeCargoView()
{
}

void CPerfilDeCargoView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EPERSONASACARGO, m_EPersonasACargo);
	DDX_Control(pDX, IDC_EREPORTAA, m_EReportaA);
	DDX_Control(pDX, IDC_ETIPODECONTRATO, m_ETipoDeContrato);
	DDX_Control(pDX, IDC_EVACANTES, m_EVacantes);
	DDX_Control(pDX, IDC_EMONTO, m_EMonto);
	DDX_Control(pDX, IDC_ETIPOSALARIO, m_ETipoSalario);
	DDX_Control(pDX, IDC_EPLAZOREQUERIMIENTO, m_EPlazo);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_EDescripcion);
	DDX_Control(pDX, IDC_CDISPONIBILIDADCOMPLETA, m_BDisponibilidadCompleta);
	DDX_Control(pDX, IDC_CDISPONIBILIDADPARAVIAJAR, m_BDisponibilidadParaViajar);
	DDX_Control(pDX, IDC_EGENERO, m_EGenero);
	DDX_Control(pDX, IDC_ENIVELESTUDIO, m_ENivelDeEstudio);
	DDX_Control(pDX, IDC_EFORMACION, m_EFormacion);
	DDX_Control(pDX, IDC_EANOS, m_EAnos);
	DDX_Control(pDX, IDC_ECARGODE, m_ECargoDe);
	DDX_Control(pDX, IDC_EAREA, m_EArea);
	DDX_Control(pDX, IDC_EADICIONAL, m_EAdicional);
	DDX_Control(pDX, IDC_LHABILIDADES, m_LCHabilidades);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}

BEGIN_MESSAGE_MAP(CPerfilDeCargoView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CPerfilDeCargoView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CPerfilDeCargoView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CPerfilDeCargoView::OnBnClickedCancel)
	ON_NOTIFY(NM_RCLICK, IDC_LHABILIDADES, &CPerfilDeCargoView::OnNMRClickLhabilidades)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// CPerfilDeCargoView diagnostics

#ifdef _DEBUG
void CPerfilDeCargoView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CPerfilDeCargoView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CPerfilDeCargoView message handlers

void CPerfilDeCargoView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Perfil de cargo");
	m_EDescripcion.InitMultiline();
	m_ENivelDeEstudio.InitMultiline();
	m_EFormacion.InitMultiline();
	m_EObservaciones.InitMultiline();

	m_LCHabilidades.AddColumn("Habilidad");
	m_LCHabilidades.SetEdit(m_LCHabilidades.AddColumn("Importancia"));

	m_LCHabilidades.AutoSizeColumns();

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=17 AND (szReservado IS NULL OR szReservado!=-1)"), query_habilidades, this);

	OnBnClickedCancel();
}

void CPerfilDeCargoView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CPerfilDeCargoView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_ECargo.Text="";
	m_EPersonasACargo.Text="";
	m_EReportaA.Text="";
	m_ETipoDeContrato.Text="";
	m_EVacantes.Text="";
	m_EMonto.Text="";
	m_ETipoSalario.Text="";
	m_EPlazo.Text="";
	m_EDescripcion.Text="";
	m_BDisponibilidadCompleta.SetCheck(0);
	m_BDisponibilidadParaViajar.SetCheck(0);
	m_EGenero.Text="";
	m_ENivelDeEstudio.Text="";
	m_EFormacion.Text="";
	m_EAnos.Text="";
	m_ECargoDe.Text="";
	m_EArea.Text="";
	m_EAdicional.Text="";
	m_LCHabilidades.DeleteAllItems();
	for(int i=0; i<m_saHabilidades.GetCount(); i++) {
		m_LCHabilidades.AddItem(m_saHabilidades[i]);
	}
	m_LCHabilidades.AutoSizeColumns();
	m_EObservaciones.Text="";
}

LRESULT CPerfilDeCargoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szOldNumero= query[0];
			} else if(query.GetID()==query_habilidades) {
				m_saHabilidades.Add(query["nombre"]);
				m_LCHabilidades.AddItem(query["nombre"]);
			} else if(query.GetID()==query_perfil) {

				m_szCurrentID= m_szOldNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_ECargo.Text=query["cargo"];
				m_EPersonasACargo.Text=query["personasacargo"];
				m_EReportaA.Text=query["reportaa"];
				m_ETipoDeContrato.Text=query["tipocontrato"];
				m_EMonto.Text=query["monto"];
				m_EVacantes.Text=query["vacantes"];
				m_ETipoSalario.Text=query["tiposalario"];
				m_EPlazo.Text=query["plazo"];
				m_EDescripcion.Text=query["descripcion"];
				m_BDisponibilidadCompleta.SetCheck(atoi(query["disponibilidadcompleta"]));
				m_BDisponibilidadParaViajar.SetCheck(atoi(query["disponibilidadparaviajar"]));
				m_EGenero.Text=query["genero"];
				m_ENivelDeEstudio.Text=query["niveleducacional"];
				m_EFormacion.Text=query["formacion"];
				m_EAnos.Text=query["anos"];
				m_EArea.Text=query["area"];
				m_ECargoDe.Text=query["experienciacargo"];
				m_EAdicional.Text=query["adicional"];
				m_EObservaciones.Text=query["observaciones"];

				CQuery habilidades("habilidad");

				habilidades+="id";
				habilidades+="habilidad";
				habilidades+="importancia";

				m_pConector->Query(habilidades.GetSelect("perfil='" + m_szCurrentID + "'"), query_habilidades_perfil, this);
			} else if(query.GetID()==query_habilidades_perfil) {
				
				int pos=-1;
				for(int i=0; i<m_LCHabilidades.GetItemCount(); i++) {
					if(m_LCHabilidades.GetItemText(i, 0)==query["habilidad"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCHabilidades.AddItem(query["habilidad"]);
				m_LCHabilidades.SetItemText(pos, 1, query["importancia"]);
				m_LCHabilidades.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_habilidades) {
				m_LCHabilidades.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CPerfilDeCargoView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery query("perfil");

	query+="fecha";
	query+="cargo";
	query+="personasacargo";
	query+="reportaa";
	query+="tipocontrato";
	query+="monto";
	query+="vacantes";
	query+="tiposalario";
	query+="plazo";
	query+="descripcion";
	query+="disponibilidadcompleta";
	query+="disponibilidadparaviajar";
	query+="genero";
	query+="niveleducacional";
	query+="formacion";
	query+="anos";
	query+="area";
	query+="experienciacargo";
	query+="adicional";
	query+="observaciones";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"),query_perfil, this);
}

void CPerfilDeCargoView::OnBnClickedOk()
{
	CQuery query("perfil");
	CString temp;
	CMyTime tiempo;

	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Por favor ingrese un cargo", 2, "perfildecargo");
		return;
	}
	if(m_ETipoDeContrato.Text.IsEmpty()) {
		SetErrorEx(&m_ETipoDeContrato, "Por favor ingrese un tipo de contrato", 2, "perfildecargo");
		return;
	}
	if(m_EVacantes.Text.IsEmpty()) {
		SetErrorEx(&m_EVacantes, "Por favor ingrese un numero de vacantes", 2, "perfildecargo");
		return;
	}
	if(m_EDescripcion.Text.IsEmpty()) {
		SetErrorEx(&m_EDescripcion, "Por favor ingrese una descripción", 2, "perfildecargo");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["cargo"]=m_ECargo.Text;
	query["personasacargo"]=m_EPersonasACargo.Text;
	query["reportaa"]=m_EReportaA.Text;
	query["tipocontrato"]=m_ETipoDeContrato.Text;
	query["monto"]=m_EMonto.Text;
	query["vacantes"]=m_EVacantes.Text;
	query["tiposalario"]=m_ETipoSalario.Text;
	query["plazo"]=m_EPlazo.Text;
	query["descripcion"]=m_EDescripcion.Text;
	temp.Format("%d",m_BDisponibilidadCompleta.GetCheck());
	query["disponibilidadcompleta"]= temp;
	temp.Format("%d", m_BDisponibilidadParaViajar.GetCheck());
	query["disponibilidadparaviajar"]=temp;
	query["genero"]=m_EGenero.Text;
	query["niveleducacional"]=m_ENivelDeEstudio.Text;
	query["formacion"]=m_EFormacion.Text;
	query["anos"]=m_EAnos.Text;
	query["area"]=m_EArea.Text;
	query["experienciacargo"]=m_ECargoDe.Text;
	query["adicional"]=m_EAdicional.Text;
	query["observaciones"]=m_EObservaciones.Text;

	if(m_szCurrentID.IsEmpty()) {
		
		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, valores[0], 3);
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	for(int i=0; i<m_LCHabilidades.GetItemCount(); i++) {

		CQuery habilidades("habilidad");

		habilidades["habilidad"]=m_LCHabilidades.GetItemText(i, 0);
		habilidades["importacia"]= m_LCHabilidades.GetItemText(i, 1);

		if(m_LCHabilidades.GetItemData(i)) {
			temp.Format("id='%d'", m_LCHabilidades.GetItemData(i));
			m_pConector->Query(habilidades.GetUpdate(temp));
		} else {
			habilidades["perfil"]= m_szCurrentID;
			m_pConector->Query(habilidades.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CPerfilDeCargoView::OnBnClickedCancel()
{
	Clean();
	m_szOldNumero="";
	m_ENumero.Text="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM perfil", query_numero, this);
}

void CPerfilDeCargoView::OnNMRClickLhabilidades(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	*pResult = 0;
}
