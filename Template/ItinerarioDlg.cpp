// ItinerarioDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "ItinerarioDlg.h"


// CItinerarioDlg dialog

IMPLEMENT_DYNAMIC(CItinerarioDlg, CDialog)

CItinerarioDlg::CItinerarioDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CItinerarioDlg::IDD, pParent)
{
	m_dtInicio= CMyTime(true);
	m_dtFin = CMyTime(true);
}

CItinerarioDlg::~CItinerarioDlg()
{
}

void CItinerarioDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DINICIO, m_DTInicio);
	DDX_Control(pDX, IDC_DFIN, m_DTFin);
	DDX_Control(pDX, IDC_EAUDITOR, m_EAuditor);
	DDX_Control(pDX, IDC_EPROCESO, m_EProceso);
	DDX_Control(pDX, IDC_ERESPONSABLE, m_EResponsable);
	DDX_Control(pDX, IDC_EREQUISITO, m_ERequisito);
	DDX_Control(pDX, IDOK, m_EAceptar);
	DDX_Control(pDX, IDCANCEL, m_ECancelar);
}


BEGIN_MESSAGE_MAP(CItinerarioDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CItinerarioDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CItinerarioDlg message handlers

BOOL CItinerarioDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_DTInicio.SetFormat(CMyTime::GetFechaCortaFormat() + " " + CMyTime::GetHoraFormat());
	m_DTFin.SetFormat(CMyTime::GetFechaCortaFormat() + " " + CMyTime::GetHoraFormat());
	
	m_DTInicio.SetTime(m_dtInicio);
	m_DTFin.SetTime(m_dtFin);
	m_EAuditor.Text= m_szAuditor;
	m_EProceso.Text= m_szProceso;
	m_EResponsable.Text= m_szResponsable;
	m_ERequisito.Text= m_szRequisito;
	return TRUE;
}

void CItinerarioDlg::OnBnClickedOk()
{
	m_DTInicio.GetTime(m_dtInicio);
	m_DTFin.GetTime(m_dtFin);
	m_szAuditor= m_EAuditor.Text;
	m_szProceso= m_EProceso.Text;
	m_szResponsable= m_EResponsable.Text;
	m_szRequisito= m_ERequisito.Text;
	OnOK();
}
