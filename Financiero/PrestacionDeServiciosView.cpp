// PrestacionDeServiciosView.cpp: archivo de implementación
//

#include "stdafx.h"
# include "../comun/comun.h"
#include "Financiero.h"
#include "PrestacionDeServiciosView.h"


// CPrestacionDeServiciosView

IMPLEMENT_DYNCREATE(CPrestacionDeServiciosView, CFormViewOrganizationExample17)

CPrestacionDeServiciosView::CPrestacionDeServiciosView()
	: CFormViewOrganizationExample17(CPrestacionDeServiciosView::IDD)
{
	m_pFormViewPrint=NULL;
}

CPrestacionDeServiciosView::~CPrestacionDeServiciosView()
{
	POSITION pos;
	DWORD_PTR key;
	CStringArray *valor;

	for (pos = m_pFactibilidad.GetStartPosition(); pos != NULL;)
	{
		m_pFactibilidad.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		delete valor;
	}

	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CPrestacionDeServiciosView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_BIR, m_BIr);
	DDX_Control(pDX, IDC_BFILTRO, m_BFiltrar);
	DDX_Control(pDX, IDC_LPRESTACION, m_LCPrestadores);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}

BEGIN_MESSAGE_MAP(CPrestacionDeServiciosView, CFormViewOrganizationExample17)
	ON_WM_DESTROY()
	ON_NOTIFY(NM_KILLFOCUS, IDC_DFECHA, &CPrestacionDeServiciosView::OnNMKillfocusDfecha)
	ON_BN_CLICKED(IDC_BFILTRO, &CPrestacionDeServiciosView::OnBnClickedBfiltro)
	ON_NOTIFY(NM_RCLICK, IDC_LPRESTACION, &CPrestacionDeServiciosView::OnNMRClickLprestacion)
	ON_BN_CLICKED(IDC_BMAS, &CPrestacionDeServiciosView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CPrestacionDeServiciosView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDOK, &CPrestacionDeServiciosView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CPrestacionDeServiciosView::OnBnClickedCancel)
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
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPRESTACION, &CPrestacionDeServiciosView::OnLvnKeydownLprestacion)
	ON_BN_CLICKED(IDC_BNUEVA, &CPrestacionDeServiciosView::OnBnClickedBnueva)
	ON_COMMAND(2001,OnBnClickedBmenos)
	ON_COMMAND(2000, OnEditar)
	ON_MESSAGE(WM_CHANGECONTRATOS, OnUpdateContratos)
	ON_NOTIFY(LVN_BEGINLABELEDIT, IDC_LPRESTACION, &CPrestacionDeServiciosView::OnLvnBeginlabeleditLprestacion)
END_MESSAGE_MAP()


// Diagnósticos de CPrestacionDeServiciosView

#ifdef _DEBUG
void CPrestacionDeServiciosView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CPrestacionDeServiciosView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// Controladores de mensajes de CPrestacionDeServiciosView

void CPrestacionDeServiciosView::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Prestación de servicios");
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltrar.SetBitmap(::GetIconoFiltro());

	m_LCPrestadores.SetEdit(m_LCPrestadores.AddColumn("Nombre"));
	m_LCPrestadores.SetCombo(m_LCPrestadores.AddColumn("Contrato"));
	CComboBoxXP* combo= m_LCPrestadores.SetCombo(m_LCPrestadores.AddColumn("Afectación"));
	combo->ModifyStyleEx(CBS_SORT, 0);
	m_LCPrestadores.SetEdit(m_LCPrestadores.AddColumn("Valor", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);
	m_LCPrestadores.SetOrdenable();
	
	m_LCPrestadores.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCPrestadores.Mensaje="No hay prestadores de servicio";
	m_LCPrestadores.AutoSizeColumns();
	m_LCPrestadores.Init();

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCPrestadores.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));

	m_DTFecha.SetFormat("MM/yyyy");
	OnUpdateContratos(0,0);

	OnBnClickedCancel();
}

