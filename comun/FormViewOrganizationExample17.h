#pragma once
#include <conector/Conector.h>

class __declspec(dllexport) CFormViewOrganizationExample17 : public CConectorFormView
{
protected:
	CString		_m_szCodigo;
	CString		_m_szVersion;
	CString		_m_szFecha;
	DECLARE_DYNAMIC(CFormViewOrganizationExample17)
public:
	CFormViewOrganizationExample17(LPCTSTR lpszTemplateName);
	CFormViewOrganizationExample17(UINT nIDTemplat);
	~CFormViewOrganizationExample17(void);
	void SetParametros(const CString &codigo, const CString &version, const CString &fecha);
	CString GetCodigo() const;
	CString GetVersion() const;
	CString GetFecha() const;
};
