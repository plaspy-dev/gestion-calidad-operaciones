// FactibilidadYRevisionView.cpp : implementation file
//

#include "stdafx.h"
# include "PropuestasyLicitaciones.h"
#include "FactibilidadYRevisionView.h"
# include "../comun/comun.h"
# include <IOFile/IOFile.h>
// CFactibilidadYRevisionView

IMPLEMENT_DYNCREATE(CFactibilidadYRevisionView, CConectorFormView)

CFactibilidadYRevisionView::CFactibilidadYRevisionView()
	: CConectorFormView(CFactibilidadYRevisionView::IDD)
{
	m_pFormViewPrint=NULL;
}

CFactibilidadYRevisionView::~CFactibilidadYRevisionView()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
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
	DDX_Control(pDX, IDC_LAIU, m_LCAIU);
	DDX_Control(pDX, IDC_LSUBTOTAL, m_LCSubtotal);
	DDX_Control(pDX, IDC_LRESULTADOS, m_LCResultados);
	DDX_Control(pDX, IDC_SSUBTOTAL, m_SSubTotal);
	DDX_Control(pDX, IDC_SAIU, m_SAIU);
	DDX_Control(pDX, IDC_SRESULTADOS, m_SResultados);
	DDX_Control(pDX, IDC_EDIT1, m_EVerificacion);
	DDX_Control(pDX, IDC_SOBJETO, m_SObjetoVerificacion);
	DDX_Control(pDX, IDC_BIR, m_BIr);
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
	ON_EN_KILLFOCUS(IDC_EDURACION, &CFactibilidadYRevisionView::OnEnKillfocusEduracion)
	ON_BN_CLICKED(IDC_CUNIONTEMPORAL, &CFactibilidadYRevisionView::OnBnClickedCuniontemporal)
	ON_EN_KILLFOCUS(IDC_ECONSORCIADOS, &CFactibilidadYRevisionView::OnEnKillfocusEconsorciados)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LCOSTOSPREVIOS, &CFactibilidadYRevisionView::OnLvnKeydownLcostosprevios)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPERSONAL, &CFactibilidadYRevisionView::OnLvnKeydownLpersonal)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LVARIOS, &CFactibilidadYRevisionView::OnLvnKeydownLvarios)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LVARIOS, OnLvnEndEditLabelLvarios)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LPRESUPUESTOOFICIAL, OnLvnEndEditLabelLPresupuesto)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LCOSTOSPREVIOS, OnLvnEndEditLabelLCostosPrevios)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LPERSONAL, OnLvnEndEditLabelLPersonal)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LAIU, OnLvnEndEditLabelLAIU)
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
	ON_EN_KILLFOCUS(IDC_EDIT1, &CFactibilidadYRevisionView::OnEnKillfocusEdit1)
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
	m_BIr.SetBitmap(::GetFlechaIr());
	GetDocument()->SetTitle("Factibilidad");
	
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
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Porcentaje retención", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Total porcentaje grupo", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Valor retenido", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCPresupuesto.SetEdit(m_LCPresupuesto.AddColumn("Total sección", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCPresupuesto.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCPresupuesto.AutoSizeColumns();
	m_LCPresupuesto.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCPresupuesto.Mensaje="No hay presupuesto oficial";


	m_LCCostosPrevios.AddColumn("Cód.");
	m_LCCostosPrevios.AddColumn("No.");
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Item"));
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Observaciones"));
	m_LCCostosPrevios.AddColumn("Incidencia", CListCtrlXP::tipocol_double);
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Cantidad", CListCtrlXP::tipocol_numero), CListCtrlXP::tipocol_numero);
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Valor unitario", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCCostosPrevios.SetEdit(m_LCCostosPrevios.AddColumn("Valor total", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCCostosPrevios.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCCostosPrevios.AutoSizeColumns();
	m_LCCostosPrevios.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCCostosPrevios.Mensaje="No hay costos previos";

	m_LCRecursosHumanos.AddColumn("Cód.");
	m_LCRecursosHumanos.AddColumn("No.");
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Item"));
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Nombre"));
	m_LCRecursosHumanos.AddColumn("Incidencia", CListCtrlXP::tipocol_double);
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Cantidad", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("% dedicación", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Ingreso (Incluido prestaciones)", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCRecursosHumanos.SetEdit(m_LCRecursosHumanos.AddColumn("Valor total", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCRecursosHumanos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCRecursosHumanos.AutoSizeColumns();
	m_LCRecursosHumanos.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCRecursosHumanos.Mensaje="No hay costos de personal";

	m_LCVarios.AddColumn("Cód.");
	m_LCVarios.AddColumn("No.");
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Item"));
	m_LCVarios.AddColumn("Incidencia", CListCtrlXP::tipocol_double);
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Cantidad", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Precio unitario", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCVarios.SetEdit(m_LCVarios.AddColumn("Valor total", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCVarios.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCVarios.AutoSizeColumns();
	m_LCVarios.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCVarios.Mensaje="No hay costos previos";

	m_LCSubtotal.AddColumn("Cód.");
	m_LCSubtotal.AddColumn("No.");
	m_LCSubtotal.AddColumn("Item");
	m_LCSubtotal.AddColumn("Incidencia", CListCtrlXP::tipocol_double);
	m_LCSubtotal.AddColumn("Valor", CListCtrlXP::tipocol_double);
	m_LCSubtotal.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCSubtotal.AutoSizeColumns();
	m_LCSubtotal.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCSubtotal.Mensaje="No hay subtotales";

	m_LCAIU.AddColumn("Cód.");
	m_LCAIU.AddColumn("No.");
	m_LCAIU.AddColumn("Item");
	m_LCAIU.AddColumn("Incidencia", CListCtrlXP::tipocol_double);
	m_LCAIU.AddColumn("Cantidad", CListCtrlXP::tipocol_numero);
	m_LCAIU.SetEdit(m_LCAIU.AddColumn("Porcentaje", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCAIU.AddColumn("Total", CListCtrlXP::tipocol_double);
	m_LCAIU.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCAIU.AutoSizeColumns();
	m_LCAIU.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCAIU.Mensaje="No hay AIU";

	m_LCResultados.AddColumn("Item");
	m_LCResultados.AddColumn("Incidencia", CListCtrlXP::tipocol_double);
	m_LCResultados.AddColumn("Resultado", CListCtrlXP::tipocol_double);
	m_LCResultados.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCResultados.AutoSizeColumns();
	m_LCResultados.SetExtendedStyle(LVS_EX_GRIDLINES);
	m_LCResultados.Mensaje="No hay resultados";

	m_LCPresupuesto.Init();
	m_LCCostosPrevios.Init();
	m_LCRecursosHumanos.Init();
	m_LCVarios.Init();
	m_LCSubtotal.Init();
	m_LCAIU.Init();
	m_LCResultados.Init();
	
	OnBnClickedCancel();

	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=22 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedpresupuesto, this);
	m_pConector->Query(query.GetSelect("nReservado=23 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedcostosprevios, this);
	m_pConector->Query(query.GetSelect("nReservado=28 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedcostosvarios, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

void CFactibilidadYRevisionView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CFactibilidadYRevisionView::Clean() {
	
	CString temp;

	m_szCurrentID="";
	m_szVerificacion="";
	m_EMeses.Text="";
	m_szOldMeses="";
	m_EObjeto.Text="";
	m_EConsorciados.Text="";
	m_EDatosConsorciados.Text="";
	m_ENotasConsorcio.Text="";
	m_ENotasAdicion.Text="";
	m_ENotasValorARecibir.Text="";
	m_EVerificacion.Text="";
	m_SObjetoVerificacion.SetWindowText("");

	for(int i=0; i<m_LCPresupuesto.GetItemCount(); i++) {
		for(int j=1; j<m_LCPresupuesto.GetColumnCount(); j++) {
			m_LCPresupuesto.SetItemText(i, j, "");
		}
		m_LCPresupuesto.SetItemData(i, 0);
	}

	m_LCPresupuesto.SetItemText(1,3,CEditFloat::GetFormatNumber("1.1"));
	m_LCPresupuesto.SetItemText(3,2,CEditFloat::GetFormatNumber("100"));
	m_LCPresupuesto.SetItemText(10,2,CEditFloat::GetFormatNumber("0"));

	m_LCPresupuesto.SetItemText(5,1,CEditFloat::GetFormatNumber("16"));
	m_LCPresupuesto.SetItemText(9,1,CEditFloat::GetFormatNumber("16"));
	m_LCPresupuesto.SetItemText(12,1,CEditFloat::GetFormatNumber("16"));
	m_LCPresupuesto.SetItemText(14,1,CEditFloat::GetFormatNumber("11"));
	m_LCPresupuesto.SetItemText(15,1,CEditFloat::GetFormatNumber("0.69"));
	m_LCPresupuesto.SetItemText(16,1,CEditFloat::GetFormatNumber("2"));
	m_LCPresupuesto.SetItemText(19,1,CEditFloat::GetFormatNumber("50"));

	m_LCCostosPrevios.DeleteAllItems();
	for(int i=0; i<m_saCostosPrevios.GetCount(); i++) {
		int pos=m_LCCostosPrevios.AddItem("5.1");
		m_LCCostosPrevios.SetItemText(pos, 2, m_saCostosPrevios[i]);
		temp.Format("%d", i+1);
		m_LCCostosPrevios.SetItemText(pos, 1, temp);
	}

	m_LCVarios.DeleteAllItems();
	for(int i=0; i<m_saCostosVarios.GetCount(); i++) { // estos son los costos varios predefinidos
		int pos= m_LCVarios.AddItem("5.3");
		m_LCVarios.SetItemText(pos, 2, m_saCostosVarios[i]);
		temp.Format("%d", i+1);
		m_LCVarios.SetItemText(pos, 1, temp);
	}

	m_LCSubtotal.DeleteAllItems();
	int pos= m_LCSubtotal.AddItem("5.4");
	m_LCSubtotal.SetItemText(pos, 1, "1");
	m_LCSubtotal.SetItemText(pos, 2, "Total costos previos");
	pos= m_LCSubtotal.AddItem("5.4");
	m_LCSubtotal.SetItemText(pos, 1, "2");
	m_LCSubtotal.SetItemText(pos, 2, "Total costos de personal");
	pos= m_LCSubtotal.AddItem("5.4");
	m_LCSubtotal.SetItemText(pos, 1, "3");
	m_LCSubtotal.SetItemText(pos, 2, "Total costos varios");
	m_LCSubtotal.AutoSizeColumns();

	m_LCAIU.DeleteAllItems();
	pos=m_LCAIU.AddItem("5.5");
	m_LCAIU.SetItemText(pos, 1, "1");
	m_LCAIU.SetItemText(pos, 2, "Administración");
	pos=m_LCAIU.AddItem("5.5");
	m_LCAIU.SetItemText(pos, 1,"2");
	m_LCAIU.SetItemText(pos, 2, "Imprevistos");
	pos=m_LCAIU.AddItem("5.5");
	m_LCAIU.SetItemText(pos, 1,"3");
	m_LCAIU.SetItemText(pos, 2, "Utilidad");

	m_LCAIU.AutoSizeColumns();

	m_LCResultados.DeleteAllItems();
	m_LCResultados.AddItem("Total A.I.U.");
	m_LCResultados.AddItem("Valor total");
	m_LCResultados.AddItem("IVA");
	m_LCResultados.AddItem("Retención e impuestos");
	m_LCResultados.AddItem("Total propuesta");
	m_LCResultados.AddItem("Chequeo");
	m_LCResultados.AddItem("Utilidad al final del ejercicio");
	m_LCResultados.AddItem("Costo de preparación");

	m_LCResultados.AutoSizeColumns();

	m_LCRecursosHumanos.DeleteAllItems();
	
	m_CUnionTemporal.SetCheck(0);
	m_CUnionTemporal.UpdateControlledDlgItems();
}

LRESULT CFactibilidadYRevisionView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_EMPTY:
			 if(query.GetID()==query_objetoverificacion) {
				 m_SObjetoVerificacion.SetWindowText("");
			 }
			break;
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_factibilidad) {
				
				m_szCurrentID=m_szCurrentNumero;
				
				m_EMeses.Number = query["duracion"];
				m_szOldMeses= m_EMeses.Text;
				m_EObjeto.Text=query["objeto"];
				m_CUnionTemporal.SetCheck(atoi(query["uniont"]));
				m_CUnionTemporal.UpdateControlledDlgItems();
				m_EConsorciados.Text= query["consorciados"];
				m_EDatosConsorciados.Text=query["datosconsorcio"];
				m_ENotasConsorcio.Text=query["notasconsorcio"];
				m_ENotasAdicion.Text=query["notasvaloradicion"];
				m_ENotasValorARecibir.Text=query["notasvalorarecibir"];
				m_EVerificacion.Text= m_szVerificacion= query["verificacion"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				if(!m_szVerificacion.IsEmpty())
					m_pConector->Query("SELECT objeto FROM verificacion_opciones_contratacion WHERE id='" + m_szVerificacion + "'", query_objetoverificacion, this);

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

				m_LCCostosPrevios.DeleteAllItems();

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
				recursos_humanos_factibilidad+="item";
				recursos_humanos_factibilidad+="numero";
				recursos_humanos_factibilidad+="nombre";
				recursos_humanos_factibilidad+="incidencia";
				recursos_humanos_factibilidad+="cantidad";
				recursos_humanos_factibilidad+="porcentaje_dedicacion";
				recursos_humanos_factibilidad+="ingreso";
				recursos_humanos_factibilidad+="total";

				m_pConector->Query(recursos_humanos_factibilidad.GetSelect(temp), query_recursoshumanos , this);

				m_LCVarios.DeleteAllItems();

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

				CQuery aiu("aiu_factibilidad");
				
				aiu+="id";
				aiu+="item";
				aiu+="procentaje";

				m_pConector->Query(aiu.GetSelect(temp), query_aiu, this);
				SetModificacion(m_szCurrentID);

			} else if(query.GetID()==query_presupuesto) {

				int pos=-1;
				for(int i=0; i<m_LCPresupuesto.GetItemCount(); i++) {
					if(m_LCPresupuesto.GetItemText(i, 0)==query["concepto"]) {
						CString temp= query["concepto"];
						pos=i;
						break;
					}
				}
				if(pos==-1) 
					pos= m_LCPresupuesto.AddItem(query["concepto"]);
				m_LCPresupuesto.SetItemText(pos, 1, atof(query["porcentaje"]) ? CEditFloat::GetFormatNumber(query["porcentaje"]) : "");
				m_LCPresupuesto.SetItemText(pos, 2, atof(query["totalporcentaje"]) ? CEditFloat::GetFormatNumber(query["totalporcentaje"]): "");
				m_LCPresupuesto.SetItemText(pos, 3, atof(query["valor"]) ? CEditFloat::GetFormatNumber(query["valor"]): "");
				m_LCPresupuesto.SetItemText(pos, 4, atof(query["totalvalor"]) ? CEditFloat::GetFormatNumber(query["totalvalor"]): "");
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
				m_LCCostosPrevios.SetItemText(pos, 4,CEditFloat::GetFormatNumber(query["incidencia"]));
				m_LCCostosPrevios.SetItemText(pos, 5,query["cantidad"]);
				m_LCCostosPrevios.SetItemText(pos, 6,CEditFloat::GetFormatNumber(query["unitario"]));
				m_LCCostosPrevios.SetItemText(pos, 7,CEditFloat::GetFormatNumber(query["total"]));
				m_LCCostosPrevios.SetItemData(pos, atoi(query["id"]));
				OnEditLista(MAKEWPARAM(pos, 0),m_LCCostosPrevios.GetDlgCtrlID());
			} else if(query.GetID()==query_recursoshumanos) {
	
				int pos= m_LCRecursosHumanos.AddItem(query["codigo"]);
				m_LCRecursosHumanos.SetItemText(pos, 1,query["numero"]);
				m_LCRecursosHumanos.SetItemText(pos, 2, query["item"]);
				m_LCRecursosHumanos.SetItemText(pos, 3,query["nombre"]);
				m_LCRecursosHumanos.SetItemText(pos, 4,CEditFloat::GetFormatNumber(query["incidencia"]));
				m_LCRecursosHumanos.SetItemText(pos, 5,CEditFloat::GetFormatNumber(query["cantidad"]));
				m_LCRecursosHumanos.SetItemText(pos, 6,CEditFloat::GetFormatNumber(query["porcentaje_dedicacion"]));
				m_LCRecursosHumanos.SetItemText(pos, 7,CEditFloat::GetFormatNumber(query["ingreso"]));
				m_LCRecursosHumanos.SetItemText(pos, 8,CEditFloat::GetFormatNumber(query["total"]));
				m_LCRecursosHumanos.SetItemData(pos, atoi(query["id"]));
				OnEditLista(MAKEWPARAM(pos, 0),m_LCRecursosHumanos.GetDlgCtrlID());
			} else if(query.GetID()==query_varios) {

				int pos= m_LCVarios.AddItem(query["codigo"]);
				m_LCVarios.SetItemText(pos, 1,query["numero"]);
				m_LCVarios.SetItemText(pos, 2,query["item"]);
				m_LCVarios.SetItemText(pos, 3,CEditFloat::GetFormatNumber(query["incidencia"]));
				m_LCVarios.SetItemText(pos, 4,CEditFloat::GetFormatNumber(query["cantidad"]));
				m_LCVarios.SetItemText(pos, 5,CEditFloat::GetFormatNumber(query["unitario"]));
				m_LCVarios.SetItemText(pos, 6,CEditFloat::GetFormatNumber(query["total"]));
				m_LCVarios.SetItemData(pos, atoi(query["id"]));
				OnEditLista(MAKEWPARAM(pos, 0),m_LCVarios.GetDlgCtrlID());
			} else if(query.GetID()==query_aiu) {
				
				int pos= -1;
				for(int i=0; i<m_LCAIU.GetItemCount(); i++) {
					if(m_LCAIU.GetItemText(i,2)==query["item"]) {
						pos= i;
						break;
					}
				}
				if(pos==-1) 
					pos= m_LCAIU.AddItem("5.5");
				CString temp;
				temp.Format("%d", pos+1);
				m_LCAIU.SetItemText(pos, 1, temp);
				m_LCAIU.SetItemData(pos, atoi(query["id"]));
				m_LCAIU.SetItemText(pos, 2, query["item"]);
				m_LCAIU.SetItemText(pos, 5, CEditFloat::GetFormatNumber(query["procentaje"]));
				OnEditLista(MAKEWPARAM(pos, 0),m_LCAIU.GetDlgCtrlID());
			} else if(query.GetID()==query_sharedpresupuesto) {
				TRACE("%s\n", query["nombre"]);
				m_LCPresupuesto.AddItem(query["nombre"]);
			} else if(query.GetID()==query_sharedcostosprevios) {
				
				CString temp;
				m_saCostosPrevios.Add(query["nombre"]);

				int pos=m_LCCostosPrevios.AddItem("5.1");
				m_LCCostosPrevios.SetItemText(pos, 2, query["nombre"]);
				temp.Format("%d", pos+1);
				m_LCCostosPrevios.SetItemText(pos, 1, temp);
			} else if(query.GetID()==query_sharedcostosvarios) {

				CString temp;
				m_saCostosVarios.Add(query["nombre"]);

				int pos=m_LCVarios.AddItem("5.3");
				m_LCVarios.SetItemText(pos, 2, query["nombre"]);
				temp.Format("%d", pos+1);
				m_LCVarios.SetItemText(pos, 1, temp);
			} else if(query.GetID()==query_verificacion) {

				
				CString temp;

				int pos=m_LCRecursosHumanos.AddItem("5.2");
				m_LCRecursosHumanos.SetItemText(pos, 2, query["cargo"]);
				m_LCRecursosHumanos.SetItemText(pos, 3, query["nombre"]);
				m_LCRecursosHumanos.SetItemText(pos, 5, m_EMeses.Text);
				temp.Format("%d", pos+1);
				m_LCRecursosHumanos.SetItemText(pos, 1, temp);
			} else if(query.GetID()==query_objetoverificacion) {
				m_SObjetoVerificacion.SetWindowText(query[0]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_presupuesto) {
				
				OnEditLista(MAKEWPARAM(0, 0),m_LCPresupuesto.GetDlgCtrlID());
				m_LCPresupuesto.Mensaje="No se encontro presupuesto";
				m_LCPresupuesto.AutoSizeColumns();
			} else if(query.GetID()==query_costosprevios) {

				m_LCCostosPrevios.Mensaje="No se encontraron costos previos";
				m_LCCostosPrevios.AutoSizeColumns();
			} else if(query.GetID()==query_recursoshumanos) {

				m_LCRecursosHumanos.Mensaje="No se encontraron recursos humanos";
				m_LCRecursosHumanos.AutoSizeColumns();
			} else if(query.GetID()==query_varios) {

				m_LCVarios.Mensaje="No se encontraron costos varios";
				m_LCVarios.AutoSizeColumns();
			} else if(query.GetID()==query_aiu) {
				OnEditLista(MAKEWPARAM(0, 0),m_LCPresupuesto.GetDlgCtrlID());
				m_LCAIU.AutoSizeColumns();
				// desbloqueamos a todos
			} else if(query.GetID()==query_sharedpresupuesto) {

				m_LCPresupuesto.SetItemText(3,2,CEditFloat::GetFormatNumber("100"));
				m_LCPresupuesto.SetItemText(10,2,CEditFloat::GetFormatNumber("0"));

				m_LCPresupuesto.SetItemText(5,1,CEditFloat::GetFormatNumber("16"));
				m_LCPresupuesto.SetItemText(9,1,CEditFloat::GetFormatNumber("16"));
				m_LCPresupuesto.SetItemText(12,1,CEditFloat::GetFormatNumber("16"));
				m_LCPresupuesto.SetItemText(14,1,CEditFloat::GetFormatNumber("11"));
				m_LCPresupuesto.SetItemText(15,1,CEditFloat::GetFormatNumber("0.69"));
				m_LCPresupuesto.SetItemText(16,1,CEditFloat::GetFormatNumber("2"));
				m_LCPresupuesto.SetItemText(19,1,CEditFloat::GetFormatNumber("50"));

				m_LCPresupuesto.AutoSizeColumns();
			} else if(query.GetID()==query_sharedcostosprevios) {
				
				m_LCCostosPrevios.AutoSizeColumns();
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
	query+="verificacion";
	
	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_factibilidad, this);
}

void CFactibilidadYRevisionView::OnBnClickedBmenoscostosprevios()
{
	if(m_LCCostosPrevios.SelectedIndex==-1)
		return;
	CString temp;
	if(m_LCCostosPrevios.GetItemData(m_LCCostosPrevios.SelectedIndex)) {
		
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		temp.Format("DELETE FROM costosprevios_factibilidad WHERE id='%d'", m_LCCostosPrevios.GetItemData(m_LCCostosPrevios.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCCostosPrevios.DeleteItem(m_LCCostosPrevios.SelectedIndex);
	for(int i=0; i<m_LCCostosPrevios.GetItemCount(); i++) {
		temp.Format("%d", i+1);
		m_LCCostosPrevios.SetItemText(i, 1, temp);
	}
	OnEditLista(MAKEWPARAM(0, 0),m_LCPresupuesto.GetDlgCtrlID());
	m_LCCostosPrevios.UpdateSize();
	OnBnClickedBmenoscostosprevios();
}

void CFactibilidadYRevisionView::OnBnClickedBmascostosprevios()
{
	CString temp;
	int pos=m_LCCostosPrevios.AddItem("5.1");
	temp.Format("%d", pos+1);
	m_LCCostosPrevios.SetItemText(pos, 1, temp);
	m_LCCostosPrevios.UpdateSize();
	m_LCCostosPrevios.EditCampo(2, pos);
}

void CFactibilidadYRevisionView::OnBnClickedBmenospersonal()
{
	if(m_LCRecursosHumanos.SelectedIndex==-1)
		return;
	CString temp;
	if(m_LCRecursosHumanos.GetItemData(m_LCRecursosHumanos.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		temp.Format("DELETE FROM recursos_humanos_factibilidad WHERE id='%d'", m_LCRecursosHumanos.GetItemData(m_LCRecursosHumanos.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCRecursosHumanos.DeleteItem(m_LCRecursosHumanos.SelectedIndex);

	for(int i=0; i<m_LCRecursosHumanos.GetItemCount(); i++) {
		temp.Format("%d", i+1);
		m_LCRecursosHumanos.SetItemText(i, 1, temp);
	}
	OnEditLista(MAKEWPARAM(0, 0),m_LCPresupuesto.GetDlgCtrlID());
	m_LCRecursosHumanos.UpdateSize();
}

void CFactibilidadYRevisionView::OnBnClickedBaddpersonal()
{
	CString temp;
	int pos=m_LCRecursosHumanos.AddItem("5.2");
	temp.Format("%d", pos+1);
	m_LCRecursosHumanos.SetItemText(pos, 1, temp);
	m_LCRecursosHumanos.SetItemText(pos, 5, m_EMeses.Text);
	m_LCRecursosHumanos.UpdateSize();
	m_LCRecursosHumanos.EditCampo(2, pos);
}

void CFactibilidadYRevisionView::OnBnClickedBmenosvarios()
{
	if(m_LCVarios.SelectedIndex==-1)
		return;
	CString temp;

	if(m_LCVarios.GetItemData(m_LCVarios.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		temp.Format("DELETE FROM costos_varios_factibilidad WHERE id='%d'", m_LCVarios.GetItemData(m_LCVarios.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCVarios.DeleteItem(m_LCVarios.SelectedIndex);
	for(int i=0; i<m_LCVarios.GetItemCount(); i++) {
		temp.Format("%d", i+1);
		m_LCVarios.SetItemText(i, 1, temp);
	}
	OnEditLista(MAKEWPARAM(0, 0),m_LCPresupuesto.GetDlgCtrlID());
	m_LCVarios.UpdateSize();
	OnBnClickedBmenosvarios();
}

void CFactibilidadYRevisionView::OnBnClickedBmasvarios()
{
	CString temp;
	int pos=m_LCVarios.AddItem("5.3");
	temp.Format("%d", pos+1);
	m_LCVarios.SetItemText(pos, 1, temp);
	m_LCVarios.SetItemText(pos, 4, m_EMeses.Text);
	m_LCVarios.UpdateSize();
	m_LCVarios.EditCampo(2, pos);
}

void CFactibilidadYRevisionView::OnBnClickedOk()
{
	CQuery query("factibilidad");
	CString temp;
	
	query["duracion"]= m_EMeses.Number;
	query["objeto"]= m_EObjeto.Text;
	temp.Format("%d", m_CUnionTemporal.GetCheck());
	query["uniont"]=temp;
	query["consorciados"]= m_EConsorciados.Text;
	query["datosconsorcio"]= m_EDatosConsorciados.Text;
	query["notasconsorcio"]= m_ENotasConsorcio.Text;
	query["notasvaloradicion"]= m_ENotasAdicion.Text;
	query["notasvalorarecibir"]= m_ENotasValorARecibir.Text;
	query["verificacion"]=m_EVerificacion.Text;

	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1)
			return ;
		m_szCurrentID=valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCPresupuesto.GetItemCount(); i++) {

		CQuery temporal("presupuesto_factibilidad");
		temporal["concepto"]=m_LCPresupuesto.GetItemText(i, 0);
		temporal["porcentaje"]=CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(i, 1));
		temporal["totalporcentaje"]=CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(i, 2));
		temporal["valor"]=CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(i, 3));
		temporal["totalvalor"]=CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(i, 4));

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
		temporal["incidencia"]=CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(i, 4));
		temporal["cantidad"]=m_LCCostosPrevios.GetItemText(i, 5);
		temporal["unitario"]=CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(i, 6));
		temporal["total"]=CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(i, 7));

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
		temporal["item"]=m_LCRecursosHumanos.GetItemText(i, 2);
		temporal["nombre"]=m_LCRecursosHumanos.GetItemText(i, 3);
		temporal["incidencia"]=CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(i, 4));
		temporal["cantidad"]=CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(i, 5));
		temporal["porcentaje_dedicacion"]=CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(i, 6));
		temporal["ingreso"]=CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(i, 7));
		temporal["total"]=CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(i, 8));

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
		temporal["incidencia"]=CEditFloat::GetNormal(m_LCVarios.GetItemText(i, 3));
		temporal["cantidad"]=CEditFloat::GetNormal(m_LCVarios.GetItemText(i, 4));
		temporal["unitario"]=CEditFloat::GetNormal(m_LCVarios.GetItemText(i, 5));
		temporal["total"]=CEditFloat::GetNormal(m_LCVarios.GetItemText(i, 6));

		if(m_LCVarios.GetItemData(i)) {
			temp.Format("id='%d'", m_LCVarios.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["factibilidad"]=m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}

	for(int i=0; i<m_LCAIU.GetItemCount(); i++) {

		CQuery temporal("aiu_factibilidad");

		temporal["item"]=m_LCAIU.GetItemText(i, 2);
		temporal["procentaje"]=CEditFloat::GetNormal(m_LCAIU.GetItemText(i, 5));

		if(m_LCAIU.GetItemData(i)) {
			temp.Format("id='%d'", m_LCAIU.GetItemData(i));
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
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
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

void CFactibilidadYRevisionView::OnLvnEndEditLabelLvarios(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	CString temp;
	int col= item->iSubItem;
	int row= item->iItem;
	double valor;

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCVarios.GetItemText(row, 5)))*atof(CEditFloat::GetNormal(m_LCVarios.GetItemText(row, 4))));
	m_LCVarios.SetItemText(row, 6, CEditFloat::GetFormatNumber(temp));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCVarios.SetItemText(row, 3, CEditFloat::GetFormatNumber(temp));

	// recalculamos los costos varios
	double total=0;
	for(int i=0; i<m_LCVarios.GetItemCount(); i++) 
		total+=atof(CEditFloat::GetNormal(m_LCVarios.GetItemText(i, 6)));
	temp.Format("%lf", total);
	m_LCSubtotal.SetItemText(2, 4, CEditFloat::GetFormatNumber(temp));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCSubtotal.SetItemText(2, 3, CEditFloat::GetFormatNumber(temp));

	UpdateTotal();
}

void CFactibilidadYRevisionView::OnLvnEndEditLabelLPresupuesto(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	CString temp;
	int col= item->iSubItem;
	int row= item->iItem;
	double valor=0;

	switch(row) {
		case 3: // modifico presupuesto
			if(col==4) {
				item->iItem= 5;
				item->iSubItem= 1;
				OnLvnEndEditLabelLPresupuesto(pNMHDR, pResult);
				return;
			} else if(col==2) {
				m_LCPresupuesto.SetItemText(row, 4,CEditFloat::GetFormatNumber( 
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(row, col)))*
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(2, 4)))/100
					));
			}
			break;
		case 5:
			if(col==1) { // iva
				valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(row, col)));
				valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)))*
					valor/(valor+100);
				m_LCPresupuesto.SetItemText(row, 3, CEditFloat::GetFormatNumber(valor));
				m_LCPresupuesto.SetItemText(4, 3, CEditFloat::GetFormatNumber(
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)))-valor
					));
			}
			break;
		case 2:
			if(col==4) {
				item->iItem= 3;
				item->iSubItem= 2;
				OnLvnEndEditLabelLPresupuesto(pNMHDR, pResult);
				return;
			}
			break;
		case 11:
			if(col==3) {
				for(int i=14; i<17; i++) {
					item->iItem= i;
					item->iSubItem= 1;
					OnLvnEndEditLabelLPresupuesto(pNMHDR, pResult);
				}
			}
			return;
			break;
		case 14:
		case 15:
		case 16: // retenciones
			if(col==1) {
				m_LCPresupuesto.SetItemText(row, 3, CEditFloat::GetFormatNumber(
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11,3)))*
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(row,col)))/100
					));
				for(int i=14; i<17; i++) 
					valor+=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(i, 1)));
				m_LCPresupuesto.SetItemText(13, 2, CEditFloat::GetFormatNumber(valor));
				m_LCPresupuesto.SetItemText(13, 4, CEditFloat::GetFormatNumber(
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11,3)))*valor/100
					));
			}
			break;
		case 12:
			if(col==12) {

				for(int i=19; i<21; i++) {

					item->iItem= i;
					item->iSubItem= 1;
					OnLvnEndEditLabelLPresupuesto(pNMHDR, pResult);
				}
			}
			return;
			break;
		case 19:
		case 20: // iva y reteiva
			if(col==1) {
				m_LCPresupuesto.SetItemText(row, 3, CEditFloat::GetFormatNumber(
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(12,3)))*
					atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(row,col)))/100));
				for(int i=19; i<21; i++) 
					valor+=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(i, 3)));
				m_LCPresupuesto.SetItemText(18, 4, CEditFloat::GetFormatNumber(valor));
				m_LCPresupuesto.SetItemText(18, 2, CEditFloat::GetFormatNumber(
					valor/atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(12,3)))*100));
			}
			break;
	}

	/*temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(1, 1)))* atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(1, 3)))/100);		
	m_LCPresupuesto.SetItemText(1, 4, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(0, 4)))-atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(1, 3))));
	m_LCPresupuesto.SetItemText(2, 4, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(2, 4)))*atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 2)))/100);
	m_LCPresupuesto.SetItemText(3, 4, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)))/1.16);
	m_LCPresupuesto.SetItemText(4, 3, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)))-atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(4, 3))));
	m_LCPresupuesto.SetItemText(5, 3, CEditFloat::GetFormatNumber(temp));

	m_LCPresupuesto.SetItemText(6, 3, m_LCPresupuesto.GetItemText(1, 3));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)));
	if(valor)
		temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(7, 4)))/valor);
	else temp="";
	m_LCPresupuesto.SetItemText(7, 2, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(9, 1)))*atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(8, 3))));
	m_LCPresupuesto.SetItemText(9, 3, CEditFloat::GetFormatNumber(temp));

	m_LCPresupuesto.SetItemText(11, 3, m_LCPresupuesto.GetItemText(4, 3));
	m_LCPresupuesto.SetItemText(12, 3, m_LCPresupuesto.GetItemText(5, 3));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(14, 3)))+atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(15, 3)))+atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(16, 3))));
	m_LCPresupuesto.SetItemText(13, 4, CEditFloat::GetFormatNumber(temp));

	valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11, 3)));
	if(valor)
		temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(13, 4)))/valor*100);
	else temp="";
	m_LCPresupuesto.SetItemText(13, 2, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(14, 1)))*atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11, 3)))/100);
	m_LCPresupuesto.SetItemText(14, 3, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(15, 1)))*atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11, 3)))/100);
	m_LCPresupuesto.SetItemText(15, 3, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(16, 1)))*atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11, 3)))/100);
	m_LCPresupuesto.SetItemText(16, 3, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11, 3)))-atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(13, 4))));
	m_LCPresupuesto.SetItemText(17, 4, CEditFloat::GetFormatNumber(temp));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11, 3)));
	if(valor)
		temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(17, 4)))/valor*100);
	else temp="";
	m_LCPresupuesto.SetItemText(17, 2, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(19, 3)))+atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(20, 3))));
	m_LCPresupuesto.SetItemText(18, 4, CEditFloat::GetFormatNumber(temp));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(11, 3)));
	if(valor)
		temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(18, 4)))/valor*100);
	else temp="";
	m_LCPresupuesto.SetItemText(18, 2, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(12, 3)))*atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(19, 1)))/100);
	m_LCPresupuesto.SetItemText(19, 3, CEditFloat::GetFormatNumber(temp));

	m_LCPresupuesto.SetItemText(20, 1, m_LCPresupuesto.GetItemText(19,1));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(12, 3)))*atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(20, 1)))/100);
	m_LCPresupuesto.SetItemText(20, 3, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)))-atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(13, 4)))-atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(18, 4))));
	m_LCPresupuesto.SetItemText(21, 4, CEditFloat::GetFormatNumber(temp));*/

	for(int i=0; i<m_LCCostosPrevios.GetItemCount(); i++) 
		OnEditLista(MAKEWPARAM(0, i),m_LCCostosPrevios.GetDlgCtrlID());
	for(int i=0; i<m_LCRecursosHumanos.GetItemCount(); i++) 
		OnEditLista(MAKEWPARAM(0, i),m_LCRecursosHumanos.GetDlgCtrlID());
	for(int i=0; i<m_LCVarios.GetItemCount(); i++) 
		OnEditLista(MAKEWPARAM(0, i),m_LCVarios.GetDlgCtrlID());
	for(int i=0; i<m_LCAIU.GetItemCount(); i++) 
		OnEditLista(MAKEWPARAM(0, i),m_LCAIU.GetDlgCtrlID());

	// subtotal
	UpdateTotal();
}

