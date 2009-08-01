// EditarAgendaDlg.cpp : implementation file
//

#include "stdafx.h"
#include "calidadcomun.h"
#include "EditarAgendaDlg.h"


// CEditarAgendaDlg dialog

IMPLEMENT_DYNAMIC(CEditarAgendaDlg, CDialog)

CEditarAgendaDlg::CEditarAgendaDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CEditarAgendaDlg::IDD, pParent)
{
	m_dtInicio.m_status= COleDateTime::error;
	m_dtTerminacion.m_status= COleDateTime::error;
}

CEditarAgendaDlg::~CEditarAgendaDlg()
{
}

void CEditarAgendaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EACTIVIDADES, m_EActividades);
	DDX_Control(pDX, IDC_DINICION, m_DTInicio);
	DDX_Control(pDX, IDC_DTERMINACION, m_DTTerminacion);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
}


BEGIN_MESSAGE_MAP(CEditarAgendaDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CEditarAgendaDlg::OnBnClickedOk)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DINICION, &CEditarAgendaDlg::OnDtnDatetimechangeDinicion)
END_MESSAGE_MAP()


// CEditarAgendaDlg message handlers

BOOL CEditarAgendaDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	m_EActividades.InitMultiline();
	m_EActividades.Text=m_szActividades;
	m_DTInicio.SetFormat("hh:mm tt");
	m_DTTerminacion.SetFormat("hh:mm tt");
	m_DTInicio.SetTime(m_dtInicio);
	m_DTTerminacion.SetTime(m_dtTerminacion);
	return TRUE;
}

void CEditarAgendaDlg::OnBnClickedOk()
{
	m_szActividades= m_EActividades.Text;
	m_DTInicio.GetTime(m_dtInicio);
	m_DTTerminacion.GetTime(m_dtTerminacion);
	m_dtInicio.SetTime(m_dtInicio.GetHour(), m_dtInicio.GetMinute(), 0);
	m_dtTerminacion.SetTime(m_dtTerminacion.GetHour(), m_dtTerminacion.GetMinute(), 0);
	OnOK();
}

void CEditarAgendaDlg::OnDtnDatetimechangeDinicion(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	COleDateTime tiempo;
	m_DTInicio.GetTime(tiempo);
	tiempo+=COleDateTimeSpan(0,1,0,0);
	m_DTTerminacion.SetTime(tiempo);
	*pResult = 0;
}
