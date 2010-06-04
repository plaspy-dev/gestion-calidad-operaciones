#pragma once
# include "comun.h"

// Cuadro de diálogo de CDlgUploadFile

class CDlgUploadFile : public CDialog
{
	DECLARE_DYNAMIC(CDlgUploadFile)
	int		m_nMaximo;
	DWORD	m_dwTamano;
public:
	CDlgUploadFile(CWnd* pParent = NULL);   // Constructor estándar
	virtual ~CDlgUploadFile();
	enum {
		query_insertar=1,
		query_actualizar,
		query_set,
	};

// Datos del cuadro de diálogo
	enum { IDD = IDD_DLGUPLOADFILE };
protected:
	time_t m_tmStartTime;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
public:
	afx_msg void OnBnClickedCancel();
public:
	virtual BOOL	OnInitDialog();
	CArchivosID		*m_pArchivo;
	CQuery			*m_pQuery;
	CString			m_szTitulo;
	CString			m_szID;
public:
	CStatic m_SProgreso;
	CConector *m_pConector;
	CString	m_szIndice;
public:
	CStatic m_SMensaje;
public:
	CTextProgressCtrl m_PCProgreso;
	LRESULT OnMySQLMensaje(WPARAM wParam, LPARAM lParam);
	void CreateUpdates();
	CString OffsetProcessPosition(int pos);
};