void CFactibilidadYRevisionView::OnLvnEndEditLabelLCostosPrevios(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	CString temp;
	int col= item->iSubItem;
	int row= item->iItem;
	double valor;

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(row, 6)))*atof(CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(row, 5))));
	m_LCCostosPrevios.SetItemText(row, 7, CEditFloat::GetFormatNumber(temp));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCCostosPrevios.SetItemText(row, 4, CEditFloat::GetFormatNumber(temp));

	// recalculamos los costos previos
	double total=0;
	for(int i=0; i<m_LCCostosPrevios.GetItemCount(); i++) 
		total+=atof(CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(i, 7)));
	temp.Format("%lf", total);
	m_LCSubtotal.SetItemText(0, 4, CEditFloat::GetFormatNumber(temp));

	valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCSubtotal.SetItemText(0, 3, CEditFloat::GetFormatNumber(temp));

	UpdateTotal();
}

void CFactibilidadYRevisionView::OnLvnEndEditLabelLPersonal(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	CString temp;
	int col= item->iSubItem;
	int row= item->iItem;
	double valor;

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(row, 7)))*atof(CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(row, 6)))/100*atof(CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(row, 5))));
	m_LCRecursosHumanos.SetItemText(row, 8, CEditFloat::GetFormatNumber(temp));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCRecursosHumanos.SetItemText(row, 4, CEditFloat::GetFormatNumber(temp));

	// recalculamos los recursos humanos
	double total=0;
	for(int i=0; i<m_LCRecursosHumanos.GetItemCount(); i++) 
		total+=atof(CEditFloat::GetNormal(m_LCRecursosHumanos.GetItemText(i, 8)));
	temp.Format("%lf", total);
	m_LCSubtotal.SetItemText(1, 4, CEditFloat::GetFormatNumber(temp));

	valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCSubtotal.SetItemText(1, 3, CEditFloat::GetFormatNumber(temp));

	UpdateTotal();
}

