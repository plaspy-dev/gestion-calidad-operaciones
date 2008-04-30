// ControlFotocopiasView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "ControlFotocopiasView.h"


// CControlFotocopiasView

IMPLEMENT_DYNCREATE(CControlFotocopiasView, CConectorFormView)

CControlFotocopiasView::CControlFotocopiasView()
	: CConectorFormView(CControlFotocopiasView::IDD)
{
	m_dwCurrentID=0;
}

CControlFotocopiasView::~CControlFotocopiasView()
{
}

void CControlFotocopiasView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ESOLICITANTE, m_ESolicitante);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_EPORDOCUMENTO, m_EPorDocumento);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LFOTOCOPIAS, m_LCFotocopiar);
}

BEGIN_MESSAGE_MAP(CControlFotocopiasView, CConectorFormView)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDOK, &CControlFotocopiasView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CControlFotocopiasView::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_LFOTOCOPIAS, &CControlFotocopiasView::OnNMDblclkLfotocopias)
	ON_NOTIFY(NM_RCLICK, IDC_LFOTOCOPIAS, &CControlFotocopiasView::OnNMRClickLfotocopias)
	ON_COMMAND(2000,OnEditar)
	ON_COMMAND(2001,OnEliminar)
END_MESSAGE_MAP()


// CControlFotocopiasView diagnostics

#ifdef _DEBUG
void CControlFotocopiasView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CControlFotocopiasView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CControlFotocopiasView message handlers

void CControlFotocopiasView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();

	GetDocument()->SetTitle("Control de fotocopias");

	m_LCFotocopiar.AddColumn("Solicitante");
	m_LCFotocopiar.AddColumn("Fecha", CListCtrlXP::tipocol_fechahora);
	m_LCFotocopiar.AddColumn("Contrato");
	m_LCFotocopiar.AddColumn("Fotocopias por documento", CListCtrlXP::tipocol_numero);
	m_LCFotocopiar.AddColumn("Fotocopias en total", CListCtrlXP::tipocol_numero);
	m_LCFotocopiar.AddColumn("Observaciones");

	m_LCFotocopiar.SetOrdenable();
	m_LCFotocopiar.AutoSizeColumns();

	m_LCFotocopiar.Mensaje="Cargando Fotocopias";
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	CQuery contratos("contratos");
	contratos["id"]="contratos.id";
	contratos["codigo"]="CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano)";
	m_pConector->Query(contratos.GetSelect("", "LEFT JOIN shared ON (shared.id=contratos.unidad) \
														LEFT JOIN entidades ON (entidades.id=contratos.cliente) "), query_contratos, this);

	CQuery query("control_fotocopias");

	query["id"]="id";
	query["solicitante"]="solicitante";
	query["fecha"]="fecha";
	query["contrato"]="contrato";
	query["numeropordocumento"]="numeropordocumento";
	query["total"]="total";
	query["observaciones"]="observaciones";

	m_pConector->Query(query.GetSelect("", "ORDER BY fecha DESC"), query_fotocopias, this);
	m_BAceptar.SetWindowText("&Agregar");	
}

void CControlFotocopiasView::OnDestroy()
{
	CConectorFormView::OnDestroy();
}

void CControlFotocopiasView::OnSize(UINT nType, int cx, int cy)
{
	CConectorFormView::OnSize(nType, cx, cy);
	if( ::IsWindow(m_LCFotocopiar)) {
		CRect rect;
		m_LCFotocopiar.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.bottom= cy-5;
		rect.right= cx-5;
		m_LCFotocopiar.MoveWindow(rect);
	}
}

