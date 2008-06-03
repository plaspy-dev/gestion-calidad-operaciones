// CajaMenorView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "CajaMenorView.h"


// CCajaMenorView

IMPLEMENT_DYNCREATE(CCajaMenorView, CConectorFormView)

CCajaMenorView::CCajaMenorView()
	: CConectorFormView(CCajaMenorView::IDD)
{
	m_dwCurrentCaja=0;
}

CCajaMenorView::~CCajaMenorView()
{
}

void CCajaMenorView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ECODIGO, m_ECodigo);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_ECONCEPTO, m_EConcepto);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_LCAJAMENOR, m_LCCaja);
	DDX_Control(pDX, IDC_CTIPO, m_CBTipo);
}

BEGIN_MESSAGE_MAP(CCajaMenorView, CConectorFormView)
	ON_BN_CLICKED(IDOK, &CCajaMenorView::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCajaMenorView::OnBnClickedCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LCAJAMENOR, &CCajaMenorView::OnNMDblclkLcajamenor)
	ON_NOTIFY(NM_RCLICK, IDC_LCAJAMENOR, &CCajaMenorView::OnNMRClickLcajamenor)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
END_MESSAGE_MAP()


// CCajaMenorView diagnostics

#ifdef _DEBUG
void CCajaMenorView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCajaMenorView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCajaMenorView message handlers
void CCajaMenorView::OnInitialUpdate()
{
	AddAnchor(IDC_ECODIGO, TOP_LEFT);
	AddAnchor(IDC_EVALOR, TOP_LEFT);
	AddAnchor(IDC_ECONCEPTO, TOP_LEFT);
	AddAnchor(IDC_DFECHA, TOP_LEFT);
	AddAnchor(IDC_SCODIGO, TOP_LEFT);
	AddAnchor(IDC_SVALOR, TOP_LEFT);
	AddAnchor(IDC_SCONCEPTO, TOP_LEFT);
	AddAnchor(IDC_SFECHA, TOP_LEFT);
	AddAnchor(IDOK, TOP_LEFT);
	AddAnchor(IDCANCEL, TOP_LEFT);

	AddAnchor(IDC_LCAJAMENOR, TOP_LEFT, BOTTOM_RIGHT);

	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Caja menor");

	m_CBTipo.SetItemData(m_CBTipo.AddString("Débito"), 1);
	m_CBTipo.SetItemData(m_CBTipo.AddString("Crédito"), 2);
	
	m_EConcepto.InitMultiline();

	m_LCCaja.AddColumn("Fecha", CMyListCtrl::tipocol_fechahora);
	m_LCCaja.AddColumn("Código");
	m_LCCaja.AddColumn("Concepto");
	m_LCCaja.AddColumn("Débito", CListCtrlXP::tipocol_double);
	m_LCCaja.AddColumn("Crédito", CListCtrlXP::tipocol_double);
	m_LCCaja.AddColumn("Saldo", CListCtrlXP::tipocol_double);

	m_LCCaja.SetOrdenable(true);
	m_LCCaja.Mensaje="Cargando caja menor";


	CQuery query("caja_menor");

	query+="id";
	query+="fecha";
	query+="codigo";
	query+="concepto";
	query+="valor";

	m_pConector->Query(query.GetSelect("", "ORDER BY fecha ASC"), query_cajamenor, this);
}

void CCajaMenorView::OnBnClickedOk()
{

	CQuery query("caja_menor");
	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);

	if(m_EConcepto.Text.IsEmpty()) {
		SetErrorEx(&m_EConcepto, "Por favor ingrese un concepto", 2, "cajamenor");
		return;
	}
	if(atof(m_EValor.GetCleanNumero())==0) {
		SetErrorEx(&m_EValor, "Por favor ingrese un valor", 2, "cajamenor");
		return;
	}
	if(m_CBTipo.SelectedIndex==-1) {
		SetErrorEx(&m_CBTipo, "Por favor seleccione un tipo.", 2, "cajamenor");
		return;
	}

	query["fecha"]= tiempo.GetFormatoMysql();
	query["codigo"]= m_ECodigo.Text;
	query["concepto"]= m_EConcepto.Text;

	if(m_CBTipo.SelectedData==1)
		query["valor"]= m_EValor.GetCleanNumero();
	else query["valor"]= "-" + m_EValor.GetCleanNumero();

	int pos;
	if(m_dwCurrentCaja) {
		CString temp;
		temp.Format("id='%d'", m_dwCurrentCaja);
		for(int i=0; i<m_LCCaja.GetItemCount(); i++) {
			if(m_LCCaja.GetItemData(i)==m_dwCurrentCaja) {
				m_LCCaja.SetItemText(i, 0, tiempo.GetFecha());
				pos=i;
				break;
			}
		}
		m_pConector->Query(query.GetUpdate(temp));
	} else {
		pos=m_LCCaja.InsertItem(0,tiempo.GetFecha());
		m_pConector->Query(query.GetInsert(), query_insertar, this);
	}
	m_LCCaja.SetItemText(pos, 1, m_ECodigo.Text);
	m_LCCaja.SetItemText(pos, 2, m_EConcepto.Text);
	m_LCCaja.SetItemText(pos, 5, "");
	if(m_CBTipo.SelectedData==1) {
		m_LCCaja.SetItemText(pos, 3, m_EValor.Text);
		m_LCCaja.SetItemText(pos, 4, "");
		if(pos>0) 
			m_LCCaja.SetItemText(pos, 5, CEditFloat::GetFormatNumber(atof(m_EValor.GetCleanNumero())+atof(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos+1, 5)))));
		else m_LCCaja.SetItemText(pos, 5, m_EValor.Text);
	} else {
		m_LCCaja.SetItemText(pos, 3, "");
		m_LCCaja.SetItemText(pos, 4, m_EValor.Text);
		if(pos>0) 
			m_LCCaja.SetItemText(pos, 5, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos+1, 5)))-atof(m_EValor.GetCleanNumero())));
		else m_LCCaja.SetItemText(pos, 5, "-" + m_EValor.Text);
	}
	OnBnClickedCancel();
}

