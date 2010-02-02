// EvaluacionDesempeno.cpp : implementation file
//

#include "stdafx.h"
#include "recursoshumanos.h"
#include "EvaluacionDesempeno.h"
# include "../comun/comun.h"

// CEvaluacionDesempeno

IMPLEMENT_DYNCREATE(CEvaluacionDesempeno, CConectorFormView)

CEvaluacionDesempeno::CEvaluacionDesempeno()
	: CConectorFormView(CEvaluacionDesempeno::IDD)
{
	m_pFormViewPrint=NULL;
}

CEvaluacionDesempeno::~CEvaluacionDesempeno()
{
	if( m_pFormViewPrint) 
		delete m_pFormViewPrint;
}

void CEvaluacionDesempeno::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_ECARGO, m_ECargo);
	DDX_Control(pDX, IDC_EAREA, m_EArea);
	DDX_Control(pDX, IDC_EEVALUADOR, m_EEvaluador);
	DDX_Control(pDX, IDC_EPERIODO, m_EPeriodo);
	DDX_Control(pDX, IDC_CPRUEBA, m_CPrueba);
	DDX_Control(pDX, IDC_EPROYECTO, m_EProyecto);
	DDX_Control(pDX, IDC_LEVALUACION, m_LCEvaluacion);
	DDX_Control(pDX, IDC_EFORTALEZA, m_EFortalezas);
	DDX_Control(pDX, IDC_EOPORTUNIDADES, m_EOportunidades);
	DDX_Control(pDX, IDC_ECAPACITACION, m_ECapacitacion);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_CNOMBRE, m_CBNombre);
	DDX_Control(pDX, IDC_BUTTON1, m_BFiltro);
	DDX_Control(pDX, IDC_CAPROBADO, m_CAprobado);
	DDX_Control(pDX, IDC_BIR, m_BIr);
}

BEGIN_MESSAGE_MAP(CEvaluacionDesempeno, CConectorFormView)
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CEvaluacionDesempeno::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDOK, &CEvaluacionDesempeno::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CEvaluacionDesempeno::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BUTTON1, &CEvaluacionDesempeno::OnBnClickedButton1)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LEVALUACION, OnLvnEndEditLabelLEvaluacion)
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


// CEvaluacionDesempeno diagnostics

#ifdef _DEBUG
void CEvaluacionDesempeno::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CEvaluacionDesempeno::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CEvaluacionDesempeno message handlers

