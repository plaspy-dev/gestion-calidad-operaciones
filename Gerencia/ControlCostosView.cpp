// ControlCostosView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "ControlCostosView.h"

#define TIMER_FACTIBILIDAD	2
#define TIMER_COSTOS		3
// CControlCostosView

IMPLEMENT_DYNCREATE(CControlCostosView, CFormViewOrganizationExample17)

CControlCostosView::CControlCostosView()
	: CFormViewOrganizationExample17(CControlCostosView::IDD)
{
	m_nVarios=-1;
	m_pFormulacion= new CFormulacion(&m_LCCostos);
}

CControlCostosView::~CControlCostosView()
{
	if(m_pFormulacion)
		delete m_pFormulacion;
}

void CControlCostosView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_BREALIZAR, m_BRealizar);
	DDX_Control(pDX, IDC_LFACTIBILIDAD, m_LCFactibilidad);
	DDX_Control(pDX, IDC_LCOSTOS, m_LCCostos);
}

BEGIN_MESSAGE_MAP(CControlCostosView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDC_BREALIZAR, &CControlCostosView::OnBnClickedBrealizar)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LCOSTOS, &CControlCostosView::OnLvnEndlabeleditLcostos)
	ON_WM_SIZE()
	ON_NOTIFY(LVN_ENDSCROLL, IDC_LCOSTOS, &CControlCostosView::OnLvnEndScrollLcostos)
	ON_NOTIFY(LVN_ENDSCROLL, IDC_LFACTIBILIDAD, &CControlCostosView::OnLvnEndScrollLfactibilidad)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LFACTIBILIDAD, &CControlCostosView::OnLvnItemchangedLfactibilidad)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LCOSTOS, &CControlCostosView::OnLvnItemchangedLcostos)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// Diagnósticos de CControlCostosView

#ifdef _DEBUG
void CControlCostosView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CControlCostosView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CControlCostosView

