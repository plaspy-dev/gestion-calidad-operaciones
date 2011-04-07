// CAdquisicionesDeBienesYServicios.cpp : implementation file
//

#include "stdafx.h"
#include "ComprasYServicios.h"
#include "AdquisicionesDeBienesYServicios.h"
# include "../comun/comun.h"

# define TAMANO_DATECTRL	100

// CAdquisicionesDeBienesYServicios

IMPLEMENT_DYNCREATE(CAdquisicionesDeBienesYServicios, CFormViewOrganizationExample17)

CAdquisicionesDeBienesYServicios::CAdquisicionesDeBienesYServicios()
	: CFormViewOrganizationExample17(CAdquisicionesDeBienesYServicios::IDD)
{

}

CAdquisicionesDeBienesYServicios::~CAdquisicionesDeBienesYServicios()
{
}

void CAdquisicionesDeBienesYServicios::DoDataExchange(CDataExchange* pDX)
{
	CFormViewOrganizationExample17::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CPROVEEDOR, m_CBProveedor);
	DDX_Control(pDX, IDC_BAGREGARPROVEEDOR, m_BAgregarProveedor);
	DDX_Control(pDX, IDC_EBIEN, m_EBien);
	DDX_Control(pDX, IDC_BAGREGARBIEN, m_BAgregarBien);
	DDX_Control(pDX, IDC_LBIENESYSERVICIOS, m_LCElementos);
	DDX_Control(pDX, IDC_EOBSERVACIONES, m_EObservaciones);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_CPROVEEDORCONTRATO, m_CBProveedorContrato);
	DDX_Control(pDX, IDC_LDOCUMENTOS, m_LCDocumentos);
	DDX_Control(pDX, IDC_BMENOS, m_BMenos);
	DDX_Control(pDX, IDC_BMAS, m_BMas);
	DDX_Control(pDX, IDC_BFILTRAR, m_BFiltrar);
}

BEGIN_MESSAGE_MAP(CAdquisicionesDeBienesYServicios, CFormViewOrganizationExample17)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CAdquisicionesDeBienesYServicios::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BAGREGARPROVEEDOR, &CAdquisicionesDeBienesYServicios::OnBnClickedBagregarproveedor)
	ON_BN_CLICKED(IDC_BAGREGARBIEN, &CAdquisicionesDeBienesYServicios::OnBnClickedBagregarbien)
	ON_BN_CLICKED(IDOK, &CAdquisicionesDeBienesYServicios::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAdquisicionesDeBienesYServicios::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_CBN_SELCHANGE(IDC_CPROVEEDOR, &CAdquisicionesDeBienesYServicios::OnCbnSelchangeCproveedor)
	ON_BN_CLICKED(IDC_BMAS, &CAdquisicionesDeBienesYServicios::OnBnClickedBmas)
	ON_BN_CLICKED(IDC_BMENOS, &CAdquisicionesDeBienesYServicios::OnBnClickedBmenos)
	ON_NOTIFY(NM_RCLICK, IDC_LDOCUMENTOS, &CAdquisicionesDeBienesYServicios::OnNMRClickLdocumentos)
	ON_NOTIFY(NM_DBLCLK, IDC_LDOCUMENTOS, &CAdquisicionesDeBienesYServicios::OnNMDblclkLdocumentos)
	ON_WM_DESTROY()
	ON_COMMAND(4000, OnVerDocumento)
	ON_COMMAND(4001, OnEditarDocumento)
	ON_COMMAND(4002, OnBnClickedBmenos)
	ON_BN_CLICKED(IDC_BFILTRAR, &CAdquisicionesDeBienesYServicios::OnBnClickedBfiltrar)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LDOCUMENTOS, &CAdquisicionesDeBienesYServicios::OnLvnKeydownLdocumentos)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS_EXCEL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS_PDF, OnUpdateFileSave)
	ON_COMMAND_RANGE(ID_FILE_SAVE_AS_EXCEL, ID_FILE_SAVE_AS_PDF, OnFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL_EXCEL, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL_PDF, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_COMMAND_RANGE(ID_FILE_SEND_MAIL_PDF, ID_FILE_SEND_MAIL_EXCEL, OnFileSendMailRange)
END_MESSAGE_MAP()


// CAdquisicionesDeBienesYServicios diagnostics

#ifdef _DEBUG
void CAdquisicionesDeBienesYServicios::AssertValid() const
{
	CFormViewOrganizationExample17::AssertValid();
}

#ifndef _WIN32_WCE
void CAdquisicionesDeBienesYServicios::Dump(CDumpContext& dc) const
{
	CFormViewOrganizationExample17::Dump(dc);
}
#endif
#endif //_DEBUG


// CAdquisicionesDeBienesYServicios message handlers

void CAdquisicionesDeBienesYServicios::OnInitialUpdate()
{
	CFormViewOrganizationExample17::OnInitialUpdate();
	GetDocument()->SetTitle("Adquisición de bienes");

	m_LCElementos.Init();

	m_LCElementos.AddColumn("Bien o servicio");
	CImageList m_imageList2;
	m_imageList2.Create(1,20,ILC_COLOR4,1,1);
	m_LCElementos.SetImageList(&m_imageList2,LVSIL_SMALL);

	m_LCDocumentos.AddColumn("Documento");
	m_LCDocumentos.AddColumn("Archivo");
	m_LCDocumentos.AddColumn("Fecha");
	m_LCDocumentos.AddColumn("Ubicación");

	m_LCDocumentos.Mensaje="No hay documentos";

	m_LCDocumentos.SetImageList(&m_imageList2,LVSIL_SMALL);
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}

	m_EObservaciones.Mensaje="Observaciones";
	m_EObservaciones.InitMultiline();

	CQuery query("proveedores");
	query+="id";
	query+="nombre";
	m_pConector->Query(query.GetSelect("estado IS NULL OR estado!=-1"), query_proveedores, this);

	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
	OnBnClickedCancel();
}

