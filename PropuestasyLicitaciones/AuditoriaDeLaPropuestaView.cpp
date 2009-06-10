// AuditoriaDeLaPropuestaView.cpp : implementation file
//

#include "stdafx.h"
# include "PropuestasyLicitaciones.h"
#include "AuditoriaDeLaPropuestaView.h"
#import "libid:2DF8D04C-5BFA-101B-BDE5-00AA0044DE52" rename_namespace("Office"), named_guids
// #import "C:\Archivos de programa\Microsoft Office\Office\mso9.dll" rename_namespace("Office"), named_guids
using namespace Office;

#import "C:\\Program Files\\Common Files\\Microsoft Shared\\VBA\\VBA6\\VBE6EXT.OLB"
using namespace VBIDE;

#import "C:\\Program Files\\Microsoft Office\\OFFICE12\\EXCEL.EXE" \
	rename( "DialogBox", "ExcelDialogBox" ) \
	rename( "RGB", "ExcelRGB" ) \
	rename( "CopyFile", "ExcelCopyFile" ) \
	rename( "ReplaceText", "ExcelReplaceText" )

// CAuditoriaDeLaPropuestaView

IMPLEMENT_DYNCREATE(CAuditoriaDeLaPropuestaView, CConectorFormView)

CAuditoriaDeLaPropuestaView::CAuditoriaDeLaPropuestaView()
	: CConectorFormView(CAuditoriaDeLaPropuestaView::IDD)
{
}

CAuditoriaDeLaPropuestaView::~CAuditoriaDeLaPropuestaView()
{
}

void CAuditoriaDeLaPropuestaView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EAUDITORES, m_EAuditores);
	DDX_Control(pDX, IDC_EENTIDAD, m_EEntidad);
	DDX_Control(pDX, IDC_EPRESUPUESTO, m_EPresupuesto);
	DDX_Control(pDX, IDC_EMEDIO, m_EMedio);
	DDX_Control(pDX, IDC_CCLASE, m_CBClase);
	DDX_Control(pDX, IDC_EOBJETO, m_EObjeto);
	DDX_Control(pDX, IDC_DEAUDITORIA, m_DTEAuditoria);
	DDX_Control(pDX, IDC_DEPROPUESTA, m_DTEPropuesta);
	DDX_Control(pDX, IDC_LREQUISITOS, m_LCRequisitos);
	DDX_Control(pDX, IDC_BADD, m_BAgregar);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_EOBSERVACIONESADICIONALES, m_EObservacionesAdicionales);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
}

BEGIN_MESSAGE_MAP(CAuditoriaDeLaPropuestaView, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CAuditoriaDeLaPropuestaView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LREQUISITOS, &CAuditoriaDeLaPropuestaView::OnNMRClickLrequisitos)
	ON_BN_CLICKED(IDC_BADD, &CAuditoriaDeLaPropuestaView::OnBnClickedBadd)
	ON_BN_CLICKED(IDC_BMENOS, &CAuditoriaDeLaPropuestaView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDOK, &CAuditoriaDeLaPropuestaView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAuditoriaDeLaPropuestaView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnBnClickedBmenos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LREQUISITOS, &CAuditoriaDeLaPropuestaView::OnLvnKeydownLrequisitos)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSave)
END_MESSAGE_MAP()


// CAuditoriaDeLaPropuestaView diagnostics

#ifdef _DEBUG
void CAuditoriaDeLaPropuestaView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CAuditoriaDeLaPropuestaView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CAuditoriaDeLaPropuestaView message handlers

