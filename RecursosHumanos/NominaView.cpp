// NominaView.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "NominaView.h"
# include "../comun/comun.h"

// CNominaView

IMPLEMENT_DYNCREATE(CNominaView, CFormViewOrganizationExample17)

CNominaView::CNominaView()
	: CFormViewOrganizationExample17(CNominaView::IDD)
{
	SetParametros("RG-EB-MA-208","3","03/02/2010");
}

CNominaView::~CNominaView()
{
}

void CNominaView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DDESDE, m_DTDesde);
	DDX_Control(pDX, IDC_DHASTA, m_DTHasta);
	DDX_Control(pDX, IDC_LNOMINA, m_LCNomina);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BVER, m_BVerTodas);
}

BEGIN_MESSAGE_MAP(CNominaView, CFormViewOrganizationExample17)
	ON_BN_CLICKED(IDOK, &CNominaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNominaView::OnBnClickedCancel)
	ON_NOTIFY(NM_KILLFOCUS, IDC_DDESDE, &CNominaView::OnNMKillfocusDdesde)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BMENOS, &CNominaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDC_BMAS, &CNominaView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BVER, &CNominaView::OnBnClickedBver)
	ON_WM_DESTROY()
	ON_COMMAND(ID_FILE_PRINT, &CNominaView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CNominaView::OnUpdateFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, &CNominaView::OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CNominaView::OnFilePrintPreview)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LNOMINA, &CNominaView::OnLvnKeydownLnomina)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LNOMINA, OnLvnEndEditLabelLNomina)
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
END_MESSAGE_MAP()


// CNominaView diagnostics

#ifdef _DEBUG
void CNominaView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CNominaView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CNominaView message handlers

