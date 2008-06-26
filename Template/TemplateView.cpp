// TemplateView.cpp: implementación de la clase CTemplateView
//

#include "stdafx.h"
#include "Template.h"

#include "TemplateView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTemplateView

IMPLEMENT_DYNCREATE(CTemplateView, CConectorFormView)

BEGIN_MESSAGE_MAP(CTemplateView, CConectorFormView)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CTemplateView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BACEPTAR, &CTemplateView::OnBnClickedBaceptar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CTemplateView::OnBnClickedBcancelar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

// Construcción o destrucción de CTemplateView

CTemplateView::CTemplateView()
	: CConectorFormView(CTemplateView::IDD)
{
}

CTemplateView::~CTemplateView()
{
}

void CTemplateView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
	DDX_Control(pDX, IDC_CSECTOR, m_CBSector);
	DDX_Control(pDX, IDC_EANO, m_EAno);
	DDX_Control(pDX, IDC_ECONTRATO, m_EContrato);
	DDX_Control(pDX, IDC_EVTL, m_EVTL);
	DDX_Control(pDX, IDC_EPARTICIPACION, m_EParticipacion);
	DDX_Control(pDX, IDC_CENTIDAD, m_CBEntidad);
	DDX_Control(pDX, IDC_EAREA, m_EArea);
	DDX_Control(pDX, IDC_DINICIAL, m_DTInicial);
	DDX_Control(pDX, IDC_DFINAL, m_DTFinal);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_ESMMLV, m_ESMMLV);
	DDX_Control(pDX, IDC_ECERTIFICACION, m_ECertificacion);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_BACEPTAR, m_BAceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelar);
}

BOOL CTemplateView::PreCreateWindow(CREATESTRUCT& cs)
{
	return CConectorFormView::PreCreateWindow(cs);
}

void CTemplateView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Consecutivo");

	m_EAno.SetLimitText(4);
	m_EObjeto.InitMultiline();
	m_EObjeto.Mensaje="Objeto";

	CQuery query("shared");
	query+="id";
	query+="nombre";

	m_pConector->Query(query.GetSelect("nReservado='3' AND (szReservado IS NULL OR szReservado!=-1)"), query_tipos, this);
	m_pConector->Query(query.GetSelect("nReservado='4' AND (szReservado IS NULL OR szReservado!=-1)"), query_sectores, this);

	query.SetTabla("entidades");
	m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_entidades, this);

	OnBnClickedBcancelar();
}


// Diagnósticos de CTemplateView

#ifdef _DEBUG
void CTemplateView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

void CTemplateView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif //_DEBUG


// Controladores de mensaje de CTemplateView

void CTemplateView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp==m_szNumero || temp.IsEmpty())
		return;
	m_szNumero= temp;

	CQuery query("contratos");

	query+="id";
	query+="tipo";
	query+="sector";
	query+="ano";
	query+="numero";
	query+="vtl";
	query+="participacion";
	query+="objeto";
	query+="contratante";
	query+="areaintervencion";
	query+="inicial";
	query+="final";
	query+="valor";
	query+="smmlv";
	query+="certificacion";

	m_pConector->Query(query.GetSelect("id=" + m_szNumero), query_contrato, this);
}

void CTemplateView::OnBnClickedBaceptar()
{
	CQuery query("contratos");
	CString temp;

	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo", 2, "consecutivos");
		return;
	}
	temp.Format("%d",m_CBTipo.SelectedData);
	query["tipo"]= temp;
	if(m_CBSector.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un sector", 2, "consecutivos");
		return;
	}
	temp.Format("%d",m_CBSector.SelectedData);
	query["sector"]=temp;
	query["ano"]= m_EAno.Text;
	query["numero"]= m_EContrato.Text;
	query["vtl"]= m_EVTL.Text;
	query["participacion"]= m_EParticipacion.Text;
	if(m_CBEntidad.SelectedIndex==-1) {
		SetErrorEx(&m_CBEntidad, "Por favor seleccione una entidad", 2, "consecutivos");
		return;
	}
	temp.Format("%d", m_CBEntidad.SelectedData);
	query["contratante"]= temp;
	query["areaintervencion"]= m_EArea.Text;
	query["valor"]= m_EValor.Text;
	query["smmlv"]= m_ESMMLV.Text;
	query["certificacion"]= m_ECertificacion.Text;
	query["objeto"]= m_EObjeto.Text;
	CMyTime tiempo;
	m_DTInicial.GetTime(tiempo);
	query["inicial"]= tiempo.GetFormatoMysql();
	m_DTFinal.GetTime(tiempo);
	query["final"]= tiempo.GetFormatoMysql();

	if(m_szID.IsEmpty()) {
		m_pConector->Query(query.GetInsert());
	} else {
		m_pConector->Query(query.GetUpdate("id=" + m_szID));
	}

	OnBnClickedBcancelar();
}

void CTemplateView::Clean() {

	m_szID="";
	m_ENumero.Text="";
	m_CBTipo.Text="";
	m_CBSector.Text="";
	m_EAno.Text="";
	m_EContrato.Text="";
	m_EVTL.Text="";
	m_EParticipacion.Text="";
	m_CBEntidad.Text="";
	m_EArea.Text="";
	m_EValor.Text="";
	m_ESMMLV.Text="";
	m_ECertificacion.Text="";
	m_EObjeto.Text="";

	CMyTime tiempo(true);
	m_DTInicial.SetTime(tiempo);
	tiempo.m_status= COleDateTime::error;
	m_DTFinal.SetTime(tiempo);
}

void CTemplateView::OnBnClickedBcancelar()
{
	Clean();
	m_szID="";
	m_szNumero="";
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM contratos",query_maxcontrato, this);
	SetError(&m_ENumero, "Listo");
}

LRESULT CTemplateView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contrato) {
				
				m_szID= query["id"];
				m_CBTipo.SelectedData=atoi(query["tipo"]);
				m_CBSector.SelectedData= atoi(query["sector"]);
				m_EAno.Text=query["ano"];
				m_EContrato.Text=query["numero"];
				m_EVTL.Text=query["vtl"];
				m_EParticipacion.Text=query["participacion"];
				m_CBEntidad.Text=query["contratante"];
				m_EArea.Text=query["areaintervencion"];
				m_EValor.Text=query["valor"];
				m_ESMMLV.Text=query["smmlv"];
				m_ECertificacion.Text=query["certificacion"];
				m_EObjeto.Text=query["objeto"];
				CMyTime tiempo(query["inicial"]);
				m_DTInicial.SetTime(tiempo);
				tiempo.SetStringDateTime(query["final"]);
				m_DTFinal.SetTime(tiempo);
			} else if(query.GetID()==query_maxcontrato) {
				m_ENumero.Text=m_szNumero=query[0];
				m_ENumero.SetSel(0,-1);
			} else if(query.GetID()==query_tipos) {
				m_CBTipo.SetItemData(m_CBTipo.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_sectores) {
				m_CBSector.SetItemData(m_CBSector.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_entidades) {
				m_CBEntidad.SetItemData(m_CBEntidad.AddString(query["nombre"]), atoi(query["id"]));
			}
			break;
		case QUERY_EMPTY:
			if(query.GetID()==query_contrato) {
				OnBnClickedBcancelar();
			}
			break;
	}
	return 0;
}

void CTemplateView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}
