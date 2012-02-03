// VerificacionDePresupuestoView.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "VerificacionDePresupuestoView.h"
# include "GraficarDlg.h"
# include "../comun/comun.h"

# define IDC_TREERESULTADOS	10124
# define TEXTO_REAL		"(Real)"
# define COLOR_FACTIBILIDAD RGB(0x66,0x66,0xFF)
# define COLOR_REAL			RGB(0x00,0x9F,0x00)

// CVerificacionDePresupuestoView

IMPLEMENT_DYNCREATE(CVerificacionDePresupuestoView, CFormViewOrganizationExample17)

CVerificacionDePresupuestoView::CVerificacionDePresupuestoView()
	: CFormViewOrganizationExample17(CVerificacionDePresupuestoView::IDD)
{
	m_HTLIEgresos=NULL;
	m_HTLIICA=NULL;
	m_HTLIIVA=NULL;
	m_HTLIRetencion=NULL;
	m_nCuentas=0;
	m_bCanSave=false;
	m_pFormViewPrint=NULL;
}

CVerificacionDePresupuestoView::~CVerificacionDePresupuestoView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CVerificacionDePresupuestoView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CFLUJO, m_CBFlujo);
	DDX_Control(pDX, IDOK, m_BOK);
}

BEGIN_MESSAGE_MAP(CVerificacionDePresupuestoView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDOK, &CVerificacionDePresupuestoView::OnBnClickedOk)
	ON_WM_SIZE()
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
END_MESSAGE_MAP()


// Diagnósticos de CVerificacionDePresupuestoView

#ifdef _DEBUG
void CVerificacionDePresupuestoView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CVerificacionDePresupuestoView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CVerificacionDePresupuestoView

void CVerificacionDePresupuestoView::OnInitialUpdate()
{
	DWORD style= 0x50810000 | WS_VISIBLE;
	style&=~WS_BORDER;
	CRect rect;
	GetClientRect(rect);
	m_TLResultados.Create(style, rect, this,IDC_TREERESULTADOS);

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


	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Verificación de presupuesto");

	CQuery query("flujo_de_caja");
	query+="id";
	query+="nombre";
	query+="desde";
	query+="hasta";

	m_pConector->Query(query.GetSelect(), query_flujos, this);
}

void CVerificacionDePresupuestoView::OnBnClickedOk()
{
	if(m_CBFlujo.SelectedIndex==-1) {
		m_CBFlujo.SetFocus();
		return;
	}

	m_pConector->KillQuery(query_guardado,this);
	m_pConector->KillQuery(query_guardadoitems,this);
	m_pConector->KillQuery(query_movimientos,this);
	m_pConector->KillQuery(query_cuentas,this);

	m_TLResultados.DeleteAllItems();
	m_HTLIEgresos=NULL;
	m_HTLIICA=NULL;
	m_HTLIRetencion=NULL;
	m_HTLIIVA=NULL;
	m_nCuentas=0;
	m_bCanSave=false;

	CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBFlujo.SelectedData;
	CString temp;

	CQuery query("flujo_de_caja");

	query+="id";
	query+="desde";
	query+="hasta";
	query+="ingresos";
	query+="egresos";
	query+="totalsaldo";
	query+="acumulado";

	temp.Format("id='%d'", info->GetData());
	m_pConector->Query(query.GetSelect(temp), query_guardado, this);
}

LRESULT CVerificacionDePresupuestoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);

	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_flujos) {
				m_CBFlujo.SetItemData(m_CBFlujo.AddString(query["nombre"]), (DWORD_PTR)m_pFlujos.Add(query["desde"],atoi(query["id"]), query["hasta"]));
			} else if(query.GetID()==query_guardado) {
								
				m_nTotalIngresos= atoi(query["ingresos"]);
				m_nTotalEgresos= atoi(query["egresos"]);
				m_nTotalSaldo=atoi(query["totalsaldo"]);
				m_nAcumulados= atoi(query["acumulado"]);

				m_uaLimpios.Add(1);
				m_uaLimpios.Add(m_nTotalIngresos-1);
				m_uaLimpios.Add(m_nTotalIngresos+2);
				m_uaLimpios.Add(m_nTotalIngresos+4);
				m_uaLimpios.Add(m_nTotalEgresos-1);
				m_uaLimpios.Add(m_nTotalEgresos+2);
				
				CQuery items("flujo_de_caja_items");

				items+="id";
				items+="fila";
				items+="col";
				items+="color";
				items+="contenido";

				m_pConector->Query(items.GetSelect("flujo_de_caja='" + query["id"] + "' ORDER BY fila,col"), query_guardadoitems, this);


				CQuery cheques("cheque");

				cheques["fecha"]="cheque.fecha"; // problemas
				cheques["credito"]="cheque.credito"; // lo que sale
				cheques["debito"]="cheque.debito"; // es lo que ingresa
				cheques["contrato"]="CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
				cheques["cuentaporpagar"]= "cheque.cuentaporpagar";

				CString fechas;
				CMyTime desde,hasta;
				desde.SetStringDateTime(query["desde"]);
				hasta.SetStringDateTime(query["hasta"]);

				fechas.Format(" AND cheque.fecha>='%s' AND cheque.fecha<='%s'", desde.GetFormatoMysql(), hasta.GetFormatoMysql());
				m_pConector->Query(cheques.GetSelect("(cheque.concepto_recibo IS NULL OR cheque.cuentaporpagar IS NOT NULL) " + fechas + " ORDER BY cheque.fecha",
					"LEFT JOIN contratos ON contratos.id=cheque.contrato\
					LEFT JOIN shared ON (shared.id=contratos.unidad) \
					LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_movimientos, this);

				SetModificacion(query["id"]);
			} else if(query.GetID()==query_guardadoitems) {

				int col= atoi(query["col"]);
				int fila= atoi(query["fila"]);

				if(fila==-1) {
					if(col==0)
						m_TLResultados.InsertColumn(query["contenido"]);
					else m_TLResultados.InsertColumn(query["contenido"], TLF_DEFAULT_RIGHT);
				} else {
					HTREELISTITEM item;
					if(col==0) {
						item= m_TLResultados.InsertItem(query["contenido"]);
						m_TLResultados.SetItemData(item, atoi(query["fila"]));
						if(CanChilds(atoi(query["fila"]))) {
							m_TLResultados.SetItemColor(m_TLResultados.InsertItem("(Factibilidad)", item), COLOR_FACTIBILIDAD);
							DWORD color=atoi(query["color"]);
							if(color)
								m_TLResultados.SetItemColor(item,color);
						}
					} else {
						if(!query["contenido"].IsEmpty()) {
							
							item= GetFila(atoi(query["fila"]));
							ASSERT(item);
							m_TLResultados.SetItemText(m_TLResultados.GetChildItem(item), query["contenido"], col);
							Resumen(item, col, false);
						}
					}
				}
			} else if(query.GetID()==query_movimientos) {

				int col= AddFecha(query["fecha"]);
				CString contrato=query["contrato"];
				if(contrato.IsEmpty())
					contrato="Oficina central";

				if(query["debito"].IsEmpty()) {
					
					HTREELISTITEM item= GetContrato(contrato, m_HTLIEgresos);
					if(item) {
						SetValor(item, ++col, atof(query["credito"]), false);
						Resumen(m_TLResultados.GetParentItem(item), col, false);
					}
				} else {

					CQuery cuenta("cuenta");
					CString temp;
					
					cuenta["contrato"]="'" + contrato + "'";
					temp.Format("'%d'", col);
					cuenta["col"]=temp;
					cuenta["valor"]=query["debito"];
					cuenta["valortotal"]="valor";
					cuenta["iva"]="iva";
					cuenta["reteica"]="reteica";
					cuenta["reteiva"]="reteiva";
					cuenta["retefuente"]="retefuente";

					m_nCuentas++;
					m_pConector->Query(cuenta.GetSelect("id='" + query["cuentaporpagar"] + "'"), query_cuentas, this);
					
				}
			} else if(query.GetID()==query_cuentas) {
				
				HTREELISTITEM item= GetContrato(query["contrato"]);
				if(item) {

					int col= atoi(query["col"]);
					double valor= atof(query["valor"]);
					double valortotal= atof(query["valortotal"]);
					double iva= atof(query["iva"]);
					double reteica= atof(query["reteica"]);
					double reteiva= atof(query["reteiva"]);
					double retefuente= atof(query["retefuente"]);

					double factoriva= valortotal ? iva/valortotal : 0;
					double factorretencion=valortotal ? retefuente/valortotal : 0;
					double factorica=valortotal ? reteica/valortotal : 0;
					double factorreteiva=valortotal ? reteiva/valortotal : 0;
					double factortotal=1+factoriva-factorretencion-factorica-factorreteiva; // 1.algo

					double valorbruto= valor;
					// + retefuente
					valorbruto+= valortotal ? valor*retefuente/valortotal : 0;
					// + reteica
					valorbruto+=valortotal ? valor*reteica/valortotal : 0;
					// + reteiva
					valorbruto+=valortotal ? valor*reteiva/valortotal : 0;

					// bruto
					SetValor(item, ++col,valorbruto, true);
					// retefuente
					SetValor(item, ++col,valor*factorretencion/factortotal, true);
					SetValor(m_HTLIRetencion, col-1, valor*factorretencion/factortotal,false);
					//iva 
					SetValor(item, ++col,valor*factoriva/factortotal, true);
					SetValor(m_HTLIIVA, col-2, valor*factoriva/factortotal,false);
					// reteica
					col++;
					SetValor(item, ++col,valor*factorica/factortotal, true);
					SetValor(m_HTLIICA, col-4, valor*factorica/factortotal,false);
					// ingresoneto
					SetValor(item, ++col,valor, true);
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_guardadoitems) {
				
				m_TLResultados.AutosizeColumns();
				m_HTLIEgresos= GetFila(m_nTotalIngresos);

				m_HTLIIVA= GetFila(m_nTotalEgresos-5);
				m_HTLIRetencion= m_TLResultados.GetNextSiblingItem(m_HTLIIVA);
				m_HTLIICA= m_TLResultados.GetNextSiblingItem(m_HTLIRetencion);

				m_HTLIIVA= m_TLResultados.InsertItem(TEXTO_REAL, m_HTLIIVA);
				m_TLResultados.SetItemColor(m_HTLIIVA, COLOR_REAL);

				m_HTLIRetencion= m_TLResultados.InsertItem(TEXTO_REAL, m_HTLIRetencion);
				m_TLResultados.SetItemColor(m_HTLIRetencion, COLOR_REAL);

				m_HTLIICA= m_TLResultados.InsertItem(TEXTO_REAL, m_HTLIICA);
				m_TLResultados.SetItemColor(m_HTLIICA, COLOR_REAL);
			} else if(query.GetID()==query_cuentas) {
				m_nCuentas--;
				if(!m_nCuentas) {
					CalcularTotalIngresosBrutos();
				}				
			}
			break;
	}
	return 0;
}

void CVerificacionDePresupuestoView::AgregarPromedios(HTREELISTITEM fila, HTREELISTITEM desde, bool ingreso) {

	HTREELISTITEM item= desde;
	double valor;
	double denominador;
	while(item) {
		
		HTREELISTITEM hijo= m_TLResultados.GetChildItem(item);
		hijo= m_TLResultados.GetNextSiblingItem(hijo);
		if(hijo==fila) 
			break;
		if(hijo) {
			valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(hijo, 2)));
			denominador= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(fila, 2)));
			if(denominador)
				valor/= denominador;
			else valor=0;
			SetValor(hijo, 1, valor, ingreso);
		}
		item=m_TLResultados.GetNextSiblingItem(item);
	}
}