void CAuditoriaDeLaPropuestaView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Auditoría de la propuesta");
	m_EObjeto.InitMultiline();
	m_EObservaciones.InitMultiline();
	m_EObservacionesAdicionales.InitMultiline();
	m_EObservaciones.Mensaje="Sobre el cumplimiento de requisitos";
	
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);

	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Auditor responsable"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Código"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Requisitos"));
	m_LCRequisitos.SetEdit(m_LCRequisitos.AddColumn("Sí/No"));
	m_LCRequisitos.Mensaje="No hay requisitos";
	m_LCRequisitos.AutoSizeColumns();
	m_LCRequisitos.SetImageList(&m_imageList2, LVSIL_SMALL);
	
	CQuery query("shared");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("nReservado=21 AND (szReservado IS NULL OR szReservado!=-1)"), query_clases, this);
	m_pConector->Query(query.GetSelect("nReservado=24 AND (szReservado IS NULL OR szReservado!=-1)"), query_sharedrequisitos, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CAuditoriaDeLaPropuestaView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CAuditoriaDeLaPropuestaView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("verificacion_opciones_contratacion");

	query+="fecha";
	query+="valor";
	query+="clase";
	query+="objeto";
	query+="entidad";
	query+="medio";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_verificacion, this);

	CQuery auditoria("auditoria_propuesta");

	auditoria+="auditores";
	auditoria+="entregaauditoria";
	auditoria+="entregapropuesta";
	auditoria+="observaciones";
	auditoria+="observacionesa";

	m_pConector->Query(auditoria.GetSelect("id='" + temp + "'"), query_auditoria, this);
}

void CAuditoriaDeLaPropuestaView::Clean() {

	CMyTime tiempo(true);
	m_szCurrentID="";
	m_DTFecha.SetTime(tiempo);
	m_EAuditores.Text="";
	m_EEntidad.Text="";
	m_EPresupuesto.Text="";
	m_EMedio.Text="";
	m_CBClase.Text="";
	m_EObjeto.Text="";
	tiempo.m_status= COleDateTime::error;
	m_DTEAuditoria.SetTime(tiempo);
	m_DTEPropuesta.SetTime(tiempo);
	m_LCRequisitos.DeleteAllItems();
	for(int i=0; i<m_saRequisitos.GetCount(); i++)
		m_LCRequisitos.SetItemText(m_LCRequisitos.AddItem(""), 2, m_saRequisitos[i]);
	m_EObservaciones.Text="";
	m_EObservacionesAdicionales.Text="";
}