void CNominaView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Nómina");

	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Nombre"));
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Valor quincena", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Retención en la fuente", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Subsidio de transporte", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Pensión", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("EPS", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Parafiscales", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("ARP", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Otros", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.SetEdit(m_LCNomina.AddColumn("Neto empleado", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("Neto empresa", CListCtrlXP::tipocol_double);
	m_LCNomina.AddColumn("Reserva", CListCtrlXP::tipocol_double);

	m_LCNomina.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCNomina.Mensaje="No hay empleados";
	m_LCNomina.AutoSizeColumns();
	m_LCNomina.Init();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCNomina.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CNominaView::OnBnClickedOk()
{
	CQuery query("nomina");
	CMyTime tiempo;
	CString temp;

	if(!m_LCNomina.GetItemCount()) {
		SetErrorEx(&m_LCNomina, "Por lo menos ingrese un empleado", 2);
		return;
	}
	m_DTDesde.GetTime(tiempo);
	query["desde"]=tiempo.GetFormatoMysql();
	m_DTHasta.GetTime(tiempo);
	query["hasta"]= tiempo.GetFormatoMysql();
	query["observaciones"]=m_EObservaciones.Text;

	m_pConector->Query("START TRANSACTION;");
	if(m_szCurrentID.IsEmpty()) {

		m_pConector->Query(query.GetInsert());
		m_DTDesde.GetTime(tiempo);
		m_szCurrentID= tiempo.GetFormatoMysql();
	} else {
		m_pConector->Query(query.GetUpdate("desde='" + m_szCurrentID +"'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCNomina.GetItemCount(); i++) {
		
		CQuery empleados("empleado_nomina");
		empleados["nombre"]=m_LCNomina.GetItemText(i, 0);
		empleados["valor"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 1));
		empleados["retencion"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,2));
		empleados["transporte"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,3));
		empleados["iss"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,4));
		empleados["eps"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,5));
		empleados["parafiscales"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,6));
		empleados["ARP"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,7));
		empleados["otros"]= CEditFloat::GetNormal(m_LCNomina.GetItemText(i,8));
		empleados["neto"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,9));
		empleados["netoempresa"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,10));
		empleados["reserva"]=CEditFloat::GetNormal(m_LCNomina.GetItemText(i,11));

		if(m_LCNomina.GetItemData(i)) {

			temp.Format("id='%d'", m_LCNomina.GetItemData(i));
			m_pConector->Query(empleados.GetUpdate(temp));
		} else {
			empleados["nomina"]= m_szCurrentID;
			m_pConector->Query(empleados.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CNominaView::OnBnClickedCancel()
{
	Clean();
	m_szOldTime="";
	m_szCurrentID="";
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_DTDesde.SetFocus();
}

void CNominaView::Clean() {

	m_szCurrentID="";
	m_EObservaciones.Text="";
	CMyTime tiempo(true);
	m_DTHasta.SetTime(tiempo);
	COleDateTimeSpan span(15,0,0,0);
	tiempo-= span;
	m_DTDesde.SetTime(tiempo);
	m_LCNomina.DeleteAllItems();
}

LRESULT CNominaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_EMPTY:
			if(query.GetID()==query_nomina) {
				CMyTime tiempo(m_szOldTime);
				m_DTDesde.SetTime(tiempo);
				if(MessageBox("No se encontro la nómina en esa fecha.\n¿Desea agregar los empleados de la última nómina?", NULL, MB_YESNOCANCEL)==IDYES) {

					CQuery query("empleado_nomina");

					query+="nombre";
					query+="valor";
					query+="retencion";
					query+="transporte";

					m_pConector->Query(query.GetSelect("nomina=(SELECT MAX(nomina) FROM empleado_nomina)"), query_antigua, this);
				}
			}
			break;
		case QUERY_RESULT:
			if(query.GetID()==query_nomina) {

				m_szCurrentID= query["desde"];
				CMyTime tiempo(m_szCurrentID);
				m_DTDesde.SetTime(tiempo);
				tiempo.SetStringDateTime(query["hasta"]);
				m_DTHasta.SetTime(tiempo);
				m_EObservaciones.Text=query["observaciones"];

				CQuery empleados("empleado_nomina");
				
				empleados+="id";
				empleados+="nombre";
				empleados+="valor";
				empleados+="retencion";
				empleados+="transporte";
				empleados+="iss";
				empleados+="eps";
				empleados+="parafiscales";
				empleados+="ARP";
				empleados+="neto";
				empleados+="otros";
				empleados+="netoempresa";
				empleados+="reserva";
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
				m_pConector->Query(empleados.GetSelect("nomina='" + m_szCurrentID + "'"), query_empleados, this);
				m_LCNomina.Mensaje="Cargando nómina";
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_empleados) {

				int i= m_LCNomina.AddItem(query["nombre"]);
				m_LCNomina.SetItemText(i, 1, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCNomina.SetItemText(i,2,CEditFloat::GetFormatNumber(query["retencion"]));
				m_LCNomina.SetItemText(i,3,CEditFloat::GetFormatNumber(query["transporte"]));
				m_LCNomina.SetItemText(i,4,CEditFloat::GetFormatNumber(query["iss"]));
				m_LCNomina.SetItemText(i,5,CEditFloat::GetFormatNumber(query["eps"]));
				m_LCNomina.SetItemText(i,6,CEditFloat::GetFormatNumber(query["parafiscales"]));
				m_LCNomina.SetItemText(i,7,CEditFloat::GetFormatNumber(query["ARP"]));
				m_LCNomina.SetItemText(i,8,CEditFloat::GetFormatNumber(query["otros"]));
				m_LCNomina.SetItemText(i,9,CEditFloat::GetFormatNumber(query["neto"]));
				m_LCNomina.SetItemText(i,10,CEditFloat::GetFormatNumber(query["netoempresa"]));
				m_LCNomina.SetItemText(i,11,CEditFloat::GetFormatNumber(query["reserva"]));
				m_LCNomina.SetItemData(i, atoi(query["id"]));
			} else if(query.GetID()==query_antigua) {

				int i= m_LCNomina.AddItem(query["nombre"]);
				m_LCNomina.SetItemText(i, 1, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCNomina.SetItemText(i,2,CEditFloat::GetFormatNumber(query["retencion"]));
				m_LCNomina.SetItemText(i,3,CEditFloat::GetFormatNumber(query["transporte"]));

				NMITEMACTIVATE item;
				item.iItem= i;
				item.iSubItem= 1;
				LRESULT result;
				OnLvnEndEditLabelLNomina((NMHDR *)&item, &result);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_empleados) {
				m_LCNomina.AutoSizeColumns();
				m_LCNomina.Mensaje="No se encontraron resultados";
			}
			break;
	}
	return 0;
}

void CNominaView::OnNMKillfocusDdesde(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMyTime tiempo;
	m_DTDesde.GetTime(tiempo);
	CString temp=tiempo.GetFormatoMysql();
	if(temp.IsEmpty() || temp==m_szOldTime)
		return;
	m_szOldTime= temp;
	m_pConector->KillQuery(query_antigua, this);
	Clean();

	CQuery query("nomina");
	query+="desde";
	query+="hasta";
	query+="observaciones";

	m_pConector->Query(query.GetSelect("desde='" + m_szOldTime + "'"), query_nomina, this);

	*pResult = 0;
}

void CNominaView::OnLvnEndEditLabelLNomina(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	double total=0, salario=0, totalempresa=0;
	CString temp;

	if(item->iItem!=-1) {
		if(item->iSubItem==1) {
			totalempresa= total= salario=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 1)));
			total-=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 2)));
			totalempresa+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 3)));
			total+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 3)));

			// pension
			total-=salario*4/100;
			totalempresa+=salario*12/100;
			m_LCNomina.SetItemText(item->iItem, 4, CEditFloat::GetFormatNumber(salario*16/100));

			// eps
			total-=salario*4/100;
			totalempresa+=salario*8.5/100;
			m_LCNomina.SetItemText(item->iItem, 5, CEditFloat::GetFormatNumber(salario*12.5/100));

			// Parafiscales
			totalempresa+=salario*9/100;
			m_LCNomina.SetItemText(item->iItem, 6, CEditFloat::GetFormatNumber(salario*9/100));

			// ARP
			totalempresa+=salario*0.522/100;
			m_LCNomina.SetItemText(item->iItem, 7, CEditFloat::GetFormatNumber(salario*0.522/100));

			// otros
			totalempresa+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 8)));
			total+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 8)));

			// neto empleado
			m_LCNomina.SetItemText(item->iItem, 9, CEditFloat::GetFormatNumber(total));
			// neto empresa
			totalempresa+=salario*21.83/100;
			m_LCNomina.SetItemText(item->iItem, 10, CEditFloat::GetFormatNumber(totalempresa));
			m_LCNomina.SetItemText(item->iItem, 11, CEditFloat::GetFormatNumber(salario*21.83/100));
		} else if(item->iSubItem>1 && item->iSubItem<9) {

			totalempresa= total= salario=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 1)));
			total-=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 2)));
			totalempresa+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 3)));
			total+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 3)));

			// pension
			double porcentaje= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 4)))/16;
			total-=porcentaje*4;
			totalempresa+=porcentaje*12;

			// eps
			porcentaje= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 5)))/12.5;
			total-=porcentaje*4;
			totalempresa+=porcentaje*8.5;

			// Parafiscales
			totalempresa+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 6)));

			// ARP
			totalempresa+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 7)));

			// otros
			totalempresa+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 8)));
			total+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(item->iItem, 8)));

			// neto empleado
			m_LCNomina.SetItemText(item->iItem, 9, CEditFloat::GetFormatNumber(total));
			// neto empresa
			totalempresa+=salario*21.83/100;
			m_LCNomina.SetItemText(item->iItem, 10, CEditFloat::GetFormatNumber(totalempresa));
			m_LCNomina.SetItemText(item->iItem, 11, CEditFloat::GetFormatNumber(salario*21.83/100));
		}
				
	}
	*pResult=0;
}