void CControlFotocopiasView::OnBnClickedOk()
{
	CMyTime tiempo;
	CString temp;

	if(m_ESolicitante.Text.IsEmpty()) {
		SetErrorEx(&m_ESolicitante, "Debe ingresar un solicitante.", 2, "controlfotocopias");
		return;
	}
	if(m_CBContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato.", 2, "controlfotocopias");
		return;
	}
	if(m_ETotal.Text.IsEmpty()) {
		SetErrorEx(&m_ETotal, "Debe ingresar un total de fotocopias.", 2, "controlfotocopias");
		return;
	}
	CWaitCursor wait;

	CQuery query("control_fotocopias");

	query["solicitante"]=m_ESolicitante.Text;
	m_DTFecha.GetTime(tiempo);
	query["fecha"]=tiempo.GetFormatoMysql();
	temp.Format("%d", m_CBContrato.SelectedData);
	query["contrato"]=temp;
	query["numeropordocumento"]=m_EPorDocumento.Text;
	query["total"]=m_ETotal.Text;
	query["observaciones"]=m_EObservaciones.Text;
	
	int pos=-1;

	if(m_dwCurrentID) {
		temp.Format("id='%d'", m_dwCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
		for(int i=0; i<m_LCFotocopiar.GetItemCount(); i++) {
			if(m_LCFotocopiar.GetItemData(i)==m_dwCurrentID) {
				pos=i;
				break;
			}
		}
	} else {
		m_pConector->Query(query.GetInsert(), query_nueva, this);
		pos= m_LCFotocopiar.InsertItem(0, "");
	}
	m_LCFotocopiar.Items[pos][0]=m_ESolicitante.Text;
	m_LCFotocopiar.Items[pos][1]=tiempo.GetFecha();
	m_LCFotocopiar.Items[pos][2]=m_CBContrato.Text;
	m_LCFotocopiar.Items[pos][3]=m_EPorDocumento.Text;
	m_LCFotocopiar.Items[pos][4]=m_ETotal.Text;
	m_LCFotocopiar.Items[pos][5]=m_EObservaciones.Text;

	OnBnClickedCancel();
}

void CControlFotocopiasView::OnBnClickedCancel()
{
	m_ESolicitante.Text="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_CBContrato.Text="";
	m_EPorDocumento.Text="";
	m_ETotal.Text="";
	m_EObservaciones.Text="";
	m_dwCurrentID=0;
	m_BAceptar.SetWindowText("&Agregar");
	m_ESolicitante.SetFocus();
}

LRESULT CControlFotocopiasView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_fotocopias) {

				CWaitCursor wait;
				int pos= m_LCFotocopiar.AddItem(query["solicitante"]);
				CMyTime tiempo(query["fecha"]);
				m_LCFotocopiar.SetItemText(pos, 1, tiempo.GetFecha());
				int sel= m_CBContrato.SelectedIndex;
				m_CBContrato.SelectedData= atoi(query["contrato"]);
				if(m_CBContrato.SelectedIndex!=-1)
					m_LCFotocopiar.SetItemText(pos, 2, m_CBContrato.Text);
				m_CBContrato.SelectedIndex=sel;
				m_LCFotocopiar.SetItemText(pos, 3, query["numeropordocumento"]);
				m_LCFotocopiar.SetItemText(pos, 4, query["total"]);
				m_LCFotocopiar.SetItemText(pos, 5, query["observaciones"]);
				m_LCFotocopiar.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_nueva) {
				for(int i=0; i<m_LCFotocopiar.GetItemCount(); i++) {
					if(!m_LCFotocopiar.GetItemData(i)) {
						m_LCFotocopiar.SetItemData(i, atoi(query[0]));
						break;
					}
				}
			} else if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]),atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_fotocopias) {
				m_LCFotocopiar.AutoSizeColumns();
				m_LCFotocopiar.Mensaje="No se encontraron fotocopias";
			}
			break;
	}
	return 0;
}

void CControlFotocopiasView::OnEliminar() {

	if(m_LCFotocopiar.SelectedIndex==-1)
		return;

	if(m_LCFotocopiar.GetItemData(m_LCFotocopiar.SelectedIndex)) {

		CString temp;
		temp.Format("DELETE FROM control_fotocopias WHERE id='%d'", m_LCFotocopiar.GetItemData(m_LCFotocopiar.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCFotocopiar.DeleteItem(m_LCFotocopiar.SelectedIndex);
}

void CControlFotocopiasView::OnEditar() {
	
	if(m_LCFotocopiar.SelectedIndex==-1)
		return;

	int pos= m_LCFotocopiar.SelectedIndex;
	m_dwCurrentID= m_LCFotocopiar.GetItemData(pos);
	m_ESolicitante.Text= m_LCFotocopiar.GetItemText(pos, 0);
	CMyTime tiempo;
	tiempo.ParseDateTime(m_LCFotocopiar.GetItemText(pos, 1));
	m_DTFecha.SetTime(tiempo);
	m_CBContrato.Text= m_LCFotocopiar.GetItemText(pos, 2);
	m_EPorDocumento.Text= m_LCFotocopiar.GetItemText(pos, 3);
	m_ETotal.Text= m_LCFotocopiar.GetItemText(pos, 4);
	m_EObservaciones.Text= m_LCFotocopiar.GetItemText(pos, 5);
	
	m_BAceptar.SetWindowText("&Editar");
}

void CControlFotocopiasView::OnNMDblclkLfotocopias(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CControlFotocopiasView::OnNMRClickLfotocopias(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 2000, "&Editar");
	menu.AppendMenu(MF_STRING, 2001, "&Eliminar");

	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());

	*pResult = 0;
}
