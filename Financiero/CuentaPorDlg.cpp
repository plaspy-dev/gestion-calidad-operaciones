// CuentaPorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "financiero.h"
#include "CuentaPorDlg.h"
# include "PagoDlg.h"
# include "RecibosDeCajaView.h"
// CCuentaPorDlg dialog

IMPLEMENT_DYNAMIC(CCuentaPorDlg, CDialog)

CCuentaPorDlg::CCuentaPorDlg(CConector *conector, CUsuario3 *usuario, CWnd* pParent, bool cobrar/*=true*/,const CString &id/*=""*/)
	: CDialog(CCuentaPorDlg::IDD, pParent)
{
	m_pParent= (CFormViewOrganizationExample17 *)pParent;
	m_pConector=conector;
	m_szID= id;
	m_bCobrar=cobrar;
	m_pUsuario3= usuario;
	m_dAmortizacion=0;
	m_dwContrato=-1;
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
	DDX_Control(pDX, IDC_CAFECTACION, m_CBAfectacion);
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
	ON_COMMAND(5000, &CCuentaPorDlg::OnEditar)
	ON_COMMAND(5001, &CCuentaPorDlg::OnBnClickedBmenos)
	ON_COMMAND(5002, &CCuentaPorDlg::OnImprimir)
	ON_UPDATE_COMMAND_UI(5002, &CCuentaPorDlg::UpdateImprimir)
	ON_CBN_SELCHANGE(IDC_CAFECTACION, &CCuentaPorDlg::OnCbnSelchangeCafectacion)
	ON_CBN_SELCHANGE(IDC_CCONTRATO, &CCuentaPorDlg::OnCbnSelchangeCcontrato)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

// CCuentaPorDlg message handlers
BOOL CCuentaPorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_LCPagos.AddColumn("Fecha",CListCtrlXP::tipocol_fechahora);
	m_LCPagos.AddColumn("Consecutivo");
	m_LCPagos.AddColumn("Cuenta");
	m_LCPagos.AddColumn("Cheque");
	m_LCPagos.AddColumn("Valor",CListCtrlXP::tipocol_double);
	m_LCPagos.AddColumn("Código PUC");

	m_LCPagos.Mensaje="No hay pagos";

	m_ESaldo.SetReadOnly(true);

	if(m_bCobrar) {
		m_CBAfectacion.EnableWindow(false);
		SetWindowText("Cuenta por cobrar");
	} else {
		SetWindowText("Cuenta por pagar");
	}

	m_CBContrato.SetItemData(m_CBContrato.AddString("Oficina central"), ( DWORD_PTR )m_pContratos.Add("Oficina central", 0));
	m_pConector->Query("SELECT contratos.factibilidad AS factibilidad, contratos.id AS id,CONCAT(LPAD(contratos.id,3,'0'), '-', shared.nombre,'-',entidades.nombre,'-',contratos.id,'-',contratos.ano) AS codigo,contratos.consorcio AS consorcio FROM contratos \
					   LEFT JOIN shared ON (shared.id=contratos.unidad) \
					   LEFT JOIN entidades ON (entidades.id=contratos.cliente) WHERE contratos.estado IS NULL ORDER BY contratos.id", query_contratos, this);

	CQuery query("shared");
	query+="id";
	query+="nombre";
	query+="descripcion";
	m_pConector->Query(query.GetSelect("nReservado=7 AND (szReservado IS NULL OR szReservado!=-1)"), query_bancos, this);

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
		query+="amortizacion";
		query+="vencimiento";
		query+="afectacion";

		m_pConector->Query(query.GetSelect("id='" + m_szID + "'" ), query_cuenta, this);

		CQuery cheques("cheque");

		cheques+="id";
		cheques+="consecutivo";
		cheques+="fecha";
		cheques+="cuenta";
		cheques+="cheque";
		cheques+="credito";
		cheques+="debito";
		cheques+="codigoPUC";

		m_pConector->Query(cheques.GetSelect("cuentaporpagar='" + m_szID + "' ORDER BY fecha DESC"), query_cheques, this);
	}

	m_BAceptar.EnableWindow(m_szID.IsEmpty() ? m_pUsuario3->CanInsert("CCuentasPorView") : m_pUsuario3->CanUpdate("CCuentasPorView"));
	return TRUE;
}