void CNominaView::OnBnClickedBmenos()
{
	if(m_LCNomina.SelectedIndex==-1)
		return;
	if(m_LCNomina.GetItemData(m_LCNomina.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM empleado_nomina WHERE id='%d'", m_LCNomina.GetItemData(m_LCNomina.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCNomina.DeleteItem(m_LCNomina.SelectedIndex);
}

void CNominaView::OnBnClickedBmas()
{
	int pos= m_LCNomina.AddItem("Nuevo");
	m_LCNomina.EditCampo(0, pos);
}

void CNominaView::OnBnClickedBver()
{
	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, "SELECT desde,hasta,observaciones FROM nomina ORDER BY desde", "Seleccione una nomina");
	if(dlg) {
		CMyTime tiempo(dlg->GetSeleccion());
		m_szOldTime="";
		m_DTDesde.SetTime(tiempo);
		LRESULT resultado;
		OnNMKillfocusDdesde(NULL,&resultado);
		delete dlg;
	}
}

void CNominaView::OnDestroy()
{
	CMyTime tiempo;
	m_DTDesde.GetTime(tiempo);
	m_szOldTime=tiempo.GetFormatoMysql();
	CFormViewOrganizationExample17::OnDestroy();
}

void CNominaView::OnFilePrint() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\nomina.html"), m_pUsuario3->GetNombreCompleto());
}

