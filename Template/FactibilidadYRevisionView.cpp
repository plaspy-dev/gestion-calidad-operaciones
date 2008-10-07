// FactibilidadYRevisionView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "FactibilidadYRevisionView.h"


// CFactibilidadYRevisionView

IMPLEMENT_DYNCREATE(CFactibilidadYRevisionView, CConectorFormView)

CFactibilidadYRevisionView::CFactibilidadYRevisionView()
	: CConectorFormView(CFactibilidadYRevisionView::IDD)
{

}

CFactibilidadYRevisionView::~CFactibilidadYRevisionView()
{
}

void CFactibilidadYRevisionView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_EDURACION, m_EMeses);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_ECONSORCIADOS, m_EConsorciados);
	DDX_Control(pDX, IDC_EDATOSCONSORCIADOS, m_EDatosConsorciados);
	DDX_Control(pDX, IDC_ENOTASCONSORCIO, m_ENotasConsorcio);
	DDX_Control(pDX, IDC_ENOTASADICION, m_ENotasAdicion);
	DDX_Control(pDX, IDC_ENOTASRECIBIR, m_ENotasValorARecibir);
	DDX_Control(pDX, IDC_LPRESUPUESTOOFICIAL, m_LCPresupuesto);
	DDX_Control(pDX, IDC_LCOSTOSPREVIOS, m_LCCostosPrevios);
	DDX_Control(pDX, IDC_LPERSONAL, m_LCRecursosHumanos);
	DDX_Control(pDX, IDC_LVARIOS, m_LCVarios);
	DDX_Control(pDX, IDC_CUNIONTEMPORAL, m_CUnionTemporal);
	DDX_Control(pDX, IDC_BMASCOSTOSPREVIOS, m_BMasCostosPrevios);
	DDX_Control(pDX, IDC_BADDPERSONAL, m_BMasRecursosHumanos);
	DDX_Control(pDX, IDC_BMASVARIOS, m_BMasVarios);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_BMENOSVARIOS, m_BMenosVarios);
	DDX_Control(pDX, IDC_BMENOSPERSONAL, m_BMenosRecursosHumanos);
	DDX_Control(pDX, IDC_BMENOSCOSTOSPREVIOS, m_BMenosCostosPrevios);
	DDX_Control(pDX, IDC_SPRESUPUESTOOFICIAL, m_SPresupuesto);
	DDX_Control(pDX, IDC_SCOSTOSPREVIOS, m_SCostosPrevios);
	DDX_Control(pDX, IDC_SPERSONAL, m_SRecursosHumanos);
	DDX_Control(pDX, IDC_SVARIOS, m_SCostosVarios);
}

BEGIN_MESSAGE_MAP(CFactibilidadYRevisionView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CFactibilidadYRevisionView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BMENOSCOSTOSPREVIOS, &CFactibilidadYRevisionView::OnBnClickedBmenoscostosprevios)
	ON_BN_CLICKED(IDC_BMASCOSTOSPREVIOS, &CFactibilidadYRevisionView::OnBnClickedBmascostosprevios)
	ON_BN_CLICKED(IDC_BMENOSPERSONAL, &CFactibilidadYRevisionView::OnBnClickedBmenospersonal)
	ON_BN_CLICKED(IDC_BADDPERSONAL, &CFactibilidadYRevisionView::OnBnClickedBaddpersonal)
	ON_BN_CLICKED(IDC_BMENOSVARIOS, &CFactibilidadYRevisionView::OnBnClickedBmenosvarios)
	ON_BN_CLICKED(IDC_BMASVARIOS, &CFactibilidadYRevisionView::OnBnClickedBmasvarios)
	ON_BN_CLICKED(IDOK, &CFactibilidadYRevisionView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFactibilidadYRevisionView::OnBnClickedCancel)
	ON_NOTIFY(NM_RCLICK, IDC_LCOSTOSPREVIOS, &CFactibilidadYRevisionView::OnNMRClickLcostosprevios)
	ON_NOTIFY(NM_RCLICK, IDC_LPERSONAL, &CFactibilidadYRevisionView::OnNMRClickLpersonal)
	ON_NOTIFY(NM_RCLICK, IDC_LVARIOS, &CFactibilidadYRevisionView::OnNMRClickLvarios)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(3000, OnEditarCostosPrevios)
	ON_COMMAND(4000, OnEditarPersonal)
	ON_COMMAND(5000, OnEditarVarios)
	ON_COMMAND(3001, OnBnClickedBmenoscostosprevios)
	ON_COMMAND(4001, OnBnClickedBmenospersonal)
	ON_COMMAND(5001, OnBnClickedBmenosvarios)