void CCuentaPorDlg::OnBnClickedOk()
{
	CQuery query("cuenta");
	CString temp;

	CMiscelaneosEx *info=NULL;
	if(m_CBContrato.SelectedIndex!=-1) {

		int pos= m_CBContrato.SelectedIndex;
		CString algo= m_CBContrato.Text;

		info= (CMiscelaneosEx *)m_CBContrato.SelectedData;
		temp.Format("%d", info->GetData());
	} else if(!m_CBContrato.Text.IsEmpty()) {
		SetErrorEx(&m_CBContrato, "Por favor seleccione un contrato", 2, "cuentasdlg");
		return;
	}
	if(m_CBAfectacion.IsWindowEnabled() && m_CBAfectacion.SelectedIndex==-1) {

		SetErrorEx(&m_CBAfectacion, "Por favor seleccione una afectación", 2, "cuentasdlg");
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
	query["afectacion"]= m_CBAfectacion.IsWindowEnabled() ? GetLeftString(m_CBAfectacion.Text," ") : "";

	CMyTime tiempo;
	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();
	m_DTVencimiento.GetTime(tiempo);
	query["vencimiento"]= tiempo.GetFormatoMysql();

	m_pConector->Query("START TRANSACTION;");

	if(m_szID.IsEmpty()) {
		query["tipo"]= m_bCobrar ? "1" : "0";
		CStringArray valores;
		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szID= valores[0];
		
	} else {
		m_pConector->Query(query.GetUpdate("id='" + m_szID +"'"));
	}
	m_pConector->Query(m_pParent->InsertModification(m_szID));

	CUIntArray	uaImpresiones;

	for(int i=0; i<m_LCPagos.GetItemCount(); i++) {

		CString IdRecibos;
		CString szConsecutivo;
		CMyTime tiempo;
		tiempo.ParseDateTime(m_LCPagos.GetItemText(i,0));

		if(m_bCobrar) {

			CQuery recibo("recibo_caja");

			recibo["fecha"]=tiempo.GetFormatoMysql();
			recibo["contrato"]= query["contrato"];
			recibo["recibido"]= m_EBeneficiario.Text;
			recibo["cheque"]= m_LCPagos.GetItemText(i, 3);
			recibo["banco"]= "";
			recibo["concepto"]=m_EConcepto.Text;
			recibo["observaciones"]= "";

			double pagar= atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(i, 4)));
			double total= atof(m_EValor.Number)+atof(m_EIVA.Number)-atof(m_EReteICA.Number)-atof(m_ERetencion.Number)-atof(m_EReteIVA.Number);

			double retencion= atof(m_ERetencion.Number)*pagar/total;
			double iva= atof(m_EIVA.Number)*pagar/total;
			double reteiva= atof(m_EReteIVA.Number)*pagar/total;
			double reteica= atof(m_EReteICA.Number)*pagar/total;

			temp.Format("%lf", pagar+reteica+reteiva+retencion);
			recibo["subtotal"]= temp;

			temp.Format("%lf", reteica);
			recibo["reteica"]= temp;
			temp.Format("%lf", reteiva);
			recibo["reteiva"]= temp;
			temp.Format("%lf", retencion);
			recibo["retefuente"]= temp;

			recibo["total"]= CEditFloat::GetNormal(m_LCPagos.GetItemText(i, 4));
			

			if(m_LCPagos.GetItemData(i)==0) {
				
				CStringArray valores;

				if(info->GetNombre().Trim().IsEmpty())
					temp.Format("SELECT IFNULL(MAX(recibo_caja.consecutivo)+1,1) FROM recibo_caja LEFT JOIN contratos ON (recibo_caja.contrato=contratos.id) WHERE DATE_FORMAT(recibo_caja.fecha,'%%y%%m')='%s' AND contratos.consorcio IS NULL", tiempo.Format("%y%m"));
				else 
					temp.Format("SELECT IFNULL(MAX(recibo_caja.consecutivo)+1,1) FROM recibo_caja LEFT JOIN contratos ON (recibo_caja.contrato=contratos.id) WHERE DATE_FORMAT(recibo_caja.fecha,'%%y%%m')='%s' AND contratos.consorcio='%s'", tiempo.Format("%y%m"), info->GetNombre().Trim());

				if(m_pConector->QueryModal(temp, &valores)<1) {
					m_pConector->Query("ROLLBACK;");
					return;
				}
				recibo["consecutivo"]=szConsecutivo= valores[0];

				if(m_pConector->QueryModal(recibo.GetInsert(), &valores)<1) {

					m_pConector->Query("ROLLBACK;");
					return ;
				}
				IdRecibos=valores[0];
			} else {

				CStringArray valores;
				temp.Format("SELECT recibo_caja_items.recibo FROM cheque LEFT JOIN recibo_caja_items ON (cheque.concepto_recibo=recibo_caja_items.id) WHERE cheque.id='%d'", m_LCPagos.GetItemData(i));
				if(m_pConector->QueryModal(temp, &valores)<0) {
					m_pConector->Query("ROLLBACK;");
					return;
				}
				if(!valores.IsEmpty()) {

					IdRecibos= valores[0];
					temp.Format("id='%s'", IdRecibos);
					m_pConector->Query(recibo.GetUpdate(temp));
				}
			}

			if(!IdRecibos.IsEmpty()) { // si existe el recibo de caja
				
				CQuery mod("modificaciones");

				mod["id"]= IdRecibos;
				mod["fecha"]="SYSDATE()";
				CString temp;
				temp.Format("%d", m_pUsuario3->GetID());
				mod["usuario"]= temp;
				mod["clase"]= "CRecibosDeCajaView";

				m_pConector->Query(mod.GetInsert());

				CQuery detalle("recibo_caja_items");

				for(int j=0; j<m_saBancos.GetCount(); j++) {
					if(m_LCPagos.GetItemText(i, 2)==m_saBancos[j]) {
						detalle["cuenta"]=m_saBancosID[j];
						break;
					}
				}
				temp.Format("%lf", pagar+reteica+reteiva+retencion);

				if(m_bCobrar)
					detalle["debito"]= temp;
				else detalle["credito"]= temp;

				// cheque de cuenta
				if(m_LCPagos.GetItemData(i)) {

					temp.Format("recibo='%s'", IdRecibos);
					m_pConector->Query(detalle.GetUpdate(temp));
				} else {
					detalle["recibo"]= IdRecibos;
					CStringArray valores;
					if(m_pConector->QueryModal(detalle.GetInsert(), &valores)<0) {
						m_pConector->Query("ROLLBACK;");
						return;
					}
					IdRecibos= valores[0];
				}
			}
		}

		CQuery cheques("cheque");

		if(m_LCPagos.GetItemData(i)==0) {
			cheques["cuentaporpagar"]= m_szID;
			temp.Format("%d", info->GetData());
			cheques["contrato"]= temp;
		} else if(info->GetData()!=m_dwContrato) {

			temp.Format("%d", info->GetData());
			cheques["contrato"]= temp;
		}

		tiempo.ParseDateTime(m_LCPagos.GetItemText(i,0));
		cheques["fecha"]=tiempo.GetFormatoMysql();
		cheques["concepto"]=m_EConcepto.Text;
		cheques["cheque"]=m_LCPagos.GetItemText(i, 3);
		cheques["beneficiario"]=m_EBeneficiario.Text;
		cheques["codigoPUC"]= m_LCPagos.GetItemText(i, 5);

		for(int j=0; j<m_saBancos.GetCount(); j++) {
			if(m_LCPagos.GetItemText(i, 2)==m_saBancos[j]) {
				cheques["cuenta"]=m_saBancosID[j];
				break;
			}
		}

		if(m_bCobrar)
			cheques["debito"]= CEditFloat::GetNormal(m_LCPagos.GetItemText(i, 4));
		else cheques["credito"]= CEditFloat::GetNormal(m_LCPagos.GetItemText(i, 4));

		if(m_LCPagos.GetItemData(i)==0) {

			// asignamos el consecutivo
			if(!m_bCobrar) {
				CStringArray valores;
				temp.Format("SELECT IFNULL(MAX(consecutivo)+1,1) FROM cheque WHERE %s IS NULL AND DATE_FORMAT(fecha,'%%y%%m')='%s'",m_bCobrar ? "credito" : "debito",tiempo.Format("%y%m"));
				if(m_pConector->QueryModal(temp, &valores)==-1) {
					continue;
				}
				szConsecutivo= valores[0];
			} 
			cheques["consecutivo"]=szConsecutivo;
			cheques["concepto_recibo"]=IdRecibos;
			uaImpresiones.Add(i);
			m_pConector->Query(cheques.GetInsert());
		} else {
			temp.Format("id='%d'", m_LCPagos.GetItemData(i));
			m_pConector->Query(cheques.GetUpdate(temp));
		}
	}

	m_pConector->Query("COMMIT;");
	for(int i=0; i<uaImpresiones.GetCount(); i++) {
		
		temp.Format("¿Desea imprimir %s por el valor de %s", m_bCobrar ? "el recibo de caja" : "el cheque", m_LCPagos.GetItemText(uaImpresiones[i], 4));
		if(MyMessageBox(temp, MB_YESNO, m_bCobrar ?  "impresioncheque" : "impresionnotadebito")==IDYES) {
			
			OnPrepareToPrint(uaImpresiones[i]);
			CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.SelectedData;
			if(m_bCobrar) {
				m_pHtmlPrint.OnPrint(this, CRecibosDeCajaView::GetFile(info ? info->GetData() : 0));
			} else {
				// 1 copia del cheque
				if(MessageBox("Por favor inserte el cheque en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
					return;
				m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\cheque.html"));
				// 2 copias del mismo
				if(MessageBox("Por favor inserte el comprobante de egreso en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
					return;
				m_pHtmlPrint.OnPrintDirect(this, CCuentaPorDlg::GetEgreso(info ? info->GetData() : 0));
				if(MessageBox("Por favor inserte la copia del comprobante de egreso en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
					return;
				m_pHtmlPrint.OnPrintDirect(this, CCuentaPorDlg::GetEgreso(info ? info->GetData() : 0));
			}
		}
	}
	OnOK();
}

CString CCuentaPorDlg::GetEgreso(int contrato) {

	CString temp;
	temp.Format("impresion\\egreso%d.html", contrato);
	temp= CApplicacion::GetAppPath(temp);
	CFile file;
	if(!file.Open(temp, CFile::modeRead)) {
		return CApplicacion::GetAppPath("impresion\\egreso.html");
	}
	file.Close();
	return temp;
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
				m_CBContrato.SetItemData(m_CBContrato.AddString(query["codigo"]), ( DWORD_PTR )m_pContratos.Add(" " + query["consorcio"], atoi(query["id"]), query["factibilidad"]));
			} else if(query.GetID()==query_cuenta) {

				m_dwContrato= atoi(query["contrato"]);
				for(int i=0; i<m_CBContrato.GetCount(); i++) {
					CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.GetItemData(i);
					if(info->GetData()==m_dwContrato) {
						m_CBContrato.SelectedIndex= i;
						break;
					}
				}
				m_CBAfectacion.Text= query["afectacion"];
				m_EConcepto.Text= query["concepto"];
				m_EBeneficiario.Text = query["beneficiario"];
				m_ENumero.Text= query["factura"];
				m_EValor.SetNumero(query["valor"]);
				m_EIVA.SetNumero(query["iva"]);
				m_EReteIVA.SetNumero(query["reteiva"]);
				m_EReteICA.SetNumero(query["reteica"]);
				m_ERetencion.SetNumero(query["retefuente"]);
				m_dAmortizacion= atof(query["amortizacion"]);
				CMyTime tiempo(query["fecha"]);
				m_DTFecha.SetTime(tiempo);
				tiempo.SetStringDateTime(query["vencimiento"]);
				m_DTVencimiento.SetTime(tiempo);
				m_ESaldo.SetNumero(query["saldo"]);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate("CCuentasPorView"));
				m_pParent->SetModificacion(m_szID);
			} else if(query.GetID()==query_bancos) {
				m_saBancos.Add(query["nombre"] + " - " + query["descripcion"]);
				m_saBancosID.Add(query["id"]);
			} else if(query.GetID()==query_cheques) {
				
				CMyTime tiempo(query["fecha"]);
				int pos= m_LCPagos.AddItem(tiempo.GetFecha());
				m_LCPagos.SetItemData(pos, atoi(query["id"]));
				m_LCPagos.SetItemText(pos, 1, query["consecutivo"]+tiempo.GetCustomFormat("-MM-yy"));

				for(int i=0; i<m_saBancosID.GetCount(); i++) {
					if(m_saBancosID[i]==query["cuenta"]) {
						m_LCPagos.SetItemText(pos, 2,m_saBancos[i]);
						break;
					}
				}
				m_LCPagos.SetItemText(pos, 3, query["cheque"]);

				if(query["credito"].IsEmpty())
					m_LCPagos.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["debito"]));
				else m_LCPagos.SetItemText(pos, 4, CEditFloat::GetFormatNumber(query["credito"]));
				m_LCPagos.SetItemText(pos, 5, query["codigoPUC"]);
			} else if(query.GetID()==query_factibilidad) {
				m_CBAfectacion.AddString( query["codigo"] + "." + query["numero"]+ " " + query["item"]);
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_cheques) {
				m_LCPagos.AutoSizeColumns();
			} else if(query.GetID()==query_factibilidad) {
				
				CString temp= m_CBAfectacion.Text;
				CString label;

				for(int i=0; i<m_CBAfectacion.GetCount(); i++) {
				
					m_CBAfectacion.GetLBText(i, label);
					label= GetLeftString(label, " ");
					if(label==temp) {
						m_CBAfectacion.SelectedIndex= i;
						break;
					}
				}
			}
			break;
	}
	return 0;
}

