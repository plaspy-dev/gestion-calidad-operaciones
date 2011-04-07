#pragma once
#include "afxdtctl.h"


// Cuadro de diálogo de CFechasDlg

class CFechasDlg : public CDialog
{
	DECLARE_DYNAMIC(CFechasDlg)

public:
	CFechasDlg(CWnd* pParent = NULL);   // Constructor estándar
	virtual ~CFechasDlg();

// Datos del cuadro de diálogo
	enum { IDD = IDD_FECHASDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	CDateTimeCtrl m_DTDesde;
	CDateTimeCtrl m_DTHasta;
	CMyTime			m_dtDesde;
	CMyTime			m_dtHasta;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
