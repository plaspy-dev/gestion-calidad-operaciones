// CuentaPorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "CuentaPorDlg.h"


// CCuentaPorDlg dialog

IMPLEMENT_DYNAMIC(CCuentaPorDlg, CDialog)

CCuentaPorDlg::CCuentaPorDlg(CConector *conector, bool cobrar/*=true*/,const CString &id/*=""*/, CWnd* pParent /*=NULL*/)
	: CDialog(CCuentaPorDlg::IDD, pParent)
{
	m_pConector=conector;
	m_szID= id;
	m_bCobrar=cobrar;
}

CCuentaPorDlg::~CCuentaPorDlg()
{
}

void CCuentaPorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CCONTRATO, m_CBContrato);
	DDX_Control(pDX, IDC_ECONCEPTO, m_EConcepto);
	DDX_Control(pDX, IDC_EBENEFICIARIO, m_EBeneficiario);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_ESALDO, m_ESaldo);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EIVA, m_EIVA);
	DDX_Control(pDX, IDC_DVENCIMIENTO, m_DTVencimiento);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDOK, m_BAceptar);
}


BEGIN_MESSAGE_MAP(CCuentaPorDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CCuentaPorDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCuentaPorDlg::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_EN_CHANGE(IDC_EVALOR, &CCuentaPorDlg::OnEnChangeEvalor)
END_MESSAGE_MAP()


// CCuentaPorDlg message handlers
BOOL CCuentaPorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	if(m_bCobrar) {
		SetWindowText("Cuenta por cobrar");
	} else {
		SetWindowText("Cuenta por pagar");
	}

	m_pConector->Query("SELECT contratos.id AS id,CONCAT(shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano) AS codigo FROM contratos \
					   LEFT JOIN shared ON (shared.id=contratos.unidad) \
					   LEFT JOIN entidades ON (entidades.id=contratos.cliente)", query_contratos, this);

	if(m_szID.IsEmpty()) {
		
	} else {

		m_BAceptar.EnableWindow(false);
		CQuery query("cuenta");

		query+="contrato";
		query+="concepto";
		query+="beneficiario";
		query+="factura";
		query+="valor";
		query+="saldo";
		query+="iva";
		query+="fecha";
		query+="vencimiento";

		m_pConector->Query(query.GetSelect("id='" + m_szID + "'" ), query_cuenta, this);
	}
	return TRUE;
}

void CCuentaPorDlg::OnBnClickedOk()
{
	CQuery query("cuenta");
	CString temp;

	if(m_CBContrato.SelectedIndex!=-1)
		temp.Format("%d", m_CBContrato.SelectedData);
	else if(!m_CBContrato.Text.IsEmpty()) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "cuentasdlg");
		return;
	}
	query["contrato"]= temp;
	query["concepto"]= m_EConcepto.Text;
	if(m_EConcepto.Text.IsEmpty()) {
		SetErrorEx(&m_EConcepto, "Por favor ingrese un concepto", 2, "cuentasdlg");
		return ;
	}
	query["beneficiario"]= m_EBeneficiario.Text;
	if(m_EBeneficiario.Text.IsEmpty()) {
		SetErrorEx(&m_EBeneficiario, "Por favor ingrese un beneficiario", 2, "cuentasdlg");
		return ;
	}
	query["factura"]= m_ENumero.Text;
	query["valor"]= m_EValor.GetCleanNumero();
	if(atoi(m_EValor.GetCleanNumero())==0) {
		SetErrorEx(&m_EValor, "Por favor ingrese un valor", 2, "cuentasdlg");
		return ;
	}
	query["saldo"]= m_ESaldo.GetCleanNumero();
	query["iva"]= m_EIVA.GetCleanNumero();

	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	m_DTVencimiento.GetTime(tiempo);
	query["vencimiento"]= tiempo.GetFormatoMysql();

	if(m_szID.IsEmpty()) {
		query["tipo"]= m_bCobrar ? "1" : "0";
		m_pConector->Query(query.GetInsert());
	} else {
		m_pConector->Query(query.GetUpdate("id='" + m_szID +"'"));
	}
	OnOK();
}

void CCuentaPorDlg::OnBnClickedCancel()
{
	OnCancel();
}

LRESULT CCuentaPorDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_contratos) {
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), atoi(query["id"]));
			} else if(query.GetID()==query_cuenta) {

				m_CBContrato.SelectedData= atoi(query["contrato"]);
				m_EConcepto.Text= query["concepto"];
				m_EBeneficiario.Text = query["beneficiario"];
				m_ENumero.Text= query["factura"];
				m_EValor.SetNumero(query["valor"]);
				m_ESaldo.SetNumero(query["saldo"]);
				m_EIVA.SetNumero(query["iva"]);
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				tiempo.SetStringDateTime(query["vencimiento"]);
				m_DTVencimiento.SetTime(tiempo);
				m_BAceptar.EnableWindow(true);
			}
			break;
		case QUERY_END:
			break;
	}
	return 0;
}

void CCuentaPorDlg::OnEnChangeEvalor()
{
	double valor=atoi(m_EValor.GetNumero());
	valor= valor*0.16;
	m_EIVA.SetNumero(valor);
}
