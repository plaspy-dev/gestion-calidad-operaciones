// DlgUploadFile.cpp: archivo de implementación
//

#include "stdafx.h"
#include "comun.h"
#include "DlgUploadFile.h"
# define MAX_BYTES (8*1024) // bits*kb
# include <math.h>
// Cuadro de diálogo de CDlgUploadFile

IMPLEMENT_DYNAMIC(CDlgUploadFile, CDialog)

CDlgUploadFile::CDlgUploadFile(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgUploadFile::IDD, pParent)
{
	m_szIndice="id";
	m_nMaximo=0;
	m_pConector=NULL;
}

CDlgUploadFile::~CDlgUploadFile()
{
}

void CDlgUploadFile::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SPROGRESO, m_SProgreso);
	DDX_Control(pDX, IDC_SMENSAJE, m_SMensaje);
	DDX_Control(pDX, IDC_PPROGRESO, m_PCProgreso);
}


BEGIN_MESSAGE_MAP(CDlgUploadFile, CDialog)
	ON_BN_CLICKED(IDOK, &CDlgUploadFile::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CDlgUploadFile::OnBnClickedCancel)
	ON_MESSAGE(WM_MYSQL, OnMySQLMensaje)
END_MESSAGE_MAP()


// Controladores de mensajes de CDlgUploadFile
// CDlgProgreso message handlers

void CDlgUploadFile::OnBnClickedOk()
{
	// OnOK();
}

void CDlgUploadFile::OnBnClickedCancel()
{
	// OnCancel();
}

void CDlgUploadFile::CreateUpdates() {

	CString temp,consulta;
	temp.Format("%s='%d'", m_szIndice, m_pArchivo->GetID());
	int tamano= MAX_BYTES;

	for(int i=1; i<m_nMaximo; i++) {

		CQuery query(m_pQuery->GetTabla());
		CByteArray arreglo;

		if(i==m_nMaximo-1) {
			tamano= m_dwTamano-i*MAX_BYTES;
		}

		arreglo.SetSize(tamano);
		memcpy(arreglo.GetData(),m_pArchivo->GetArchivo()->GetData()+i*MAX_BYTES,tamano);
		query.SetBinario("archivo", arreglo);
		consulta= query.GetUpdate(temp);
		consulta.Replace("archivo=", "archivo=CONCAT(archivo,");
		consulta.Replace(" WHERE " + m_szIndice + "=", ") WHERE " + m_szIndice + "=");
		m_pConector->Query(consulta, query_actualizar, this);
	}
}

BOOL CDlgUploadFile::OnInitDialog()
{
	CDialog::OnInitDialog();

	ASSERT(m_pArchivo);
	ASSERT(m_pQuery);

	if(!m_pConector)
		m_pConector= (CConector* )AfxGetMainWnd()->SendMessage(WM_QUERYCONECTOR);
	
	CStringArray resultado;
	DWORD	dwMaxSize=0;
	CString temp;

	if(m_pConector->Find("SHOW VARIABLES LIKE 'max_allowed_packet';",this, &resultado)!=-1) {

		dwMaxSize= atoi(resultado[1]);
	}
	m_dwTamano= m_pArchivo->GetArchivo()->GetCount();

	time(&m_tmStartTime);

	if(m_dwTamano>dwMaxSize) {

		char tamano[MAX_PATH],tamano2[MAX_PATH];
		StrFormatByteSize(dwMaxSize, tamano, MAX_PATH);
		StrFormatByteSize(m_dwTamano, tamano2, MAX_PATH);

		temp.Format("No se pudo subir el archivo tamaño maximo de archivo '%s'.\n'%s' ==> '%s'", tamano, m_pArchivo->m_szArchivo, tamano2);
		MessageBox(temp, NULL, MB_ICONERROR);
		OnCancel();
		return FALSE;
	}
	m_nMaximo= ceil((double)m_dwTamano/MAX_BYTES); // numero de iteraciones

	if(m_pArchivo->GetID()==0) {
		
		CByteArray arreglo;
		arreglo.SetSize(m_nMaximo==1 ? m_dwTamano : MAX_BYTES);
		memcpy(arreglo.GetData(),m_pArchivo->GetArchivo()->GetData(),m_nMaximo==1 ? m_dwTamano : MAX_BYTES);
		m_pQuery->SetBinario("archivo", arreglo);
		m_pConector->Query(m_pQuery->GetInsert(), query_insertar, this);
	} else {
		
		CByteArray arreglo;
		arreglo.SetSize(m_nMaximo==1 ? m_dwTamano : MAX_BYTES);
		memcpy(arreglo.GetData(),m_pArchivo->GetArchivo()->GetData(),m_nMaximo==1 ? m_dwTamano : MAX_BYTES);
		m_pQuery->SetBinario("archivo", arreglo);

		temp.Format("%s='%d'", m_szIndice, m_pArchivo->GetID());

		m_pConector->Query(m_pQuery->GetUpdate(temp), query_insertar, this);
		CreateUpdates();
	}

	SetWindowText(m_szTitulo);

	m_PCProgreso.SetRange(0, m_nMaximo);
	m_PCProgreso.SetPos(0);

	temp.Format("%d de %d", m_PCProgreso.GetPos()*MAX_BYTES,m_dwTamano);
	m_SMensaje.SetWindowText(temp);
	m_SProgreso.SetWindowText("Calculando...");
	return TRUE;
}

