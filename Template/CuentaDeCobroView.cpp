// CuentaDeCobroView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "CuentaDeCobroView.h"


// CCuentaDeCobroView

IMPLEMENT_DYNCREATE(CCuentaDeCobroView, CConectorFormView)

CCuentaDeCobroView::CCuentaDeCobroView()
	: CConectorFormView(CCuentaDeCobroView::IDD)
{

}

CCuentaDeCobroView::~CCuentaDeCobroView()
{
}

void CCuentaDeCobroView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EENTIDAD, m_EEntidad);
	DDX_Control(pDX, IDC_LCONCEPTO, m_LCConcepto);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDC_ESUBTOTAL, m_ESubtotal);
	DDX_Control(pDX, IDC_EIVA, m_EIVA);
	DDX_Control(pDX, IDC_ETOTAL, m_ETotal);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
}

BEGIN_MESSAGE_MAP(CCuentaDeCobroView, CConectorFormView)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CCuentaDeCobroView::OnEnKillfocusEnumero)
	ON_NOTIFY(NM_RCLICK, IDC_LCONCEPTO, &CCuentaDeCobroView::OnNMRClickLconcepto)
	ON_BN_CLICKED(IDC_BMAS, &CCuentaDeCobroView::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CCuentaDeCobroView::OnBnClickedBmenos)
	ON_BN_CLICKED(IDCANCEL, &CCuentaDeCobroView::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &CCuentaDeCobroView::OnBnClickedOk)
	ON_WM_DESTROY()
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_MESSAGE(WM_MYSQL,OnMySQLMessage)
	ON_MESSAGE(WM_LISTANOTIFICACIONEX, OnListaNotificacion)
END_MESSAGE_MAP()


// CCuentaDeCobroView diagnostics

#ifdef _DEBUG
void CCuentaDeCobroView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCuentaDeCobroView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCuentaDeCobroView message handlers

void CCuentaDeCobroView::OnInitialUpdate()
{
	CConectorFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Cuenta de cobro");
	m_EObservaciones.InitMultiline();
	m_EObservaciones.Mensaje="Observaciones";

	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCConcepto.SetEdit(m_LCConcepto.AddColumn("Concepto"));
	m_LCConcepto.SetEdit(m_LCConcepto.AddColumn("Valor", CListCtrlXP::tipocol_double), CListCtrlXP::tipocol_double);

	m_LCConcepto.Mensaje="No hay conceptos";
	m_LCConcepto.AutoSizeColumns();
	m_LCConcepto.SetImageList(&m_imageList2, LVSIL_SMALL);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CCuentaDeCobroView::OnEnKillfocusEnumero()
{
	CString temp= m_ENumero.Text;
	if(temp.IsEmpty() || temp==m_szCurrentNumero) 
		return;
	m_szCurrentNumero=temp;
	Clean();
	CQuery query("cuenta_de_cobro");

	query+="fecha";
	query+="entidad";
	query+="subtotal";
	query+="iva";
	query+="total";
	query+="observaciones";

	m_pConector->Query(query.GetSelect("id='" + temp + "'"), query_cuenta, this);
}

void CCuentaDeCobroView::Clean() {

	m_szCurrentID="";
	m_DTFecha.SetTime(CMyTime(true));
	m_EEntidad.Text="";
	m_LCConcepto.DeleteAllItems();
	m_EObservaciones.Text="";
	m_ESubtotal.Number="";
	m_EIVA.Number="";
	m_ETotal.Number="";
}

LRESULT CCuentaDeCobroView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);

	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text=m_szCurrentNumero=query[0];
			} else if(query.GetID()==query_cuenta) {

				m_szCurrentID=m_szCurrentNumero;
				m_DTFecha.SetTime(CMyTime(query["fecha"]));
				m_EEntidad.Text= query["entidad"];
				m_ESubtotal.Number= query["subtotal"];
				m_EIVA.Number= query["iva"];
				m_ETotal.Number= query["total"];
				m_EObservaciones.Text= query["observaciones"];

				m_LCConcepto.Mensaje="Cargando conceptos";

				CQuery items("cuenta_de_cobro_items");

				items+="id";
				items+="concepto";
				items+="valor";

				m_pConector->Query(items.GetSelect("factura='" + m_szCurrentID + "'"), query_conceptos, this);
			} else if(query.GetID()==query_conceptos) {

				int pos= m_LCConcepto.AddItem(query["concepto"]);
				m_LCConcepto.SetItemText(pos, 1, CEditFloat::GetFormatNumber(query["valor"]));
				m_LCConcepto.SetItemData(pos, atoi(query["id"]));
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_conceptos) {
				m_LCConcepto.AutoSizeColumns();
				m_LCConcepto.Mensaje="No hay conceptos";
			}
			break;
	}
	return 0;
}