void CFactibilidadYRevisionView::OnLvnEndEditLabelLAIU(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	CString temp;
	int col= item->iSubItem;
	int row= item->iItem;
	double valor;

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)))*atof(CEditFloat::GetNormal(m_LCAIU.GetItemText(row, 5)))/100);
	m_LCAIU.SetItemText(row, 6, CEditFloat::GetFormatNumber(temp));

	valor= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCAIU.SetItemText(row, 3, CEditFloat::GetFormatNumber(temp));

	double total=0;
	for( int i=0; i<m_LCAIU.GetItemCount(); i++) 

		total+=atof(CEditFloat::GetNormal(m_LCAIU.GetItemText(i, 6)));
	temp.Format("%lf", total);
	m_LCResultados.SetItemText(0, 2,CEditFloat::GetFormatNumber(temp));

	valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCResultados.SetItemText(0, 1, CEditFloat::GetFormatNumber(temp));

	UpdateTotal();
}

LRESULT CFactibilidadYRevisionView::OnEditLista(WPARAM wParam, LPARAM lParam) {

	NMITEMACTIVATE nm;

	nm.hdr.hwndFrom = GetDlgItem(lParam)->GetSafeHwnd();
	nm.hdr.idFrom	= lParam;
	nm.hdr.code		= LVN_ENDLABELEDIT;

	nm.iItem = HIWORD(wParam);
	nm.iSubItem	= LOWORD(wParam);

	LRESULT resultado=0;

	switch(lParam) {

		case IDC_LVARIOS:
			OnLvnEndEditLabelLvarios((NMHDR *) &nm, &resultado);
			break;
		case IDC_LPRESUPUESTOOFICIAL:
			OnLvnEndEditLabelLPresupuesto((NMHDR *) &nm, &resultado);
			break;
		case IDC_LCOSTOSPREVIOS:
			OnLvnEndEditLabelLCostosPrevios((NMHDR *) &nm, &resultado);
			break;
		case IDC_LPERSONAL:
			OnLvnEndEditLabelLPersonal((NMHDR *) &nm, &resultado);
			break;
		case IDC_LAIU:
			OnLvnEndEditLabelLAIU((NMHDR *) &nm, &resultado);
			break;
		default:
			ASSERT(FALSE);
			break;
	}
	return resultado;
	// return SendMessage(WM_NOTIFY, GetDlgCtrlID(), (LPARAM)&nm );	
}

