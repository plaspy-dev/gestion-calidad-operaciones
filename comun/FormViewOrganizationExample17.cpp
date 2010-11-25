#include "StdAfx.h"
#include "FormViewOrganizationExample17.h"

IMPLEMENT_DYNAMIC(CFormViewOrganizationExample17, CConectorFormView)

CFormViewOrganizationExample17::CFormViewOrganizationExample17(LPCTSTR lpszTemplateName) : CConectorFormView(lpszTemplateName)
{
}

CFormViewOrganizationExample17::CFormViewOrganizationExample17(UINT nIDTemplate) : CConectorFormView(nIDTemplate)
{
}

CFormViewOrganizationExample17::~CFormViewOrganizationExample17(void)
{
}

void CFormViewOrganizationExample17::SetParametros(const CString &codigo, const CString &version, const CString &fecha) {

	_m_szCodigo= codigo;
	_m_szVersion= version;
	_m_szFecha= fecha;
}

CString CFormViewOrganizationExample17::GetCodigo() const {

	return _m_szCodigo;
}

CString CFormViewOrganizationExample17::GetVersion() const {

	return _m_szVersion;
}

CString CFormViewOrganizationExample17::GetFecha() const {

	return _m_szFecha;
}