void CVerificacionDePresupuestoView::AgregarTotales(HTREELISTITEM fila, HTREELISTITEM desde, bool ingreso/*=true*/) {

	double total;
	for(int i=2; i<m_TLResultados.GetColumnCount(); i++) {

		if(i%COLUMNAS_MENSUALES==3) 
			continue;
		if(!ingreso) {
			if(i!=2 && i%COLUMNAS_MENSUALES!=4)
				continue;
		}
		total=0;
		HTREELISTITEM item= desde;
		while(item) {
			HTREELISTITEM hijo= m_TLResultados.GetChildItem(item);
			hijo= m_TLResultados.GetNextSiblingItem(hijo);
			if(hijo==fila) 
				break;
			if(hijo) 
				total+= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(hijo, i)));
			item= m_TLResultados.GetNextSiblingItem(item);
		}
		SetValor(fila, i, total, ingreso);
	}
}

void CVerificacionDePresupuestoView::AgregarAcumulados(HTREELISTITEM total, HTREELISTITEM acumulados, bool ingreso/*=true*/) {

	CString temp;
	double valor;
	// calculamos el acumulado
	for(int i=4; i<m_TLResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		if(i==4) { // primer mes
			
			valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i)));
			SetValor(acumulados, i, valor, ingreso);
			if(ingreso) {
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+1)));
				SetValor(acumulados, i+1, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+2)));
				SetValor(acumulados, i+2, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+3)));
				SetValor(acumulados, i+3, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+4)));
				SetValor(acumulados, i+4, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+5)));
				SetValor(acumulados, i+5, valor, ingreso);
			}
		} else {
			valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i)))+atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(acumulados, i-COLUMNAS_MENSUALES)));
			SetValor(acumulados, i, valor, ingreso);
			if(ingreso) {

				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+1)))+atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(acumulados, i+1-COLUMNAS_MENSUALES)));
				SetValor(acumulados, i+1, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+2)))+atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(acumulados, i+2-COLUMNAS_MENSUALES)));
				SetValor(acumulados, i+2, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+3)))+atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(acumulados, i+3-COLUMNAS_MENSUALES)));
				SetValor(acumulados, i+3, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+4)))+atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(acumulados, i+4-COLUMNAS_MENSUALES)));
				SetValor(acumulados, i+4, valor, ingreso);
				valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(total, i+5)))+atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(acumulados, i+5-COLUMNAS_MENSUALES)));
				SetValor(acumulados, i+5, valor, ingreso);
			}
		}
	}
}

