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
	DDX_Control(pDX, IDC_ERETEIVA, m_EReteIVA);
	DDX_Control(pDX, IDC_ERETEICA, m_EReteICA);
	DDX_Control(pDX, IDC_ERETENCION, m_ERetencion);
	DDX_Control(pDX, IDC_LPAGOS, m_LCPagos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
}


BEGIN_MESSAGE_MAP(CCuentaPorDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CCuentaPorDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCuentaPorDlg::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_EN_CHANGE(IDC_EVALOR, &CCuentaPorDlg::OnEnChangeEvalor)
	ON_EN_CHANGE(IDC_ERETEIVA, &CCuentaPorDlg::OnEnChangeEreteiva)
	ON_EN_CHANGE(IDC_ERETEICA, &CCuentaPorDlg::OnEnChangeEreteica)
	ON_EN_CHANGE(IDC_ERETENCION, &CCuentaPorDlg::OnEnChangeEretencion)
	ON_BN_CLICKED(IDC_BMAS, &CCuentaPorDlg::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CCuentaPorDlg::OnBnClickedBmenos)
	ON_NOTIFY(NM_DBLCLK, IDC_LPAGOS, &CCuentaPorDlg::OnNMDblclkLpagos)
	ON_NOTIFY(NM_RCLICK, IDC_LPAGOS, &CCuentaPorDlg::OnNMRClickLpagos)
END_MESSAGE_MAP()


// CCuentaPorDlg message handlers
BOOL CCuentaPorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_LCPagos.AddColumn("Fecha",CListCtrlXP::tipocol_fechahora);
	m_LCPagos.AddColumn("Cuenta");
	m_LCPagos.AddColumn("Cheque");
	m_LCPagos.AddColumn("Valor",CListCtrlXP::tipocol_double);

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
		query+="reteiva";
		query+="reteica";
		query+="retefuente";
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
	query["reteiva"]=m_EReteIVA.GetCleanNumero();
	query["reteica"]=m_EReteICA.GetCleanNumero();
	query["retefuente"]=m_ERetencion.GetCleanNumero();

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
				m_EReteIVA.SetNumero(query["reteiva"]);
				m_EReteICA.SetNumero(query["reteica"]);
				m_ERetencion.SetNumero(query["retefuente"]);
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
	double valor=atof(m_EValor.GetNumero());
	double iva= valor*0.16;
	m_EIVA.SetNumero(iva);
	m_ESaldo.SetNumero(iva+valor);
}

void CCuentaPorDlg::OnEnChangeEreteiva()
{
	
}

void CCuentaPorDlg::OnEnChangeEreteica()
{
	
}

void CCuentaPorDlg::OnEnChangeEretencion()
{
	double valor=atof(m_EValor.GetNumero());
	valor-=atof(m_EIVA.GetNumero());
	valor-=atof(m_ERetencion.GetNumero());
	m_ESaldo.SetNumero(valor);
}

void CCuentaPorDlg::OnBnClickedBmas()
{
		
}

void CCuentaPorDlg::OnBnClickedBmenos()
{
	if(m_LCPagos.SelectedIndex==-1)
		return;
	if(m_LCPagos.GetItemData(m_LCPagos.SelectedIndex)) {
		CString temp;
		DWORD_PTR id= m_LCPagos.GetItemData(m_LCPagos.SelectedIndex);
		temp.Format("DELETE FROM cheque WHERE id='%d'", id);
		m_pConector->Query(temp);
	}
	m_LCPagos.DeleteItem(m_LCPagos.SelectedIndex);
}

void CCuentaPorDlg::OnNMDblclkLpagos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);

	*pResult = 0;
}

void CCuentaPorDlg::OnNMRClickLpagos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);

	*pResult = 0;
}
