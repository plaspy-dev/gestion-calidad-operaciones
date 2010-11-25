// NoConformidadesView.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "NoConformidadesView.h"
# include "../comun/comun.h"
# define IDC_TLISTADO 1542
// CNoConformidadesView

IMPLEMENT_DYNCREATE(CNoConformidadesView, CFormViewOrganizationExample17)

CNoConformidadesView::CNoConformidadesView()
	: CFormViewOrganizationExample17(CNoConformidadesView::IDD)
{
	SetParametros("RG-EB-MA-014","3","03/03/2010");
}

CNoConformidadesView::~CNoConformidadesView()
{
}

void CNoConformidadesView::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CNoConformidadesView, CFormViewOrganizationExample17)	
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_SIZE()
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
	ON_NOTIFY(NM_RCLICK, IDC_TLISTADO, OnRClickArbol)
	ON_COMMAND(2000, OnAbrir)
END_MESSAGE_MAP()


// CNoConformidadesView diagnostics

#ifdef _DEBUG
void CNoConformidadesView::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CNoConformidadesView::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CNoConformidadesView message handlers

void CNoConformidadesView::OnInitialUpdate()
{
	DWORD style= 0x50810000 | WS_VISIBLE;
	style&=~WS_BORDER;
	CRect rect;
	GetClientRect(rect);
	m_TLResultados.Create(style, rect, this,IDC_TLISTADO);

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
	GetDocument()->SetTitle("Consolidado de no conformidades");

	m_TLResultados.InsertColumn("Consecutivo/Acción", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Fuente/Responsable", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Proceso/Plazo", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Fecha/Cumplimiento", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Estado/Verificado por", TLF_DEFAULT_LEFT, 100);
	m_TLResultados.InsertColumn("Cierre", TLF_DEFAULT_LEFT, 100);

	m_TLResultados.AutosizeColumns();
	m_TLResultados.SetMessageLista("Cargando no conformidades");

	/*
		1.	Consecutivo                              1. Número
		2.	Fuente                                   2. Fuente
		3.	Fecha de cumplimiento                    3. Cumplimiento
		4.	Fecha final de ejecución                 4. Cierre a la No conformidad
		5.	Estado                                   5. Estado
		6.	Responsable                              6. Responsable 
		7.	Observaciones                            7. Manual 
		8.	Seguimiento                              8. Manual 
		9.	Fecha                                    9. Fecha
	*/

	CQuery noconformidades("accion");

	noconformidades["id"]="accion.id";
	noconformidades["tipo"]="tipo.nombre";
	noconformidades["fuente"]="shared.nombre";
	noconformidades["proceso"]="accion.proceso";
	noconformidades["fecha"]="accion.fecha";
	noconformidades["estado"]="IF(accion.estado=1, 'Abierta', 'Cerrada')";
	noconformidades["cierre"]="accion.cierre";

	m_pConector->Query(noconformidades.GetSelect("", "LEFT JOIN shared ON (shared.id=accion.fuente) LEFT JOIN shared AS tipo ON (tipo.id=accion.tipo)"),query_noconformidades, this);
}


LRESULT CNoConformidadesView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_noconformidades) {

				HTREELISTITEM item= m_TLResultados.InsertItem(query["id"] + " (" + query["tipo"] + ")");
				m_TLResultados.SetItemText(item, query["fuente"], 1);
				m_TLResultados.SetItemText(item, query["proceso"], 2);
				CMyTime fecha(query["fecha"]);
				m_TLResultados.SetItemText(item, fecha.GetFecha(), 3);
				m_TLResultados.SetItemText(item, query["estado"], 4);
				m_TLResultados.SetItemText(item, query["cierre"], 5);

				m_TLResultados.SetItemData(item, atoi(query["id"]));

				CQuery acciones("acciones");

				acciones+="accion";
				acciones+="szaccion";
				acciones+="responsable";
				acciones+="plazo";
				acciones+="cumplimiento";
				acciones+="verificadopor";

				m_pConector->Query(acciones.GetSelect("accion='" + query["id"] + "'"), query_acciones,this);
			} else if(query.GetID()==query_acciones) {

				HTREELISTITEM parent= m_TLResultados.GetRootItem();
				while(parent) {
					if(GetLeftString(m_TLResultados.GetItemText(parent, 0), " ")==query["accion"])
						break;
					parent= m_TLResultados.GetNextSiblingItem(parent);
				}
				if(parent) {
					HTREELISTITEM item= m_TLResultados.InsertItem(query["szaccion"], parent);
					m_TLResultados.SetItemText(item, query["responsable"], 1);
					m_TLResultados.SetItemText(item, query["plazo"], 2);
					m_TLResultados.SetItemText(item, query["cumplimiento"], 3);
					m_TLResultados.SetItemText(item, query["verificadopor"], 4);
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_noconformidades) {
				m_TLResultados.SetMessageLista("No se encontraron 'no conformidades'");
				m_TLResultados.AutosizeColumns();
			}
			break;
	}
	return 0;
}

void CNoConformidadesView::OnSize(UINT nType, int cx, int cy)
{
	CFormViewOrganizationExample17::OnSize(nType, cx, cy);
	if(::IsWindow(m_TLResultados)) 
		m_TLResultados.MoveWindow(5,5,cx-10,cy-10);
}


void CNoConformidadesView::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CNoConformidadesView::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CNoConformidadesView::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(!m_szCurrentID.IsEmpty());
}
void CNoConformidadesView::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CNoConformidadesView::OnFileSendMailRange(UINT id) {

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

void CNoConformidadesView::OnRClickArbol( NMHDR* pNMHDR, LRESULT* pResult) {

	LPNMTREELIST lpnmtl = ( LPNMTREELIST )pNMHDR;
	HTREELISTITEM  item = 	lpnmtl->pItem;

	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 2000, "&Ver");
	menu.AppendMenu(MF_SEPARATOR);

	m_TLResultados.GetMenuContextual(&menu);
	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	*pResult=0;
}

void CNoConformidadesView::OnAbrir() {

	HTREELISTITEM item= m_TLResultados.GetSelectedItem();
	if(item) {
		if(!m_TLResultados.GetItemData(item))
			item= m_TLResultados.GetParentItem(item);
		CString temp;
		temp.Format("%d", m_TLResultados.GetItemData(item));
		
		((CMDIFrameWndXP *)AfxGetMainWnd())->SendMessage(WM_TREENAVEGADOR, 100, (LPARAM)(const char *)"CAccionesPreventivasCalidadView");
		((CMDIFrameWndXP *)AfxGetMainWnd())->SendMessageBroadCast(WM_ACCIONESCORRECTIVAS, NULL, (LPARAM)(const char *)temp);
	}
}