void CFactibilidadYRevisionView::UpdateTotal() {

	static int referencia= 0;

	if(referencia>10) // ya se realizaron muchos chequeos en la llamada recursiva.
		return;

	referencia++;

	CString temp;
	double total=0;
	double valor;

	for(int i=0; i<m_LCSubtotal.GetItemCount(); i++) 
		total+=atof(CEditFloat::GetNormal(m_LCSubtotal.GetItemText(i, 4)));
	total+=atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(0, 2)));
	temp.Format("%lf", total);
	m_LCResultados.SetItemText(1, 2,CEditFloat::GetFormatNumber(temp));

	valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
	if(valor)
		temp.Format("%lf", atof(temp)/valor*100);
	else temp="";
	m_LCResultados.SetItemText(1, 1, CEditFloat::GetFormatNumber(temp));

	m_LCResultados.SetItemText(2, 1, "16");
	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)))*atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(2, 1)))/116);
	m_LCResultados.SetItemText(2, 2, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(14, 1)))+ atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(15, 1)))+atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(16, 1))));
	m_LCResultados.SetItemText(3, 1, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3, 4)))*atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(3, 1)))/116);
	m_LCResultados.SetItemText(3, 2, CEditFloat::GetFormatNumber(temp));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(1,2)))+atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(2,2)))+atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(3,2))));
	m_LCResultados.SetItemText(4, 2, CEditFloat::GetFormatNumber(temp));

	// el chequeo siempre tiene que ser 0
	double chequeo= atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(3,4)))-atof(CEditFloat::GetNormal(m_LCResultados.GetItemText(4,2)));
	m_LCResultados.SetItemText(5, 2, CEditFloat::GetFormatNumber(chequeo));
	
	// utliidad
	double utilidad= atof(CEditFloat::GetNormal(m_LCAIU.GetItemText(2, 6)))+chequeo;
	double porcentaje= 0;
	valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));

	if(atoi(m_EConsorciados.Text) && m_CUnionTemporal.GetCheck()) {
		temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCAIU.GetItemText(2,6)))/atoi(m_EConsorciados.Text));
		m_LCResultados.SetItemText(6,2, CEditFloat::GetFormatNumber(temp));
	} else m_LCResultados.SetItemText(6,2, m_LCAIU.GetItemText(2,6));

	temp.Format("%lf", atof(CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(0, 7)))+ atof(CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(1, 7)))+atof(CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(5, 7)))+atof(CEditFloat::GetNormal(m_LCCostosPrevios.GetItemText(6, 7))));
	m_LCResultados.SetItemText(7,2, CEditFloat::GetFormatNumber(temp));
	

	if(chequeo!=0) {
		double valor= atof(CEditFloat::GetNormal(m_LCAIU.GetItemText(2, 6)));
		valor+= chequeo;
		m_LCAIU.SetItemText(2, 6, CEditFloat::GetFormatNumber(valor)); // valor
		// porcentaje
		m_LCAIU.SetItemText(2, 5, CEditFloat::GetFormatNumber((valor*100)/atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)))));
		
		double total=0;
		for( int i=0; i<m_LCAIU.GetItemCount(); i++) 

			total+=atof(CEditFloat::GetNormal(m_LCAIU.GetItemText(i, 6)));
		temp.Format("%lf", total);
		m_LCResultados.SetItemText(0, 2,CEditFloat::GetFormatNumber(temp));

		valor=atof(CEditFloat::GetNormal(m_LCPresupuesto.GetItemText(21, 4)));
		if(valor)
			temp.Format("%lf", atof(temp)/valor*100);
		else temp="";
		m_LCResultados.SetItemText(0, 1, CEditFloat::GetFormatNumber(temp));
		UpdateTotal();
	}
	referencia--;
}