LRESULT CPrestacionDeServiciosView::OnUpdateContratos(WPARAM wParam, LPARAM lParam) {

	CComboBoxXP *combo= (CComboBoxXP *)m_LCPrestadores.GetControl(1);
	combo->ResetContent(false);
	combo->SetItemData(combo->AddString("Oficina central"), ( DWORD_PTR )m_pContratos.Add("Oficina central", 0));

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(LPAD(contratos.id,3,'0'),'-',shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	contratos["factibilidad"]="contratos.factibilidad";
	m_pConector->Query(contratos.GetSelect("contratos.estado IS NULL", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
											   LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);
	return 0;
}

void CPrestacionDeServiciosView::OnDestroy()
{
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	tiempo.SetDate(tiempo.GetYear(), tiempo.GetMonth(), 1);
	m_szOldTime=tiempo.GetFormatoMysql();
	CFormViewOrganizationExample17::OnDestroy();
}

void CPrestacionDeServiciosView::OnNMKillfocusDfecha(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	tiempo.SetDate(tiempo.GetYear(), tiempo.GetMonth(), 1);
	CString temp=tiempo.GetFormatoMysql();
	if(temp.IsEmpty() || temp==m_szOldTime)
		return;
	m_szOldTime= temp;
	m_pConector->KillQuery(query_antigua, this);
	Clean();

	CQuery query("prestacion_de_servicios");

	query+="fecha";
	query+="observaciones";

	m_pConector->Query(query.GetSelect("fecha='" + m_szOldTime + "'"), query_nomina, this);
	*pResult = 0;
}

void CPrestacionDeServiciosView::OnBnClickedBfiltro()
{
	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, "SELECT fecha,observaciones FROM prestacion_de_servicios ORDER BY fecha DESC", "Seleccione una fecha");
	if(dlg) {
		CMyTime tiempo(dlg->GetSeleccion());
		m_szOldTime="";
		m_DTFecha.SetTime(tiempo);
		LRESULT resultado;
		OnNMKillfocusDfecha(NULL,&resultado);
		delete dlg;
	}
}

void CPrestacionDeServiciosView::OnNMRClickLprestacion(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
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

void CPrestacionDeServiciosView::OnBnClickedBmas()
{
	int pos= m_LCPrestadores.AddItem("Nuevo");
	m_LCPrestadores.EditCampo(0, pos);
}

void CPrestacionDeServiciosView::OnEditar() {

	if(m_LCPrestadores.SelectedIndex==-1)
		return;
	m_LCPrestadores.EditCampo(0, m_LCPrestadores.SelectedIndex);
}

void CPrestacionDeServiciosView::OnBnClickedBmenos()
{
	if(m_LCPrestadores.SelectedIndex==-1)
		return;
	if(m_LCPrestadores.GetItemData(m_LCPrestadores.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		temp.Format("DELETE FROM prestacion_de_servicios_prestadores WHERE id='%d'", m_LCPrestadores.GetItemData(m_LCPrestadores.SelectedIndex));
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
	}
	m_LCPrestadores.DeleteItem(m_LCPrestadores.SelectedIndex);
}

void CPrestacionDeServiciosView::OnBnClickedOk()
{
	if(m_LCPrestadores.GetItemCount()==0) {

		SetError("Por favor agregue un prestador de servicios", &m_BMas, 2);
		return;
	}

	for(int i=0; i<m_LCPrestadores.GetItemCount(); i++) {

		if(m_LCPrestadores.GetItemText(i, 0).IsEmpty()) {
			SetError("Por favor ingrese un nombre", NULL, 2);
			m_LCPrestadores.EditCampo(0, i);
			return;
		}
		CComboBoxXP *combo=(CComboBoxXP *)m_LCPrestadores.GetControl(1);
		combo->Text= m_LCPrestadores.GetItemText(i, 1);
		if(combo->SelectedIndex==-1) {
			SetError("Por favor seleccione un contrato", NULL, 2);
			m_LCPrestadores.EditCampo(1, i);
			return;
		}

		combo=(CComboBoxXP *)m_LCPrestadores.GetControl(2);

		if(FillFactiblidad(i)) {
			
			combo->Text= m_LCPrestadores.GetItemText(i, 2);
			if(combo->SelectedIndex==-1) {
				SetError("Por favor seleccione un afectación.", NULL, 2);
				m_LCPrestadores.EditCampo(2, i);
				return;
			}
		} else {

			if(!m_LCPrestadores.GetItemText(i, 2).IsEmpty()) {
				SetError("Este contrato no tiene factiblidad.", NULL, 2);
				m_LCPrestadores.EditCampo(2, i);
				return;
			}
		}

		if(m_LCPrestadores.GetItemText(i, 3).IsEmpty()) {
			SetError("Por favor ingrese un valor", NULL, 2);
			m_LCPrestadores.EditCampo(3, i);
			return;
		}
	}


	CQuery query("prestacion_de_servicios");
	CMyTime tiempo;
	CString temp;

	m_DTFecha.GetTime(tiempo);

	query["observaciones"] = m_EObservaciones.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		tiempo.SetDate(tiempo.GetYear(), tiempo.GetMonth(), 1);
		m_szCurrentID= tiempo.GetFormatoMysql();
		query["fecha"]=m_szCurrentID;
		m_pConector->Query(query.GetInsert());
	} else {
		m_pConector->Query(query.GetUpdate("fecha='" + m_szCurrentID + "'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));
	for(int i=0; i<m_LCPrestadores.GetItemCount(); i++) {
		
		CQuery empleados("prestacion_de_servicios_prestadores");
		
		empleados["nombre"]=m_LCPrestadores.GetItemText(i, 0);
		CComboBoxXP *combo=(CComboBoxXP *)m_LCPrestadores.GetControl(1);
		combo->Text= m_LCPrestadores.GetItemText(i, 1);
		if(combo->SelectedIndex==-1) {
			// error
		}
		CMiscelaneosEx *info=(CMiscelaneosEx *)combo->SelectedData;
		temp.Format("%d", info->GetData());
		empleados["contrato"]=temp;
		empleados["afectacion"]= GetLeftString(m_LCPrestadores.GetItemText(i, 2), " ");
		empleados["valor"]= CEditFloat::GetNormal(m_LCPrestadores.GetItemText(i, 3));
		
		if(m_LCPrestadores.GetItemData(i)) {
			temp.Format("id='%d'", m_LCPrestadores.GetItemData(i));
			m_pConector->Query(empleados.GetUpdate(temp));
		} else {
			empleados["prestacion"]= m_szCurrentID;
			m_pConector->Query(empleados.GetInsert());
		}
	}
	m_pConector->Query("COMMIT;");
	OnBnClickedCancel();
}

void CPrestacionDeServiciosView::OnBnClickedCancel()
{
	Clean();
	m_szOldTime="";
	m_szCurrentID="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_DTFecha.SetFocus();
}

LRESULT CPrestacionDeServiciosView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_antigua) {
				
				int pos= m_LCPrestadores.AddItem(query["nombre"]);
				CComboBoxXP *combo=(CComboBoxXP *)m_LCPrestadores.GetControl(1);
				for(int i=0; i<combo->GetCount(); i++) {
					CMiscelaneosEx *info= (CMiscelaneosEx *)combo->GetItemData(i);
					if(info->GetData()==atoi(query["contrato"])) {
						combo->SelectedIndex= pos;
						break;
					}
				}
				m_LCPrestadores.SetItemText(pos, 1, combo->Text);

				if(query["afectacion"].IsEmpty()) {
					m_LCPrestadores.SetItemText(pos, 2, "");
				} else if(FillFactiblidad(pos)) {

					combo=(CComboBoxXP *)m_LCPrestadores.GetControl(2);
					CString temp= query["afectacion"];
					combo->Text= temp;
					CString label;

					for(int i=0; i<combo->GetCount(); i++) {

						combo->GetLBText(i, label);
						label= GetLeftString(label, " ");
						if(label==temp) {
							combo->SelectedIndex= i;
							break;
						}
					}					
					m_LCPrestadores.SetItemText(pos, 2, combo->Text);
				} else {
					m_LCPrestadores.SetItemText(pos, 2, query["afectacion"]);
				}
				m_LCPrestadores.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["valor"]));

			} else if(query.GetID()==query_nomina) {
			
				m_szCurrentID= query["fecha"];
				m_EObservaciones.Text=query["observaciones"];

				m_LCPrestadores.Mensaje="Cargando prestadores de servicio";
				CQuery empleados("prestacion_de_servicios_prestadores"); 

				empleados+="id";
				empleados+="nombre";
				empleados+="contrato";
				empleados+="afectacion";
				empleados+="valor";

				m_pConector->Query(empleados.GetSelect("prestacion='" + m_szCurrentID + "' ORDER BY nombre"), query_empleados, this);
				SetModificacion(m_szCurrentID);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));
			} else if(query.GetID()==query_empleados) {

				int pos= m_LCPrestadores.AddItem(query["nombre"]);
				CComboBoxXP *combo=(CComboBoxXP *)m_LCPrestadores.GetControl(1);
				for(int i=0; i<combo->GetCount(); i++) {
					CMiscelaneosEx *info= (CMiscelaneosEx *)combo->GetItemData(i);
					if(info->GetData()==atoi(query["contrato"])) {
						combo->SelectedIndex= i;
						break;
					}
				}
				m_LCPrestadores.SetItemText(pos, 1, combo->Text);

				if(query["afectacion"].IsEmpty()) {
					m_LCPrestadores.SetItemText(pos, 2, "");
				} else if(FillFactiblidad(pos)) {

					combo=(CComboBoxXP *)m_LCPrestadores.GetControl(2);
					CString temp= query["afectacion"];
					combo->Text= temp;
					CString label;

					for(int i=0; i<combo->GetCount(); i++) {

						combo->GetLBText(i, label);
						label= GetLeftString(label, " ");
						if(label==temp) {
							combo->SelectedIndex= i;
							break;
						}
					}					
					m_LCPrestadores.SetItemText(pos, 2, combo->Text);
				} else {
					m_LCPrestadores.SetItemText(pos, 2, query["afectacion"]);
				}
				m_LCPrestadores.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCPrestadores.SetItemData(pos, atoi(query["id"]));

			} else if(query.GetID()==query_contratos) {
				CComboBoxXP *combo=(CComboBoxXP *)m_LCPrestadores.GetControl(1);
				combo->SetItemData(combo->AddString(query["codigo"]), (DWORD_PTR)m_pContratos.Add(query["codigo"],atoi(query["id"]), query["factibilidad"]));
				if(!query["factibilidad"].IsEmpty()) {

					/*CQuery varios("costosprevios_factibilidad");

					varios+="codigo";
					varios+="numero";
					varios+="item";
					varios["contrato"]=query["id"];

					m_pConector->Query(varios.GetSelect("factibilidad='" + query["factibilidad"] + "'"), query_factibilidad, this);*/

					CQuery personal("recursos_humanos_factibilidad");
					personal+="codigo";
					personal+="numero";
					personal["item"]="nombre";
					personal["contrato"]=query["id"];
					m_pConector->Query(personal.GetSelect("factibilidad='" + query["factibilidad"] + "'"), query_factibilidad, this);

					/*varios.SetTabla("costos_varios_factibilidad");
					m_pConector->Query(varios.GetSelect("factibilidad='" + query["factibilidad"] + "'"), query_factibilidad, this);*/
				}
			} else if(query.GetID()==query_factibilidad) {

				CStringArray *valores= (CStringArray *)m_pFactibilidad[(void *)atoi(query["contrato"])];
				if(!valores) {
					valores= new CStringArray();
					m_pFactibilidad[(void *)atoi(query["contrato"])]= valores;
				}
				valores->Add(query["codigo"] + "." + query["numero"]+ " " + query["item"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_empleados || query.GetID()==query_antigua) {
				m_LCPrestadores.AutoSizeColumns();
				m_LCPrestadores.Mensaje="No se encontraron prestadores de servicio";
			}
			break;
	}
	return 0;
}