void CCuentaDeCobroView::OnEditar() {

	if(m_LCConcepto.SelectedIndex==-1)
		return;
	m_LCConcepto.EditCampo(0, m_LCConcepto.SelectedIndex);
}

void CCuentaDeCobroView::OnEliminar() {

	OnBnClickedBmenos();
}

void CCuentaDeCobroView::OnNMRClickLconcepto(NMHDR *pNMHDR, LRESULT *pResult)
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

void CCuentaDeCobroView::OnBnClickedBmas()
{
	m_LCConcepto.EditCampo(0, m_LCConcepto.AddItem(""));
}

void CCuentaDeCobroView::OnBnClickedBmenos()
{
	if(m_LCConcepto.SelectedIndex==-1)
		return;
	if(m_LCConcepto.GetItemData(m_LCConcepto.SelectedIndex)) {

		if(!m_pUsuario3->CanDelete(this))
			return;

		CString temp;
		temp.Format("DELETE FROM cuenta_de_cobro_items WHERE id='%d'", m_LCConcepto.GetItemData(m_LCConcepto.SelectedIndex));
		m_pConector->Query(temp);
	}
	m_LCConcepto.DeleteItem(m_LCConcepto.SelectedIndex);
	OnListaNotificacion(MAKEWPARAM(0, 1),m_LCConcepto.GetDlgCtrlID());
}

void CCuentaDeCobroView::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM cuenta_de_cobro", query_numero, this);
}

void CCuentaDeCobroView::OnBnClickedOk()
{
	CQuery query("cuenta_de_cobro");
	CMyTime tiempo;
	CString temp;
	if(m_EEntidad.Text.IsEmpty()) {
		SetErrorEx(&m_EEntidad, "Por favor ingrese una entidad", 2, "facturas");
		return;
	}

	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	query["entidad"]= m_EEntidad.Text;
	query["subtotal"]= m_ESubtotal.Number;
	query["iva"]= m_EIVA.Number;
	query["total"]= m_ETotal.Number;
	query["observaciones"]= m_EObservaciones.Text;

	if(m_szCurrentID.IsEmpty()) {

		CStringArray valores;
		if(m_pConector->Find(query.GetInsert(), this, &valores)<1)
			return ;
		m_szCurrentID=valores[0];
	} else {
		temp.Format("id='%s'", m_szCurrentID);
		m_pConector->Query(query.GetUpdate(temp));
	}

	for(int i=0; i<m_LCConcepto.GetItemCount(); i++) {

		CQuery items("cuenta_de_cobro_items");
		items["concepto"]=m_LCConcepto.GetItemText(i, 0);
		items["valor"]=CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1));
		if(m_LCConcepto.GetItemData(i)) {
			temp.Format("id='%d'", m_LCConcepto.GetItemData(i));
			m_pConector->Query(items.GetUpdate(temp));
		} else {
			items["factura"]= m_szCurrentID;
			m_pConector->Query(items.GetInsert());
		}
	}
	OnBnClickedCancel();
}

void CCuentaDeCobroView::OnDestroy()
{
	m_ENumero.Text="";
	CConectorFormView::OnDestroy();
}

LRESULT CCuentaDeCobroView::OnListaNotificacion(WPARAM wParam, LPARAM lParam) {

	int col= LOWORD(wParam);
	int row= HIWORD(wParam);
	if(lParam==m_LCConcepto.GetDlgCtrlID()) {
		if(col==1) {
			double total=0;
			for(int i=0; i<m_LCConcepto.GetItemCount(); i++) 
				total+=atof(CEditFloat::GetNormal(m_LCConcepto.GetItemText(i, 1)));
			m_ESubtotal.Number=total;
			m_EIVA.Number= total*0.16;
			m_ETotal.Number= total*1.16;
		}
	}
	return 0;
}