void CControlCostosView::OnInitialUpdate()
{
	AddAnchor(IDC_CCONTRATO, TOP_LEFT);
	AddAnchor(IDC_BREALIZAR, TOP_LEFT);
	AddAnchor(IDC_LFACTIBILIDAD, TOP_LEFT, CSize(30,100));
	AddAnchor(IDC_LCOSTOS, CSize(30,0), BOTTOM_RIGHT);

	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Control costos");

	m_LCFactibilidad.AddColumn("Código");
	m_LCFactibilidad.AddColumn("Item");
	m_LCFactibilidad.AddColumn("Incidencia", CListCtrlXP::tipocol_double);
	m_LCFactibilidad.AddColumn("Cantidad", CListCtrlXP::tipocol_double);
	m_LCFactibilidad.AddColumn("Valor unitario", CListCtrlXP::tipocol_double);
	m_LCFactibilidad.AddColumn("Valor total", CListCtrlXP::tipocol_double);

	m_LCFactibilidad.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCFactibilidad.AutoSizeColumns();

	// m_LCCostos.AddColumn("Item");
	m_LCCostos.SetEdit(m_LCCostos.AddColumn("Ejecutado Anterior", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCCostos.SetEdit(m_LCCostos.AddColumn("Ejecutado Actual", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCCostos.SetEdit(m_LCCostos.AddColumn("Ejecutado acumulado", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCCostos.SetEdit(m_LCCostos.AddColumn("Por ejecutar", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCCostos.AddColumn("Total", CListCtrlXP::tipocol_double);
	m_LCCostos.AddColumn("Desviación", CListCtrlXP::tipocol_double);
	m_LCCostos.AddColumn("Proyectado", CListCtrlXP::tipocol_double);
	m_LCCostos.AddColumn("Mes actual", CListCtrlXP::tipocol_double);

	m_LCCostos.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCCostos.AutoSizeColumns();

	
	CRect rc,rclist;
	m_LCFactibilidad.GetWindowRect(rclist);
	ScreenToClient(rclist);

	rc.right= rc.left= rclist.right;
	rc.top= rclist.top;
	rc.bottom= rclist.bottom;

	m_SCVertical.Create(WS_CHILD | WS_VISIBLE | WS_EX_TRANSPARENT | WS_GROUP, rc, this, 5000);
	m_SCVertical.SetRange(100, 100, -1);

	OnUpdateContratos(0,0);
}

void CControlCostosView::OnBnClickedBrealizar()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return;
	}
	CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.SelectedData;
	if(info->GetExtra().IsEmpty()) {
		SetError("Este contrato no tiene factibilidad asociada.", &m_CBContrato, 2);
		return;
	}

	CString temp;
	temp.Format("factibilidad='%s'", info->GetExtra());

	m_LCFactibilidad.DeleteAllItems();
	m_LCFactibilidad.Mensaje="Cargando factibilidad";
	m_LCCostos.DeleteAllItems();
	m_LCCostos.Mensaje="Cargando factibilidad";

	CQuery costosprevios("costosprevios_factibilidad");

	costosprevios+="codigo";
	costosprevios+="numero";
	costosprevios+="item";
	costosprevios+="incidencia";
	costosprevios+="cantidad";
	costosprevios+="unitario";
	costosprevios+="total";

	m_pConector->Query(costosprevios.GetSelect(temp), query_costosprevios , this);


	CQuery recursos_humanos_factibilidad("recursos_humanos_factibilidad");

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

	varios+="codigo";
	varios+="numero";
	varios+="item";
	varios+="incidencia";
	varios+="cantidad";
	varios+="unitario";
	varios+="total";

	m_pConector->Query(varios.GetSelect(temp), query_varios , this);

	// primer dia del mes.
	CMyTime actual(true), anterior;
	actual.SetDate(actual.GetYear(), actual.GetMonth(), 1);
	// primer dia del mes anterior
	if(actual.GetMonth()==1) 
		anterior.SetDate(actual.GetYear()-1, 12, 1);
	else anterior.SetDate(actual.GetYear(), actual.GetMonth()-1, 1);

	CQuery cuenta("cuenta");

	cuenta+="afectacion";
	cuenta["valor"]="SUM(valor)";

	temp.Format("contrato='%d' AND tipo=0 AND fecha>='%s' AND fecha<'%s' GROUP BY afectacion", info->GetData(), anterior.GetFormatoMysql(), actual.GetFormatoMysql());
	m_pConector->Query(cuenta.GetSelect(temp), query_actual, this);

	temp.Format("contrato='%d' AND tipo=0 AND fecha<'%s' GROUP BY afectacion", info->GetData(), anterior.GetFormatoMysql());
	m_pConector->Query(cuenta.GetSelect(temp), query_anterior, this);

	temp.Format("contrato='%d' AND tipo=0 AND fecha>='%s' GROUP BY afectacion", info->GetData(), actual.GetFormatoMysql());
	m_pConector->Query(cuenta.GetSelect(temp), query_mes, this);


	CQuery empleados("prestacion_de_servicios_prestadores"); 

	empleados["afectacion"]="afectacion";
	empleados["valor"]="SUM(valor)";

	temp.Format("prestacion_de_servicios_prestadores.contrato='%d' AND prestacion_de_servicios.fecha>='%s' AND prestacion_de_servicios.fecha<'%s' GROUP BY afectacion", info->GetData(), anterior.GetFormatoMysql(), actual.GetFormatoMysql());
	m_pConector->Query(empleados.GetSelect(temp, "LEFT JOIN prestacion_de_servicios ON prestacion_de_servicios_prestadores.prestacion=prestacion_de_servicios.fecha"), query_empleados, this);

	temp.Format("prestacion_de_servicios_prestadores.contrato='%d' AND prestacion_de_servicios.fecha<'%s' GROUP BY afectacion", info->GetData(), anterior.GetFormatoMysql());
	m_pConector->Query(empleados.GetSelect(temp, "LEFT JOIN prestacion_de_servicios ON prestacion_de_servicios_prestadores.prestacion=prestacion_de_servicios.fecha"), query_empleadosanterior, this);

	temp.Format("prestacion_de_servicios_prestadores.contrato='%d' AND prestacion_de_servicios.fecha>='%s' GROUP BY afectacion", info->GetData(), actual.GetFormatoMysql());
	m_pConector->Query(empleados.GetSelect(temp, "LEFT JOIN prestacion_de_servicios ON prestacion_de_servicios_prestadores.prestacion=prestacion_de_servicios.fecha"), query_empleadosmes, this);

	CQuery contrato("contratos");
	
	contrato+="inicial";
	contrato+="final";

	temp.Format("id='%d'", info->GetData());
	m_pConector->Query(contrato.GetSelect(temp), query_duracion, this);
}

LRESULT CControlCostosView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	contratos["factibilidad"]="contratos.factibilidad";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

int CControlCostosView::AddFila(const CString &texto, bool color/*=true*/) {

	int pos=m_LCFactibilidad.AddItem("");
	m_LCFactibilidad.SetItemText(pos, 1, texto);
	if(color)
		m_LCFactibilidad.SetColorText(pos, ::GetSysColor(COLOR_HIGHLIGHT), true);

	pos= m_LCCostos.AddItem(color ? texto : "");

	if(color) {
		m_LCCostos.SetColorText(pos, ::GetSysColor(COLOR_HIGHLIGHT), true);
	} else {

		CString temp;

		temp.Format("cell(%d,0)+cell(%d,1)", pos, pos);
		m_pFormulacion->AddRegla(pos, 2, temp);

		temp.Format("cell(%d,2)+cell(%d,3)", pos, pos);
		m_pFormulacion->AddRegla(pos, 4, temp);

		temp.Format("cell(%d,6)-cell(%d,4)", pos, pos);
		m_pFormulacion->AddRegla(pos, 5, temp);
	}
	return pos;
}

void CControlCostosView::AddTotal() {

	int inicio=0;
	for(int i=m_LCFactibilidad.GetItemCount()-1; i>=0; i--) {

		if(m_LCFactibilidad.GetItemText(i, 1)=="Total") {
			inicio= i+1;
			break;
		}
	}
	int pos= AddFila("Total");
	CString temp;
	CString formula;

	for(int j=0; j<m_LCCostos.GetColumnCount(); j++) {

		formula="";
		for(int i=inicio; i<pos; i++) {
			temp.Format("cell(%d,%d)", i, j);
			if(!formula.IsEmpty()) 
				formula+="+";
			formula+=temp;
		}
		m_pFormulacion->AddRegla(pos, j, formula);
	}
	m_LCFactibilidad.AddItem("");
	m_LCCostos.AddItem("");
}

int CControlCostosView::FindAfectacion(const CString &afectacion) {

	if(afectacion.IsEmpty())
		return m_nVarios;
	CString codigo;
	for(int i=0; i<m_LCFactibilidad.GetItemCount(); i++) {
		codigo= m_LCFactibilidad.GetItemText(i, 0);
		if(codigo==afectacion) {
			return i;
		}
	}
	return m_nVarios;
}

void CControlCostosView::AddAnterior(const CString &afectacion, const CString &valor) {

	int pos= FindAfectacion(afectacion);
	m_LCCostos.SetItemText(pos, 0, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCCostos.GetItemText(pos, 0)))+atof(valor)));
	m_pFormulacion->Calcular(pos, 0);
}

void CControlCostosView::AddActual(const CString &afectacion, const CString &valor) {

	int pos= FindAfectacion(afectacion);
	m_LCCostos.SetItemText(pos, 1, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCCostos.GetItemText(pos, 1)))+atof(valor)));
	m_pFormulacion->Calcular(pos, 1);
}