void CAdquisicionesDeBienesYServicios::OnEnKillfocusEnumero()
{
	CString temp=m_ENumero.Text;
	if(temp.IsEmpty() || m_szCurrentNumero==temp)
		return;
	m_szCurrentNumero=temp;

	CQuery query("adquisicion");
	query+="fecha";
	query+="proveedor";
	query+="observaciones";
	
	m_pConector->Query(query.GetSelect("id='" +temp +"'"), query_adquisicion, this);
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBagregarproveedor()
{
	if(m_CBProveedor.SelectedIndex==-1) {
		SetErrorEx(&m_CBProveedor, "Debe seleccionar un proveedor", 2, "bienes y servicios");
		return;
	}
	CString temp=m_CBProveedor.Text;
	for(int i=0; i<m_LCElementos.GetColumnCount(); i++) {
		char texto[1024];
		LVCOLUMN col;
		col.mask=LVCF_TEXT;
		col.cchTextMax= 1024;
		col.pszText= texto;
		m_LCElementos.GetColumn(i, &col);
		if(temp==col.pszText) {
			m_LCElementos.DeleteColumn(i);
			m_BAgregarProveedor.SetWindowText("Agregar");
			return;
		}
	}
	m_LCElementos.SetEdit(m_LCElementos.AddColumn(m_CBProveedor.Text));
	m_CBProveedor.Text="";
	m_CBProveedor.SetFocus();
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBagregarbien()
{
	if(m_EBien.Text.IsEmpty()) {
		SetErrorEx(&m_EBien, "Debe ingresar un bien o servicio", 2, "bienes y servicios");
		return;
	}
	int pos=0;
	for(int i=0; m_LCElementos.GetItemCount(); i++) {
		pos=i;
		if(m_LCElementos.GetItemData(i)==-1) {
			break;
		}
	}
	m_LCElementos.InsertItem(pos, m_EBien.Text);
	m_EBien.Text="";
	m_EBien.SetFocus();
}

void CAdquisicionesDeBienesYServicios::OnBnClickedOk()
{
	CQuery query("adquisicion");
	CStringArray valores;
	CString temp;
	CMyTime tiempo;


	m_DTFecha.GetTime(tiempo);
	query["fecha"]= tiempo.GetFormatoMysql();

	if(m_CBProveedorContrato.SelectedIndex==-1) {
		if(m_CBProveedorContrato.GetWindowTextLength()>0) {
			SetErrorEx(&m_CBProveedorContrato,"Por favor seleccione un proveedor", 2, "adquisicion");
			return; 
		}
		temp.Empty();
	} else temp.Format("%d", m_CBProveedorContrato.SelectedData);
	query["proveedor"]= temp;
	query["observaciones"]=m_EObservaciones.Text;

	m_pConector->Query("START TRANSACTION;");

	if(m_szCurrentID.IsEmpty()) {

		if(m_pConector->QueryModal(query.GetInsert(), &valores)<1) {
			m_pConector->Query("ROLLBACK;");
			return;
		}
		m_szCurrentID=valores[0];
	} else {
		m_pConector->Query(query.GetUpdate("id='" + m_szCurrentID +"'"));
	}
	m_pConector->Query(InsertModification(m_szCurrentID));

	int i=0;
	for(i=0; i<m_LCElementos.GetItemCount(); i++) {
		if(m_LCElementos.GetItemData(i)==-1) // este es el separador
			break;
		CQuery descripcion("descripcion_adquisicion");
		CString id;
		descripcion["adquisicion"]= m_szCurrentID;
		descripcion["descripcion"]= m_LCElementos.GetItemText(i, 0);
		
		DWORD_PTR data=m_LCElementos.GetItemData(i);
		if(data) {
			id.Format("%d", data);
			temp.Format("id='%d'", data);
			m_pConector->Query(descripcion.GetUpdate(temp));
		} else {
			if(m_pConector->QueryModal(descripcion.GetInsert(), &valores)<1) {
				m_pConector->Query("ROLLBACK;");
				return;
			}
			id=valores[0];
		}

		for(int j=1; j<m_LCElementos.GetColumnCount(); j++) {
			
			CQuery proveedores("proveedor_adquisicion");

			proveedores["descripcion_adquisicion"]=id;
			char texto[1024];
			LVCOLUMN col;
			col.mask=LVCF_TEXT;
			col.cchTextMax= 1024;
			col.pszText= texto;
			m_LCElementos.GetColumn(j, &col);
			int pos= m_CBProveedor.FindStringExact(-1, texto);
			temp.Format("%d", m_CBProveedor.GetItemData(pos));
			proveedores["proveedor"]=temp;
			proveedores["oferta"]= m_LCElementos.GetItemText(i, j);

			temp.Format("descripcion_adquisicion='%s' AND proveedor='%d'", id, m_CBProveedor.GetItemData(pos));
			m_pConector->Query(proveedores.GetUpdate(temp));
			temp= proveedores.GetInsert();
			temp.Replace("INSERT INTO ", "INSERT IGNORE INTO ");
			m_pConector->Query(temp);
		}
	}

	for(i++; i<m_LCElementos.GetItemCount(); i++) {

		CQuery descripcion("caracteristicas_proveedor_adquisicion");
		descripcion["adquisicion"]=m_szCurrentID;
		descripcion["objeto"]= m_LCElementos.GetItemText(i, 0);

		for(int j=1; j<m_LCElementos.GetColumnCount(); j++) {
			
			char texto[1024];
			LVCOLUMN col;
			col.mask=LVCF_TEXT;
			col.cchTextMax= 1024;
			col.pszText= texto;
			m_LCElementos.GetColumn(j, &col);
			int pos= m_CBProveedor.FindStringExact(-1, texto);
			temp.Format("%d", m_CBProveedor.GetItemData(pos));
			descripcion["proveedor"]=temp;
			descripcion["resultado"]= m_LCElementos.GetItemText(i, j);

			temp.Format("adquisicion='%s' AND proveedor='%d' AND objeto='%s'", m_szCurrentID, m_CBProveedor.GetItemData(pos), m_LCElementos.GetItemText(i, 0));
			m_pConector->Query(descripcion.GetUpdate(temp));
			temp= descripcion.GetInsert();
			temp.Replace("INSERT INTO ", "INSERT IGNORE INTO ");
			m_pConector->Query(temp);
		}
	}

	// insertamos los documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);

		temp.Empty();
		if(info && info->GetID()) 
			temp.Format("id='%d'", info->GetID());

		CQuery documentos("documentos_adquisicion");
		if(info->m_szDocumento.IsEmpty()) {
			if(temp.IsEmpty())
				continue;
		}
		ASSERT(info);
		documentos["documento"]=info->m_szDocumento;
		documentos["nombre"]=info->m_szArchivo;
		documentos["fecha"]= info->m_dtFecha.GetFormatoMysql();
		documentos["ubicacion"]= info->m_szUbicacion;
		if(info->HasFile()) {
			if(temp.IsEmpty()) 
				documentos["adquisicion"]= m_szCurrentID;
			GetUploadDlg(&documentos, info, "Subiendo " + info->m_szArchivo);
		} else {
			if(temp.IsEmpty()) {
				documentos["adquisicion"]= m_szCurrentID;
				m_pConector->Query(documentos.GetInsert());
			} else m_pConector->Query(documentos.GetUpdate(temp));
		}
	}
	m_pConector->Query("COMMIT;");

	OnBnClickedCancel();
}

void CAdquisicionesDeBienesYServicios::Clean() {

	m_szCurrentID="";
	m_EObservaciones.Text="";
	m_CBProveedor.Text="";
	m_CBProveedorContrato.Text="";
	m_EBien.Text="";
	CMyTime tiempo(true);
	m_DTFecha.SetTime(tiempo);

	m_LCElementos.DeleteAllItems();
	while(m_LCElementos.GetColumnCount()>1) 
		m_LCElementos.DeleteColumn(1);

	m_LCElementos.SetItemData(m_LCElementos.AddItem("---"), -1);
	m_LCElementos.AddItem("Tiempo de entrega");	
	m_LCElementos.AddItem("Garantía");
	m_LCElementos.AddItem("Valor final");
	m_LCElementos.AddItem("Forma de pago");
	m_LCElementos.AddItem("Experiencia");

	// documentos
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	m_LCDocumentos.AutoSizeColumns();

	if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
		int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
		m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
		m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
	}
}

