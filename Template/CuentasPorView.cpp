// CuentasPorView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "CuentasPorView.h"
# include "CuentaPorDlg.h"

# define IDC_TCUENTASPOR	1001

// CCuentasPorView

IMPLEMENT_DYNCREATE(CCuentasPorView, CConectorFormView)

CCuentasPorView::CCuentasPorView()
	: CConectorFormView(CCuentasPorView::IDD)
{

}

CCuentasPorView::~CCuentasPorView()
{
}

void CCuentasPorView::DoDataExchange(CDataExchange* pDX)
{
	CConectorFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCuentasPorView, CConectorFormView)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_NOTIFY(NM_DBLCLK, IDC_TCUENTASPOR, OnDbClickedArbol)
	ON_NOTIFY(NM_RCLICK, IDC_TCUENTASPOR, OnRClickArbol)
	ON_NOTIFY(TLN_ITEMEXPANDING, IDC_TCUENTASPOR, OnExpand)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_TCUENTASPOR, OnColumnClick)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_COMMAND(4200, OnCuentasPorPagar)
	ON_COMMAND(4201, OnCuentasPorCobrar)
END_MESSAGE_MAP()


// CCuentasPorView diagnostics

#ifdef _DEBUG
void CCuentasPorView::AssertValid() const
{
	CConectorFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCuentasPorView::Dump(CDumpContext& dc) const
{
	CConectorFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCuentasPorView message handlers

void CCuentasPorView::OnInitialUpdate()
{
	GetDocument()->SetTitle("Cuentas por cobrar y pagar");

	DWORD style= 0x50810000 | WS_VISIBLE;
	style&=~WS_BORDER;
	CRect rect;
	GetClientRect(rect);
	m_TLCorrespondencia.Create(style, rect, this,IDC_TCUENTASPOR);

	m_TLCorrespondencia.SetStyle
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

	AddAnchor(IDC_TCUENTASPOR, TOP_LEFT, BOTTOM_RIGHT);
	CConectorFormView::OnInitialUpdate();


	CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();

	POSITION pos= main->m_listControlBars.GetHeadPosition();
	for (int i=0;i < main->m_listControlBars.GetCount();i++)
	{
		CWnd *handle= (CWnd *)main->m_listControlBars.GetNext(pos);
		if(handle && handle->IsKindOf(RUNTIME_CLASS(CToolBarXP))) {
			m_wndPrincipal= (CToolBarXP *) handle;
			// main->DockControlBarLeftOf(&m_wndToolBar,(CToolBar *)handle);
			break;
		}
	}
}

void CCuentasPorView::OnDestroy()
{
	CConectorFormView::OnDestroy();
}


LRESULT CCuentasPorView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

void CCuentasPorView::OnDbClickedArbol( NMHDR* pNMHDR, LRESULT* pResult) {

}

void CCuentasPorView::OnRClickArbol( NMHDR* pNMHDR, LRESULT* pResult) {

}

void CCuentasPorView::OnExpand( NMHDR* pNMHDR, LRESULT* pResult) {

}

void CCuentasPorView::OnColumnClick( NMHDR* pNMHDR, LRESULT* pResult) {

}

void CCuentasPorView::OnFileNew() {

	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 4200, "Cuenta por pagar");
	menu.AppendMenu(MF_STRING, 4201, "Cuenta por cobrar");

	CRect rect;

	m_wndPrincipal->GetItemRect(0, rect);
	m_wndPrincipal->ClientToScreen(rect);

	m_wndPrincipal->SetButtonStyle (0, m_wndPrincipal->GetButtonStyle (0)|TBBS_INDETERMINATE);
	m_wndPrincipal->UpdateWindow();
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, rect.left, rect.bottom, this);
	m_wndPrincipal->SetButtonStyle(0, m_wndPrincipal->GetButtonStyle (0)&~TBBS_INDETERMINATE);
}

void CCuentasPorView::OnCuentasPorPagar() {
	
	CCuentaPorDlg dlg("", m_pConector);
	dlg.DoModal();
}

void CCuentasPorView::OnCuentasPorCobrar() {

	CCuentaPorDlg dlg("", m_pConector);
	dlg.DoModal();
}
