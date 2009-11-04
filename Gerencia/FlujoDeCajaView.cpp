// FlujoDeCajaView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "FlujoDeCajaView.h"
# include "../comun/comun.h"

// CFlujoDeCajaView

IMPLEMENT_DYNCREATE(CFlujoDeCajaView, CConectorFormView)

CFlujoDeCajaView::CFlujoDeCajaView()
	: CConectorFormView(CFlujoDeCajaView::IDD)
{
	m_nCurrentPos=0;
	m_nTotalIngresos=-1;
	m_nIngresosAcumulados=-1;
	m_nTotalEgresos=-1;
	m_nEgresosAcumulados=-1;
	m_pFormViewPrint=NULL;
}

CFlujoDeCajaView::~CFlujoDeCajaView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CFlujoDeCajaView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_DHASTA, m_DTHasta);
	DDX_Control(pDX, IDC_BGENERAR, m_BGenerar);
	DDX_Control(pDX, IDC_LRESULTADO, m_LCResultados);
}

BEGIN_MESSAGE_MAP(CFlujoDeCajaView, CConectorFormView)
	ON_BN_CLICKED(IDC_BGENERAR, &CFlujoDeCajaView::OnBnClickedButton1)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS_EXCEL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS_PDF, OnUpdateFileSave)
	ON_COMMAND_RANGE(ID_FILE_SAVE_AS_EXCEL, ID_FILE_SAVE_AS_PDF, OnFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL_EXCEL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL_PDF, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_COMMAND_RANGE(ID_FILE_SEND_MAIL_PDF, ID_FILE_SEND_MAIL_EXCEL, OnFileSendMailRange)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
END_MESSAGE_MAP()


// Diagnósticos de CFlujoDeCajaView

#ifdef _DEBUG
void CFlujoDeCajaView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CFlujoDeCajaView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CFlujoDeCajaView

void CFlujoDeCajaView::OnInitialUpdate()
{
	AddAnchor(IDC_LRESULTADO, TOP_LEFT, BOTTOM_RIGHT);
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Flujo de caja");
	
	CMyTime tiempo(true);

	// tiempo-=COleDateTimeSpan(30, 0, 0, 0);
	m_DTDesde.SetTime(tiempo);
	tiempo+=COleDateTimeSpan(60, 0, 0, 0);
	m_DTHasta.SetTime(tiempo);

	m_LCResultados.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCResultados.Mensaje="Seleccione el rango de fechas";
	m_LCResultados.SetCanShowMenu();
}

void CFlujoDeCajaView::AddMonth(CMyTime fecha) {

	m_nMeses++;
	m_LCResultados.AddColumn(fecha.GetFecha());

	m_LCResultados.AddColumn("Valor Bruto", CListCtrlXP::tipocol_double);
	m_LCResultados.AddColumn("Retefuente 11%", CListCtrlXP::tipocol_double);
	m_LCResultados.AddColumn("IVA 16%", CListCtrlXP::tipocol_double);
	m_LCResultados.AddColumn("Otros", CListCtrlXP::tipocol_double);
	m_LCResultados.AddColumn("ReteICA", CListCtrlXP::tipocol_double);
	m_LCResultados.AddColumn("Ingreso Neto", CListCtrlXP::tipocol_double);
}

void CFlujoDeCajaView::BuildColumns(CMyTime desde, CMyTime hasta) {

	m_LCResultados.Mensaje="Cargando flujo de caja";
	m_LCResultados.DeleteAllItems();
	while(m_LCResultados.GetColumnCount())
		m_LCResultados.DeleteColumn(0);

	m_LCResultados.AddColumn("Concepto");
	m_LCResultados.AddColumn("Promedio Mes", CListCtrlXP::tipocol_double);
	m_LCResultados.AddColumn("Total ingresos Brutos", CListCtrlXP::tipocol_double);

	int pos=1;
	CString temp;
	int old=-1;

	while(desde<hasta) {

		if(old!=desde.GetMonth())
			AddMonth(desde);
		old= desde.GetMonth();
		desde+= COleDateTimeSpan(30,0,0,0);
	}
	if(old!=desde.GetMonth())
		AddMonth(desde);
}

void CFlujoDeCajaView::OnBnClickedButton1()
{		
	CMyTime desde, hasta;
	CString temp;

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

	temp.Format("forma_de_pago_pagos.fecha_radicacion>='%s' AND forma_de_pago_pagos.fecha_radicacion<='%s'", desde.GetFormatoMysql(), hasta.GetFormatoMysql());
	m_pConector->Query(ingresos.GetSelect(temp, "LEFT JOIN contratos ON (contratos.id=forma_de_pago_pagos.contrato) LEFT JOIN shared ON (shared.id=contratos.unidad) \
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

int CFlujoDeCajaView::FindContrato(DWORD id) {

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

void CFlujoDeCajaView::RestoreTittle() {

	// finalizamos las cuentas
	int inicial=m_nIngresosAcumulados+1;
	int pos=m_nTotalEgresos;
	if(inicial!=-1) {

		for(int j=1; j<m_LCResultados.GetColumnCount(); j++) {

			double total=0;
			for(int i=inicial; i<m_LCResultados.GetItemCount(); i++) {

				if(pos==i+1)
					break;

				total+= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(i, j)));
			}
			if(total)
				m_LCResultados.SetItemText(pos, j, CEditFloat::GetFormatNumber(total));
		}

		for(int i=inicial; i<m_LCResultados.GetItemCount(); i++) {

			if(pos==i+1)
				break;

			double subtotal= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(i, 2))); // este es el total del contrato
			if(subtotal) {

				double total= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, 2)));
				if(total)
					m_LCResultados.SetItemText(i, 1, CEditFloat::GetFormatNumber(subtotal*100/total) + "%");
			}
		}
	}

	// ahora los egresos acumulados
	pos= m_nEgresosAcumulados= m_LCResultados.AddItem("Egresos acumulados");
	m_LCResultados.SetItemData(pos, -2); // aqui totalizamos todo

	m_LCResultados.SetItemText(pos, 2, m_LCResultados.GetItemText(pos-1, 2));
	for(int j=3; j<m_LCResultados.GetColumnCount(); j++) {
		double total= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos-1, j))); // este es el de arriba
		if(j>9) {
			total+=atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, j-7))); // este es el anterior
		}
		if(total)
			m_LCResultados.SetItemText(pos, j, CEditFloat::GetFormatNumber(total));
	}

	// ahora Saldo mensual
	m_LCResultados.AddItem("");
	pos= m_LCResultados.AddItem("Saldo mensual");

	for(int j=4; j<m_LCResultados.GetColumnCount(); j+=7) {

		double valor=atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nTotalIngresos, j)))
			-atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nTotalEgresos, j)));
		if(valor)
			m_LCResultados.SetItemText(pos, j, CEditFloat::GetFormatNumber(valor));
	}

	pos= m_LCResultados.AddItem("Saldo acumulado");
	for(int j=4; j<m_LCResultados.GetColumnCount(); j+=7) {

		double valor=atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nIngresosAcumulados, j)))
			-atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(m_nEgresosAcumulados, j)));
		if(valor)
			m_LCResultados.SetItemText(pos, j, CEditFloat::GetFormatNumber(valor));
	}


	// finalizamos los titulos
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