void CControlCostosView::AddMes(const CString &afectacion, const CString &valor) {

	int pos= FindAfectacion(afectacion);
	m_LCCostos.SetItemText(pos, 7, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCCostos.GetItemText(pos, 7)))+atof(valor)));
	m_pFormulacion->Calcular(pos, 7);
}

LRESULT CControlCostosView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_TITLE:
			if(query.GetID()==query_costosprevios) {
				AddFila("Costos previos");
			} else if(query.GetID()==query_recursoshumanos) {
				AddFila("Recursos humanos");
			} else if(query.GetID()==query_varios) {
				AddFila("Varios");
			}
			break;
		case QUERY_RESULT:
			if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), (DWORD_PTR) new CMiscelaneosEx(query["codigo"], atoi(query["id"]), query["factibilidad"]));
			} else if(query.GetID()==query_costosprevios) {

				int pos= AddFila(query["item"], false);
				m_LCFactibilidad.SetItemText(pos, 0, query["codigo"] + "." + query["numero"]);
				m_LCFactibilidad.SetItemText(pos, 1, query["item"]);
				m_LCFactibilidad.SetItemText(pos, 2, query["incidencia"]);
				m_LCFactibilidad.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["cantidad"]));
				m_LCFactibilidad.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["unitario"]));
				m_LCFactibilidad.SetItemText(pos, 5, CEditFloat::GetFormatNumber(query["total"]));

				m_pFormulacion->Calcular(pos, 6);
				m_LCCostos.SetItemText(pos, 6, CEditFloat::GetFormatNumber(query["total"]));

			} else if(query.GetID()==query_recursoshumanos) {

				int pos= AddFila(query["nombre"],false);
				m_LCFactibilidad.SetItemText(pos, 0, query["codigo"] + "."+ query["numero"]);
				m_LCFactibilidad.SetItemText(pos, 1, query["nombre"]);
				m_LCFactibilidad.SetItemText(pos, 2, query["incidencia"]);
				m_LCFactibilidad.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["cantidad"]));
				m_LCFactibilidad.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["ingreso"]));
				m_LCFactibilidad.SetItemText(pos, 5, CEditFloat::GetFormatNumber(query["total"]));

				m_pFormulacion->Calcular(pos, 6);
				m_LCCostos.SetItemText(pos, 6, CEditFloat::GetFormatNumber(query["total"]));

			} else if(query.GetID()==query_varios) {

				int pos= AddFila(query["item"], false);
				m_LCFactibilidad.SetItemText(pos, 0, query["codigo"]+"."+query["numero"]);
				m_LCFactibilidad.SetItemText(pos, 1, query["item"]);
				m_LCFactibilidad.SetItemText(pos, 2, query["incidencia"]);
				m_LCFactibilidad.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["cantidad"]));
				m_LCFactibilidad.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["unitario"]));
				m_LCFactibilidad.SetItemText(pos, 5, CEditFloat::GetFormatNumber(query["total"]));

				m_pFormulacion->Calcular(pos, 6);
				m_LCCostos.SetItemText(pos, 6, CEditFloat::GetFormatNumber(query["total"]));

			} else if(query.GetID()==query_actual) {
				AddActual(query["afectacion"], query["valor"]);
			} else if(query.GetID()==query_anterior) {
				AddAnterior(query["afectacion"], query["valor"]);
			} else if(query.GetID()==query_empleados) {
				AddActual(query["afectacion"], query["valor"]);
			} else if(query.GetID()==query_empleadosanterior) {
				AddAnterior(query["afectacion"], query["valor"]);
			} else if(query.GetID()==query_duracion) {
				CMyTime final(query["final"]);
				CMyTime inicial(query["inicial"]);
				CMyTime actual(true);
				// actual.SetDate(actual.GetYear(), actual.GetMonth(), 1); // establecemos la fecha en el primero del mes
				COleDateTimeSpan duracion= final-inicial;
				int duracioncontrato= duracion.GetTotalDays();
				duracion=actual-inicial;
				int transcurridocontrato= duracion.GetTotalDays();

				double ejecucion= transcurridocontrato*100/duracioncontrato;
				double faltante= 100-ejecucion;
				faltante/=100;
				double valor;

				for(int i=1; i<m_LCFactibilidad.GetItemCount(); i++) {

					if(m_LCFactibilidad.GetItemText(i, 1)=="Total") 
						continue;
					valor= atof(CEditFloat::GetNormal(m_LCFactibilidad.GetItemText(i, 5)));
					m_LCCostos.SetItemText(i, 3, CEditFloat::GetFormatNumber(valor*faltante));
					m_pFormulacion->Calcular(i, 3);
				}
			} else if(query.GetID()==query_empleadosmes) {
				AddMes(query["afectacion"], query["valor"]);
			} else if(query.GetID()==query_mes) {
				AddMes(query["afectacion"], query["valor"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_costosprevios) {
				
				AddTotal();
				m_LCFactibilidad.AutoSizeColumns();
				m_LCCostos.AutoSizeColumns();
			} else if(query.GetID()==query_recursoshumanos) {
				
				AddTotal();
				m_LCFactibilidad.AutoSizeColumns();
				m_LCCostos.AutoSizeColumns();
			} else if(query.GetID()==query_varios) {
				
				AddTotal();
				m_nVarios= AddFila("Varios");
				m_LCFactibilidad.AutoSizeColumns();
				m_LCCostos.AutoSizeColumns();
			} else if(query.GetID()==query_duracion) {

				m_LCFactibilidad.AutoSizeColumns();
				m_LCCostos.AutoSizeColumns();
			}
			break;

	}
	return 0;
}