void CCuentaPorDlg::OnEnChangeEvalor()
{
	double valor=atof(m_EValor.GetNumero());
	double iva= valor*0.16;
	m_EIVA.SetNumero(iva);
	OnEnChangeEretencion();
}

void CCuentaPorDlg::OnEnChangeEreteiva()
{
	OnEnChangeEretencion();
}

void CCuentaPorDlg::OnEnChangeEreteica()
{
	OnEnChangeEretencion();
}

void CCuentaPorDlg::OnEnChangeEretencion()
{
	double valor=atof(m_EValor.GetNumero());
	valor+=atof(m_EIVA.GetNumero());
	valor-=atof(m_EReteICA.GetNumero());
	valor-=atof(m_EReteIVA.GetNumero());
	valor-=atof(m_ERetencion.GetNumero());
	valor-=m_dAmortizacion;

	for(int i=0; i<m_LCPagos.GetItemCount(); i++) 
		valor-= atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(i, 4)));
	m_ESaldo.SetNumero(valor);
}

void CCuentaPorDlg::OnBnClickedBmas()
{
	if(m_CBContrato.SelectedIndex==-1) {
		SetError(&m_CBContrato, "Por favor seleccione un contrato", 2);
		return;
	}
	CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.SelectedData;

	CPagoDlg dlg(m_pConector);
	dlg.m_bCobrar= m_bCobrar;
	dlg.m_szReteICATotal= m_EReteICA.Number;
	dlg.m_szRetencionTotal= m_ERetencion.Number;
	dlg.m_szValorTotal= m_ESaldo.Number;
	dlg.m_szIVATotal= m_EIVA.Number;
	dlg.m_szReteIVATotal= m_EReteIVA.Number;
	dlg.m_szConsorcio= info ? info->GetNombre() : "";
	dlg.m_dAmortizacion= m_dAmortizacion;

	if(dlg.DoModal()==IDOK) {

		int pos=m_LCPagos.InsertItem(0, dlg.m_dtFecha.GetFecha());
		m_LCPagos.SetItemText(pos, 1, dlg.m_szConsecutivo);
		m_LCPagos.SetItemText(pos, 2, dlg.m_szCuenta);
		m_LCPagos.SetItemText(pos, 3, dlg.m_szCheque);
		m_ESaldo.SetNumero(atof(m_ESaldo.GetNumero())-dlg.m_dValor);
		m_LCPagos.SetItemText(pos, 4, CEditFloat::GetFormatNumber(dlg.m_dValor));
		m_LCPagos.AutoSizeColumns();
	}
}

