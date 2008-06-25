// ProgramaAuditoriaDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "ProgramaAuditoriaDlg.h"


// CProgramaAuditoriaDlg dialog

IMPLEMENT_DYNAMIC(CProgramaAuditoriaDlg, CDialog)

CProgramaAuditoriaDlg::CProgramaAuditoriaDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CProgramaAuditoriaDlg::IDD, pParent)
{

}

CProgramaAuditoriaDlg::~CProgramaAuditoriaDlg()
{
}

void CProgramaAuditoriaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EPROGRAMA, m_EPrograma);
	DDX_Control(pDX, IDC_EMACROPROCESO, m_EMacroproceso);
	DDX_Control(pDX, IDC_EPROCESO, m_EProceso);
	DDX_Control(pDX, IDC_ENUMERALES, m_ENumerales);
	DDX_Control(pDX, IDC_EAUDITOR, m_EAuditor);
	DDX_Control(pDX, IDC_EAUDITADO, m_EAuditado);
	DDX_Control(pDX, IDC_EPROCEDIMIENTO, m_EProcedimiento);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
}


BEGIN_MESSAGE_MAP(CProgramaAuditoriaDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CProgramaAuditoriaDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CProgramaAuditoriaDlg message handlers

BOOL CProgramaAuditoriaDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_EPrograma.InitMultiline();
	m_EMacroproceso.InitMultiline();
	m_EProceso.InitMultiline();
	m_ENumerales.InitMultiline();
	m_EAuditor.InitMultiline();
	m_EAuditado.InitMultiline();
	m_EProcedimiento.InitMultiline();

	m_EPrograma.Text=m_szPrograma;
	m_EMacroproceso.Text=m_szMacroproceso;
	m_EProceso.Text= m_szProceso;
	m_ENumerales.Text= m_szNumerales;
	m_EAuditor.Text= m_szAuditor;
	m_EAuditado.Text= m_szAuditado;
	m_EProcedimiento.Text= m_szProcedimiento;
	return TRUE;
}

void CProgramaAuditoriaDlg::OnBnClickedOk()
{
	m_szPrograma=m_EPrograma.Text;
	m_szMacroproceso=m_EMacroproceso.Text;
	m_szProceso=m_EProceso.Text;
	m_szNumerales=m_ENumerales.Text;
	m_szAuditor=m_EAuditor.Text;
	m_szAuditado=m_EAuditado.Text;
	m_szProcedimiento=m_EProcedimiento.Text;
	OnOK();
}
