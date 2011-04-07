// FechasDlg.cpp: archivo de implementación
//

#include "stdafx.h"
#include "Gerencia.h"
#include "FechasDlg.h"


// Cuadro de diálogo de CFechasDlg

IMPLEMENT_DYNAMIC(CFechasDlg, CDialog)

CFechasDlg::CFechasDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFechasDlg::IDD, pParent)
{

}

CFechasDlg::~CFechasDlg()
{
}

void CFechasDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DATETIMEPICKER1, m_DTDesde);
	DDX_Control(pDX, IDC_DATETIMEPICKER2, m_DTHasta);
}


BEGIN_MESSAGE_MAP(CFechasDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CFechasDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// Controladores de mensajes de CFechasDlg

void CFechasDlg::OnBnClickedOk()
{
	m_DTDesde.GetTime(m_dtDesde);
	m_DTHasta.GetTime(m_dtHasta);
	OnOK();
}

BOOL CFechasDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	m_dtHasta= CMyTime(true);
	m_dtDesde= m_dtHasta-COleDateTimeSpan(60,0,0,0);
	m_DTDesde.SetTime(m_dtDesde);
	return TRUE;
}