void CCuentaPorDlg::OnBnClickedBmenos()
{
	if(m_LCPagos.SelectedIndex==-1)
		return;
	if(m_LCPagos.GetItemData(m_LCPagos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete("CCuentasPorView"))
			return;
		if(MessageBox("¿Esta seguro de eliminar el pago seleccionado?", NULL, MB_ICONQUESTION | MB_YESNOCANCEL)!=IDYES)
			return;
		CString temp;
		DWORD_PTR id= m_LCPagos.GetItemData(m_LCPagos.SelectedIndex);
		temp.Format("DELETE FROM cheque WHERE id='%d'", id);
		m_pConector->Query(temp);
	}
	m_ESaldo.SetNumero(atof(m_ESaldo.GetNumero())+atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(m_LCPagos.SelectedIndex, 4))));
	m_LCPagos.DeleteItem(m_LCPagos.SelectedIndex);
}

void CCuentaPorDlg::OnEditar() {

	if(m_LCPagos.SelectedIndex==-1)
		return;
	if(m_CBContrato.SelectedIndex==-1) {
		SetError(&m_CBContrato, "Por favor seleccione un contrato", 2);
		return;
	}
	CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.SelectedData;

	CPagoDlg dlg(m_pConector);
	int pos= m_LCPagos.SelectedIndex;

	dlg.m_szReteICATotal= m_EReteICA.Number;
	dlg.m_szRetencionTotal= m_ERetencion.Number;
	dlg.m_szValorTotal= m_EValor.Number;
	dlg.m_szIVATotal= m_EIVA.Number;
	dlg.m_szReteIVATotal= m_EReteIVA.Number;
	dlg.m_szConsorcio= info ? info->GetNombre() : "";
	dlg.m_dAmortizacion= m_dAmortizacion;

	dlg.m_bCobrar= m_bCobrar;
	dlg.m_dtFecha.ParseDateTime(m_LCPagos.GetItemText(pos, 0));
	dlg.m_szConsecutivo= m_LCPagos.GetItemText(pos, 1);
	dlg.m_szCuenta= m_LCPagos.GetItemText(pos, 2);
	dlg.m_szCheque= m_LCPagos.GetItemText(pos, 3);
	dlg.m_dValor= atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)));
	dlg.m_szCodigoPUC= m_LCPagos.GetItemText(pos, 5);
	dlg.m_szBeneficiario=m_EBeneficiario.Text;
	if(m_LCPagos.GetItemData(pos))
		dlg.m_szCurrentID.Format("%d", m_LCPagos.GetItemData(pos));
	dlg.m_szConcepto= m_EConcepto.Text;
	dlg.m_bCobrar=m_bCobrar;
	dlg.m_dwContrato= info ? info->GetData() : 0;
	dlg.m_szContrato= m_CBContrato.Text;

	dlg.m_pUsuario3= m_pUsuario3;

	if(dlg.DoModal()==IDOK) {

		m_LCPagos.SetItemText(pos, 0, dlg.m_dtFecha.GetFecha());
		m_LCPagos.SetItemText(pos, 1, dlg.m_szConsecutivo);
		m_LCPagos.SetItemText(pos, 2, dlg.m_szCuenta);
		m_LCPagos.SetItemText(pos, 3, dlg.m_szCheque);
		m_ESaldo.SetNumero(atof(m_ESaldo.GetNumero())-(dlg.m_dValor-atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))));
		m_LCPagos.SetItemText(pos, 4, CEditFloat::GetFormatNumber(dlg.m_dValor));
		m_LCPagos.SetItemText(pos, 5, dlg.m_szCodigoPUC);
		m_LCPagos.AutoSizeColumns();
	}
}