void CNominaView::OnUpdateFilePrint(CCmdUI *pCmdUI) {

	pCmdUI->Enable(!m_szCurrentID.IsEmpty());
}

void CNominaView::OnFilePrintPreview() {

	OnPrepareToPrint();
	m_pHtmlPrint.OnPrintPreview(this, CApplicacion::GetAppPath("impresion\\nomina.html"), m_pUsuario3->GetNombreCompleto());
}

void CNominaView::OnPrepareToPrint() {

	CString temp;
	CMyTime tiempo;

	m_DTDesde.GetTime(tiempo);
	m_pHtmlPrint["$fechainicial"]=tiempo.GetFecha(true);
	m_DTHasta.GetTime(tiempo);
	m_pHtmlPrint["$fechafinal"]=tiempo.GetFecha(true);
	double quincena=0, retencion=0, transporte=0, pension=0, eps=0, neto=0,otros=0;

	for(int i=0; i<m_LCNomina.GetItemCount(); i++) {

		temp.Format("$nombre[%d]", i);
		m_pHtmlPrint[temp]=m_LCNomina.GetItemText(i, 0);
		temp.Format("$quincena[%d]", i);
		m_pHtmlPrint[temp]=m_LCNomina.GetItemText(i, 1);
		quincena+= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 1)));
		temp.Format("$retencion[%d]", i);
		m_pHtmlPrint[temp]=m_LCNomina.GetItemText(i, 2);
		retencion+= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 2)));
		temp.Format("$transporte[%d]", i);
		m_pHtmlPrint[temp]=m_LCNomina.GetItemText(i, 3);
		transporte+= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 3)));

		// pension
		temp.Format("$iss[%d]", i);
		double porcentaje= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 4)))/16;
		pension+=porcentaje*4;
		m_pHtmlPrint[temp]= CEditFloat::GetFormatNumber(porcentaje*4);
		
		// eps
		temp.Format("$eps[%d]", i);		
		porcentaje= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 5)))/12.5;
		eps+=porcentaje*4;
		m_pHtmlPrint[temp]=CEditFloat::GetFormatNumber(porcentaje*4);

		// otros
		temp.Format("$otros[%d]", i);
		otros+=atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 8)));
		m_pHtmlPrint[temp]=m_LCNomina.GetItemText(i, 8);
		
		temp.Format("$neto[%d]", i);
		m_pHtmlPrint[temp]=m_LCNomina.GetItemText(i, 9);
		neto+= atof(CEditFloat::GetNormal(m_LCNomina.GetItemText(i, 9)));
		temp.Format("$firma[%d]", i);
		m_pHtmlPrint[temp]="______________________";
	}

	for(int i=m_LCNomina.GetItemCount(); i<10; i++) {

		temp.Format("$nombre[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$quincena[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$retencion[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$transporte[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$iss[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$eps[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$otros[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$neto[%d]", i);
		m_pHtmlPrint[temp]="";
		temp.Format("$firma[%d]", i);
		m_pHtmlPrint[temp]="";
	}
	m_pHtmlPrint["$totalquincena"]=CEditFloat::GetFormatNumber(quincena);
	m_pHtmlPrint["$totalretencion"]=CEditFloat::GetFormatNumber(retencion);
	m_pHtmlPrint["$totaltransporte"]=CEditFloat::GetFormatNumber(transporte);
	m_pHtmlPrint["$totalpension"]=CEditFloat::GetFormatNumber(pension);
	m_pHtmlPrint["$totaleps"]=CEditFloat::GetFormatNumber(eps);
	m_pHtmlPrint["$totalotros"]=CEditFloat::GetFormatNumber(otros);
	m_pHtmlPrint["$totalneto"]=CEditFloat::GetFormatNumber(neto);	
}

void CNominaView::OnLvnKeydownLnomina(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CNominaView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CNominaView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CNominaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CNominaView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CNominaView::OnFileSendMailRange(UINT id) {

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