CString CDlgUploadFile::OffsetProcessPosition(int pos)
{
	CString cadena;

	time_t tmCurrentTime;
	time(&tmCurrentTime);
	//calculate the last interval
	CTimeSpan LastTimeInterval(tmCurrentTime-m_tmStartTime);
	long lTotalElapsedSec = LastTimeInterval.GetTotalSeconds();

	//the estimated time left in seconds
	double dRemainingSecs=((m_nMaximo-pos)*lTotalElapsedSec)/pos;
	CTimeSpan TempSpan((long)dRemainingSecs);

	if(TempSpan.GetTotalSeconds()<=60) {
		if(TempSpan.GetSeconds()==1)
			cadena= TempSpan.Format("Falta %S segundo");
		else cadena= TempSpan.Format("Faltan %S segundos");
	} else if(TempSpan.GetTotalMinutes()<=60) {
		if(TempSpan.GetMinutes()==1)
			cadena = TempSpan.Format("Faltan %M minutos");
		else cadena = TempSpan.Format("Falta %M minuto");
		if(TempSpan.GetSeconds()==1)
			cadena+= TempSpan.Format(" y %S segundo");
		else if(TempSpan.GetSeconds()>1)
			cadena+= TempSpan.Format(" y %S segundos");
	} else {
		if(TempSpan.GetHours()==1)
			cadena = TempSpan.Format("Faltan %H horas");
		else cadena = TempSpan.Format("Falta %H hora");
		if(TempSpan.GetMinutes()==1)
			cadena += TempSpan.Format(",%M minutos");
		else if(TempSpan.GetMinutes()>1)
			cadena += TempSpan.Format(",%M minuto");
		if(TempSpan.GetSeconds()==1)
			cadena+= TempSpan.Format(" y %S segundo");
		else if(TempSpan.GetSeconds()==0)
			cadena+= TempSpan.Format(" y %S segundos");
	}
	cadena.Replace(" 0", " ");
	return cadena;
}

LRESULT CDlgUploadFile::OnMySQLMensaje(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage query(lParam);
	if(wParam==QUERY_RESULT) {
		if(query.GetID()==query_insertar) {
			m_szID=query[0];
		} 
	} else if(wParam==THREAD_END) {
		if(query.GetID()!=query_set) {

			if(query.GetID()==query_insertar) {
				m_pArchivo->SetID(atoi(m_szID));
				CreateUpdates();
			}

			int pos= m_PCProgreso.StepIt()+1;
			if(pos==m_nMaximo) {
				OnOK();
			} else {
				CString temp;
				
				char tamano[MAX_PATH],tamano2[MAX_PATH];
				StrFormatByteSize((pos-1)*MAX_BYTES, tamano, MAX_PATH);
				StrFormatByteSize(m_dwTamano, tamano2, MAX_PATH);

				temp.Format("%s de %s", tamano,tamano2);
				m_SMensaje.SetWindowText(temp);
				m_SProgreso.SetWindowText(OffsetProcessPosition(pos));
			}
		}
	}
	return 0;
}