void CAdquisicionesDeBienesYServicios::OnBnClickedCancel()
{
	Clean();
	m_szCurrentNumero="";
	m_ENumero.Text="";
	m_ENumero.SetFocus();
	m_pConector->Query("SELECT IFNULL(MAX(id)+1,1) FROM adquisicion", query_numero, this);
	m_BAceptar.EnableWindow(m_pUsuario3->CanInsert(this));
}

int CAdquisicionesDeBienesYServicios::GetProveedor(int proveedor) {
	
	int oldindex= m_CBProveedor.SelectedIndex;
	m_CBProveedor.SelectedData=proveedor;
	int col=-1;

	if(m_CBProveedor.SelectedIndex==-1) {
		m_CBProveedor.SelectedIndex=oldindex;
		return col;
	}
	CString szProveedor=m_CBProveedor.Text;

	for(int j=1; j<m_LCElementos.GetColumnCount(); j++) {
			
		char texto[1024];
		LVCOLUMN columna;
		columna.mask=LVCF_TEXT;
		columna.cchTextMax= 1024;
		columna.pszText= texto;
		m_LCElementos.GetColumn(j, &columna);
		if(szProveedor==texto) {
			col=j;
			break;
		}
	}
	if(col==-1) {
		col= m_LCElementos.AddColumn(szProveedor);
		m_LCElementos.AutoSizeColumns();
	}
	m_CBProveedor.SelectedIndex=oldindex;
	return col;
}