void CEvaluacionDesempeno::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Evaluación de desempeño");
	m_BIr.SetBitmap(::GetFlechaIr());
	m_BFiltro.SetBitmap(::GetIconoFiltro());

	m_EFortalezas.InitMultiline();
	m_EOportunidades.InitMultiline();
	m_ECapacitacion.InitMultiline();
	m_EObservaciones.InitMultiline();

	m_LCEvaluacion.AddColumn("Aspectos a evaluar");
	m_LCEvaluacion.AddColumn("Peso", CListCtrlXP::tipocol_numero);
	m_LCEvaluacion.SetEdit(m_LCEvaluacion.AddColumn("Valor", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCEvaluacion.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCEvaluacion.AutoSizeColumns();
	m_LCEvaluacion.Mensaje="No hay aspectos";
	m_LCEvaluacion.Init();

	m_CAprobado.EnableWindow(m_pUsuario3->IsAdmin(this));

	CQuery query("shared");
	query+="nombre";
	query+="descripcion";
	m_pConector->Query(query.GetSelect("nReservado=12 AND (szReservado IS NULL OR szReservado!=-1)"), query_aspectosevaluacion, this);

	m_pConector->Query("SELECT nombre FROM evaluacion_desempeno GROUP BY nombre" , query_nombres, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CEvaluacionDesempeno::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

void CEvaluacionDesempeno::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szOldNumero) 
		return;
	m_szOldNumero=temp;
	Clean();

	CQuery evaluacion("evaluacion_desempeno");

	evaluacion["nombre"]="evaluacion_desempeno.nombre";
	evaluacion["cargo"]="evaluacion_desempeno.cargo";
	evaluacion["area"]="evaluacion_desempeno.area";
	evaluacion["evaluador"]="evaluacion_desempeno.evaluador";
	evaluacion["periodo"]="evaluacion_desempeno.periodo";
	evaluacion["periododeprueba"]="evaluacion_desempeno.periododeprueba";
	evaluacion["proyectoasignado"]="evaluacion_desempeno.proyectoasignado";
	evaluacion["fortalezas"]="evaluacion_desempeno.fortalezas";
	evaluacion["oportunidades"]="evaluacion_desempeno.oportunidades";
	evaluacion["capacitacion"]="evaluacion_desempeno.capacitacion";
	evaluacion["observaciones"]="evaluacion_desempeno.observaciones";
	evaluacion["aprobado"]="evaluacion_desempeno.aprobado";

	if(m_pUsuario3->IsAdmin(this)) {
		m_pConector->Query(evaluacion.GetSelect("evaluacion_desempeno.id='" + temp + "'"),query_evaluacion, this);
	} else {
		CString join, condicion;
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=evaluacion_desempeno.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("evaluacion_desempeno.id='%s' AND modificaciones.usuario='%d' GROUP BY evaluacion_desempeno.id", temp, m_pUsuario3->GetID());
		m_pConector->Query(evaluacion.GetSelect(condicion, join),query_evaluacion, this);
	}
}

void CEvaluacionDesempeno::OnBnClickedOk()
{
	CQuery evaluacion("evaluacion_desempeno");
	CString temp;

	if(m_CBNombre.Text.IsEmpty()) {
		SetErrorEx(&m_CBNombre, "Debe ingresar un nombre", 2, "evualacion desempeño");
		return;
	}
	if(m_ECargo.Text.IsEmpty()) {
		SetErrorEx(&m_ECargo, "Debe ingresar un cargo", 2, "evualacion desempeño");
		return;
	}

	evaluacion["nombre"]=m_CBNombre.Text;
	evaluacion["cargo"]= m_ECargo.Text;
	evaluacion["area"]=m_EArea.Text;
	evaluacion["evaluador"]=m_EEvaluador.Text;
	evaluacion["periodo"]=m_EPeriodo.Text;
	temp.Format("%d", m_CPrueba.GetCheck());
	evaluacion["periododeprueba"]=temp;
	evaluacion["proyectoasignado"]=m_EProyecto.Text;
	evaluacion["fortalezas"]=m_EFortalezas.Text;
	evaluacion["oportunidades"]=m_EOportunidades.Text;
	evaluacion["capacitacion"]= m_ECapacitacion.Text;
	evaluacion["observaciones"]= m_EObservaciones.Text;
	temp.Format("%d", m_CAprobado.GetCheck());
	evaluacion["aprobado"]= temp;
	
	if(m_szCurrentID.IsEmpty()) {
		CStringArray valores;
		if(m_pConector->Find(evaluacion.GetInsert(), this, &valores)<1) {
			SetErrorEx(NULL, "Error conectando a la base de datos", 3, "evualacion desempeño");
			return;
		}
		m_szCurrentID= valores[0];
	} else {
		m_pConector->Query(evaluacion.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));
	
	for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) {
		CQuery evaluaciones("aspectosdesempeno");

		evaluaciones["aspecto"]= m_LCEvaluacion.GetItemText(i, 0);
		evaluaciones["peso"]= m_LCEvaluacion.GetItemText(i, 1);
		evaluaciones["valor"]= CEditFloat::GetNormal(m_LCEvaluacion.GetItemText(i, 2));

		if(m_LCEvaluacion.GetItemData(i)) {
			temp.Format("id='%d'", m_LCEvaluacion.GetItemData(i));
			m_pConector->Query(evaluaciones.GetUpdate(temp));
		} else {
			evaluaciones["evaluacion"]=m_szCurrentID;
			m_pConector->Query(evaluaciones.GetInsert());
		}
	}
	if(m_CBNombre.SelectedIndex==-1) 
		m_CBNombre.AddString(m_CBNombre.Text);
	OnBnClickedCancel();
}

void CEvaluacionDesempeno::OnBnClickedCancel()
{
	m_ENumero.Text="";
	m_szOldNumero="";
	m_szCurrentID="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM evaluacion_desempeno", query_numero, this);	
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	Clean();
}

void CEvaluacionDesempeno::Clean()
{
	m_szCurrentID="";
	m_CBNombre.Text="";
	m_ECargo.Text="";
	m_EArea.Text="";
	m_EEvaluador.Text="";
	m_EPeriodo.Text="";
	m_CPrueba.SetCheck(0);
	m_EProyecto.Text="";
	m_EFortalezas.Text="";
	m_EOportunidades.Text="";
	m_ECapacitacion.Text="";
	m_EObservaciones.Text="";

	m_LCEvaluacion.DeleteAllItems();
	for(int i=0;i<m_saAspectos.GetCount(); i++) {
		m_LCEvaluacion.SetItemText(m_LCEvaluacion.AddItem(m_saAspectos[i]), 1, m_saPesos[i]);
	}
}