void CControlCostosView::OnDestroy()
{
	KillTimer(TIMER_FACTIBILIDAD);
	KillTimer(TIMER_COSTOS);
	for(int i=0; i<m_CBContrato.GetCount(); i++) {
		CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.GetItemData(i);
		delete info;
	}
	CFormViewOrganizationExample17::OnDestroy();
}

void CControlCostosView::OnLvnEndlabeleditLcostos(NMHDR *pNMHDR, LRESULT *pResult)
{
	// NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	m_pFormulacion->Calcular(item->iItem, item->iSubItem);
	*pResult = 0;
}

void CControlCostosView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if( ::IsWindow( m_SCVertical)) {

		CRect rect;
		m_LCFactibilidad.GetWindowRect(rect);
		ScreenToClient(rect);

		m_SCVertical.MoveWindow(rect.right+1,rect.top, 5, rect.bottom-45);
		m_SCVertical.SetRange(cx/2, cx/2, rect.right);
	}
}

BOOL CControlCostosView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	if( wParam==5000) {
		SPC_NMHDR* pHdr = (SPC_NMHDR*) lParam;
		CSplitterControl::ChangeWidth(&m_LCFactibilidad, pHdr->delta);
		CSplitterControl::ChangeWidth(&m_LCCostos, -pHdr->delta, CW_RIGHTALIGN);
		Invalidate();
		UpdateWindow();
	}
	return CFormViewOrganizationExample17::OnNotify(wParam, lParam, pResult);
}

