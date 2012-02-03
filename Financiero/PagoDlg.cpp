// PagoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "financiero.h"
#include "PagoDlg.h"
# include "RecibosDeCajaView.h"
# include "CuentaPorDlg.h"
// CPagoDlg dialog

IMPLEMENT_DYNAMIC(CPagoDlg, CDialog)

CPagoDlg::CPagoDlg(CConector *conector, CWnd* pParent /*=NULL*/)
	: CDialog(CPagoDlg::IDD, pParent)
{
	m_pConector= conector;
	m_dwCuenta=0;
	m_dValor=0;
	m_dtFecha= CMyTime(true);
	m_bCobrar=false;
	m_pUsuario3=NULL;
	m_dwContrato=0;
	m_dAmortizacion=0;
}

CPagoDlg::~CPagoDlg()
{
}

void CPagoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CCUENTA, m_CBCuenta);
	DDX_Control(pDX, IDC_ECHEQUE, m_ECheque);
	DDX_Control(pDX, IDC_EVALOR, m_EValor);
	DDX_Control(pDX, IDC_BIMPRIMIR, m_BImprimir);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_ECONSECUTIVO, m_EConsecutivo);
	DDX_Control(pDX, IDC_EPUC, m_ECodigoPUC);
}


BEGIN_MESSAGE_MAP(CPagoDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CPagoDlg::OnBnClickedOk)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BIMPRIMIR, &CPagoDlg::OnBnClickedBimprimir)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DFECHA, &CPagoDlg::OnDtnDatetimechangeDfecha)
END_MESSAGE_MAP()


// CPagoDlg message handlers

void CPagoDlg::OnBnClickedOk()
{
	if(atof(m_EValor.GetCleanNumero())<=0) {
		SetErrorEx(&m_EValor, "Por favor ingrese un valor", 2, "pagodlg");
		return;
	}
	if(m_CBCuenta.SelectedIndex==-1 && !m_CBCuenta.Text.IsEmpty()) {
		SetErrorEx(&m_CBCuenta, "Por favor seleccione una cuenta", 2, "pagodlg");
		return;
	}

	m_szConsecutivo = m_EConsecutivo.Text;
	m_szCheque= m_ECheque.Text;
	m_DTFecha.GetTime(m_dtFecha);
	m_dValor= atof(m_EValor.GetCleanNumero());
	m_dwCuenta= m_CBCuenta.SelectedData;
	m_szCuenta= m_CBCuenta.Text;
	m_szCodigoPUC= m_ECodigoPUC.Text;

	OnOK();
}

BOOL CPagoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_EConsecutivo.Text= m_szConsecutivo;
	m_ECheque.Text= m_szCheque;
	m_DTFecha.SetTime(m_dtFecha);
	m_EValor.SetNumero(m_dValor);
	m_CBCuenta.Text= m_szCuenta;
	m_ECodigoPUC.Text= m_szCodigoPUC;
	
	if(m_szCurrentID.IsEmpty())
		m_EValor.Number= m_szValorTotal;

	m_BImprimir.Enable= !m_szCurrentID.IsEmpty();

	OnDtnDatetimechangeDfecha(NULL, NULL);

	CQuery query("shared");
	query+="id";
	query+="nombre";
	query+="descripcion";
	m_pConector->Query(query.GetSelect("nReservado=7 AND (szReservado IS NULL OR szReservado!=-1)"), query_cuentas, this);

	return TRUE;
}

LRESULT CPagoDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	switch(wParam) {

		case QUERY_RESULT:
			if(query.GetID()==query_cuentas) {
				m_CBCuenta.SetItemData(m_CBCuenta.AddString(query["nombre"] + " - " + query["descripcion"]), atoi(query["id"]));
			} else if(query.GetID()==query_numero) {
				CMyTime tiempo;
				m_DTFecha.GetTime(tiempo);
				m_EConsecutivo.Text= query[0]+tiempo.GetCustomFormat("-MM-yy");
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_cuentas) {
				m_CBCuenta.Text= m_szCuenta;
				if(m_dwCuenta)
					m_CBCuenta.SelectedData= m_dwCuenta;
			}
			break;
	}
	return 0;
}

