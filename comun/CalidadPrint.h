#pragma once
# include <JPrint\JPrint.h>

class __declspec(dllexport) CCalidadPrint : public CPrintFormView
{
protected:
	HANDLE		m_bitmap;
public:
	CCalidadPrint(void);
public:
	virtual ~CCalidadPrint(void);
	virtual void PrintHeader(CDC* pDC, CPrintInfo* pInfo);
	virtual void PrintFooter(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo, bool first=true);
	void SetBmpHeader(const CString &szRuta);
};
