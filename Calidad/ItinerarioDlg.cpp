// ItinerarioDlg.cpp : implementation file
//

#include "stdafx.h"
#include "calidad.h"
#include "ItinerarioDlg.h"


// CItinerarioDlg dialog

IMPLEMENT_DYNAMIC(CItinerarioDlg, CDialog)

CItinerarioDlg::CItinerarioDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CItinerarioDlg::IDD, pParent)
{
	m_dtInicio= CMyTime(true);
}

CItinerarioDlg::~CItinerarioDlg()
{
}

void CItinerarioDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DINICIO, m_DTInicio);
	DDX_Control(pDX, IDOK, m_EAceptar);
	DDX_Control(pDX, IDCANCEL, m_ECancelar);
	DDX_Control(pDX, IDC_ELUGAR, m_ELugar);
	DDX_Control(pDX, IDC_EACTIVIDAD, m_EActividad);
	DDX_Control(pDX, IDC_ETEMAS, m_ETemas);
	DDX_Control(pDX, IDC_EPARTICIPANTES, m_EParticipantes);
	DDX_Control(pDX, IDC_EAUDITOR, m_EAuditor);
	DDX_Control(pDX, IDC_EDURACION, m_EDuracion);
}


BEGIN_MESSAGE_MAP(CItinerarioDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CItinerarioDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CItinerarioDlg message handlers

BOOL CItinerarioDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_EActividad.InitMultiline();
	m_ETemas.InitMultiline();
	m_EParticipantes.InitMultiline();

	m_DTInicio.SetFormat(CMyTime::GetFechaCortaFormat() + " " + CMyTime::GetHoraFormat());
	
	m_DTInicio.SetTime(m_dtInicio);
	m_ELugar.Text=m_szLugar;
	m_EActividad.Text=m_szActividad;
	m_ETemas.Text=m_szTemas;
	m_EParticipantes.Text=m_szParticipantes;
	m_EAuditor.Text=m_szAuditor;
	m_EDuracion.Text=m_szDuracion;

	return TRUE;
}

void CItinerarioDlg::OnBnClickedOk()
{
	m_DTInicio.GetTime(m_dtInicio);
	m_szLugar= m_ELugar.Text;
	m_szActividad= m_EActividad.Text;
	m_szTemas= m_ETemas.Text;
	m_szParticipantes= m_EParticipantes.Text;
	m_szAuditor= m_EAuditor.Text;
	m_szDuracion= m_EDuracion.Text;
	OnOK();
}
