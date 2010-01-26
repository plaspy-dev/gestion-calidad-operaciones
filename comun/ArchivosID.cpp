#include "StdAfx.h"
#include "ArchivosID.h"

CArchivosID::CArchivosID(const CString &archivo)
{
	m_dwID=0;
	SetFile(archivo);
	m_dtFecha.m_status= COleDateTime::error;
}

CArchivosID::CArchivosID(DWORD id/*=0*/) {
	
	m_dwID=id;
	m_dtFecha.m_status= COleDateTime::error;
}

CArchivosID::~CArchivosID(void)
{
}

void CArchivosID::SetID(DWORD id) {
	m_dwID=id;
}

bool CArchivosID::SetFile(const CString &archivo) {
	
	m_baArchivo.RemoveAll();
	CFile file;
	if(file.Open(archivo, CFile::modeRead)) {
		
		m_baArchivo.SetSize(file.GetLength());
		file.Read(m_baArchivo.GetData(), file.GetLength());
		file.Close();
		return true;
	}
	return false;
}

DWORD CArchivosID::GetID() const {
	return m_dwID;
}

CByteArray *CArchivosID::GetArchivo() {
	
	return &m_baArchivo;
}

bool CArchivosID::HasFile() const {

	return !m_baArchivo.IsEmpty();
}

void CArchivosID::Clean() {

	m_baArchivo.RemoveAll();
	m_dwID=0;
	m_szArchivo="";
	m_szDocumento="";
	m_dtFecha.m_status= COleDateTime::error;
	m_szUbicacion= "";
}

CArchivosID &CArchivosID::operator=(const CArchivosID &archivo) {
	if(&archivo!=this) {

		m_baArchivo.Copy(archivo.m_baArchivo);
		m_dwID= archivo.m_dwID;
		m_szArchivo= archivo.m_szArchivo;
		m_szDocumento= archivo.m_szDocumento;
		m_dtFecha= archivo.m_dtFecha;
		m_szUbicacion= archivo.m_szUbicacion;
	}
	return *this;	
}

bool CArchivosID::SaveFile(const CString &archivo) {
	
	if(m_baArchivo.IsEmpty())
		return false;
	DeleteFile(archivo);
	CFile file;
	if(file.Open(archivo, CFile::modeWrite | CFile::modeCreate)) {

		file.Write(m_baArchivo.GetData(), m_baArchivo.GetCount());
		file.Close();
		return true;
	}
	return false;
}

void CArchivosID::SetFile(const CByteArray *arreglo) {
	
	ASSERT(arreglo);
	if(arreglo) 
		m_baArchivo.Copy(*arreglo);
}