void CCuentaPorDlg::OnNMDblclkLpagos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	OnEditar();
	*pResult = 0;
}

void CCuentaPorDlg::OnNMRClickLpagos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem==-1)
		return;

	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 5000, "&Editar");
	menu.AppendMenu(MF_STRING, 5001, "&Eliminar");
	menu.AppendMenu(MF_STRING, 5002, "&Imprimir");

	menu.SetDefaultItem(5000);

	POINT point;
	GetCursorPos( &point );
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
	*pResult = 0;
}

void CCuentaPorDlg::UpdateImprimir(CCmdUI *pCmdUI) {

	if(m_LCPagos.SelectedIndex==-1) {
		pCmdUI->Enable(false);
	} else {
		pCmdUI->Enable(m_LCPagos.GetItemData(m_LCPagos.SelectedIndex));
	}
}

void CCuentaPorDlg::OnPrepareToPrint(int pos) {

	CString temp;
	CMyTime tiempo;
	tiempo.ParseDateTime(m_LCPagos.GetItemText(pos, 0));
	double dTotal= atof(m_EValor.Number);
	dTotal-=m_dAmortizacion;

	m_pHtmlPrint["$direccion"]="";
	m_pHtmlPrint["$nit"]= "";
	m_pHtmlPrint["$ano"]=tiempo.Format("%Y");
	m_pHtmlPrint["$mes"]=tiempo.Format("%m");
	m_pHtmlPrint["$dia"]=tiempo.Format("%d");
	m_pHtmlPrint["$fecha"]= tiempo.GetFecha();
	m_pHtmlPrint["$beneficiario"]=m_EBeneficiario.Text;
	temp=CNumberClass::ToLetras(atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4))));
	temp.MakeUpper();
	m_pHtmlPrint["$valorenletras"]=temp + " PESOS";
	m_pHtmlPrint["$valor"]=m_LCPagos.GetItemText(pos, 4);
	m_pHtmlPrint["$numero"]=m_LCPagos.GetItemText(pos, 1);
	m_pHtmlPrint["$puc"]=m_LCPagos.GetItemText(pos, 5);
	m_pHtmlPrint["$concepto"]=m_EConcepto.Text;
	m_pHtmlPrint["$banco"]=m_LCPagos.GetItemText(pos, 2);
	m_pHtmlPrint["$cheque"]=m_LCPagos.GetItemText(pos, 3);

	double factoriva= dTotal ? atof(m_EIVA.Number)/dTotal : 0;
	double factorretencion=dTotal ? atof(m_ERetencion.Number)/dTotal : 0;
	double factorica=dTotal ? atof(m_EReteICA.Number)/dTotal : 0;
	double factorreteiva=dTotal ? atof(m_EReteIVA.Number)/dTotal : 0;
	double factortotal=1+factoriva-factorretencion-factorica-factorreteiva; // 1.algo

	double valorbruto= atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)));
	double subtotal= valorbruto/factortotal;
	m_pHtmlPrint["$subtotal"]= CEditFloat::GetFormatNumber(subtotal);

	// + retefuente
	valorbruto+= dTotal ? atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))*atof(m_ERetencion.Number)/dTotal : 0;
	// + reteica
	valorbruto+=dTotal ? atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))*atof(m_EReteICA.Number)/dTotal : 0;
	// + reteiva
	valorbruto+=dTotal ? atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))*atof(m_EReteIVA.Number)/dTotal : 0;

	m_pHtmlPrint["$valorbruto"]= CEditFloat::GetFormatNumber(valorbruto);

	// este es el recibo de caja

	if(m_bCobrar) {

		double pagar= atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)));
		double total= dTotal+atof(m_EIVA.Number)-atof(m_EReteICA.Number)-atof(m_ERetencion.Number)-atof(m_EReteIVA.Number);
		
		factoriva= total ? atof(m_EIVA.Number)/total : 0;
		factorretencion=total ? atof(m_ERetencion.Number)/total : 0;
		factorica=total ? atof(m_EReteICA.Number)/total : 0;
		factorreteiva=total ? atof(m_EReteIVA.Number)/total : 0;

		double retencion= pagar*factorretencion;
		double iva= pagar*factoriva;
		double reteiva= pagar*factorreteiva;
		double reteica= pagar*factorica;

		m_pHtmlPrint["$contrato"]=m_CBContrato.Text;
		m_pHtmlPrint["$recibidode"]=m_EBeneficiario.Text;
		m_pHtmlPrint["$total"]= m_LCPagos.GetItemText(pos, 4);

		m_pHtmlPrint["$retefuente"]= CEditFloat::GetFormatNumber(retencion);
		m_pHtmlPrint["$reteica"]=CEditFloat::GetFormatNumber(reteica);
		m_pHtmlPrint["$reteiva"]=CEditFloat::GetFormatNumber(reteiva);

		temp= CEditFloat::GetFormatNumber(pagar+reteica+reteiva+retencion);

		m_pHtmlPrint["$cuenta[0]"]=m_LCPagos.GetItemText(pos, 2);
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

	m_pHtmlPrint["$IVA"]=CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))*factoriva/factortotal);
	m_pHtmlPrint["$Retefuente"]= CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))*factorretencion/factortotal);
	m_pHtmlPrint["$ReteICA"]=CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))*factorica/factortotal);
	m_pHtmlPrint["$ReteIVA"]=CEditFloat::GetFormatNumber(atof(CEditFloat::GetNormal(m_LCPagos.GetItemText(pos, 4)))*factorreteiva/factortotal);
}