void CPrestacionDeServiciosView::Clean() {
	
	m_szCurrentID="";
	m_EObservaciones.Text="";
	m_LCPrestadores.DeleteAllItems();
}


void CPrestacionDeServiciosView::OnLvnKeydownLprestacion(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CPrestacionDeServiciosView::OnBnClickedBnueva()
{
	if(MessageBox("¿Desea agregar los prestadores del último periodo?", NULL, MB_YESNOCANCEL)==IDYES) {

		CQuery query("prestacion_de_servicios_prestadores");

		query+="nombre";
		query+="valor";
		query+="afectacion";
		query+="contrato";
		
		m_pConector->Query(query.GetSelect("prestacion=(SELECT MAX(fecha) FROM prestacion_de_servicios) ORDER BY nombre"), query_antigua, this);
	}
}

void CPrestacionDeServiciosView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CPrestacionDeServiciosView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CPrestacionDeServiciosView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CPrestacionDeServiciosView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CPrestacionDeServiciosView::OnFileSendMailRange(UINT id) {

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


BOOL CPrestacionDeServiciosView::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pFormViewPrint)
		delete m_pFormViewPrint;
	m_pFormViewPrint= new CCalidadPrint();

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

void CPrestacionDeServiciosView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CPrestacionDeServiciosView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CPrestacionDeServiciosView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}

bool CPrestacionDeServiciosView::FillFactiblidad(int fila) {

	CMiscelaneosEx *info= m_pContratos.Find(m_LCPrestadores.GetItemText(fila, 1));
	if(info) {
		CComboBoxXP *combo= (CComboBoxXP*) m_LCPrestadores.GetControl(2);
		combo->ResetContent(false);
		if(!info->GetExtra().IsEmpty()) { // tiene factibilidad
			CStringArray *valores= (CStringArray *)m_pFactibilidad[(void *)info->GetData()];
			if(valores) {
				for(int i=0; i<valores->GetCount(); i++) {
					combo->AddString(valores->GetAt(i));
				}
				return true;
			}
		}
		return false;
	}
	return false;
}

void CPrestacionDeServiciosView::OnLvnBeginlabeleditLprestacion(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMITEMACTIVATE *pDispInfo = (NMITEMACTIVATE *)pNMHDR;
	if(pDispInfo->iSubItem==2) {
		FillFactiblidad(pDispInfo->iItem);
	}
	*pResult = 0;
}
