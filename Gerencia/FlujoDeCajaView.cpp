// FlujoDeCajaView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "FlujoDeCajaView.h"
# include "../comun/comun.h"
# include "../comun/MathParser.h"
# include "GraficarDlg.h"

// CFlujoDeCajaView

IMPLEMENT_DYNCREATE(CFlujoDeCajaView, CFormViewOrganizationExample17)

CFlujoDeCajaView::CFlujoDeCajaView()
	: CFormViewOrganizationExample17(CFlujoDeCajaView::IDD)
{
	m_nCurrentPos=0;
	m_nTotalIngresos=-1;
	m_nIngresosAcumulados=-1;
	m_nTotalEgresos=-1;
	m_nEgresosAcumulados=-1;
	m_pFormViewPrint=NULL;
	m_pFormulacion= new CFormulacion(&m_LCResultados);
	m_pGraficar= NULL;
}

CFlujoDeCajaView::~CFlujoDeCajaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
	delete m_pFormulacion;
	if(m_pGraficar)
		delete m_pGraficar;
}

void CFlujoDeCajaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_DHASTA, m_DTHasta);
	DDX_Control(pDX, IDC_BGENERAR, m_BGenerar);
	DDX_Control(pDX, IDC_LRESULTADO, m_LCResultados);
	DDX_Control(pDX, IDC_EOFICINACENTRAL, m_EOficinaCentral);
	DDX_Control(pDX, IDC_BGRAFICAR, m_BGraficar);
}

BEGIN_MESSAGE_MAP(CFlujoDeCajaView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDC_BGENERAR, &CFlujoDeCajaView::OnBnClickedButton1)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS_EXCEL, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_SAVE_AS_EXCEL, OnFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL_EXCEL, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_COMMAND(ID_FILE_SEND_MAIL_EXCEL, OnFileSendMailRange)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	ON_WM_DESTROY()
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LRESULTADO, &CFlujoDeCajaView::OnLvnEndlabeleditLresultado)
	ON_BN_CLICKED(IDC_BGRAFICAR, &CFlujoDeCajaView::OnBnClickedBgraficar)
END_MESSAGE_MAP()


// Diagnósticos de CFlujoDeCajaView

#ifdef _DEBUG
void CFlujoDeCajaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CFlujoDeCajaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CFlujoDeCajaView

void CFlujoDeCajaView::OnInitialUpdate()
{
	AddAnchor(IDC_LRESULTADO, TOP_LEFT, BOTTOM_RIGHT);
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Flujo de caja");
	
	CMyTime tiempo(true);

	// tiempo-=COleDateTimeSpan(30, 0, 0, 0);
	m_DTDesde.SetTime(tiempo);
	tiempo+=COleDateTimeSpan(60, 0, 0, 0);
	m_DTHasta.SetTime(tiempo);

# ifdef _DEBUG
	m_DTDesde.SetTime(COleDateTime(2010,01,1,0,0,0));
	m_DTHasta.SetTime(COleDateTime(2010,12,31,0,0,0));
# endif

	m_EOficinaCentral.Number=AfxGetApp()->GetProfileString("flujodecaja", "oficinacentral");

	m_LCResultados.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCResultados.Mensaje="Seleccione el rango de fechas";
	m_LCResultados.SetCanShowMenu();
	m_BGraficar.EnableWindow(false);
}