void CVerificacionDePresupuestoView::CalcularTotalIngresosBrutos() {

	CWaitCursor wait;

	double total=0;
	HTREELISTITEM item= m_TLResultados.GetRootItem();
	HTREELISTITEM hijo;
	bool ingreso=true;

	while(item) {
		hijo= m_TLResultados.GetChildItem(item);
		hijo= m_TLResultados.GetNextSiblingItem(hijo);
		if(hijo) {
			total=0;
			for(int i=4; i<m_TLResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) 
				total+= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(hijo, i)));
			SetValor(hijo, 2, total, ingreso);
		}
		if(m_TLResultados.GetItemData(item)==m_nTotalIngresos)
			ingreso=false;
		item= m_TLResultados.GetNextSiblingItem(item);
	}

	HTREELISTITEM ingresos =GetFila(m_nTotalIngresos);
	ingresos= m_TLResultados.InsertItem(TEXTO_REAL, ingresos);
	m_TLResultados.SetItemColor(ingresos, COLOR_REAL);
	AgregarTotales(ingresos, m_TLResultados.GetRootItem());
	
	HTREELISTITEM egresos = GetFila(m_nTotalEgresos);
	egresos= m_TLResultados.InsertItem(TEXTO_REAL, egresos);
	m_TLResultados.SetItemColor(egresos, COLOR_REAL);
	HTREELISTITEM inicioegresos=GetFila(m_nTotalIngresos+3);
	AgregarTotales(egresos, inicioegresos, false);

	AgregarPromedios(ingresos, m_TLResultados.GetRootItem(),true);
	AgregarPromedios(egresos, inicioegresos,false);
	
	item=GetFila(m_nTotalIngresos+1);
	item= m_TLResultados.InsertItem(TEXTO_REAL, item);
	m_TLResultados.SetItemColor(item, COLOR_REAL);
	AgregarAcumulados(ingresos, item);

	item=GetFila(m_nTotalEgresos+1);
	item= m_TLResultados.InsertItem(TEXTO_REAL, item);
	m_TLResultados.SetItemColor(item, COLOR_REAL);
	AgregarAcumulados(egresos, item, false);

	item= GetFila(m_nTotalEgresos+3);
	item= m_TLResultados.InsertItem(TEXTO_REAL, item);
	m_TLResultados.SetItemColor(item, COLOR_REAL);

	for(int i=4; i<m_TLResultados.GetColumnCount(); i+=COLUMNAS_MENSUALES) {

		total= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(ingresos, i)))-
			atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(egresos, i)));
		SetValor(item, i, total, true);
	}
	HTREELISTITEM saldo= item;
	
	item= GetFila(m_nTotalEgresos+4);
	item= m_TLResultados.InsertItem(TEXTO_REAL, item);
	m_TLResultados.SetItemColor(item, COLOR_REAL);
	AgregarAcumulados(saldo, item, true);

	// el ultimo total
	total= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(ingresos, 2)))-
		atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(egresos, 2)));
	SetValor(saldo, 2, total, true);

	m_bCanSave=true;
}