void CCajaMenorView::OnBnClickedCancel()
{
	m_dwCurrentCaja=0;
	m_ECodigo.Text="";
	m_EConcepto.Text="";
	m_EValor.Text="";
	m_CBTipo.Text="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);
	m_BAceptar.SetWindowText("Agregar");
	m_ECodigo.SetFocus();
}

LRESULT CCajaMenorView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_cajamenor) {

				CMyTime tiempo(query["fecha"]);
				int pos= m_LCCaja.InsertItem(0, tiempo.GetFecha());
				m_LCCaja.SetItemText(pos, 1, query["codigo"]);
				m_LCCaja.SetItemText(pos, 2, query["concepto"]);
				double valor= atof(query["valor"]);
				if(valor>0)
					m_LCCaja.SetItemText(pos, 3, CEditFloat::GetFormatNumber(query["valor"]));
				else m_LCCaja.SetItemText(pos, 4, CEditFloat::GetFormatNumber(abs(atof(query["valor"]))));
				if(m_LCCaja.GetItemCount()>1) 
					m_LCCaja.SetItemText(pos, 5, CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos+1, 5)))+valor));
				else m_LCCaja.SetItemText(pos, 5, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCCaja.SetItemData(pos, atoi(query["id"]));
			} else if(query.GetID()==query_insertar) {
				for(int i=0; i<m_LCCaja.GetItemCount(); i++) {
					if(!m_LCCaja.GetItemData(i)) {
						m_LCCaja.SetItemData(i, atoi(query[0]));
						break;
					}
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_cajamenor) {
				m_LCCaja.Mensaje="no hay caja menor";
				m_LCCaja.AutoSizeColumns();
			}
			break;
	}
	return 0;
}


void CCajaMenorView::OnNMDblclkLcajamenor(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CCajaMenorView::OnNMRClickLcajamenor(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem==-1)
		return;
	CNewMenu menu;
	menu.CreatePopupMenu();
	
	menu.AppendMenu(MF_STRING, 2000, "&Editar");
	menu.AppendMenu(MF_STRING, 2001, "Eliminar");
	
	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	*pResult = 0;
}

void CCajaMenorView::OnEditar() {

	if(m_LCCaja.SelectedIndex==-1)
		return;
	int pos= m_LCCaja.SelectedIndex;
	CMyTime tiempo;
	tiempo.ParseDateTime(m_LCCaja.GetItemText(pos, 0));
	m_DTFecha.SetTime(tiempo);
	m_ECodigo.Text= m_LCCaja.GetItemText(pos, 1);
	m_EConcepto.Text= m_LCCaja.GetItemText(pos, 2);
	if(m_LCCaja.GetItemText(pos, 3).IsEmpty()) {
		m_EValor.SetNumero(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos,4)));
		m_CBTipo.SelectedData=2;
	} else {
		m_EValor.SetNumero(CEditFloat::GetNormal(m_LCCaja.GetItemText(pos,3)));
		m_CBTipo.SelectedData=1;
	}
	m_dwCurrentCaja= m_LCCaja.GetItemData(pos);
	m_BAceptar.SetWindowText("Editar");
}

void CCajaMenorView::OnEliminar() {
	
	if(m_LCCaja.SelectedIndex==-1)
		return;

	if(m_LCCaja.GetItemData(m_LCCaja.SelectedIndex)) {

		CString temp;
		temp.Format("DELETE FROM caja_menor WHERE id='%d'", m_LCCaja.GetItemData(m_LCCaja.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCCaja.DeleteItem(m_LCCaja.SelectedIndex);
}
