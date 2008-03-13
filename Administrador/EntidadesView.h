#pragma once



// CEntidadesView form view

class CEntidadesView : public CConectorFormView
{
	DECLARE_DYNCREATE(CEntidadesView)

protected:
	CEntidadesView();           // protected constructor used by dynamic creation
	virtual ~CEntidadesView();

public:
	enum { IDD = IDD_ENTIDADESVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
};


