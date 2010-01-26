#pragma once
# include <componentes/componentes.h>

class __declspec(dllexport) CArchivosID
{
	DWORD m_dwID;
	CByteArray m_baArchivo;
public:
	CString		m_szArchivo;
	CString		m_szDocumento;
	CMyTime		m_dtFecha;
	CString		m_szUbicacion;

// funciones
	CArchivosID(const CString &archivo);
	CArchivosID(DWORD id=0);
	~CArchivosID(void);
	DWORD GetID() const;
	void SetID(DWORD id);
	CByteArray *GetArchivo();
	bool HasFile() const;
	CArchivosID &operator=(const CArchivosID &archivo);
	bool	SetFile(const CString &archivo);
	void	SetFile(const CByteArray *arreglo);
	bool	SaveFile(const CString &archivo);
	void	Clean();
};
