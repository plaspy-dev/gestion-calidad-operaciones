// PagoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "PagoDlg.h"


// CPagoDlg dialog

IMPLEMENT_DYNAMIC(CPagoDlg, CDialog)

CPagoDlg::CPagoDlg(CConector *conector, CWnd* pParent /*=NULL*/)
	: CDialog(CPagoDlg::IDD, pParent)
{
	m_pConector= conector;
}

CPagoDlg::~CPagoDlg()
{
}

void CPagoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CCUENTA, m_ECuenta);
	DDX_Control(pDX, IDC_ECHEQUE, m_ECheque);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
}


BEGIN_MESSAGE_MAP(CPagoDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CPagoDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CPagoDlg message handlers

void CPagoDlg::OnBnClickedOk()
{

	OnOK();
}

BOOL CPagoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	return TRUE;
}
