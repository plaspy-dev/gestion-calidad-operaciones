#pragma once



// CFactibilidadYRevisionView form view

class CFactibilidadYRevisionView : public CFormView
{
	DECLARE_DYNCREATE(CFactibilidadYRevisionView)

protected:
	CFactibilidadYRevisionView();           // protected constructor used by dynamic creation
	virtual ~CFactibilidadYRevisionView();

public:
	enum { IDD = IDD_FACTIBILIDADYREVISIONVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};