void CFactibilidadYRevisionView::OnEnKillfocusEduracion()
{
	if(m_szOldMeses!=m_EMeses.Text) {

		CString temp= m_szOldMeses;
		m_szOldMeses= m_EMeses.Text;
		for(int i=0; i<m_LCRecursosHumanos.GetItemCount(); i++) {

			if(m_LCRecursosHumanos.GetItemText(i, 5)==temp)
				m_LCRecursosHumanos.SetItemText(i, 5, m_EMeses.Text);
		}
		for(int i=0; i<m_LCVarios.GetItemCount(); i++) {

			if(m_LCVarios.GetItemText(i, 4)==temp)
				m_LCVarios.SetItemText(i, 4, m_EMeses.Text);
		}
	}
}

void CFactibilidadYRevisionView::OnBnClickedCuniontemporal()
{
	UpdateTotal();
}

void CFactibilidadYRevisionView::OnEnKillfocusEconsorciados()
{
	UpdateTotal();
}

void CFactibilidadYRevisionView::OnLvnKeydownLcostosprevios(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenoscostosprevios();
	*pResult = 0;
}

void CFactibilidadYRevisionView::OnLvnKeydownLpersonal(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenospersonal();
	*pResult = 0;
}

void CFactibilidadYRevisionView::OnLvnKeydownLvarios(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenosvarios();
	*pResult = 0;
}

void CFactibilidadYRevisionView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CFactibilidadYRevisionView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CFactibilidadYRevisionView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CFactibilidadYRevisionView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CFactibilidadYRevisionView::OnFileSendMailRange(UINT id) {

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


BOOL CFactibilidadYRevisionView::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pFormViewPrint)
		delete m_pFormViewPrint;
	m_pFormViewPrint= new CPrintFormView();

	m_pFormViewPrint->SetFormView(this);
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

void CFactibilidadYRevisionView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CFactibilidadYRevisionView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CFactibilidadYRevisionView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

void CFactibilidadYRevisionView::OnEnKillfocusEdit1()
{
	CString temp= m_EVerificacion.Text;
	if(temp.IsEmpty() || temp==m_szVerificacion) 
		return;
	m_szVerificacion= m_EVerificacion.Text;
	
	m_pConector->Query("SELECT objeto FROM verificacion_opciones_contratacion WHERE id='" + m_szVerificacion + "'", query_objetoverificacion, this);

	CQuery verificacion("personal_verifiacion_opciones_contratacion");

	verificacion+="cargo";
	verificacion+="nombre";

	m_pConector->Query(verificacion.GetSelect("verificacion='" + m_szVerificacion + "'"), query_verificacion, this);
}
