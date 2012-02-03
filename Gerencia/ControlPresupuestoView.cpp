// ControlPresupuestoView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "ControlPresupuestoView.h"
# include "../comun/comun.h"
# include "FechasDlg.h"

# define IDC_TREERECIBIDOS			1002
// CControlPresupuestoView

IMPLEMENT_DYNCREATE(CControlPresupuestoView, CFormViewOrganizationExample17)

CControlPresupuestoView::CControlPresupuestoView()
	: CFormViewOrganizationExample17(CControlPresupuestoView::IDD)
{
	m_hIngresoRow=NULL;
	m_hEgresosRow=NULL;
	m_nTotalContratos=0;
	m_hEgresosRowOficinaCentral=NULL;
	m_hDesviacion=NULL;
	m_hPrestacionDeServicios=NULL;
	m_nFaltantes=0;
	m_dTotalPrestadores=0;
	m_dTotalContratoPrestadores=0;
	m_nCurrentCol=0;
}

CControlPresupuestoView::~CControlPresupuestoView()
{
}

void CControlPresupuestoView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_BREALIZAR, m_BRealizar);
}

BEGIN_MESSAGE_MAP(CControlPresupuestoView, CFormViewOrganizationExample17)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_BN_CLICKED(IDC_BREALIZAR, &CControlPresupuestoView::OnBnClickedBrealizar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// Diagnósticos de CControlPresupuestoView

#ifdef _DEBUG
void CControlPresupuestoView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CControlPresupuestoView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CControlPresupuestoView

void CControlPresupuestoView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Control presupuesto");

	DWORD style= 0x50810000 | WS_VISIBLE | WS_HSCROLL;
	style&=~WS_BORDER;
	CRect rect;
	GetClientRect(rect);
	m_TLResultados.Create(style, rect, this,IDC_TREERECIBIDOS);

	m_TLResultados.SetStyle
		( 0
		| TLC_TREELIST								// TreeList or List
		| TLC_MULTIPLESELECT						// single or multiple select
		| TLC_SHOWSELACTIVE							// show active column of selected item
		| TLC_SHOWSELALWAYS							// show selected item always
		| TLC_SHOWSELFULLROWS						// show selected item in fullrow mode

		| TLC_HEADER								// show header
		| TLC_HGRID									// show horizonal grid lines
		| TLC_VGRID									// show vertical grid lines
		| TLC_TGRID									// show tree horizonal grid lines ( when HGRID & VGRID )
		| TLC_HGRID_EXT								// show extention horizonal grid lines
		| TLC_VGRID_EXT								// show extention vertical grid lines
		| TLC_HGRID_FULL							// show full horizonal grid lines

		| TLC_TREELINE								// show tree line
		| TLC_ROOTLINE								// show root line
		| TLC_BUTTON								// show expand/collapse button [+]
		);

	m_TLResultados.SetMessageLista("Por favor seleccione un contrato");
	m_TLResultados.SetCanSort(false);

	OnUpdateContratos(0,0);
}

LRESULT CControlPresupuestoView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);
	m_CBContrato.AddString("(Todos)");

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

int CControlPresupuestoView::AddFecha(const CString &fecha) {

	CMyTime myfecha(fecha);
	CString szfecha= myfecha.GetFecha();// myfecha.GetCustomFormat("MMMM yyyy");

	for(int i=0; i<m_TLResultados.GetColumnCount(); i++) {

		CMyTime tiempo;

		if(tiempo.ParseDateTime(m_TLResultados.GetColumnText(i))) {
			
			if(tiempo.GetMonth()==myfecha.GetMonth() && tiempo.GetYear()==myfecha.GetYear()) {

				return i;
			}
		}
	}
	int col= m_TLResultados.InsertColumn(szfecha, TLF_DEFAULT_RIGHT);
	m_TLResultados.SetType(col, CListCtrlXP::tipocol_double);
	return col;
}