LRESULT CFlujoDeCajaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);

	switch(wParam) {
		case QUERY_COUNT2:
			if(query.GetID()==query_ingresos) {
				if(query.GetCount()) {
					m_LCResultados.AddItem("Ingresos");
					m_LCResultados.AddItem("");
				}
			} else if(query.GetID()==query_egresos) {
				if(query.GetCount()) {
					m_LCResultados.AddItem("");
					m_LCResultados.AddItem("Egresos");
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
				if(pos==-1) {
					pos= m_LCResultados.AddItem(query["codigo"]);
					m_LCResultados.SetItemData(pos, id);
				}
				double bruto= atof(query["valor_bruto"]);
				double total= bruto+atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, 2)));

				m_LCResultados.SetItemText(pos, 2,CEditFloat::GetFormatNumber(total)); // este es el total del proyecto

				int ncolumna= FindColumna(fecha);
				if(ncolumna!=-1) {

					bruto+= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, ncolumna+1))); // es lo que estaba mas el mes.
					m_LCResultados.SetItemText(pos, ncolumna+1, CEditFloat::GetFormatNumber(bruto));
					m_LCResultados.SetItemText(pos, ncolumna+2, CEditFloat::GetFormatNumber((bruto/1.16)*0.11));
					m_LCResultados.SetItemText(pos, ncolumna+3, CEditFloat::GetFormatNumber((bruto/1.16)*0.16));
					m_LCResultados.SetItemText(pos, ncolumna+4, CEditFloat::GetFormatNumber(0));
					m_LCResultados.SetItemText(pos, ncolumna+5, CEditFloat::GetFormatNumber((bruto/1.16)*0.0069));
					m_LCResultados.SetItemText(pos, ncolumna+6, CEditFloat::GetFormatNumber( bruto- ((bruto/1.16)*0.11)-((bruto/1.16)*0.08)-((bruto/1.16)*0.0069) ));
				}
			} else if(query.GetID()==query_egresos) {

				int pos= FindContrato(atoi(query["id"]));
				if(pos==-1) {
					pos= m_LCResultados.AddItem(query["codigo"]);
					m_LCResultados.SetItemData(pos, atoi(query["id"]));
				}

				m_pFechas.Add(query["inicial"], atoi(query["id"]), query["final"]);
				if(query["factibilidad"].IsEmpty()) {
					m_LCResultados.SetItemText(pos, 2, "No se encontro la factibilidad Asociada al proyecto");
				} else {

					m_nCurrentPos++;
					CQuery recursoshumanos("factibilidad");

					recursoshumanos["total"]="SUM(recursos_humanos_factibilidad.total)";
					recursoshumanos["incidencia"]="SUM(recursos_humanos_factibilidad.incidencia)";
					recursoshumanos["duracion"]="factibilidad.duracion";
					recursoshumanos["contrato"]="'" + query["id"] + "'";

					m_pConector->Query(recursoshumanos.GetSelect("factibilidad.id='"+  query["factibilidad"]+ "'",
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
					info= m_pTotales.Add("", atoi(m_szCurrentContrato));
				temp.Format("%lf", atof(info->GetNombre())+atof(query["porcentaje"]));
				info->SetNombre(temp);
			} else if(query.GetID()==query_varios) {

				m_szCurrentContrato= query["contrato"];
				CString temp;
				CMiscelaneosEx *info= m_pTotales.Find(atoi(m_szCurrentContrato));
				if(!info) 
					info= m_pTotales.Add("", atoi(m_szCurrentContrato));
				temp.Format("%lf", atof(info->GetNombre())+atof(query["incidencia"]));
				info->SetNombre(temp);
			} else if(query.GetID()==query_recursoshumanos) {

				m_szCurrentContrato= query["contrato"];
				CString temp;
				double valorcontrato= atof(query["total"])*100/atof(query["incidencia"]);
				CMiscelaneosEx *info= m_pTotales.Find(atoi(m_szCurrentContrato));
				if(!info) 
					info= m_pTotales.Add("", atoi(m_szCurrentContrato));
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
								pos= m_LCResultados.InsertItem(i-1, query["codigo"]);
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

						if(m_LCResultados.GetItemText(pos, ncolumna+1).IsEmpty()) {
							double total= atof(query["valor"])+atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, 2)));
							m_LCResultados.SetItemText(pos, 2,CEditFloat::GetFormatNumber(total)); // este es el total del proyecto
						}
						m_LCResultados.SetItemText(pos, ncolumna+1, CEditFloat::GetFormatNumber(atof(query["valor"])));
						/*m_LCResultados.SetItemText(pos, ncolumna+2, CEditFloat::GetFormatNumber((bruto/1.16)*0.11));
						m_LCResultados.SetItemText(pos, ncolumna+3, CEditFloat::GetFormatNumber((bruto/1.16)*0.16));
						m_LCResultados.SetItemText(pos, ncolumna+4, CEditFloat::GetFormatNumber(0));
						m_LCResultados.SetItemText(pos, ncolumna+5, CEditFloat::GetFormatNumber((bruto/1.16)*0.0069));
						m_LCResultados.SetItemText(pos, ncolumna+6, CEditFloat::GetFormatNumber(query["valor_neto"]));*/
					}
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_ingresos) {

				m_LCResultados.AddItem("");
				int pos= m_nTotalIngresos= m_LCResultados.AddItem("Total Ingresos");
				m_LCResultados.SetItemData(pos, -1);

				for(int j=1; j<m_LCResultados.GetColumnCount(); j++) {
					
					double total=0;
					for(int i=1; i<m_LCResultados.GetItemCount(); i++) {

						if(pos==i+1)
							break;
						total+= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(i, j)));
					}
					if(total)
						m_LCResultados.SetItemText(pos, j, CEditFloat::GetFormatNumber(total));
				}

				for(int i=1; i<m_LCResultados.GetItemCount(); i++) {

					if(pos==i+1)
						break;

					double subtotal= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(i, 2))); // este es el total del contrato
					if(subtotal) {
						
						double total= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, 2)));
						if(total)
							m_LCResultados.SetItemText(i, 1, CEditFloat::GetFormatNumber(subtotal*100/total) + "%");
					}
				}

				// ahora los ingresos acumulados
				pos= m_nIngresosAcumulados= m_LCResultados.AddItem("Acumulado ingresos");
				m_LCResultados.SetItemData(pos, -2); // aqui totalizamos todo

				m_LCResultados.SetItemText(pos, 2, m_LCResultados.GetItemText(pos-1, 2));
				for(int j=3; j<m_LCResultados.GetColumnCount(); j++) {
					double total= atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos-1, j))); // este es el de arriba
					if(j>9) {
						total+=atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, j-7))); // este es el anterior
					}
					if(total)
						m_LCResultados.SetItemText(pos, j, CEditFloat::GetFormatNumber(total));
				}

				m_LCResultados.Mensaje="No se encontraron resultados";
				m_LCResultados.AutoSizeColumns();
			} else if(query.GetID()==query_egresos) {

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
							
							while(inicio<final) {

								int ncolumna= FindColumna(inicio);
								if(ncolumna!=-1) {

									if(m_LCResultados.GetItemText(pos, ncolumna+1).IsEmpty()) {
										double total= mes+atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, 2)));
										m_LCResultados.SetItemText(pos, 2,CEditFloat::GetFormatNumber(total)); // este es el total del proyecto
									}
									m_LCResultados.SetItemText(pos, ncolumna+1, CEditFloat::GetFormatNumber(mes));
									/*m_LCResultados.SetItemText(pos, ncolumna+2, CEditFloat::GetFormatNumber((bruto/1.16)*0.11));
									m_LCResultados.SetItemText(pos, ncolumna+3, CEditFloat::GetFormatNumber((bruto/1.16)*0.16));
									m_LCResultados.SetItemText(pos, ncolumna+4, CEditFloat::GetFormatNumber(0));
									m_LCResultados.SetItemText(pos, ncolumna+5, CEditFloat::GetFormatNumber((bruto/1.16)*0.0069));
									m_LCResultados.SetItemText(pos, ncolumna+6, CEditFloat::GetFormatNumber(query["valor_neto"]));*/
								}
								inicio+=COleDateTimeSpan(30,0,0,0);
							}
							int ncolumna= FindColumna(inicio);
							if(ncolumna!=-1) {
								
								if(m_LCResultados.GetItemText(pos, ncolumna+1).IsEmpty()) {
									double total= mes+atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(pos, 2)));
									m_LCResultados.SetItemText(pos, 2,CEditFloat::GetFormatNumber(total)); // este es el total del proyecto
								}
								m_LCResultados.SetItemText(pos, ncolumna+1, CEditFloat::GetFormatNumber(mes));
								/*m_LCResultados.SetItemText(pos, ncolumna+2, CEditFloat::GetFormatNumber((bruto/1.16)*0.11));
								m_LCResultados.SetItemText(pos, ncolumna+3, CEditFloat::GetFormatNumber((bruto/1.16)*0.16));
								m_LCResultados.SetItemText(pos, ncolumna+4, CEditFloat::GetFormatNumber(0));
								m_LCResultados.SetItemText(pos, ncolumna+5, CEditFloat::GetFormatNumber((bruto/1.16)*0.0069));
								m_LCResultados.SetItemText(pos, ncolumna+6, CEditFloat::GetFormatNumber(query["valor_neto"]));*/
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

void CFlujoDeCajaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CFlujoDeCajaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CFlujoDeCajaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && m_LCResultados.GetItemCount());
}

void CFlujoDeCajaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CFlujoDeCajaView::OnFileSendMailRange(UINT id) {

	if(id==ID_FILE_SEND_MAIL_EXCEL) {
		if(SaveToExcel(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
		}
	} else {
		if(SaveToPDF(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"), false)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"));
		}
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