END_MESSAGE_MAP()


// CFactibilidadYRevisionView diagnostics

#ifdef _DEBUG
void CFactibilidadYRevisionView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CFactibilidadYRevisionView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CFactibilidadYRevisionView message handlers

void CFactibilidadYRevisionView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Factibilidad y control de costos");
	
	m_EObjeto.InitMultiline();
	m_ENotasConsorcio.InitMultiline();
	m_ENotasAdicion.InitMultiline();
	m_ENotasValorARecibir.InitMultiline();
	m_EDatosConsorciados.InitMultiline();

	m_CUnionTemporal.SetNextSectionId(IDC_SNOTAS);
	m_CUnionTemporal.AddControlledDlgItem(m_EDatosConsorciados.GetDlgCtrlID());
	m_CUnionTemporal.AddControlledDlgItem(IDC_SDATOSCONSORCIADOS);
	m_CUnionTemporal.UpdateControlledDlgItems();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCPresupuesto.AddColumn("Concepto");
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Porcentaje retención"));
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Total porcentaje grupo"));
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Valor retenido"));
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Total sección"));
	m_LCPresupuesto.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCPresupuesto.AutoSizeColumns();
	m_LCPresupuesto.Mensaje="No hay presupuesto oficial";


	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Código"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Numero"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Item"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Observaciones"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Incidencia"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Cantidad"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Valor unitario"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Valor total"));
	m_LCCostosPrevios.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCCostosPrevios.AutoSizeColumns();
	m_LCCostosPrevios.Mensaje="No hay costos previos";

	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Código"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Numero"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Item"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Nombre"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Incidencia"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Cantidad"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("% dedicación"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Ingreso (Incluido prestaciones)"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Valor total"));
	m_LCRecursosHumanos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCRecursosHumanos.AutoSizeColumns();
	m_LCRecursosHumanos.Mensaje="No hay costos de personal";

	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Código"));
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Numero"));
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Item"));
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Incidencia"));
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Cantidad"));
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Precio unitario"));
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Valor total"));
	m_LCVarios.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCVarios.AutoSizeColumns();
	m_LCVarios.Mensaje="No hay costos previos";

	CRect rect;
	m_LCPresupuesto.GetWindowRect(rect);
	m_LCPresupuesto.SetMinSize(CSize (rect.Width(), rect.Height()));
	m_LCPresupuesto.SetMaxSize(CSize(-1,-1));

	m_LCCostosPrevios.GetWindowRect(rect);
	m_LCCostosPrevios.SetMinSize(CSize (rect.Width(), rect.Height()));
	m_LCCostosPrevios.SetMaxSize(CSize(-1,-1));

	m_LCRecursosHumanos.GetWindowRect(rect);
	m_LCRecursosHumanos.SetMinSize(CSize (rect.Width(), rect.Height()));
	m_LCRecursosHumanos.SetMaxSize(CSize(-1,-1));

	m_LCVarios.GetWindowRect(rect);
	m_LCVarios.SetMinSize(CSize (rect.Width(), rect.Height()));
	m_LCVarios.SetMaxSize(CSize(-1,-1));

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=22 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedpresupuesto, this);
	m_pConector->Query(query.GetSelect("nReservado=23 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedcostosprevios, this);

	OnBnClickedCancel();
}

void CFactibilidadYRevisionView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CFactibilidadYRevisionView::Clean() {
	
	m_szCurrentID="";
	m_EMeses.Text="";
	m_EObjeto.Text="";
	m_EConsorciados.Text="";
	m_EDatosConsorciados.Text="";
	m_ENotasConsorcio.Text="";
	m_ENotasAdicion.Text="";
	m_ENotasValorARecibir.Text="";
	for(int i=0; i<m_LCPresupuesto.GetItemCount(); i++) {
		for(int j=1; j<m_LCPresupuesto.GetColumnCount(); j++) {
			m_LCPresupuesto.SetItemText(i, j, "");
		}
		m_LCPresupuesto.SetItemData(i, 0);
	}
	m_LCPresupuesto.UpdateSize();
	m_LCCostosPrevios.DeleteAllItems();
	for(int i=0; i<m_saCostosPrevios.GetCount(); i++) {
		m_LCCostosPrevios.SetItemText(m_LCCostosPrevios.AddItem(""), 2, m_saCostosPrevios[i]);
	}
	m_LCPresupuesto.UpdateSize();
	m_LCRecursosHumanos.DeleteAllItems();
	m_LCRecursosHumanos.UpdateSize();
	m_LCVarios.DeleteAllItems();
	m_LCVarios.UpdateSize();
	m_CUnionTemporal.SetCheck(0);
	m_CUnionTemporal.UpdateControlledDlgItems();
}

LRESULT CFactibilidadYRevisionView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_factibilidad) {
				
				m_szCurrentID=m_szCurrentNumero;
				
				m_EMeses.Text=query["duracion"];
				m_EObjeto.Text=query["objeto"];
				m_CUnionTemporal.SetCheck(atoi(query["uniont"]));
				m_CUnionTemporal.UpdateControlledDlgItems();
				m_EConsorciados.Text= query["consorciados"];
				m_EDatosConsorciados.Text=query["datosconsorcio"];
				m_ENotasConsorcio.Text=query["notasconsorcio"];
				m_ENotasAdicion.Text=query["notasvaloradicion"];
				m_ENotasValorARecibir.Text=query["notasvalorarecibir"];

				CString temp;
				temp.Format("factibilidad='%s'", m_szCurrentID);

				CQuery presupuesto("presupuesto_factibilidad");
				
				presupuesto+="id";
				presupuesto+="concepto";
				presupuesto+="porcentaje";
				presupuesto+="totalporcentaje";
				presupuesto+="valor";
				presupuesto+="totalvalor";

				m_pConector->Query(presupuesto.GetSelect(temp), query_presupuesto , this);

				CQuery costosprevios("costosprevios_factibilidad");

				costosprevios+="id";
				costosprevios+="codigo";
				costosprevios+="numero";
				costosprevios+="item";
				costosprevios+="observaciones";
				costosprevios+="incidencia";
				costosprevios+="cantidad";
				costosprevios+="unitario";
				costosprevios+="total";

				m_pConector->Query(costosprevios.GetSelect(temp), query_costosprevios , this);

				CQuery recursos_humanos_factibilidad("recursos_humanos_factibilidad");

				recursos_humanos_factibilidad+="id";
				recursos_humanos_factibilidad+="codigo";
				recursos_humanos_factibilidad+="numero";
				recursos_humanos_factibilidad+="nombre";
				recursos_humanos_factibilidad+="incidencia";
				recursos_humanos_factibilidad+="cantidad";
				recursos_humanos_factibilidad+="porcentaje_dedicacion";
				recursos_humanos_factibilidad+="ingreso";
				recursos_humanos_factibilidad+="total";

				m_pConector->Query(recursos_humanos_factibilidad.GetSelect(temp), query_recursoshumanos , this);

				CQuery varios("costos_varios_factibilidad");

				varios+="id";
				varios+="codigo";
				varios+="numero";
				varios+="item";
				varios+="incidencia";
				varios+="cantidad";
				varios+="unitario";
				varios+="total";

				m_pConector->Query(varios.GetSelect(temp), query_varios , this);
			} else if(query.GetID()==query_presupuesto) {

				int pos=-1;
				for(int i=0; i<m_LCPresupuesto.GetItemCount(); i++) {
					if(m_LCPresupuesto.GetItemText(i, 0)==query["concepto"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1) 
					pos= m_LCPresupuesto.AddItem(query["concepto"]);
				m_LCPresupuesto.SetItemText(pos, 1, query["porcentaje"]);
				m_LCPresupuesto.SetItemText(pos, 2, query["totalporcentaje"]);
				m_LCPresupuesto.SetItemText(pos, 3, query["valor"]);
				m_LCPresupuesto.SetItemText(pos, 4, query["totalvalor"]);
				m_LCPresupuesto.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_costosprevios) {

				int pos=-1;
				for(int i=0; i<m_LCCostosPrevios.GetItemCount(); i++) {
					if(m_LCCostosPrevios.GetItemText(i, 2)==query["item"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCCostosPrevios.AddItem("");
				m_LCCostosPrevios.SetItemText(pos, 0, query["codigo"]);
				m_LCCostosPrevios.SetItemText(pos, 1,query["numero"]);
				m_LCCostosPrevios.SetItemText(pos, 2,query["item"]);
				m_LCCostosPrevios.SetItemText(pos, 3,query["observaciones"]);
				m_LCCostosPrevios.SetItemText(pos, 4,query["incidencia"]);
				m_LCCostosPrevios.SetItemText(pos, 5,query["cantidad"]);
				m_LCCostosPrevios.SetItemText(pos, 6,query["unitario"]);
				m_LCCostosPrevios.SetItemText(pos, 7,query["total"]);
				m_LCCostosPrevios.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_recursoshumanos) {

				
				int pos= m_LCRecursosHumanos.AddItem(query["codigo"]);
				m_LCRecursosHumanos.SetItemText(pos, 1,query["numero"]);
				m_LCRecursosHumanos.SetItemText(pos, 2,query["nombre"]);
				m_LCRecursosHumanos.SetItemText(pos, 3,query["incidencia"]);
				m_LCRecursosHumanos.SetItemText(pos, 4,query["cantidad"]);
				m_LCRecursosHumanos.SetItemText(pos, 5,query["porcentaje_dedicacion"]);
				m_LCRecursosHumanos.SetItemText(pos, 6,query["ingreso"]);
				m_LCRecursosHumanos.SetItemText(pos, 7,query["total"]);
				m_LCRecursosHumanos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_varios) {

				int pos= m_LCVarios.AddItem(query["codigo"]);
				m_LCVarios.SetItemText(pos, 1,query["numero"]);
				m_LCVarios.SetItemText(pos, 2,query["item"]);
				m_LCVarios.SetItemText(pos, 3,query["incidencia"]);
				m_LCVarios.SetItemText(pos, 4,query["cantidad"]);
				m_LCVarios.SetItemText(pos, 5,query["unitario"]);
				m_LCVarios.SetItemText(pos, 6,query["total"]);
				m_LCVarios.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_sharedpresupuesto) {
				m_LCPresupuesto.AddItem(query["nombre"]);
			} else if(query.GetID()==query_sharedcostosprevios) {
				m_saCostosPrevios.Add(query["nombre"]);
				m_LCCostosPrevios.SetItemText(m_LCCostosPrevios.AddItem(""), 2, query["nombre"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_presupuesto) {
				
				m_LCPresupuesto.Mensaje="No se encontro presupuesto";
				m_LCPresupuesto.AutoSizeColumns();
				m_LCPresupuesto.UpdateSize();
			} else if(query.GetID()==query_costosprevios) {

				m_LCCostosPrevios.Mensaje="No se encontraron costos previos";
				m_LCCostosPrevios.AutoSizeColumns();
				m_LCCostosPrevios.UpdateSize();
			} else if(query.GetID()==query_recursoshumanos) {

				m_LCRecursosHumanos.Mensaje="No se encontraron recursos humanos";
				m_LCRecursosHumanos.AutoSizeColumns();
				m_LCRecursosHumanos.UpdateSize();
			} else if(query.GetID()==query_varios) {

				m_LCVarios.Mensaje="No se encontraron costos varios";
				m_LCVarios.AutoSizeColumns();
				m_LCVarios.UpdateSize();
			} else if(query.GetID()==query_sharedpresupuesto) {
				m_LCPresupuesto.AutoSizeColumns();
				m_LCPresupuesto.UpdateSize();
			} else if(query.GetID()==query_sharedcostosprevios) {
				
				m_LCCostosPrevios.AutoSizeColumns();
				m_LCCostosPrevios.UpdateSize();
			}
			break;
	}
	return 0;
}

void CFactibilidadYRevisionView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("factibilidad");

	query+="duracion";
	query+="objeto";
	query+="uniont";
	query+="consorciados";
	query+="datosconsorcio";
	query+="notasconsorcio";
	query+="notasvaloradicion";
	query+="notasvalorarecibir";
	
	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_factibilidad, this);
}

void CFactibilidadYRevisionView::OnBnClickedBmenoscostosprevios()
{
	if(m_LCCostosPrevios.SelectedIndex==-1)
		return;
	if(m_LCCostosPrevios.GetItemData(m_LCCostosPrevios.SelectedIndex)) {

		CString temp;
		temp.Format("DELETE FROM costosprevios_factibilidad WHERE id='%d'", m_LCCostosPrevios.GetItemData(m_LCCostosPrevios.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCCostosPrevios.DeleteItem(m_LCCostosPrevios.SelectedIndex);
	m_LCCostosPrevios.UpdateSize();
}

void CFactibilidadYRevisionView::OnBnClickedBmascostosprevios()
{
	int pos=m_LCCostosPrevios.AddItem("");
	m_LCCostosPrevios.UpdateSize();
	m_LCCostosPrevios.EditCampo(0, pos);
}

void CFactibilidadYRevisionView::OnBnClickedBmenospersonal()
{
	if(m_LCRecursosHumanos.SelectedIndex==-1)
		return;
	if(m_LCRecursosHumanos.GetItemData(m_LCRecursosHumanos.SelectedIndex)) {

		CString temp;
		temp.Format("DELETE FROM recursos_humanos_factibilidad WHERE id='%d'", m_LCRecursosHumanos.GetItemData(m_LCRecursosHumanos.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCRecursosHumanos.DeleteItem(m_LCRecursosHumanos.SelectedIndex);
	m_LCRecursosHumanos.UpdateSize();
}

void CFactibilidadYRevisionView::OnBnClickedBaddpersonal()
{
	int pos=m_LCRecursosHumanos.AddItem("");
	m_LCRecursosHumanos.UpdateSize();
	m_LCRecursosHumanos.EditCampo(0, pos);
}

void CFactibilidadYRevisionView::OnBnClickedBmenosvarios()
{
	if(m_LCVarios.SelectedIndex==-1)
		return;
	if(m_LCVarios.GetItemData(m_LCVarios.SelectedIndex)) {

		CString temp;
		temp.Format("DELETE FROM costos_varios_factibilidad WHERE id='%d'", m_LCVarios.GetItemData(m_LCVarios.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCVarios.DeleteItem(m_LCVarios.SelectedIndex);
	m_LCVarios.UpdateSize();
}

void CFactibilidadYRevisionView::OnBnClickedBmasvarios()
{
	int pos=m_LCVarios.AddItem("");
	m_LCVarios.UpdateSize();
	m_LCVarios.EditCampo(0, pos);
}

void CFactibilidadYRevisionView::OnBnClickedOk()
{
	CQuery query("factibilidad");
	CString temp;
	
	query["duracion"]= m_EMeses.Text;
	query["objeto"]= m_EObjeto.Text;
	temp.Format("%d", m_CUnionTemporal.GetCheck());
	query["uniont"]=temp;
	query["consorciados"]= m_EConsorciados.Text;
	query["datosconsorcio"]= m_EDatosConsorciados.Text;
	query["notasconsorcio"]= m_ENotasConsorcio.Text;
	query["notasvaloradicion"]= m_ENotasAdicion.Text;
	query["notasvalorarecibir"]= m_ENotasValorARecibir.Text;

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1)
			return ;
		m_szCurrentID=valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	for(int i=0; i<m_LCPresupuesto.GetItemCount(); i++) {

		CQuery temporal("presupuesto_factibilidad");
		temporal["concepto"]=m_LCPresupuesto.GetItemText(i, 0);
		temporal["porcentaje"]=m_LCPresupuesto.GetItemText(i, 1);
		temporal["totalporcentaje"]=m_LCPresupuesto.GetItemText(i, 2);
		temporal["valor"]=m_LCPresupuesto.GetItemText(i, 3);
		temporal["totalvalor"]=m_LCPresupuesto.GetItemText(i, 4);

		if(m_LCPresupuesto.GetItemData(i)) {
			temp.Format("id='%d'", m_LCPresupuesto.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["factibilidad"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCCostosPrevios.GetItemCount(); i++) {

		CQuery temporal("costosprevios_factibilidad");
		temporal["codigo"]=m_LCCostosPrevios.GetItemText(i, 0);
		temporal["numero"]=m_LCCostosPrevios.GetItemText(i, 1);
		temporal["item"]=m_LCCostosPrevios.GetItemText(i, 2);
		temporal["observaciones"]=m_LCCostosPrevios.GetItemText(i, 3);
		temporal["incidencia"]=m_LCCostosPrevios.GetItemText(i, 4);
		temporal["cantidad"]=m_LCCostosPrevios.GetItemText(i, 5);
		temporal["unitario"]=m_LCCostosPrevios.GetItemText(i, 6);
		temporal["total"]=m_LCCostosPrevios.GetItemText(i, 7);

		if(m_LCCostosPrevios.GetItemData(i)) {
			temp.Format("id='%d'", m_LCCostosPrevios.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["factibilidad"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCRecursosHumanos.GetItemCount(); i++) {

		CQuery temporal("recursos_humanos_factibilidad");
		temporal["codigo"]=m_LCRecursosHumanos.GetItemText(i, 0);
		temporal["numero"]=m_LCRecursosHumanos.GetItemText(i, 1);
		temporal["nombre"]=m_LCRecursosHumanos.GetItemText(i, 2);
		temporal["incidencia"]=m_LCRecursosHumanos.GetItemText(i, 3);
		temporal["cantidad"]=m_LCRecursosHumanos.GetItemText(i, 4);
		temporal["porcentaje_dedicacion"]=m_LCRecursosHumanos.GetItemText(i, 5);
		temporal["ingreso"]=m_LCRecursosHumanos.GetItemText(i, 6);
		temporal["total"]=m_LCRecursosHumanos.GetItemText(i, 7);

		if(m_LCRecursosHumanos.GetItemData(i)) {
			temp.Format("id='%d'", m_LCRecursosHumanos.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["factibilidad"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCVarios.GetItemCount(); i++) {

		CQuery temporal("costos_varios_factibilidad");
		temporal["codigo"]=m_LCVarios.GetItemText(i, 0);
		temporal["numero"]=m_LCVarios.GetItemText(i, 1);
		temporal["item"]=m_LCVarios.GetItemText(i, 2);
		temporal["incidencia"]=m_LCVarios.GetItemText(i, 3);
		temporal["cantidad"]=m_LCVarios.GetItemText(i, 4);
		temporal["unitario"]=m_LCVarios.GetItemText(i, 5);
		temporal["total"]=m_LCVarios.GetItemText(i, 6);

		if(m_LCVarios.GetItemData(i)) {
			temp.Format("id='%d'", m_LCVarios.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["factibilidad"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	OnBnClickedCancel();
}

void CFactibilidadYRevisionView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM factibilidad", query_numero, this);
}

void CFactibilidadYRevisionView::OnNMRClickLcostosprevios(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 3000, "&Editar");
		menu.AppendMenu(MF_STRING, 3001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CFactibilidadYRevisionView::OnNMRClickLpersonal(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 4000, "&Editar");
		menu.AppendMenu(MF_STRING, 4001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CFactibilidadYRevisionView::OnNMRClickLvarios(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 5000, "&Editar");
		menu.AppendMenu(MF_STRING, 5001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CFactibilidadYRevisionView::OnEditarCostosPrevios() {

	if(m_LCCostosPrevios.SelectedIndex==-1)
		return;
	m_LCCostosPrevios.EditCampo(0, m_LCCostosPrevios.SelectedIndex);
}

void CFactibilidadYRevisionView::OnEditarPersonal() {
	if(m_LCRecursosHumanos.SelectedIndex==-1)
		return;
	m_LCRecursosHumanos.EditCampo(0, m_LCRecursosHumanos.SelectedIndex);
}

void CFactibilidadYRevisionView::OnEditarVarios() {
	if(m_LCVarios.SelectedIndex==-1)
		return;
	m_LCVarios.EditCampo(0, m_LCVarios.SelectedIndex);
}
