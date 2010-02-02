// ControlPresupuestoView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "ControlPresupuestoView.h"
# include "../comun/comun.h"

// CControlPresupuestoView

IMPLEMENT_DYNCREATE(CControlPresupuestoView, CConectorFormView)

CControlPresupuestoView::CControlPresupuestoView()
	: CConectorFormView(CControlPresupuestoView::IDD)
{
	m_nIngresoRow=0;
	m_nEgresosRow=0;
	m_nTotalContratos=0;
	m_nEgresosRowOficinaCentral=0;
	m_nDesviacion=0;
	m_nFaltantes=0;
}

CControlPresupuestoView::~CControlPresupuestoView()
{
}

void CControlPresupuestoView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_LRESULTADOS, m_LCResultados);
	DDX_Control(pDX, IDC_BREALIZAR, m_BRealizar);
}

BEGIN_MESSAGE_MAP(CControlPresupuestoView, CConectorFormView)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_BN_CLICKED(IDC_BREALIZAR, &CControlPresupuestoView::OnBnClickedBrealizar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// Diagnósticos de CControlPresupuestoView

#ifdef _DEBUG
void CControlPresupuestoView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CControlPresupuestoView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CControlPresupuestoView

void CControlPresupuestoView::OnInitialUpdate()
{
	AddAnchor(IDC_CCONTRATO, TOP_LEFT);
	AddAnchor(IDC_BREALIZAR, TOP_LEFT);
	AddAnchor(IDC_LRESULTADOS, TOP_LEFT, BOTTOM_RIGHT);

	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Control presupuesto");

	m_LCResultados.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCResultados.Mensaje="Por favor seleccione un contrato";

	OnUpdateContratos(0,0);
}

LRESULT CControlPresupuestoView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	m_CBContrato.ResetContent(false);

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

int CControlPresupuestoView::AddFecha(const CString &fecha) {

	CMyTime myfecha(fecha);
	CString szfecha= myfecha.GetFecha();// myfecha.GetCustomFormat("MMMM yyyy");

	for(int i=0; i<m_LCResultados.GetColumnCount(); i++) {

		char texto[1024];
		LVCOLUMN col;

		col.pszText= texto;
		col.cchTextMax= 1024;
		col.mask= LVCF_TEXT;
		CMyTime tiempo;

		if(m_LCResultados.GetColumn(i, &col) && tiempo.ParseDateTime(col.pszText)) {
			
			if(tiempo.GetMonth()==myfecha.GetMonth() && tiempo.GetYear()==myfecha.GetYear()) {

				return i;
			}
		}
	}
	return m_LCResultados.AddColumn(szfecha, CListCtrlXP::tipocol_double);
}

void CControlPresupuestoView::Resumen() {

	if(m_nFaltantes==0) {
		for(int i=1; i<m_LCResultados.GetColumnCount(); i++) {

			double total= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nIngresoRow, i)));
			total-= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nEgresosRow, i)));
			total-= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nEgresosRowOficinaCentralContrato, i)));
			m_LCResultados.SetItemText(m_nDesviacion, i, CEditFloat::GetFormatNumber(total));


			// restablecemos el titulo de la columna
			char texto[1024];
			LVCOLUMN col;

			col.pszText= texto;
			col.cchTextMax= 1024;
			col.mask= LVCF_TEXT;
			CMyTime tiempo;

			if(m_LCResultados.GetColumn(i, &col) && tiempo.ParseDateTime(col.pszText)) {
				strcpy_s(col.pszText, 1024,tiempo.GetCustomFormat("MMMM yyyy"));
				m_LCResultados.SetColumn(i, &col);
			}
		}
		m_LCResultados.AutoSizeColumns();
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

				m_LCResultados.SetItemText(m_nIngresoRow, col,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nIngresoRow, col))) + atof(query["debito"])));
				m_LCResultados.SetItemText(m_nEgresosRow, col,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nEgresosRow, col))) + atof(query["credito"])));
			} else if(query.GetID()==query_oficinacentral) {

				int col= AddFecha(query["fecha"]);
				m_LCResultados.SetItemText(m_nEgresosRowOficinaCentral, col,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nEgresosRowOficinaCentral, col))) + atof(query["credito"])));
				m_LCResultados.SetItemText(m_nEgresosRowOficinaCentralContrato, col,  CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nEgresosRowOficinaCentralContrato, col))) + atof(query["credito"])/m_nTotalContratos));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_movimientos) {
				
				for(int i=0; i<m_LCResultados.GetColumnCount(); i++) {

					char texto[1024];
					LVCOLUMN col;

					col.pszText= texto;
					col.cchTextMax= 1024;
					col.mask= LVCF_TEXT;
					CMyTime tiempo;

					if(m_LCResultados.GetColumn(i, &col) && tiempo.ParseDateTime(col.pszText)) {

						CQuery cheques("cheque");
						CString temp;

						cheques+="fecha"; // problemas
						cheques+="credito"; // lo que sale
						// cheques+="debito"; // es lo que ingresa

						m_nFaltantes++;
						temp.Format("contrato='0' AND MONTH(fecha)='%d' AND YEAR(fecha)='%d' ORDER BY FECHA", tiempo.GetMonth(), tiempo.GetYear());
						m_pConector->Query(cheques.GetSelect(temp), query_oficinacentral, this);
					}
				}
				Resumen();
			} else if(query.GetID()==query_oficinacentral) {
				Resumen();
			}
			break;
			
	}
	return 0;
}

void CControlPresupuestoView::OnBnClickedBrealizar()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetError("Por favor seleccione un contrato", &m_CBContrato, 2);
		return;
	}

	m_nTotalContratos=0;
	m_LCResultados.DeleteAllItems();
	while(m_LCResultados.GetColumnCount())
		m_LCResultados.DeleteColumn(0);

	m_LCResultados.AddColumn("Concepto");

	m_nFaltantes=0;

	m_LCResultados.AddItem("");
	m_LCResultados.AddItem("");
	m_nIngresoRow= m_LCResultados.AddItem("Ingresos");
	m_nEgresosRow= m_LCResultados.AddItem("Egresos");
	m_nEgresosRowOficinaCentral= m_LCResultados.AddItem("Egresos Oficina central");
	m_nEgresosRowOficinaCentralContrato= m_LCResultados.AddItem("Egresos Oficina central (Contrato)");
	m_LCResultados.AddItem("");
	m_nDesviacion= m_LCResultados.AddItem("Desviación");

	CString temp;

	// obtenemos el total de los contratos
	m_pConector->Query("SELECT COUNT(*) FROM contratos", query_contratoscount, this);

	// primero calculamos los ingresos
	CQuery cheques("cheque");
	
	cheques+="fecha"; // problemas
	cheques+="credito"; // lo que sale
	cheques+="debito"; // es lo que ingresa

	temp.Format("contrato='%d' ORDER BY fecha", m_CBContrato.SelectedData);
	m_pConector->Query(cheques.GetSelect(temp), query_movimientos, this);
}