LRESULT CAdquisicionesDeBienesYServicios::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {
	
	CMySQLMessage query(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(query.GetID()==query_numero) {
				m_ENumero.Text= m_szCurrentNumero = query[0];
			} else if(query.GetID()==query_adquisicion) {
				m_szCurrentID= m_szCurrentNumero;
				CMyTime tiempo(query["fecha"]);
				m_CBProveedorContrato.SelectedData= atoi(query["proveedor"]);
				m_EObservaciones.Text= query["observaciones"];
				m_DTFecha.SetTime(tiempo);
				m_BAceptar.EnableWindow(m_pUsuario3->CanUpdate(this));

				// documentos
				CQuery documentos("documentos_adquisicion");

				documentos+="id";
				documentos+="documento";
				documentos+="nombre";
				documentos+="fecha";
				documentos+="ubicacion";

				m_LCDocumentos.DeleteAllItems();
				m_LCDocumentos.Mensaje="Cargando documentos";

				m_pConector->Query(documentos.GetSelect("adquisicion='" +  m_szCurrentID + "'"), query_documentos, this);


				CQuery descripcion("descripcion_adquisicion");
				descripcion+="id";
				descripcion+="descripcion";
				m_pConector->Query(descripcion.GetSelect("adquisicion='" + m_szCurrentID + "'"), query_descripcion, this);

				CQuery caracteristicas("caracteristicas_proveedor_adquisicion");
				
				caracteristicas+="objeto";
				caracteristicas+="proveedor";
				caracteristicas+="resultado";

				m_pConector->Query(caracteristicas.GetSelect("adquisicion='" + m_szCurrentID + "'"),query_caracteristicas, this);
				SetModificacion(m_szCurrentID);
			} else if(query.GetID()==query_descripcion) {

				int i;
				for(i=0; i<m_LCElementos.GetItemCount(); i++) {
					if(m_LCElementos.GetItemData(i)==-1)
						break;
				}
				m_LCElementos.InsertItem(i, query["descripcion"]);
				m_LCElementos.SetItemData(i, atoi(query["id"]));

				CQuery proveedores("proveedor_adquisicion");

				proveedores+="descripcion_adquisicion";
				proveedores+="proveedor";
				proveedores+="oferta";
				
				m_pConector->Query(proveedores.GetSelect("descripcion_adquisicion='" + query["id"] + "'"), query_proveedor, this);
			} else if(query.GetID()==query_proveedor) {
				
				int pos=-1;
				for(int i=0; i<m_LCElementos.GetItemCount(); i++) {
					if(m_LCElementos.GetItemData(i)==atoi(query["descripcion_adquisicion"])) {
						pos=i;
						break;
					}
				}
				if(pos!=-1) {
					int col= GetProveedor(atoi(query["proveedor"]));
					if(col!=-1) 
						m_LCElementos.SetItemText(pos, col, query["oferta"]);
				}
			} else if(query.GetID()==query_caracteristicas) {

				int pos=-1;
				for(int i=0; i<m_LCElementos.GetItemCount(); i++) {
					if(m_LCElementos.GetItemData(i))
						continue;
					if(m_LCElementos.GetItemText(i, 0)==query["objeto"]) {
						pos=i;
						break;
					}
				}
				if(pos==-1)
					pos= m_LCElementos.AddItem(query["objeto"]);
				int col= GetProveedor(atoi(query["proveedor"]));
				if(col!=-1) 
					m_LCElementos.SetItemText(pos, col, query["resultado"]);
			} else if(query.GetID()==query_proveedores) {
				m_CBProveedor.SetItemData(m_CBProveedor.AddString(query["nombre"]), atoi(query["id"]));
				m_CBProveedorContrato.SetItemData(m_CBProveedorContrato.AddString(query["nombre"]), atoi(query["id"]));				
			} else if(query.GetID()==query_documentos) {

				int pos= m_LCDocumentos.AddItem(query["documento"]);
				CArchivosID *info= new CArchivosID(atoi(query["id"]));
				info->m_szDocumento=query["documento"];
				info->m_szArchivo= query["nombre"];
				info->m_dtFecha= CMyTime(query["fecha"]);
				info->m_szUbicacion= query["ubicacion"];

				m_LCDocumentos.SetItemData(pos, ( DWORD_PTR) info);
				m_LCDocumentos.SetItemText(pos, 1, query["nombre"]);
				m_LCDocumentos.SetItemText(pos, 2, query["fecha"]);
				m_LCDocumentos.SetItemText(pos, 3, query["ubicacion"]);
			} else if(query.GetID()==query_file) {
				CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
				ASSERT(info);
				if(info) {
					info->SetFile(query.GetBinaryData());
					AfxGetApp()->EndWaitCursor();
					if(info->HasFile())
						OnVerDocumento();
				} else {
					AfxGetApp()->EndWaitCursor();
				}
			}
			break;
		case QUERY_END:
			if(query.GetID()==query_documentos) {
				m_LCDocumentos.AutoSizeColumns();
				if(m_LCDocumentos.GetColumnWidth(2)<TAMANO_DATECTRL) {
					int tamano= m_LCDocumentos.GetColumnWidth(3)-(TAMANO_DATECTRL-m_LCDocumentos.GetColumnWidth(2));
					m_LCDocumentos.SetColumnWidth(3,tamano<TAMANO_DATECTRL ? TAMANO_DATECTRL : tamano);
					m_LCDocumentos.SetColumnWidth(2,TAMANO_DATECTRL);
				}
				m_LCDocumentos.Mensaje="No se encontraron documentos.";
			}
			break;
	}
	return 0;
}