void CControlPresupuestoView::Resumen() {

	if(m_nFaltantes==0) {
		for(int i=1; i<m_TLResultados.GetColumnCount(); i++) {

			double total= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hIngresoRow, i)));
			total-= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRow, i)));
			total-= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRowOficinaCentralContrato, i)));
			m_TLResultados.SetItemText(m_hDesviacion, CEditFloat::GetFormatNumber(total), i);


			// restablecemos el titulo de la columna
			CMyTime tiempo;

			if( tiempo.ParseDateTime(m_TLResultados.GetColumnText(i))) {
				m_TLResultados.SetColumnText(i, tiempo.GetCustomFormat("MMMM yyyy"));				
			}
		}
		m_TLResultados.AutosizeColumns();
	} else m_nFaltantes--;
}

LRESULT CControlPresupuestoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_contratoscount) {
				m_nTotalContratos= atoi(query[0]);
			} else if(query.GetID()==query_movimientos) {

				int col= AddFecha(query["fecha"]);
				if(query["debito"].IsEmpty()) {

					m_TLResultados.SetItemText(m_hEgresosRow, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRow, col))) + atof(query["credito"])), col);
					HTREELISTITEM item= m_TLResultados.InsertItem(query["concepto"], m_hEgresosRow);
					m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(query["credito"]), col);
				} else {
					m_TLResultados.SetItemText(m_hIngresoRow, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hIngresoRow, col))) + atof(query["debito"])), col);
					HTREELISTITEM item= m_TLResultados.InsertItem(query["concepto"], m_hIngresoRow);
					m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(query["debito"]), col);
				}
			} else if(query.GetID()==query_oficinacentral) {

				int col= AddFecha(query["fecha"]);

				m_TLResultados.SetItemText(m_hEgresosRowOficinaCentral,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRowOficinaCentral, col))) + atof(query["credito"])), col);
				HTREELISTITEM item= m_TLResultados.InsertItem(query["concepto"], m_hEgresosRowOficinaCentral);
				m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(query["credito"]), col);
			} else if(query.GetID()==query_prestadores) {
				
				if(atoi(query["contrato"])==m_CBContrato.SelectedData || m_CBContrato.SelectedData==0) {

					m_nCurrentCol= AddFecha(query["fecha"]);

					m_TLResultados.SetItemText(m_hPrestacionDeServicios,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hPrestacionDeServicios, m_nCurrentCol))) + atof(query["valor"])), m_nCurrentCol);
					HTREELISTITEM item= m_TLResultados.InsertItem(query["nombre"], m_hPrestacionDeServicios);
					m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(query["valor"]), m_nCurrentCol);
					m_dTotalContratoPrestadores+= atof(query["valor"]);
				} else if(query["contrato"]=="0") {
					
					m_nCurrentCol= AddFecha(query["fecha"]);

					m_TLResultados.SetItemText(m_hPrestacionDeServicios,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hPrestacionDeServicios, m_nCurrentCol))) + atof(query["valor"])/m_nTotalContratos), m_nCurrentCol);
					HTREELISTITEM item= m_TLResultados.InsertItem(query["nombre"], m_hPrestacionDeServicios);
					m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(query["valor"]), m_nCurrentCol);
					m_dTotalContratoPrestadores+= atof(query["valor"])/m_nTotalContratos;
				}
				m_dTotalPrestadores+= atof(query["valor"]);
			} else if(query.GetID()==query_ingresos) {

				m_TLResultados.SetItemText(m_hIngresoRow, CEditFloat::GetFormatNumber(query[0]), m_TLResultados.GetColumnCount()-2);
				m_TLResultados.SetItemText(m_hIngresoRow, CEditFloat::GetFormatNumber(
					atof(query[0])- atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hIngresoRow,m_TLResultados.GetColumnCount()-3))))
					, m_TLResultados.GetColumnCount()-1);
			} else if(query.GetID()==query_factibilidad) {

				if(query[0].IsEmpty()) {
					
					m_TLResultados.SetItemText(m_hEgresosRow, "No se encontro factibilidad asociada al proyecto", m_TLResultados.GetColumnCount()-2);
				} else {
					m_pConector->Query("SELECT SUM(total) FROM recursos_humanos_factibilidad WHERE factibilidad=" + query[0] + ";", query_recursoshumanos, this);
					m_pConector->Query("SELECT SUM(total) FROM costos_varios_factibilidad WHERE factibilidad=" + query[0] + ";", query_costosvarios, this);
				}
			} else if(query.GetID()==query_recursoshumanos) {

				m_TLResultados.SetItemText(m_hPrestacionDeServicios, CEditFloat::GetFormatNumber(query[0]), m_TLResultados.GetColumnCount()-2);
				m_TLResultados.SetItemText(m_hPrestacionDeServicios, CEditFloat::GetFormatNumber(
					atof(query[0])- atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hPrestacionDeServicios,m_TLResultados.GetColumnCount()-3))))
					, m_TLResultados.GetColumnCount()-1);
			} else if(query.GetID()==query_costosvarios) {

				m_TLResultados.SetItemText(m_hEgresosRowOficinaCentralContrato, CEditFloat::GetFormatNumber(query[0]), m_TLResultados.GetColumnCount()-2);
				m_TLResultados.SetItemText(m_hEgresosRowOficinaCentralContrato, CEditFloat::GetFormatNumber(
					atof(query[0])- atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hPrestacionDeServicios,m_TLResultados.GetColumnCount()-3))))
					, m_TLResultados.GetColumnCount()-1);

				m_TLResultados.SetItemText(m_hEgresosRow, CEditFloat::GetFormatNumber(atof(query[0])+ atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hPrestacionDeServicios,m_TLResultados.GetColumnCount()-2))) ), m_TLResultados.GetColumnCount()-2);
				m_TLResultados.SetItemText(m_hEgresosRow, CEditFloat::GetFormatNumber(
					atof(query[0])+ atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hPrestacionDeServicios,m_TLResultados.GetColumnCount()-2)))- atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRow,m_TLResultados.GetColumnCount()-3))))
					, m_TLResultados.GetColumnCount()-1);


				m_TLResultados.SetItemText(m_hDesviacion, CEditFloat::GetFormatNumber(
					atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hIngresoRow,m_TLResultados.GetColumnCount()-2)))-
					atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRow,m_TLResultados.GetColumnCount()-2)))
					), m_TLResultados.GetColumnCount()-2);

				m_TLResultados.SetItemText(m_hDesviacion, CEditFloat::GetFormatNumber(
					atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hIngresoRow,m_TLResultados.GetColumnCount()-1)))-
					atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRow,m_TLResultados.GetColumnCount()-1)))
					), m_TLResultados.GetColumnCount()-1);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_movimientos) {
				
				for(int i=0; i<m_TLResultados.GetColumnCount(); i++) {

					CMyTime tiempo;

					if(tiempo.ParseDateTime(m_TLResultados.GetColumnText(i))) {

						CQuery cheques("cheque");
						CString temp;

						cheques+="fecha"; // problemas
						cheques+="credito"; // lo que sale
						// cheques+="debito"; // es lo que ingresa
						cheques+="concepto";
						cheques+="beneficiario";

						m_nFaltantes++;
						temp.Format("contrato='0' AND (concepto_recibo IS NULL OR cuentaporpagar IS NOT NULL) AND credito IS NOT NULL AND MONTH(fecha)='%d' AND YEAR(fecha)='%d' ORDER BY FECHA", tiempo.GetMonth(), tiempo.GetYear());
						m_pConector->Query(cheques.GetSelect(temp), query_oficinacentral, this);
					}
				}
				Resumen();
			} else if(query.GetID()==query_oficinacentral) {
				
				if(m_nFaltantes==0) {
					m_nCurrentCol=-1;
					for(int i=0; i<m_TLResultados.GetColumnCount(); i++) {

						CMyTime tiempo;

						if(tiempo.ParseDateTime(m_TLResultados.GetColumnText(i))) {

							CQuery prestacion("prestacion_de_servicios");
							CString temp;

							prestacion["fecha"]="prestacion_de_servicios.fecha";
							prestacion["nombre"]="prestacion_de_servicios_prestadores.nombre";
							prestacion["valor"]="prestacion_de_servicios_prestadores.valor";
							prestacion["contrato"]="prestacion_de_servicios_prestadores.contrato";

							m_nFaltantes++;
							temp.Format("MONTH(prestacion_de_servicios.fecha)='%d' AND YEAR(prestacion_de_servicios.fecha)='%d'", tiempo.GetMonth(), tiempo.GetYear());
							m_pConector->Query(prestacion.GetSelect(temp, "LEFT JOIN prestacion_de_servicios_prestadores ON (prestacion_de_servicios.fecha=prestacion_de_servicios_prestadores.prestacion)"), query_prestadores, this);
						}
					}
				}
				Resumen();
			} else if(query.GetID()==query_prestadores) {
				if(m_nCurrentCol!=-1) {
					HTREELISTITEM item= m_TLResultados.GetChildItem(m_hEgresosRowOficinaCentralContrato);
					double total= m_dTotalPrestadores ? (m_dTotalContratoPrestadores/m_dTotalPrestadores)*100 : 0;
					m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(total) +" %", m_nCurrentCol);
					m_TLResultados.SetItemText(m_hEgresosRowOficinaCentralContrato,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRowOficinaCentral, m_nCurrentCol)))*total/100), m_nCurrentCol);
				}
				m_nCurrentCol=-1;
				if(m_nFaltantes==0) {

					HTREELISTITEM item= m_TLResultados.GetChildItem(m_hEgresosRowOficinaCentralContrato);
					double total=0;
					for(int i=1; i<m_TLResultados.GetColumnCount(); i++) {

						total+= atof(CEditFloat::GetNormal(GetLeftString(m_TLResultados.GetItemText(item, i), " %")));
					}
					total= m_TLResultados.GetColumnCount()>1 ? total/m_TLResultados.GetColumnCount()-1 : 0;
					m_TLResultados.SetItemText(m_hEgresosRowOficinaCentralContrato, "Egresos Oficina central (Contrato " + CEditFloat::GetFormatNumber(total) + " %)");

					int col= m_TLResultados.GetColumnCount();
					m_TLResultados.InsertColumn("Total", TLF_DEFAULT_RIGHT);

					double egresos=0,prestacion=0,oficinacentral=0, oficinacontrato=0, desviacion=0;
					total=0;
					for(int i=1; i<col; i++) {
						total+=atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hIngresoRow, i)));
						egresos+=atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRow, i)));
						prestacion+=atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hPrestacionDeServicios, i)));
						oficinacentral+=atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRowOficinaCentral, i)));
						oficinacontrato+=atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hEgresosRowOficinaCentralContrato, i)));
						desviacion+=atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(m_hDesviacion, i)));
					}
					m_TLResultados.SetItemText(m_hIngresoRow, CEditFloat::GetFormatNumber(total), col);
					m_TLResultados.SetItemText(m_hEgresosRow, CEditFloat::GetFormatNumber(egresos), col);
					m_TLResultados.SetItemText(m_hPrestacionDeServicios, CEditFloat::GetFormatNumber(prestacion), col);
					m_TLResultados.SetItemText(m_hEgresosRowOficinaCentral, CEditFloat::GetFormatNumber(oficinacentral), col);
					m_TLResultados.SetItemText(m_hEgresosRowOficinaCentralContrato, CEditFloat::GetFormatNumber(oficinacontrato), col);
					m_TLResultados.SetItemText(m_hDesviacion, CEditFloat::GetFormatNumber(desviacion), col);

					m_TLResultados.InsertColumn("Proyección", TLF_DEFAULT_RIGHT);
					m_TLResultados.InsertColumn("Por ejecutar", TLF_DEFAULT_RIGHT);

					CString temp;
					if(m_CBContrato.SelectedData!=0) {
						temp.Format("SELECT SUM(valor_bruto) FROM forma_de_pago_pagos WHERE contrato='%d'", m_CBContrato.SelectedData);
						m_pConector->Query(temp, query_ingresos, this);
					}

					if(m_CBContrato.SelectedData!=0) {
						temp.Format("SELECT factibilidad FROM contratos WHERE id='%d'", m_CBContrato.SelectedData);					
						m_pConector->Query(temp, query_factibilidad, this);
					}
				}
				Resumen();
			} else if(query.GetID()==query_factibilidad || query.GetID()==query_costosvarios) {
				m_TLResultados.AutosizeColumns();
			}
			break;
			
	}
	return 0;
}