bool CVerificacionDePresupuestoView::CanChilds(int indice) {

	for(int i=0; i<m_uaLimpios.GetCount(); i++) {
		if(m_uaLimpios[i]==indice)
			return false;
	}
	return true;
}

void CVerificacionDePresupuestoView::SetValor(HTREELISTITEM item, int col, double valor, bool ingreso) {

	m_TLResultados.SetItemText(item, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(item, col))) + valor), col);
	Resumen(m_TLResultados.GetParentItem(item), col, ingreso);
}

void CVerificacionDePresupuestoView::Resumen(HTREELISTITEM padre, int col, bool ingreso) {

	HTREELISTITEM factibilidad= m_TLResultados.GetChildItem(padre);
	HTREELISTITEM real= m_TLResultados.GetNextSiblingItem(factibilidad);

	double valor=0;
	if(ingreso) {
		valor= (real ? atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(real, col))): 0)-
			atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(factibilidad, col)));
	} else {
		valor= atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(factibilidad, col)))- 
		(real ? atof(CEditFloat::GetNormal(m_TLResultados.GetItemText(real, col))): 0);
	}

	m_TLResultados.SetItemText(padre, 
		CEditFloat::GetFormatNumber(valor), col);
}

HTREELISTITEM CVerificacionDePresupuestoView::GetContrato(const CString &contrato, HTREELISTITEM desde/*=NULL*/) {

	HTREELISTITEM item= desde ? desde : m_TLResultados.GetRootItem();
	CString temp;
	while(item) {
		temp=m_TLResultados.GetItemText(item);
		if(temp==contrato || GetLeftString(temp, " (")==contrato) {

			HTREELISTITEM parent= item;
			item= m_TLResultados.GetChildItem(item); // la factibilidad
			item= m_TLResultados.GetNextSiblingItem(item); // real
			if(!item) {
				item= m_TLResultados.InsertItem(TEXTO_REAL, parent);
				m_TLResultados.SetItemColor(item, COLOR_REAL);
			}
			return item;
		}
		item= m_TLResultados.GetNextSiblingItem(item);
	}
	return NULL;
}

