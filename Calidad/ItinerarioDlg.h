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
	CString	m_szLugar;
	CString	m_szActividad;
	CString	m_szTemas;
	CString	m_szParticipantes;
	CString	m_szAuditor;
	CString	m_szDuracion;
public:
	CDateTimeCtrl m_DTInicio;
	CButtonXP m_EAceptar;
	CButtonXP m_ECancelar;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	CEditXP m_ELugar;
	CEditXP m_EActividad;
	CEditXP m_ETemas;
	CEditXP m_EParticipantes;
	CEditXP m_EAuditor;
	CEditXP m_EDuracion;
};