void CPagoDlg::OnPrepareToPrint() {

	CString temp;
	CMyTime tiempo;
	double dTotal= atof(m_szValorTotal);
	dTotal-=m_dAmortizacion;

	m_DTFecha.GetTime(tiempo);
	
	m_pHtmlPrint["$direccion"]="";
	m_pHtmlPrint["$nit"]= "";
	m_pHtmlPrint["$ano"]=tiempo.Format("%Y");
	m_pHtmlPrint["$mes"]=tiempo.Format("%m");
	m_pHtmlPrint["$dia"]=tiempo.Format("%d");
	m_pHtmlPrint["$fecha"]= tiempo.GetFecha();
	m_pHtmlPrint["$beneficiario"]=m_szBeneficiario;
	temp=CNumberClass::ToLetras(atof(m_EValor.Number));
	temp.MakeUpper();
	m_pHtmlPrint["$valorenletras"]=temp + " PESOS";
	m_pHtmlPrint["$valor"]=m_EValor.Text;
	m_pHtmlPrint["$numero"]=m_EConsecutivo.Text;
	m_pHtmlPrint["$puc"]=m_ECodigoPUC.Text;
	m_pHtmlPrint["$concepto"]=m_szConcepto;
	m_pHtmlPrint["$banco"]=m_CBCuenta.Text;
	m_pHtmlPrint["$cheque"]=m_ECheque.Text;
	
	double factoriva= dTotal ? atof(m_szIVATotal)/dTotal : 0;
	double factorretencion=dTotal ? atof(m_szRetencionTotal)/dTotal : 0;
	double factorica=dTotal ? atof(m_szReteICATotal)/dTotal : 0;
	double factorreteiva=dTotal ? atof(m_szReteIVATotal)/dTotal : 0;
	double factortotal=1+factoriva-factorretencion-factorica-factorreteiva; // 1.algo

	double valorbruto= atof(m_EValor.Number);
	double subtotal= valorbruto/factortotal;
	m_pHtmlPrint["$subtotal"]= CEditFloat::GetFormatNumber(subtotal);

	// + retefuente
	valorbruto+= dTotal ? atof(CEditFloat::GetNormal(m_EValor.Number))*atof(m_szRetencionTotal)/dTotal : 0;
	// + reteica
	valorbruto+=dTotal ? atof(CEditFloat::GetNormal(m_EValor.Number))*atof(m_szReteICATotal)/dTotal : 0;
	// + reteiva
	valorbruto+=dTotal ? atof(CEditFloat::GetNormal(m_EValor.Number))*atof(m_szReteIVATotal)/dTotal : 0;

	m_pHtmlPrint["$valorbruto"]= CEditFloat::GetFormatNumber(valorbruto);

	// este es el recibo de caja

	if(m_bCobrar) {

		double pagar= atof(m_EValor.Number);
		double total= dTotal+atof(m_szIVATotal)-atof(m_szReteICATotal)-atof(m_szRetencionTotal)-atof(m_szReteIVATotal);

		factoriva= total ? atof(m_szIVATotal)/total : 0;
		factorretencion=total ? atof(m_szRetencionTotal)/total : 0;
		factorica=total ? atof(m_szReteICATotal)/total : 0;
		factorreteiva=total ? atof(m_szReteIVATotal)/total : 0;

		double retencion= pagar*factorretencion;
		double iva= pagar*factoriva;
		double reteiva= pagar*factorreteiva;
		double reteica= pagar*factorica;

		m_pHtmlPrint["$contrato"]=m_szContrato;
		m_pHtmlPrint["$recibidode"]=m_szBeneficiario;

		m_pHtmlPrint["$total"]= m_EValor.Text;

		m_pHtmlPrint["$retefuente"]= CEditFloat::GetFormatNumber(retencion);
		m_pHtmlPrint["$reteica"]=CEditFloat::GetFormatNumber(reteica);
		m_pHtmlPrint["$reteiva"]=CEditFloat::GetFormatNumber(reteiva);

		temp= CEditFloat::GetFormatNumber(pagar+reteica+reteiva+retencion);

		m_pHtmlPrint["$cuenta[0]"]=m_CBCuenta.Text;
		m_pHtmlPrint["$debito[0]"]=m_bCobrar ? temp : "";
		m_pHtmlPrint["$credito[0]"]=m_bCobrar ? "" : temp;


		for(int i=1; i<10; i++) {
			temp.Format("$cuenta[%d]", i);
			m_pHtmlPrint[temp]="";
			temp.Format("$debito[%d]", i);
			m_pHtmlPrint[temp]="";
			temp.Format("$credito[%d]", i);
			m_pHtmlPrint[temp]="";
		}
	}

	m_pHtmlPrint["$IVA"]=CEditFloat::GetFormatNumber(atof(m_EValor.Number)*factoriva/factortotal);
	m_pHtmlPrint["$Retefuente"]= CEditFloat::GetFormatNumber(atof(m_EValor.Number)*factorretencion/factortotal);
	m_pHtmlPrint["$ReteICA"]=CEditFloat::GetFormatNumber(atof(m_EValor.Number)*factorica/factortotal);
	m_pHtmlPrint["$ReteIVA"]=CEditFloat::GetFormatNumber(atof(m_EValor.Number)*factorreteiva/factortotal);
}