LRESULT CEvaluacionDesempeno::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	CMySQLMessage query(lParam);
	
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text = m_szOldNumero= query[0];
			} else if(query.GetID()==query_evaluacion) {

				m_szCurrentID= m_szOldNumero;
				m_CBNombre.Text= query["nombre"];
				m_ECargo.Text= query["cargo"];
				m_EArea.Text= query["area"];
				m_EEvaluador.Text= query["evaluador"];
				m_EPeriodo.Text= query["periodo"];
				m_CPrueba.SetCheck(atoi(query["periododeprueba"]));
				m_EProyecto.Text= query["proyectoasignado"];
				m_EFortalezas.Text= query["fortalezas"];
				m_EOportunidades.Text= query["oportunidades"];
				m_ECapacitacion.Text= query["capacitacion"];
				m_EObservaciones.Text= query["observaciones"];
				m_CAprobado.SetCheck(atoi(query["aprobado"]));
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				CQuery evaluaciones("aspectosdesempeno");

				evaluaciones+="id";
				evaluaciones+="aspecto";
				evaluaciones+="peso";
				evaluaciones+="valor";

				m_pConector->Query(evaluaciones.GetSelect("evaluacion='" + m_szCurrentID + "'"), query_aspectos,this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_aspectos) {
				CString aspecto=query["aspecto"];
				int pos=-1;
				for(int i=0; i<m_LCEvaluacion.GetItemCount(); i++) {
					if(m_LCEvaluacion.GetItemText(i, 0)==aspecto) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCEvaluacion.AddItem(aspecto);
				m_LCEvaluacion.SetItemData(pos, atoi(query["id"]));
				m_LCEvaluacion.SetItemText(pos, 1, query["peso"]);
				m_LCEvaluacion.SetItemText(pos, 2, CEditFloat::GetFormatNumber(query["valor"]));
			} else if(query.GetID()==query_aspectosevaluacion) {
				m_saAspectos.Add(query["nombre"]);
				m_saPesos.Add(query["descripcion"]);
				m_LCEvaluacion.SetItemText(m_LCEvaluacion.AddItem(query["nombre"]), 1, query["descripcion"]);
			} else if(query.GetID()==query_nombres) {
				m_CBNombre.AddString(query[0]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_aspectos || query.GetID()==query_aspectosevaluacion) {
				if(query.GetID()==query_aspectosevaluacion) {
					m_saAspectos.Add("Total");
					m_saPesos.Add("");
					m_LCEvaluacion.AddItem("Total");
				}
				m_LCEvaluacion.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CEvaluacionDesempeno::OnBnClickedButton1()
{
	if(m_CBNombre.Text.IsEmpty()) {
		SetErrorEx(&m_CBNombre, "Por favor ingrese un nombre", 2, "evaluaciondesempeno");
		return ;
	}

	CQuery query("evaluacion_desempeno");

	query["Número"]="evaluacion_desempeno.id";
	query["Nombre"]="evaluacion_desempeno.nombre";
	query["Cargo"]="evaluacion_desempeno.cargo";
	query["Periodo"]="evaluacion_desempeno.periodo";


	CString join, condicion;

	if(m_pUsuario3->IsAdmin(this)) {
		condicion.Format("evaluacion_desempeno.nombre LIKE '%%%s%%'", m_CBNombre.Text);
	} else {
		join.Format("LEFT JOIN modificaciones ON (modificaciones.clase='%s' AND modificaciones.id=evaluacion_desempeno.id)", GetRuntimeClass()->m_lpszClassName);
		condicion.Format("modificaciones.usuario='%d' AND evaluacion_desempeno.nombre LIKE '%%%s%%' GROUP BY evaluacion_desempeno.id", m_pUsuario3->GetID(), m_CBNombre.Text);
	}

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect(condicion, join), "Nombre " + m_CBNombre.Text);
	if(dlg) {
		m_szOldNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
		delete dlg;
	}	
}

void CEvaluacionDesempeno::OnLvnEndEditLabelLEvaluacion(NMHDR *pNMHDR, LRESULT *pResult) {

	NMITEMACTIVATE *item= (NMITEMACTIVATE *)pNMHDR;
	int col= item->iSubItem;
	int row= item->iItem;
	
	if(item->iItem!=-1) {
		if(item->iSubItem==2) {
			CString temp;
			if(item->iItem!=m_LCEvaluacion.GetItemCount()-1) { // diferente al que tiene el total
				temp= CEditFloat::GetNormal(m_LCEvaluacion.GetItemText(item->iItem, item->iSubItem));
				if(atof(temp)>5) {
					SetErrorEx(NULL, "Por favor ingrese un valor menor o igual a 5", 2, "EvaluacionDesempeno");
					m_LCEvaluacion.SetItemText(item->iItem, item->iSubItem, "5");
					m_LCEvaluacion.EditCampo(item->iItem,item->iSubItem);
					return;
				}
			}
			double total=0;
			for(int i=0; i<m_LCEvaluacion.GetItemCount()-1; i++) 
				total+= atof(CEditFloat::GetNormal(m_LCEvaluacion.GetItemText(i, 2)))*atof(m_LCEvaluacion.GetItemText(i, 1));
			m_LCEvaluacion.SetItemText(m_LCEvaluacion.GetItemCount()-1, 2, CEditFloat::GetFormatNumber((double)total/100));
		}
	}

	*pResult=0;
}


void CEvaluacionDesempeno::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CEvaluacionDesempeno::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CEvaluacionDesempeno::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_pUsuario3->CanPrint(this) && !m_szCurrentID.IsEmpty());
}

void CEvaluacionDesempeno::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CEvaluacionDesempeno::OnFileSendMailRange(UINT id) {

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


BOOL CEvaluacionDesempeno::OnPreparePrinting(CPrintInfo* pInfo)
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

void CEvaluacionDesempeno::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnBeginPrinting(pDC, pInfo);
}

void CEvaluacionDesempeno::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnPrint(pDC, pInfo);
}

void CEvaluacionDesempeno::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pFormViewPrint->OnEndPrinting(pDC, pInfo);
	delete m_pFormViewPrint;
	m_pFormViewPrint= NULL;
}
