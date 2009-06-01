#pragma once
#include "afxdtctl.h"
#include "afxwin.h"


// CItinerarioDlg dialog

class CItinerarioDlg : public CDialog
{
	DECLARE_DYNAMIC(CItinerarioDlg)

public:
	CItinerarioDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CItinerarioDlg();

// Dialog Data
	enum { IDD = IDD_ITINERARIODLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public: // variables
	CMyTime m_dtInicio;
	CMyTime m_dtFin;
	CString m_szAuditor;
	CString m_szProceso;
	CString m_szResponsable;
	CString m_szRequisito;
public:
	CDateTimeCtrl m_DTInicio;
	CDateTimeCtrl m_DTFin;
	CEditXP m_EAuditor;
	CEditXP m_EProceso;
	CEditXP m_EResponsable;
	CEditXP m_ERequisito;
	CButtonXP m_EAceptar;
	CButtonXP m_ECancelar;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
};