void CPagoDlg::OnBnClickedBimprimir()
{
	OnPrepareToPrint();
	m_pHtmlPrint.SetFooter(" ");
	if(m_bCobrar) {
		m_pHtmlPrint.OnPrint(this, CRecibosDeCajaView::GetFile(m_dwContrato));
	} else {
		// 1 copia del cheque
		if(MessageBox("Por favor inserte el cheque en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
			return;
		m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\cheque.html"));
		// 2 copias del mismo
		if(MessageBox("Por favor inserte el comprobante de egreso en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
			return;
		m_pHtmlPrint.OnPrintDirect(this, CCuentaPorDlg::GetEgreso(m_dwContrato));
		if(MessageBox("Por favor inserte la copia del comprobante de egreso en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
			return;
		m_pHtmlPrint.OnPrintDirect(this, CCuentaPorDlg::GetEgreso(m_dwContrato));
	}
}

void CPagoDlg::OnDtnDatetimechangeDfecha(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	if(m_szCurrentID.IsEmpty()) {
		CMyTime tiempo;
		CString temp;
		m_DTFecha.GetTime(tiempo);

		if(m_bCobrar) {
			if(m_szConsorcio.IsEmpty())
				temp.Format("SELECT IFNULL(MAX(recibo_caja.consecutivo)+1,1) FROM recibo_caja LEFT JOIN contratos ON (recibo_caja.contrato=contratos.id) WHERE DATE_FORMAT(recibo_caja.fecha,'%%y%%m')='%s' AND contratos.consorcio IS NULL", tiempo.Format("%y%m"));
			else 
				temp.Format("SELECT IFNULL(MAX(recibo_caja.consecutivo)+1,1) FROM recibo_caja LEFT JOIN contratos ON (recibo_caja.contrato=contratos.id) WHERE DATE_FORMAT(recibo_caja.fecha,'%%y%%m')='%s' AND contratos.consorcio='%s'", tiempo.Format("%y%m"), m_szConsorcio.Trim());
		} else {
			temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM cheque WHERE debito IS NULL AND DATE_FORMAT(fecha,'%%y%%m')='%s'",tiempo.Format("%y%m"));
		}
		m_pConector->Query(temp, query_numero, this);
	}
	if(pResult)
		*pResult = 0;
}