void CAdquisicionesDeBienesYServicios::OnCbnSelchangeCproveedor()
{
	if(m_CBProveedor.SelectedIndex!=-1) {
		CString temp;
		m_CBProveedor.GetLBText(m_CBProveedor.SelectedIndex, temp);
		for(int i=0; i<m_LCElementos.GetColumnCount(); i++) {
			char texto[1024];
			LVCOLUMN col;
			col.mask=LVCF_TEXT;
			col.cchTextMax= 1024;
			col.pszText= texto;
			m_LCElementos.GetColumn(i, &col);
			if(temp==texto) {
				m_BAgregarProveedor.SetWindowText("Quitar");
				return;
			}
		}
		m_BAgregarProveedor.SetWindowText("Agregar");
	}
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBmas()
{
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector);
	if(dlg) {

		CArchivosID *info= new CArchivosID();
		*info= dlg->m_pArchivo;
		int pos= m_LCDocumentos.AddItem(info->m_szDocumento);
		m_LCDocumentos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCDocumentos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCDocumentos.SetItemText(pos, 3, info->m_szUbicacion);
		m_LCDocumentos.SetItemData(pos, (DWORD_PTR) info);
		delete dlg;
	}
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBmenos()
{
	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	if(m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex)) {
		if(!m_pUsuario3->CanDelete(this)){
			MessageBox("Necesita privilegios para realizar esta acción.", NULL, MB_ICONERROR);
			return;
		}
		CString temp;
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
		temp.Format("DELETE FROM documentos_adquisicion WHERE id='%d'", info->GetID());
		m_pConector->Query(temp);
		m_pConector->Query(InsertModification(m_szCurrentID));
		delete info;
	}
	m_LCDocumentos.DeleteItem(m_LCDocumentos.SelectedIndex);
}

