// FichaTecnicaDocumentoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "comun.h"
#include "FichaTecnicaDocumentoDlg.h"
# include <IOFile/IOFile.h>

// CFichaTecnicaDocumentoDlg dialog

IMPLEMENT_DYNAMIC(CFichaTecnicaDocumentoDlg, CDialog)

CFichaTecnicaDocumentoDlg::CFichaTecnicaDocumentoDlg(CConector *conector,const CArchivosID *archivo/*=NULL*/, bool fichatecnica/*=true*/, CWnd* pParent /*=NULL*/)
	: CDialog(CFichaTecnicaDocumentoDlg::IDD, pParent)
{
	m_pConector= conector;
	m_bFichaTecnica=fichatecnica;
	if(archivo)
		m_pArchivo= *archivo;
}

CFichaTecnicaDocumentoDlg::~CFichaTecnicaDocumentoDlg()
{
}

void CFichaTecnicaDocumentoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDOCUMENTO, m_EDocumento);
	DDX_Control(pDX, IDC_SARCHIVO, m_SArchivo);
	DDX_Control(pDX, IDC_BBUSCAR, m_BBuscar);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_EUBICACION, m_EUbicacion);
	DDX_Control(pDX, IDOK, m_BAceptar);
	DDX_Control(pDX, IDCANCEL, m_BCancelar);
	DDX_Control(pDX, IDC_BELIMINARARCHIVO, m_BEliminar);
}


BEGIN_MESSAGE_MAP(CFichaTecnicaDocumentoDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CFichaTecnicaDocumentoDlg::OnBnClickedOk)
	ON_STN_CLICKED(IDC_SARCHIVO, &CFichaTecnicaDocumentoDlg::OnStnClickedSarchivo)
	ON_BN_CLICKED(IDC_BBUSCAR, &CFichaTecnicaDocumentoDlg::OnBnClickedBbuscar)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_BN_CLICKED(IDC_BELIMINARARCHIVO, &CFichaTecnicaDocumentoDlg::OnBnClickedBeliminararchivo)
END_MESSAGE_MAP()


// CFichaTecnicaDocumentoDlg message handlers

BOOL CFichaTecnicaDocumentoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	m_DTFecha.SetTime(m_pArchivo.m_dtFecha);
	m_EDocumento.Text= m_pArchivo.m_szDocumento;
	m_EUbicacion.Text= m_pArchivo.m_szUbicacion;
	m_SArchivo.SetURL("");
	m_SArchivo.m_bDefaultClickProcess=true;
	m_SArchivo.SetWindowText(m_pArchivo.m_szArchivo);
	m_SArchivo.SetURL("");
	m_BEliminar.EnableWindow(!m_pArchivo.m_szArchivo.IsEmpty());

	return TRUE;
}

void CFichaTecnicaDocumentoDlg::OnBnClickedOk()
{
	if(m_EDocumento.Text.IsEmpty()) {
		SetErrorEx(&m_EDocumento, "El documento debe tener un nombre.", 2, "FichaTecnicaDocumentoDlg");
		return;
	}
	m_DTFecha.GetTime(m_pArchivo.m_dtFecha);
	m_pArchivo.m_szDocumento=m_EDocumento.Text;
	m_pArchivo.m_szUbicacion=m_EUbicacion.Text;
	OnOK();
}

void CFichaTecnicaDocumentoDlg::OnStnClickedSarchivo()
{
	if(m_pArchivo.GetID() && !m_pArchivo.m_szArchivo.IsEmpty() && !m_pArchivo.HasFile() ) { // cargamos el archivo de la base de datos

		AfxGetApp()->BeginWaitCursor();
		CString temp;
		if(m_bFichaTecnica)
			temp.Format("SELECT archivo FROM documentos_contrato WHERE id='%d'", m_pArchivo.GetID());
		else temp.Format("SELECT archivo FROM documentos_adquisicion WHERE id='%d'", m_pArchivo.GetID());
		m_pConector->QueryBinary(temp, 1, this);
		return;
	}
	if(!m_pArchivo.HasFile())
		return;

	CWaitCursor wait;
	CString archivo= CImport::GetTemporalPath(m_pArchivo.m_szArchivo);
	if(m_pArchivo.SaveFile(archivo))
		ShellExecute(NULL, "open", archivo, NULL,NULL,SW_SHOWNORMAL);
}

void CFichaTecnicaDocumentoDlg::OnBnClickedBbuscar()
{
	CFileDialog dlg(true);
	TCHAR nombrearchivo[MAX_PATH];
	dlg.GetOFN().lpstrFileTitle= nombrearchivo;
	dlg.GetOFN().nMaxFileTitle= MAX_PATH;
	
	if(dlg.DoModal()==IDOK) {	
		if(!m_pArchivo.SetFile(dlg.GetPathName())) {
			AfxMessageBox("No se puede tener acceso al archivo '" + dlg.GetPathName() + "'.\nCompruebe que el archivo no este siendo usado por otra aplicación.", MB_ICONERROR);
			return;
		}
		m_pArchivo.m_szArchivo= dlg.GetFileName();
		m_SArchivo.SetWindowText(m_pArchivo.m_szArchivo);
		m_SArchivo.SetURL("");
		m_SArchivo.SizeToContent();
		m_BEliminar.EnableWindow(!m_pArchivo.m_szArchivo.IsEmpty());
	}
}

LRESULT CFichaTecnicaDocumentoDlg::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	if(wParam==QUERY_RESULT) {
		CMySQLMessage query(lParam);
		if(query.GetID()==1) {
			m_pArchivo.SetFile(query.GetBinaryData());
			AfxGetApp()->EndWaitCursor();
			if(m_pArchivo.HasFile())
				OnStnClickedSarchivo();
		}
	}
	return 0;
}
void CFichaTecnicaDocumentoDlg::OnBnClickedBeliminararchivo()
{
	m_pArchivo.m_szArchivo="";
	m_pArchivo.GetArchivo()->RemoveAll();
	m_SArchivo.SetWindowText("");
	m_SArchivo.SetURL("");
	m_BEliminar.EnableWindow(false);
}