void CControlCostosView::UpdateScrollLCostos() {

	RECT rect;
	int top_index=m_LCFactibilidad.GetTopIndex();
	if (m_LCCostos.GetItemRect (top_index, &rect, LVIR_LABEL))
	{

		CSize size;
		size.cx = 0;
		size.cy = rect.bottom - rect.top;
		size.cy *= top_index - m_LCCostos.GetTopIndex();
		if (top_index != m_LCCostos.GetTopIndex())
			m_LCCostos.Scroll(size);
	}
}

void CControlCostosView::UpdateScrollLFactibilidad() {

	RECT rect;
	int top_index=m_LCCostos.GetTopIndex();
	if (m_LCFactibilidad.GetItemRect (top_index, &rect, LVIR_LABEL))
	{
		CSize size;
		size.cx = 0;
		size.cy = rect.bottom - rect.top;
		size.cy *= top_index - m_LCFactibilidad.GetTopIndex();
		if (top_index != m_LCFactibilidad.GetTopIndex())
			m_LCFactibilidad.Scroll (size);
	}
}

void CControlCostosView::OnLvnEndScrollLcostos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVSCROLL pStateChanged = reinterpret_cast<LPNMLVSCROLL>(pNMHDR);
	if(pStateChanged->dy) {
		
		UpdateScrollLFactibilidad();
	}
	*pResult = 0;
}

void CControlCostosView::OnLvnEndScrollLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVSCROLL pStateChanged = reinterpret_cast<LPNMLVSCROLL>(pNMHDR);
	if(pStateChanged->dy) {

		UpdateScrollLCostos();
	}
	*pResult = 0;
}

void CControlCostosView::OnLvnItemchangedLfactibilidad(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	if(pNMLV->uChanged&LVIF_STATE) {

		if(pNMLV->uNewState&LVIS_SELECTED) {
			
			m_LCCostos.SelectedIndex=pNMLV->iItem;
			KillTimer(TIMER_COSTOS);
			SetTimer(TIMER_COSTOS, 10, NULL);
		} else if(pNMLV->uOldState&LVIS_SELECTED) { // quitamos la seleccion

			m_LCCostos.SetItemState(pNMLV->iItem, pNMLV->uNewState, LVIS_SELECTED);
		}
	}	
	*pResult = 0;
}

void CControlCostosView::OnLvnItemchangedLcostos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	if(pNMLV->uChanged&LVIF_STATE) {

		if(pNMLV->uNewState&LVIS_SELECTED) {

			m_LCFactibilidad.SelectedIndex=pNMLV->iItem;
			KillTimer(TIMER_FACTIBILIDAD);
			SetTimer(TIMER_FACTIBILIDAD, 10, NULL);
		} else if(pNMLV->uOldState&LVIS_SELECTED) { // quitamos la seleccion

			m_LCFactibilidad.SetItemState(pNMLV->iItem, pNMLV->uNewState, LVIS_SELECTED);
		}
	}
	*pResult = 0;
}

void CControlCostosView::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent==TIMER_FACTIBILIDAD) {
		KillTimer(TIMER_FACTIBILIDAD);
		UpdateScrollLFactibilidad();
	} else if(nIDEvent==TIMER_COSTOS) {
		KillTimer(TIMER_COSTOS);
		UpdateScrollLCostos();
	}
	CFormViewOrganizationExample17::OnTimer(nIDEvent);
}