void CAdquisicionesDeBienesYServicios::OnNMRClickLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(pNMItemActivate->iItem!=-1) {
		CNewMenu menu;
		menu.CreatePopupMenu();
		if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
			menu.AppendMenu(MF_STRING, 4000, "&Ver archivo");
		menu.AppendMenu(MF_STRING, 4001, "&Editar");
		menu.AppendMenu(MF_STRING, 4002, "&Eliminar");
		menu.SetDefaultItem(0, TRUE);

		POINT point;
		GetCursorPos( &point );
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	}
	*pResult = 0;
}

void CAdquisicionesDeBienesYServicios::OnEditarDocumento() {

	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	int pos= m_LCDocumentos.SelectedIndex;

	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(pos);
	CFichaTecnicaDocumentoDlg *dlg= GetDlgDocumento(m_pConector, info, false);
	if(dlg) {

		*info= dlg->m_pArchivo;
		m_LCDocumentos.SetItemText(pos, 0, info->m_szDocumento);
		m_LCDocumentos.SetItemText(pos, 1, info->m_szArchivo);
		m_LCDocumentos.SetItemText(pos, 2, info->m_dtFecha.GetFecha());
		m_LCDocumentos.SetItemText(pos, 3, info->m_szUbicacion);
		delete dlg;
	}
}