void CControlPresupuestoView::OnBnClickedBrealizar()
{
	CString fechas;
	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return;
	}

	m_pConector->KillQuery(-1, this);
	if(m_CBContrato.SelectedData==0) {
		
		CFechasDlg dlg;
		if(dlg.DoModal()!=IDOK) {
			return;
		}
		fechas.Format(" AND fecha>='%s' AND fecha<='%s'", dlg.m_dtDesde.GetFormatoMysql(), dlg.m_dtHasta.GetFormatoMysql());
	}

	m_nTotalContratos=0;
	m_TLResultados.DeleteAllItems();
	while(m_TLResultados.GetColumnCount())
		m_TLResultados.DeleteColumn(0);

	m_TLResultados.InsertColumn("Concepto");

	m_nFaltantes=0;
	m_dTotalPrestadores=0;
	m_dTotalContratoPrestadores=0;

	m_TLResultados.InsertItem("");
	m_hIngresoRow= m_TLResultados.InsertItem("Ingresos");
	m_TLResultados.SetItemBold(m_hIngresoRow);
	m_TLResultados.SetItemColor(m_hIngresoRow, ::GetSysColor(COLOR_HIGHLIGHT));
	m_hEgresosRow= m_TLResultados.InsertItem("Egresos");
	m_TLResultados.SetItemBold(m_hEgresosRow);
	m_TLResultados.SetItemColor(m_hEgresosRow, ::GetSysColor(COLOR_HIGHLIGHT));

	m_hPrestacionDeServicios= m_TLResultados.InsertItem("Prestación de servicios");
	m_TLResultados.SetItemBold(m_hPrestacionDeServicios);
	m_TLResultados.SetItemColor(m_hPrestacionDeServicios, ::GetSysColor(COLOR_HIGHLIGHT));

	m_hEgresosRowOficinaCentral= m_TLResultados.InsertItem("Egresos Oficina central");
	m_TLResultados.SetItemBold(m_hEgresosRowOficinaCentral);
	m_TLResultados.SetItemColor(m_hEgresosRowOficinaCentral, ::GetSysColor(COLOR_HIGHLIGHT));

	m_hEgresosRowOficinaCentralContrato= m_TLResultados.InsertItem("Egresos Oficina central (Contrato)");
	m_TLResultados.InsertItem("Incidencia", m_hEgresosRowOficinaCentralContrato);

	m_TLResultados.SetItemBold(m_hEgresosRowOficinaCentralContrato);
	m_TLResultados.SetItemColor(m_hEgresosRowOficinaCentralContrato, ::GetSysColor(COLOR_HIGHLIGHT));
	m_TLResultados.InsertItem("");
	m_hDesviacion= m_TLResultados.InsertItem("Desviación");
	m_TLResultados.SetItemBold(m_hDesviacion);
	m_TLResultados.SetItemColor(m_hDesviacion, ::GetSysColor(COLOR_HIGHLIGHT));

	CString temp;

	// obtenemos el total de los contratos
	m_pConector->Query("SELECT COUNT(*) FROM contratos", query_contratoscount, this);

	// primero calculamos los ingresos
	CQuery cheques("cheque");
	
	cheques+="fecha"; // problemas
	cheques+="credito"; // lo que sale
	cheques+="debito"; // es lo que ingresa
	cheques+="concepto";
	cheques+="beneficiario";

	if(m_CBContrato.SelectedData!=0) {
		temp.Format("contrato='%d' AND (concepto_recibo IS NULL OR cuentaporpagar IS NOT NULL) ORDER BY fecha", m_CBContrato.SelectedData);
	} else {
		temp="(concepto_recibo IS NULL OR cuentaporpagar IS NOT NULL) " + fechas + " ORDER BY fecha";
	}
	m_pConector->Query(cheques.GetSelect(temp), query_movimientos, this);
}

void CControlPresupuestoView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if(::IsWindow(m_TLResultados)) 
		m_TLResultados.MoveWindow(5,40,cx-10,cy-40);
}