int CVerificacionDePresupuestoView::AddFecha(const CString &fecha) {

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
	ASSERT(false);
	return -1;
}

HTREELISTITEM CVerificacionDePresupuestoView::GetFila(const int fila) {

	HTREELISTITEM item= m_TLResultados.GetRootItem();
	while(item) {

		if(m_TLResultados.GetItemData(item)==fila)
			return item;
		item= m_TLResultados.GetNextSiblingItem(item);
	}
	return NULL;
}

void CVerificacionDePresupuestoView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if(::IsWindow(m_TLResultados)) 
		m_TLResultados.MoveWindow(5,35,cx-10,cy-45);
}

bool CVerificacionDePresupuestoView::Guardar(const CString &archivo, bool showfile) {

	CWaitCursor wait;
	CExport pExport(NULL);
	CTreeListCtrl *pTree= &m_TLResultados;

	pExport.SetRows(pTree->GetItemCount());

	CStringArray result;
	if(!pExport.CustomExportLocal( archivo, GetDocument()->GetTitle())) {
		AfxMessageBox("No se puede obtener acceso a \"" + archivo + "\".\nCompruebe que el archivo no este siendo utilizado por otro proceso.", MB_OK | MB_ICONERROR);
		return false;
	}

	int len= pTree->GetColumnCount();

	for( int i=0; i<len; i++) {
		result.Add(pTree->GetColumnText(i));
		pExport.SetTipoColumna(i, pTree->GetColumnType(i));
	}

	pExport.Inicio(result);
	ULONG filas= pTree->GetItemCount();
	AfxGetMainWnd()->PostMessage(WM_STATUSBAR, 0, (LPARAM)filas);

	HTREELISTITEM item= NULL;
	HTREELISTITEM subitem= NULL;

	item= pTree->GetRootItem();
	while( item) {

		result.RemoveAll();
		for( int j=0; j<len; j++) 
			result.Add(pTree->GetItemText(item,j));
		pExport.Agregar( result);
		AfxGetMainWnd()->PostMessage(WM_STATUSBAR, 1);

		subitem= pTree->GetChildItem(item);
		while( subitem) {

			result.RemoveAll();
			result.Add("");
			for( int j=0; j<len; j++) 
				result.Add(pTree->GetItemText(subitem,j));
			pExport.Agregar( result);
			AfxGetMainWnd()->PostMessage(WM_STATUSBAR, 1);
			subitem= pTree->GetNextSiblingItem(subitem);
		}
		item= pTree->GetNextSiblingItem(item);
	}
	pExport.Terminar();
	AfxGetMainWnd()->PostMessage(WM_STATUSBAR, 2);
	if(showfile) {
		if( MyMessageBox("¿Desea ver el archivo?", MB_ICONQUESTION | MB_YESNOCANCEL, "showfile")==IDYES) 
			ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);
	}
	return true;
}

void CVerificacionDePresupuestoView::OnFileSaveAs() {

	CFileDialog dlg(false, "xls", GetDocument()->GetTitle() + ".xls", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	Guardar(dlg.GetPathName(), true);
}

void CVerificacionDePresupuestoView::OnFileSave() {

	OnFileSaveAs();
}

void CVerificacionDePresupuestoView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_bCanSave && m_pUsuario3->CanPrint(this));
}

void CVerificacionDePresupuestoView::OnFileSendMail() {

	OnFileSendMailRange();
}

void CVerificacionDePresupuestoView::OnFileSendMailRange() {

	if(Guardar(CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false)) {
		SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
	}
}


BOOL CVerificacionDePresupuestoView::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pFormViewPrint)
		delete m_pFormViewPrint;
	m_pFormViewPrint= new CTreeListPrint();

	m_pFormViewPrint->SetTreeListCtrl(&m_TLResultados);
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

void CVerificacionDePresupuestoView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CVerificacionDePresupuestoView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CVerificacionDePresupuestoView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