void CAdquisicionesDeBienesYServicios::OnVerDocumento() {
	if(m_LCDocumentos.SelectedIndex==-1)
		return;
	CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(m_LCDocumentos.SelectedIndex);
	if(info->GetID() && !info->m_szArchivo.IsEmpty() && !info->HasFile() ) { // cargamos el archivo de la base de datos
		AfxGetApp()->BeginWaitCursor();
		CString temp;
		temp.Format("SELECT archivo FROM documentos_adquisicion WHERE id='%d'", info->GetID());
		m_pConector->QueryBinary(temp, query_file, this);
		return;
	}
	if(!info->HasFile())
		return;
	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(info->m_szArchivo);
	if(info->SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);
}

void CAdquisicionesDeBienesYServicios::OnNMDblclkLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE *>(pNMHDR);
	if(!m_LCDocumentos.GetItemText(pNMItemActivate->iItem, 1).IsEmpty()) 
		OnVerDocumento();
	else OnEditarDocumento();
	*pResult = 0;
}

void CAdquisicionesDeBienesYServicios::OnDestroy()
{
	m_ENumero.Text="";
	for(int i=0; i<m_LCDocumentos.GetItemCount(); i++) {
		CArchivosID *info= (CArchivosID *)m_LCDocumentos.GetItemData(i);
		delete info;
	}
	m_LCDocumentos.DeleteAllItems();
	CFormViewOrganizationExample17::OnDestroy();
}

void CAdquisicionesDeBienesYServicios::OnBnClickedBfiltrar()
{
	if(m_CBProveedorContrato.SelectedIndex==-1) {
		SetErrorEx(&m_CBProveedorContrato, "Por favor seleccione un proveedor", 2, "adquisiciondebienesyservicios");
		return ;
	}
	
	CQuery query("adquisicion");

	query["Número"]="id";
	query["Fecha"]="DATE_FORMAT(fecha, '%d/%m/%Y')";

	CString temp;
	temp.Format("%d", m_CBProveedorContrato.SelectedData);

	CFiltroDlg *dlg= GetDlgFiltro(m_pConector, query.GetSelect("proveedor='" + temp + "'"), "Proveedor " + m_CBProveedorContrato.Text);
	if(dlg) {
		m_szCurrentNumero="";
		m_ENumero.Text= dlg->GetSeleccion();
		OnEnKillfocusEnumero();
	}
}

void CAdquisicionesDeBienesYServicios::OnLvnKeydownLdocumentos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) 
		OnBnClickedBmenos();
	*pResult = 0;
}

void CAdquisicionesDeBienesYServicios::OnFileSaveAs(UINT id) {

	CFileDialog dlg(false, id==ID_FILE_SAVE_AS_EXCEL ? "xls" : "pdf", GetDocument()->GetTitle() + (id==ID_FILE_SAVE_AS_EXCEL ? ".xls" : ".pdf"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,"Archivos de Excel|*.xls|Archivos de PDF|*.pdf||", this);
	if(dlg.DoModal()!=IDOK)
		return;
	if(dlg.GetFileExt().CompareNoCase("xls")==0) 
		SaveToExcel(this, dlg.GetPathName());
	else 
		SaveToPDF(this, dlg.GetPathName());
}

void CAdquisicionesDeBienesYServicios::OnFileSave() {

	OnFileSaveAs(ID_FILE_SAVE_AS_EXCEL);
}

void CAdquisicionesDeBienesYServicios::OnUpdateFileSave(CCmdUI *pCmdUI) {

	pCmdUI->Enable(!m_szCurrentID.IsEmpty());
}

void CAdquisicionesDeBienesYServicios::OnFileSendMail() {

	OnFileSendMailRange(ID_FILE_SEND_MAIL_PDF);
}

void CAdquisicionesDeBienesYServicios::OnFileSendMailRange(UINT id) {

	if(id==ID_FILE_SEND_MAIL_EXCEL) {
		if(SaveToExcel(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"), false)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".xls"));
		}
	} else {
		if(SaveToPDF(this, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"), false)) {
			SendEmailEx(*this, NULL, NULL, GetDocument()->GetTitle(), NULL, CImport::GetTemporalPath(GetDocument()->GetTitle() + ".pdf"));
		}
	}
}