void CFlujoDeCajaView::AddMonth(CMyTime fecha) {

	m_nMeses++;
	m_LCResultados.AddColumn(fecha.GetFecha());

	m_LCResultados.SetEdit(m_LCResultados.AddColumn("Valor Bruto", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCResultados.SetEdit(m_LCResultados.AddColumn("Retefuente", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCResultados.SetEdit(m_LCResultados.AddColumn("IVA 16%", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCResultados.SetEdit(m_LCResultados.AddColumn("Otros", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCResultados.SetEdit(m_LCResultados.AddColumn("ReteICA", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCResultados.SetEdit(m_LCResultados.AddColumn("Ingreso Neto", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
}

void CFlujoDeCajaView::BuildColumns(CMyTime desde, CMyTime hasta) {

	m_LCResultados.Mensaje="Cargando flujo de caja";
	m_LCResultados.DeleteAllItems();
	while(m_LCResultados.GetColumnCount())
		m_LCResultados.DeleteColumn(0);

	m_LCResultados.SetEdit(m_LCResultados.AddColumn("Concepto"));
	m_LCResultados.SetEdit(m_LCResultados.AddColumn("Promedio Mes", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCResultados.SetEdit(m_LCResultados.AddColumn("Total ingresos Brutos", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);

	int pos=1;
	CString temp;
	int old=-1;

	desde.SetDate(desde.GetYear(), desde.GetMonth(), 1);

	while(desde<hasta) {

		if(old!=desde.GetMonth())
			AddMonth(desde);
		old= desde.GetMonth();
		if(desde.GetMonth()==12) // ultimo mes
			desde.SetDate(desde.GetYear()+1, 1, 1);
		else desde.SetDate(desde.GetYear(), desde.GetMonth()+1, 1);
	}
	if(old!=desde.GetMonth())
		AddMonth(desde);
}

void CFlujoDeCajaView::OnBnClickedButton1()
{		
	CMyTime desde, hasta;
	CString temp;

	m_BGraficar.EnableWindow(false);
	if(m_pGraficar) {

		delete m_pGraficar;
		m_pGraficar=NULL;
	}

	m_pTotales.DeleteAll();
	m_pFechas.DeleteAll();
	m_nMeses=0;
	m_nTotalIngresos=-1;
	m_nIngresosAcumulados=-1;
	m_nTotalEgresos=-1;
	m_nEgresosAcumulados=-1;

	m_DTDesde.GetTime(desde);
	m_DTHasta.GetTime(hasta);

	BuildColumns(desde, hasta);

	CQuery ingresos("forma_de_pago_pagos");
	
	ingresos["id"]="contratos.id";
	ingresos["codigo"]="CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	ingresos["fecha_radicacion"]="forma_de_pago_pagos.fecha_radicacion";
	ingresos["valor_bruto"]="forma_de_pago_pagos.valor_bruto";
	ingresos["valor_neto"]="forma_de_pago_pagos.valor_neto";
	ingresos["retencion"]="IFNULL(presupuesto_factibilidad.porcentaje,11)";

	temp.Format("forma_de_pago_pagos.fecha_radicacion>='%s' AND forma_de_pago_pagos.fecha_radicacion<='%s'", desde.GetFormatoMysql(), hasta.GetFormatoMysql());
	temp+= " AND (contratos.factibilidad IS NULL OR presupuesto_factibilidad.concepto LIKE '%retencion%fuente%')";
	m_pConector->Query(ingresos.GetSelect(temp, "LEFT JOIN contratos ON (contratos.id=forma_de_pago_pagos.contrato) \
												LEFT JOIN shared ON (shared.id=contratos.unidad) \
												LEFT JOIN presupuesto_factibilidad ON (presupuesto_factibilidad.factibilidad=contratos.factibilidad)\
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_ingresos, this);
	// aqui sacamos los egresos
	
	CQuery egresos("contratos");

	egresos["id"]="contratos.id";
	egresos["inicial"]="contratos.inicial";
	egresos["final"]="contratos.final";
	egresos["codigo"]="CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	egresos["factibilidad"]="contratos.factibilidad";
	
	temp.Format("(contratos.final>='%s' AND contratos.final<='%s') OR \
				(contratos.inicial>='%s' AND contratos.inicial<='%s')"
				, desde.GetFormatoMysql(), hasta.GetFormatoMysql()
				, desde.GetFormatoMysql(), hasta.GetFormatoMysql());
	m_pConector->Query(egresos.GetSelect(temp, "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente)"), query_egresos, this);

	// tambien agregarmos las cuentas por pagar

	CQuery cuentas("cuenta");

	cuentas["id"]="cuenta.id";
	cuentas["contrato"]="cuenta.contrato";
	cuentas["vencimiento"]= "cuenta.vencimiento";
	cuentas["valor"]="cuenta.saldo";
	cuentas["codigo"]= "IFNULL(CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano),'Oficina central')";
	
	temp.Format("cuenta.tipo=0 AND cuenta.vencimiento>='%s' AND cuenta.vencimiento<='%s'", desde.GetFormatoMysql(), hasta.GetFormatoMysql());
	m_pConector->Query(cuentas.GetSelect(temp, "LEFT JOIN contratos ON (contratos.id=cuenta.contrato) \
											   LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente)"), query_cuentas, this);
}

int CFlujoDeCajaView::FindContrato(const CString &contrato) {

	int inicial=m_nIngresosAcumulados+1, pos=-1;

	if(inicial!=-1) {
		for(int i=inicial; i<m_LCResultados.GetItemCount(); i++) {
			if(m_LCResultados.GetItemData(i)==0 && m_LCResultados.GetItemText(i, 0)==contrato) {
				pos=i;
				break;
			}
		}
	}
	return pos;
}

int CFlujoDeCajaView::FindContrato(DWORD id) {

	if(id==0)
		return FindContrato("Oficina central");

	int inicial=m_nIngresosAcumulados+1, pos=-1;

	if(inicial!=-1) {
		for(int i=inicial; i<m_LCResultados.GetItemCount(); i++) {
			if(m_LCResultados.GetItemData(i)==id) {
				pos=i;
				break;
			}
		}
	}
	return pos;
}

void CFlujoDeCajaView::AgregarTotales(int fila, int desde, bool ingreso/*=true*/) {

	CString temp;
	CString szTotal;

	// el total de los ingresos
	for(int j=2; j<m_LCResultados.GetColumnCount(); j++) {
		if(j%COLUMNAS_MENSUALES==3) 
			continue;
		if(!ingreso) {
			if(j!=2 && j%COLUMNAS_MENSUALES!=4)
				continue;
		}
		szTotal="";
		for(int i=desde; i<fila; i++) {
			temp.Format("cell(%d,%d)",i, j);
			if(!szTotal.IsEmpty())
				szTotal+="+";
			szTotal+= temp;
		}
		m_pFormulacion->AddRegla(fila, j, szTotal);
	}
}

void CFlujoDeCajaView::AgregarPromedios(int fila, int desde) {

	CString temp;
	// calculamos los promedios
	for(int i=desde; i<fila-1; i++) {

		temp.Format("cell(%d,2)/cell(%d,2)*100",i, fila);
		m_pFormulacion->AddRegla(i, 1, temp);
	}
}

void CFlujoDeCajaView::AgregarAcumulados(int total, int acumulados, bool ingreso/*=true*/) {

	CString temp;
	// calculamos el acumulado
	for(int i=4; i<m_LCResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		if(i==4) { // primer mes
			temp.Format("cell(%d,%d)", total, i);
			m_pFormulacion->AddRegla(acumulados, i, temp);
			if(ingreso) {
				temp.Format("cell(%d,%d)", total, i+1);
				m_pFormulacion->AddRegla(acumulados, i+1, temp);
				temp.Format("cell(%d,%d)", total, i+2);
				m_pFormulacion->AddRegla(acumulados, i+2, temp);
				temp.Format("cell(%d,%d)", total, i+3);
				m_pFormulacion->AddRegla(acumulados, i+3, temp);
				temp.Format("cell(%d,%d)", total, i+4);
				m_pFormulacion->AddRegla(acumulados, i+4, temp);
				temp.Format("cell(%d,%d)", total, i+5);
				m_pFormulacion->AddRegla(acumulados, i+5, temp);
			}
		} else {
			temp.Format("cell(%d,%d)+cell(%d,%d)", total, i, acumulados, i-COLUMNAS_MENSUALES);
			m_pFormulacion->AddRegla(acumulados, i, temp);
			if(ingreso) {

				temp.Format("cell(%d,%d)+cell(%d,%d)", total, i+1, acumulados, i+1-COLUMNAS_MENSUALES);
				m_pFormulacion->AddRegla(acumulados, i+1, temp);
				temp.Format("cell(%d,%d)+cell(%d,%d)", total, i+2, acumulados, i+2-COLUMNAS_MENSUALES);
				m_pFormulacion->AddRegla(acumulados, i+2, temp);
				temp.Format("cell(%d,%d)+cell(%d,%d)", total, i+3, acumulados, i+3-COLUMNAS_MENSUALES);
				m_pFormulacion->AddRegla(acumulados, i+3, temp);
				temp.Format("cell(%d,%d)+cell(%d,%d)", total, i+4, acumulados, i+4-COLUMNAS_MENSUALES);
				m_pFormulacion->AddRegla(acumulados, i+4, temp);
				temp.Format("cell(%d,%d)+cell(%d,%d)", total, i+5, acumulados, i+5-COLUMNAS_MENSUALES);
				m_pFormulacion->AddRegla(acumulados, i+5, temp);
			}
		}
	}
}

int CFlujoDeCajaView::AddContrato(const CString &contrato) {

	int pos= FindContrato(contrato);
	if(pos==-1) {

		int inicial=m_nIngresosAcumulados+1;
		if(inicial!=-1) {
			for(int i=inicial; i<m_LCResultados.GetItemCount(); i++) {
				if(m_LCResultados.GetItemData(i)==-1) {
					pos= m_LCResultados.InsertItem(i-1, contrato);
					AddFila(pos, 0, false);
					if(m_nTotalEgresos!=-1)
						m_nTotalEgresos++;
					break;
				}
			}
		}
	}
	return pos;
}

void CFlujoDeCajaView::AddOficinaCentral() {

	// agregamos la oficina central
	int pos= AddContrato("Oficina central");
	for(int i=4; i<m_LCResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		m_LCResultados.SetItemText(pos, i, m_EOficinaCentral.Text);
		m_pFormulacion->Calcular(pos, i);
	}
}

void CFlujoDeCajaView::AddEgreso(const CString &egreso, int columna) {
	
	int pos= AddContrato(egreso);
	CString temp;
	for(int i=columna; i<m_LCResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		temp.Format("cell(%d,%d)", m_nTotalIngresos,i);
		m_pFormulacion->AddRegla(pos, i-(columna-4), temp);
	}
}

void CFlujoDeCajaView::RestoreTittle() {

	CString temp;

	AddFila(m_LCResultados.InsertItem(m_nTotalEgresos-3, ""), 0, false);
	m_nTotalEgresos++;
	AddFila(m_LCResultados.InsertItem(m_nTotalEgresos-3, ""), 0, false);
	m_nTotalEgresos++;
	AddFila(m_LCResultados.InsertItem(m_nTotalEgresos-3, ""), 0, false);
	m_nTotalEgresos++;

	AddOficinaCentral();
	AddEgreso("IVA", 6);
	AddEgreso("Retención en la fuente", 5);
	AddEgreso("ICA", 8);
	AddEgreso("Otros", 7);

	// agregamos los titulos que faltan
	int pos= m_nEgresosAcumulados= m_LCResultados.AddItem("Egresos acumulados");
	m_LCResultados.SetColorText(pos, RGB(255,0,0), true);
	m_LCResultados.SetColorText(m_nTotalEgresos, RGB(255,0,0), true);
	m_LCResultados.SetItemData(pos, -2); // aqui totalizamos todo

	AgregarTotales(m_nTotalIngresos,2);
	AgregarTotales(m_nTotalEgresos, m_nIngresosAcumulados+4, false);
	
	AgregarPromedios(m_nTotalIngresos, 2);
	AgregarPromedios(m_nTotalEgresos, m_nIngresosAcumulados+4);

	AgregarAcumulados(m_nTotalIngresos, m_nIngresosAcumulados);
	AgregarAcumulados(m_nTotalEgresos, m_nEgresosAcumulados, false);

	m_LCResultados.AddItem("");
	int saldo= m_LCResultados.AddItem("Saldo mensual");
	m_LCResultados.SetColorText(saldo, RGB(0,85,0), true);

	for(int i=4; i<m_LCResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		temp.Format("cell(%d,%d)-cell(%d,%d)", m_nTotalIngresos, i, m_nTotalEgresos, i);
		m_pFormulacion->AddRegla(saldo, i, temp);
	}

	int acumuladopos= m_LCResultados.AddItem("Saldo acumulado");
	m_LCResultados.SetColorText(acumuladopos, RGB(0,85,0), true);	
	AgregarAcumulados(saldo, acumuladopos, false);

	// el ultimo total
	temp.Format("cell(%d,%d)-cell(%d,%d)", m_nTotalIngresos, 2, m_nTotalEgresos, 2);
	m_pFormulacion->AddRegla(saldo, 2, temp);

	// finalizamos restaurando los titulos
	for(int i=0; i<m_LCResultados.GetColumnCount(); i++) {

		CMyTime columna;
		char texto[1024];
		LVCOLUMN col;

		col.pszText= texto;
		col.mask= LVCF_TEXT;
		col.cchTextMax= 1024;

		if(m_LCResultados.GetColumn(i, &col) && columna.ParseDateTime(texto)) {

			strcpy(texto,columna.GetCustomFormat("MMMM/yyyy"));
			m_LCResultados.SetColumn(i, &col);
		}
	}
	m_BGraficar.EnableWindow(true);
}

int CFlujoDeCajaView::FindColumna(CMyTime fecha) {

	int ncolumna=-1;

	for(int i=0; i<m_LCResultados.GetColumnCount(); i++) {

		CMyTime columna;
		char texto[1024];
		LVCOLUMN col;

		col.pszText= texto;
		col.cchTextMax= 1024;
		col.mask= LVCF_TEXT;

		if(m_LCResultados.GetColumn(i, &col) && columna.ParseDateTime(texto)) {

			if(columna.GetMonth()==fecha.GetMonth() && columna.GetYear()==fecha.GetYear()) {

				ncolumna= i;
				break;
			}
		}
	}
	return ncolumna;
}

void CFlujoDeCajaView::AddFila(int fila, double retencion, bool ingreso/*=true*/) {

	CString temp;
	CString total;

	for(int i=4; i<m_LCResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		temp.Format("cell(%d,%d)", fila, i);
		if(!total.IsEmpty())
			total+="+";
		total+=temp;
	}
	m_pFormulacion->AddRegla(fila, 2, total);

	if(ingreso) {

		for(int i=5; i<m_LCResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

			
			temp.Format("(cell(%d,%d)/1.16)*%f",fila, i-1, retencion);
			m_pFormulacion->AddRegla(fila, i, temp); // retencion

			temp.Format("(cell(%d,%d)/1.16)*0.16",fila, i-1);
			m_pFormulacion->AddRegla(fila, i+1, temp); //iva

			temp.Format("(cell(%d,%d)/1.16)*0.0069",fila, i-1);
			m_pFormulacion->AddRegla(fila, i+3, temp); // reteica

			temp.Format("(cell(%d,%d)-cell(%d,%d)-cell(%d,%d)/2-cell(%d,%d)",fila, i-1, fila, i, fila, i+1, fila, i+3);
			m_pFormulacion->AddRegla(fila, i+4, temp); // ingreso neto
		}
	}
}

void CFlujoDeCajaView::SetItemText(int fila, int columna, const CString &texto) {

	m_LCResultados.SetItemText(fila, columna, 
		CEditFloat::GetFormatNumber(atof(texto)+
		atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(fila, columna)))
		));
	m_pFormulacion->Calcular(fila, columna);
}

LRESULT CFlujoDeCajaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);

	switch(wParam) {
		case QUERY_COUNT2:
			if(query.GetID()==query_ingresos) {
				if(query.GetCount()) {
					m_LCResultados.SetColorText(m_LCResultados.AddItem("Ingresos"), RGB(0,0,255), true);
					m_LCResultados.AddItem("");
				}
			} else if(query.GetID()==query_egresos) {
				if(query.GetCount()) {
					m_LCResultados.AddItem("");
					m_LCResultados.SetColorText(m_LCResultados.AddItem("Egresos"), RGB(255,0,0), true);
					m_LCResultados.AddItem("");
				}
			} else if(query.GetID()==query_recursoshumanos) {
				m_szCurrentContrato.Empty();
			}
			break;
		case QUERY_RESULT:
			if(query.GetID()==query_ingresos) {

				int id=atoi(query["id"]);
				CMyTime fecha(query["fecha_radicacion"]);

				int pos=-1;
				for(int i=0; i<m_LCResultados.GetItemCount(); i++) {
					if(m_LCResultados.GetItemData(i)==id) {
						pos=i;
						break;
					}
				}
				double retencion= atof(query["retencion"])/100;
				if(pos==-1) {
					pos= m_LCResultados.AddItem(query["codigo"]);
					m_LCResultados.SetItemData(pos, id);
					AddFila(pos, retencion);
				}
				
				int ncolumna= FindColumna(fecha);
				if(ncolumna!=-1) {
					SetItemText(pos, ncolumna+1, query["valor_bruto"]);
				}
			} else if(query.GetID()==query_egresos) {

				int pos= FindContrato(atoi(query["id"]));
				if(pos==-1) {
					pos= m_LCResultados.AddItem(query["codigo"]);
					AddFila(pos, 0, false);
					m_LCResultados.SetItemData(pos, atoi(query["id"]));
				}

				m_pFechas.Add(query["inicial"], atoi(query["id"]), query["final"]);
				if(query["factibilidad"].IsEmpty()) {
					m_LCResultados.SetItemText(pos, 0, 
						m_LCResultados.GetItemText(pos, 0 ) + " (No se encontro la factibilidad Asociada al proyecto)");
				} else {

					m_nCurrentPos++;
					CQuery recursoshumanos("factibilidad");

					recursoshumanos["total"]="SUM(recursos_humanos_factibilidad.total)";
					recursoshumanos["incidencia"]="SUM(recursos_humanos_factibilidad.incidencia)";
					recursoshumanos["duracion"]="factibilidad.duracion";
					recursoshumanos["contrato"]="'" + query["id"] + "'";

					m_pConector->Query(recursoshumanos.GetSelect("factibilidad.id='"+  query["factibilidad"]+ "' GROUP BY factibilidad.id",
						"LEFT JOIN recursos_humanos_factibilidad ON (recursos_humanos_factibilidad.factibilidad=factibilidad.id)"), query_recursoshumanos, this);

					CQuery varios("costos_varios_factibilidad");

					varios["incidencia"]="SUM(incidencia)";
					varios["contrato"]="'" + query["id"] + "'";

					m_pConector->Query(varios.GetSelect("factibilidad='"+  query["factibilidad"]+ "'"), query_varios, this);

					CQuery factbilidad("aiu_factibilidad");

					factbilidad["porcentaje"]="SUM(procentaje)";
					factbilidad["contrato"]="'" + query["id"] + "'";

					m_pConector->Query(factbilidad.GetSelect("factibilidad='"+  query["factibilidad"]+ "' AND item!='Utilidad'"), query_factibilidad, this);
				}
			} else if(query.GetID()==query_factibilidad) {

				m_szCurrentContrato= query["contrato"];
				CString temp;
				CMiscelaneosEx *info= m_pTotales.Find(atoi(m_szCurrentContrato));
				if(!info) 
					info= m_pTotales.Add("0", atoi(m_szCurrentContrato));
				temp.Format("%lf", atof(info->GetNombre())+atof(query["porcentaje"]));
				info->SetNombre(temp);
			} else if(query.GetID()==query_varios) {

				m_szCurrentContrato= query["contrato"];
				CString temp;
				CMiscelaneosEx *info= m_pTotales.Find(atoi(m_szCurrentContrato));
				if(!info) 
					info= m_pTotales.Add("0", atoi(m_szCurrentContrato));
				temp.Format("%lf", atof(info->GetNombre())+atof(query["incidencia"]));
				info->SetNombre(temp);
			} else if(query.GetID()==query_recursoshumanos) {

				m_szCurrentContrato= query["contrato"];
				CString temp;
				double valorcontrato= atof(query["total"])*100/atof(query["incidencia"]);
				CMiscelaneosEx *info= m_pTotales.Find(atoi(m_szCurrentContrato));
				if(!info) 
					info= m_pTotales.Add("0", atoi(m_szCurrentContrato));
				temp.Format("%lf", atof(info->GetNombre())+atof(query["incidencia"]));
				info->SetNombre(temp);
				temp.Format("%lf", valorcontrato/atof(query["duracion"])); // valor por mes
				info->SetExtra(temp);
			} else if(query.GetID()==query_cuentas) {

				int pos= FindContrato(atoi(query["contrato"]));
				if(pos==-1) {

					int inicial=m_nIngresosAcumulados+1;
					if(inicial!=-1) {
						for(int i=inicial; i<m_LCResultados.GetItemCount(); i++) {
							if(m_LCResultados.GetItemData(i)==-1) {
								pos= m_LCResultados.InsertItem(i-3, query["codigo"]);
								AddFila(pos, 0, false);
								m_LCResultados.SetItemData(pos, atoi(query["contrato"]));
								if(m_nTotalEgresos!=-1)
									m_nTotalEgresos++;
								break;
							}
						}
					}
				}
				if(pos!=-1) {
					int ncolumna= FindColumna(CMyTime(query["vencimiento"]));
					if(ncolumna!=-1) {
						SetItemText(pos, ncolumna+1, query["valor"]);
					}
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_ingresos) {

				AddFila(m_LCResultados.AddItem(""), 11, true);
				AddFila(m_LCResultados.AddItem(""), 11, true);
				AddFila(m_LCResultados.AddItem(""), 11, true);
				AddFila(m_LCResultados.AddItem(""), 11, true);

				m_LCResultados.AddItem("");
				int pos= m_nTotalIngresos= m_LCResultados.AddItem("Total Ingresos");
				m_LCResultados.SetColorText(pos, RGB(0,0,255), true);
				m_LCResultados.SetItemData(pos, -1);

				pos= m_nIngresosAcumulados= m_LCResultados.AddItem("Acumulado ingresos");
				m_LCResultados.SetColorText(pos, RGB(0,0,255), true);
				m_LCResultados.SetItemData(pos, -2); // aqui totalizamos todo
				
				m_LCResultados.Mensaje="No se encontraron resultados";
				m_LCResultados.AutoSizeColumns();
			} else if(query.GetID()==query_egresos) {

				m_LCResultados.AddItem("");
				m_LCResultados.AddItem("Oficina central");
				m_LCResultados.AddItem("");
				m_nTotalEgresos= m_LCResultados.AddItem("Total Egresos");
				m_LCResultados.SetItemData(m_nTotalEgresos, -1);
				m_LCResultados.AutoSizeColumns();
			} else if(query.GetID()==query_factibilidad) { // este es el ultimo
				
				if(!m_szCurrentContrato.IsEmpty()) { // aqui ejecutamos los rellenos
					
					CMiscelaneosEx *info= m_pTotales.Find(atoi(m_szCurrentContrato));
					CMiscelaneosEx *fecha= m_pFechas.Find(atoi(m_szCurrentContrato));
					if(info && fecha) { // encontramos el total y todo
						CMyTime inicio(fecha->GetNombre()), final(fecha->GetExtra());
						double total= atof(info->GetExtra());
						double incidencia= atof(info->GetNombre());
						double mes= total*incidencia/100; // este es el valor del mes.
						int pos= FindContrato(atoi(m_szCurrentContrato));

						if(pos!=-1) {

							CString temp;
							if(final.EsValido()) {
								while(inicio<final) {

									int ncolumna= FindColumna(inicio);
									if(ncolumna!=-1) {
										temp.Format("%lf", mes);
										SetItemText(pos, ncolumna+1, temp);
									}
									inicio+=COleDateTimeSpan(30,0,0,0);
								}
							}
							int ncolumna= FindColumna(inicio);
							if(ncolumna!=-1) {
								
								temp.Format("%lf", mes);
								SetItemText(pos, ncolumna+1, temp);
							}
						}
					}
				}
				m_szCurrentContrato.Empty();
				m_nCurrentPos--;
				if(!m_nCurrentPos)
					RestoreTittle();
				m_LCResultados.AutoSizeColumns();
			} else if(query.GetID()==query_cuentas) {
				
				if(!m_nCurrentPos)
					RestoreTittle();
				m_LCResultados.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CFlujoDeCajaView::OnFileSaveAs() {

	CFileDialog dlg(false, "xls", GetDocument()->GetTitle() + ".xls", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	SaveToExcel(this, dlg.GetPathName());	
}

void CFlujoDeCajaView::OnFileSave() {

	OnFileSaveAs();
}

void CFlujoDeCajaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && m_LCResultados.GetItemCount());
}

void CFlujoDeCajaView::OnFileSendMail() {

	OnFileSendMailRange();
}

void CFlujoDeCajaView::OnFileSendMailRange() {

	if(SaveToExcel(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false)) {
		SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
	}
}


BOOL CFlujoDeCajaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pFormViewPrint)
		delete m_pFormViewPrint;
	m_pFormViewPrint= new CListDemoViewPrint();

	m_pFormViewPrint->SetListCtrl(&m_LCResultados);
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

void CFlujoDeCajaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CFlujoDeCajaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CFlujoDeCajaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CFlujoDeCajaView::OnDestroy()
{
	AfxGetApp()->WriteProfileString("flujodecaja", "oficinacentral", m_EOficinaCentral.Number);
	CFormViewOrganizationExample17::OnDestroy();
}

void CFlujoDeCajaView::OnLvnEndlabeleditLresultado(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	m_pFormulacion->Calcular(item->iItem, item->iSubItem);
	*pResult = 0;
}

void CFlujoDeCajaView::OnBnClickedBgraficar()
{
	if(!m_pGraficar) {
		m_pGraficar= new CGraficarDlg(&m_LCResultados, m_nTotalIngresos, m_nTotalEgresos, this);
	} else if(!m_pGraficar->IsWindowVisible()) {
		delete m_pGraficar;
		m_pGraficar= new CGraficarDlg(&m_LCResultados, m_nTotalIngresos, m_nTotalEgresos, this);
	} else {
		delete m_pGraficar;
		m_pGraficar=NULL;
	}
}