void CCuentaPorDlg::OnImprimir() {

	if(m_LCPagos.SelectedIndex==-1 || !m_LCPagos.GetItemData(m_LCPagos.SelectedIndex))
		return;
	m_pHtmlPrint.SetFooter(" ");
	OnPrepareToPrint(m_LCPagos.SelectedIndex);
	CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.SelectedData;
	if(m_bCobrar) {		
		m_pHtmlPrint.OnPrint(this, CRecibosDeCajaView::GetFile(info ? info->GetData() : 0));
	} else {
		// 1 copia del cheque
		if(MessageBox("Por favor inserte el cheque en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
			return;
		m_pHtmlPrint.OnPrint(this, CApplicacion::GetAppPath("impresion\\cheque.html"));
		// 2 copias del mismo
		if(MessageBox("Por favor inserte el comprobante de egreso en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
			return;
		m_pHtmlPrint.OnPrintDirect(this, CCuentaPorDlg::GetEgreso(info ? info->GetData() : 0));
		if(MessageBox("Por favor inserte la copia del comprobante de egreso en la impresora", NULL, MB_OKCANCEL)==IDCANCEL)
			return;
		m_pHtmlPrint.OnPrintDirect(this, CCuentaPorDlg::GetEgreso(info ? info->GetData() : 0));
	}
}

void CCuentaPorDlg::OnCbnSelchangeCafectacion()
{
	
}

void CCuentaPorDlg::OnCbnSelchangeCcontrato()
{
	if(m_CBContrato.SelectedIndex==-1)
		return;
	if(!m_bCobrar) {

		m_pConector->KillQuery(query_factibilidad, this);

		CMiscelaneosEx *info= (CMiscelaneosEx *)m_CBContrato.SelectedData;
		m_CBAfectacion.EnableWindow(!info->GetExtra().IsEmpty());

		if(info->GetExtra().IsEmpty()) 
			return;

		m_CBAfectacion.ResetContent(false);

		m_CBAfectacion.AddString("5.5.1 Administración");
		m_CBAfectacion.AddString("5.5.2 Imprevistos");
		m_CBAfectacion.AddString("5.5.3 Utilidad");
		m_CBAfectacion.AddString("5.2 Total personal");
		m_CBAfectacion.AddString("(Ninguna)");

		CQuery varios("costosprevios_factibilidad");

		varios+="codigo";
		varios+="numero";
		varios+="item";

		m_pConector->Query(varios.GetSelect("factibilidad='" + info->GetExtra() + "'"), query_factibilidad, this);

		CQuery personal("recursos_humanos_factibilidad");
		personal+="codigo";
		personal+="numero";
		personal["item"]="nombre";
		m_pConector->Query(personal.GetSelect("factibilidad='" + info->GetExtra() + "'"), query_factibilidad, this);

		varios.SetTabla("costos_varios_factibilidad");
		m_pConector->Query(varios.GetSelect("factibilidad='" + info->GetExtra() + "'"), query_factibilidad, this);
	}
}

void CCuentaPorDlg::OnDestroy()
{
	m_CBContrato.Text="";
	CDialog::OnDestroy();
}