LRESULT CAuditoriaDeLaPropuestaView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_clases) {
				m_CBClase.SetItemData(m_CBClase.AddString(query["nombre"]), atoi(query["id"]));
			} else if(query.GetID()==query_verificacion) {
				
				m_szCurrentID= m_szCurrentNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EPresupuesto.Number =query["valor"];
				m_CBClase.SelectedData=atoi(query["clase"]);
				m_EObjeto.Text=query["objeto"];
				m_EEntidad.Text=query["entidad"];
				m_EMedio.Text=query["medio"];
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

			} else if(query.GetID()==query_auditoria) {

				m_EAuditores.Text=query["auditores"];
				m_DTEAuditoria.SetTime(CMyTime(query["entregaauditoria"]));
				m_DTEPropuesta.SetTime(CMyTime(query["entregapropuesta"]));
				m_EObservaciones.Text=query["observaciones"];
				m_EObservacionesAdicionales.Text=query["observacionesa"];

				m_LCRequisitos.Mensaje="Cargando requisitos";

				CString temp;
				temp.Format("auditoria_propuesta='%s'", m_szCurrentID);
				CQuery requisitos("requisito_auditoria_propuesta");
				requisitos+="id";
				requisitos+="auditor";
				requisitos+="codigo";
				requisitos+="requisitos";
				requisitos+="sino";
				
				m_pConector->Query(requisitos.GetSelect(temp), query_requisitos, this);

				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_requisitos) {

				int pos= -1;
				for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {
					if(m_LCRequisitos.GetItemText(i, 2)==query["requisitos"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCRequisitos.AddItem("");
				m_LCRequisitos.SetItemText(pos, 0, query["auditor"]);
				m_LCRequisitos.SetItemText(pos, 1, query["codigo"]);
				m_LCRequisitos.SetItemText(pos, 2, query["requisitos"]);
				m_LCRequisitos.SetItemText(pos, 3, query["sino"]);
				m_LCRequisitos.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_sharedrequisitos) {
				m_LCRequisitos.SetItemText(m_LCRequisitos.AddItem(""), 2, query["nombre"]);
				m_saRequisitos.Add(query["nombre"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_requisitos || query.GetID()==query_sharedrequisitos) {
				
				m_LCRequisitos.Mensaje="No hay requisitos";
				m_LCRequisitos.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CAuditoriaDeLaPropuestaView::OnNMRClickLrequisitos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		menu.AppendMenu(MF_STRING, 2000, "&Editar");
		menu.AppendMenu(MF_STRING, 2001, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CAuditoriaDeLaPropuestaView::OnBnClickedBadd()
{
	m_LCRequisitos.EditCampo(0, m_LCRequisitos.AddItem(""));
}

void CAuditoriaDeLaPropuestaView::OnBnClickedBmenos()
{
	if(m_LCRequisitos.SelectedIndex==-1)
		return;
	if(m_LCRequisitos.GetItemData(m_LCRequisitos.SelectedIndex)) {
		
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM requisito_auditoria_propuesta WHERE id='%d'", m_LCRequisitos.GetItemData(m_LCRequisitos.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCRequisitos.DeleteItem(m_LCRequisitos.SelectedIndex);
}

void CAuditoriaDeLaPropuestaView::OnBnClickedOk()
{
	CQuery query("verificacion_opciones_contratacion");
	CMyTime tiempo;
	CString temp;

	if(m_CBClase.SelectedIndex==-1) {
		SetErrorEx(&m_CBClase, "Por favor seleccione una clase", 2, "CVerificacionDeOpcionesDeContratacionView");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["valor"]= m_EPresupuesto.Number;
	temp.Format("%d", m_CBClase.SelectedData);
	query["clase"]= temp;
	query["objeto"]= m_EObjeto.Text;
	query["entidad"]= m_EEntidad.Text;
	query["medio"]= m_EMedio.Text;

	CQuery auditoria("auditoria_propuesta");

	auditoria["auditores"]= m_EAuditores.Text;
	m_DTEAuditoria.GetTime(tiempo);
	auditoria["entregaauditoria"]= tiempo.GetFormatoMysql();
	m_DTEPropuesta.GetTime(tiempo);
	auditoria["entregapropuesta"]= tiempo.GetFormatoMysql();
	auditoria["observaciones"]= m_EObservaciones.Text;
	auditoria["observacionesa"]= m_EObservacionesAdicionales.Text;
	
	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1)
			return ;
		m_szCurrentID=valores[0];
		m_pConector->Query(auditoria.GetInsert());
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		m_pConector->Query(auditoria.GetUpdate(temp));
	}

	m_pConector->Query(InsertModification(m_szCurrentID));

	for(int i=0; i<m_LCRequisitos.GetItemCount(); i++) {

		CQuery temporal("requisito_auditoria_propuesta");
		temporal["auditor"]= m_LCRequisitos.GetItemText(i, 0);
		temporal["codigo"]= m_LCRequisitos.GetItemText(i, 1);
		temporal["requisitos"]= m_LCRequisitos.GetItemText(i, 2);
		temporal["sino"]= m_LCRequisitos.GetItemText(i, 3);
		
		if(m_LCRequisitos.GetItemData(i)) {
			temp.Format("id='%d'", m_LCRequisitos.GetItemData(i));
			m_pConector->Query(temporal.GetUpdate(temp));
		} else {
			temporal["auditoria_propuesta"]= m_szCurrentID;
			m_pConector->Query(temporal.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CAuditoriaDeLaPropuestaView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM auditoria_propuesta", query_numero, this);
}

void CAuditoriaDeLaPropuestaView::OnEditar() {

	if(m_LCRequisitos.SelectedIndex==-1)
		return;
	m_LCRequisitos.EditCampo(0, m_LCRequisitos.SelectedIndex);
}

void CAuditoriaDeLaPropuestaView::OnLvnKeydownLrequisitos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

# include "BasicExcel.h"
using namespace YExcel;

inline void SetValor(BasicExcelWorksheet* sheet, const CString &valor, int row, int col, int tipo) {

	CString actual;
	switch(sheet->Cell(row, col)->Type()) {
		case BasicExcelCell::INT:
			actual.Format("%d", sheet->Cell(row, col)->GetInteger());
			break;
		case BasicExcelCell::DOUBLE:
			actual.Format("%lf", sheet->Cell(row, col)->GetDouble());
			break;
		default:
			actual = sheet->Cell(row, col)->GetString();
			break;
	}
	if(!actual.IsEmpty()) 
		SetValor(sheet, actual, row, col+1, sheet->Cell(row, col)->Type());
	switch(tipo) {
		case BasicExcelCell::INT:
			sheet->Cell(row, col)->SetInteger(atoi(valor));
			break;
		case BasicExcelCell::DOUBLE:
			sheet->Cell(row, col)->SetDouble(atof(valor));
			break;
		default:
			sheet->Cell(row, col)->SetString(valor);
			break;
	}
}

inline char *GetRange(int col, int row) {

	CString rango;
}

void CAuditoriaDeLaPropuestaView::OnFileSave() {

	CFileDialog dlg(false, "xls", GetDocument()->GetTitle() + ".xls", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Todos los archivos (*.*)|*.*||");
	if(dlg.DoModal()!=IDOK)
		return;

	CWaitCursor wait;

	COleVariant
		covTrue((short)TRUE),
		covFalse((short)FALSE),
		covOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	Excel::_ApplicationPtr pApplication;
	Excel::WorkbooksPtr pWorkBooks=NULL;
	Excel::_WorkbookPtr pBook=NULL;
	Excel::_WorksheetPtr	pSheet=NULL;

	if ( FAILED( pApplication.CreateInstance( _T("Excel.Application") ) ) )
	{
		MessageBox( "No se puede iniciar Microsoft Excel.", NULL, MB_ICONERROR);
		return;
	}

	DeleteFile(dlg.GetPathName());

	pWorkBooks= pApplication->GetWorkbooks();
	pBook= pWorkBooks->Add(); // uno nuevo

	pSheet= pBook->Worksheets->Item[1]; // primera hoja

	CWnd *item= GetWindow(GW_CHILD);
	CRect rect;
	CString text;
	int pos=0;
	int tipo= BasicExcelCell::STRING;
	CString rango;

	CPtrArray pHorizontales;

	while(item) {

		tipo= BasicExcelCell::STRING;
		if(item->IsKindOf(RUNTIME_CLASS(CButton))) { // es un boton

		} else if(item->IsKindOf(RUNTIME_CLASS(CListCtrl))) {
			
			pos++;
			pHorizontales.Add(NULL);
			pos++;
			pHorizontales.Add(NULL);
			CListCtrl *lista= (CListCtrl *)item;
			CHeaderCtrl *header=lista->GetHeaderCtrl();
			for(int i=0; i<header->GetItemCount(); i++) {

				char cadena[MAX_PATH];
				HDITEMA itemheader;
				itemheader.cchTextMax= MAX_PATH;
				itemheader.mask= HDI_TEXT;
				itemheader.pszText= cadena;
				header->GetItem(i, &itemheader);
				rango.Format("A%d", i+1);
				// pSheet->Range[pos+1][i+1]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= itemheader.pszText;
				pSheet->Range[rango.GetString()]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= itemheader.pszText;
				pSheet->Range[rango.GetString()]->Font->Bold = VARIANT_TRUE;
				// sheet->Cell(pos, i)->SetString(itemheader.pszText);
			}
			pHorizontales.Add(NULL);
			pos++;
			for(int i=0; i<lista->GetItemCount() ;i++) {
				for(int j=0; j<header->GetItemCount(); j++) {
					rango.Format("B%d", i+j+1);
					pSheet->Range[rango.GetString()]->Value[Excel::XlRangeValueDataType::xlRangeValueDefault]= lista->GetItemText(i, j).GetString();
					// sheet->Cell(pos, j)->SetString(lista->GetItemText(i, j));
				}
				pHorizontales.Add(NULL);
				pos++;
			}
		} else {
			TCHAR clase[MAX_PATH];
			if(GetClassName(*item, clase, MAX_PATH)) {
				CString szClase= clase;
				if(szClase=="Button" && item->GetStyle()&BS_GROUPBOX) { // es un group box
					item= item->GetWindow(GW_HWNDNEXT);
					continue;
				}
			}
			item->GetWindowRect(rect);
			if(item->IsKindOf(RUNTIME_CLASS(CEdit))) { // buscamos si es numerico
				if(item->GetRuntimeClass()==RUNTIME_CLASS(CEditFloat)) {
					text= ((CEditFloat *)item)->Number;
					tipo= BasicExcelCell::DOUBLE;
				} else if(item->GetStyle()&ES_NUMBER) { // es un entero
					tipo= BasicExcelCell::INT;
				}
			}
			if(tipo==BasicExcelCell::STRING || tipo==BasicExcelCell::INT)
				item->GetWindowText(text);
			if(item->IsKindOf(RUNTIME_CLASS(CDateTimeCtrl))) { // validamos el datetime a ver si tiene una fecha valida
				CMyTime tiempo;
				((CDateTimeCtrl *)item)->GetTime(tiempo);
				if(!tiempo.EsValido()) {
					text="";
				}
			}
			
			pos=-1;
			CPtrArray *ptr=NULL;
			for(int i=0; i<pHorizontales.GetCount(); i++) {
				CPtrArray *temp=(CPtrArray *)pHorizontales[i];
				if(temp) {
					for(int j=0; j<temp->GetCount(); j++) {
						CRect rect1;
						CWnd *itemrect= (CWnd *)temp->GetAt(j);
						itemrect->GetWindowRect(rect1);
						if(rect1.top<rect.CenterPoint().y && rect1.bottom>rect.CenterPoint().y) { // esta en el punto
							ptr= temp;
							pos= i; // lo encontramos
							break;
						}
					}
				}
				if(ptr)
					break;
			}
			int col=-1;
			if(!ptr) { // es nuevo
				ptr= new CPtrArray();
				ptr->Add(item);
				pos= pHorizontales.Add(ptr);
				col=0;
			} else { // toca reubicar a los elementos
				
				for(int i=0; i<ptr->GetCount(); i++) {
					CRect rect1;
					CWnd *itemrect= (CWnd *)ptr->GetAt(i);
					itemrect->GetWindowRect(rect1);

					if(rect.CenterPoint().x<rect1.CenterPoint().x) { // es menor
						col= i;
						ptr->InsertAt(i, item);
						break;
					}
				}
				if(col==-1)
					col= ptr->Add(item);
			}
			// SetValor(sheet, text, pos, col, tipo);
		}
		item= item->GetWindow(GW_HWNDNEXT);
	}
	for(int i=0; i<pHorizontales.GetCount(); i++) {
		CPtrArray *temp= (CPtrArray *)pHorizontales[i];
		if(temp)
			delete temp;
	}
	COleVariant archivo(dlg.GetPathName());
	if(FAILED(pBook->SaveAs(archivo, Excel::XlFileFormat::xlExcel8, covOptional, covOptional, covOptional, covOptional, Excel::XlSaveAsAccessMode::xlNoChange))) {
		
		pBook->Close( VARIANT_FALSE );
		pApplication->Quit( );
		MessageBox("No se puede crear el archivo '" + dlg.GetPathName() + "'.", NULL, MB_ICONERROR);
		return;
	}
	pBook->Close( VARIANT_FALSE );
	pApplication->Quit( );

	if(MyMessageBox("¿Desea ver el archivo '" + dlg.GetPathName() + "'", MB_YESNOCANCEL | MB_ICONQUESTION, "verarchivo")==IDYES) {

		ShellExecute(NULL, "open", dlg.GetPathName(), NULL, NULL, SW_NORMAL);
	}
}

void CAuditoriaDeLaPropuestaView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(true);
}
