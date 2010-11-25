#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"
# include "../comun/comun.h"


// CPerfilDeCargoView form view

class CPerfilDeCargoView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CPerfilDeCargoView)

	CString m_szCurrentID;
	CString m_szOldNumero;
	CStringArray m_saHabilidades;
	CCalidadPrint	*m_pFormViewPrint;
protected:
	CPerfilDeCargoView();           // protected constructor used by dynamic creation
	virtual ~CPerfilDeCargoView();

public:
	enum { IDD = IDD_PERFILDECARGOVIEW };
	enum {
		query_perfil=1,
		query_habilidades,
		query_numero,
		query_habilidades_perfil,
		query_contratos,
	};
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
	afx_msg void OnDestroy();
	CEditXP m_ENumero;
	CDateTimeCtrl m_DTFecha;
	CEditXP m_ECargo;
	CEditXP m_EPersonasACargo;
	CEditXP m_EReportaA;
	CEditXP m_ETipoDeContrato;
	CEditXP m_EVacantes;
	CEditFloat m_EMonto;
	CEditXP m_ETipoSalario;
	CEditXP m_EPlazo;
	CEditXP m_EDescripcion;
	CButton m_BDisponibilidadParaViajar;
	CEditXP m_ENivelDeEstudio;
	CEditXP m_EFormacion;
	CEditXP m_EAnos;
	CEditXP m_ECargoDe;
	CEditXP m_EArea;
	CEditXP m_EAdicional;
	CListCtrlXP m_LCHabilidades;
	CEditXP m_EObservaciones;
	CButtonXP m_BAceptar;
	CButtonXP m_BCancelar;

	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMRClickLhabilidades(NMHDR *pNMHDR, LRESULT *pResult);
	CComboBoxXP m_CBContrato;
	CButtonXP m_BFiltro;
	afx_msg void OnBnClickedBfiltro();
	CEditXP m_ETiempoEjecucion;
	CComboBoxXP m_CBGenero;
	CComboBoxXP m_CBDisponibilidad;
	afx_msg void OnLvnEndEditLabelLHabilidades(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
	LRESULT OnUpdateContratos(WPARAM wParam, LPARAM lParam);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
};


