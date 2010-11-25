#pragma once
#include "afxwin.h"
#include "afxcmn.h"

# include "../comun/comun.h"
# include "../comun/Formulacion.h"

// CFactibilidadYRevisionView form view

class CFactibilidadYRevisionView : public CFormViewOrganizationExample17
{
	DECLARE_DYNCREATE(CFactibilidadYRevisionView)

protected:
	CFormulacion	*m_pFormulacion;
	CCalidadPrint	*m_pFormViewPrint;
	CString		m_szCurrentNumero;
	CString		m_szCurrentID;
	CString		m_szVerificacion;
	CStringArray	m_saCostosPrevios;
	CStringArray	m_saCostosVarios;
	CString		m_szOldMeses;
	CFactibilidadYRevisionView();           // protected constructor used by dynamic creation
	virtual ~CFactibilidadYRevisionView();

public:
	enum { IDD = IDD_FACTIBILIDADYREVISIONVIEW };
	enum {
		query_numero=1,
		query_factibilidad,
		query_presupuesto,
		query_costosprevios,
		query_recursoshumanos,
		query_varios,
		query_sharedpresupuesto,
		query_sharedcostosprevios,
		query_aiu,
		query_sharedcostosvarios,
		query_verificacion,
		query_objetoverificacion,
	};
	void Clean();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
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
	CEditFloat m_EMeses;
	CEditXP m_EObjeto;
	CEditXP m_EConsorciados;
	CEditXP m_EDatosConsorciados;
	CEditXP m_ENotasConsorcio;
	CEditXP m_ENotasAdicion;
	CEditXP m_ENotasValorARecibir;
	CListCtrlSize m_LCPresupuesto;
	CListCtrlSize m_LCCostosPrevios;
	CListCtrlSize m_LCRecursosHumanos;
	CListCtrlSize m_LCVarios;
	CCheckBoxSeparator m_CUnionTemporal;
	CButtonXP m_BMasCostosPrevios;
	CButtonXP m_BMasRecursosHumanos;
	CButtonXP m_BMasVarios;
	CButtonXP m_BCancelar;
	CButtonXP m_BAceptar;
	CButtonXP m_BMenosVarios;
	CButtonXP m_BMenosRecursosHumanos;
	CButtonXP m_BMenosCostosPrevios;
	CStaticSeparator m_SPresupuesto;
	CStaticSeparator m_SCostosPrevios;
	CStaticSeparator m_SRecursosHumanos;
	CStaticSeparator m_SCostosVarios;
	afx_msg void OnEnKillfocusEnumero();
	afx_msg void OnBnClickedBmenoscostosprevios();
	afx_msg void OnBnClickedBmascostosprevios();
	afx_msg void OnBnClickedBmenospersonal();
	afx_msg void OnBnClickedBaddpersonal();
	afx_msg void OnBnClickedBmenosvarios();
	afx_msg void OnBnClickedBmasvarios();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMRClickLcostosprevios(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLpersonal(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickLvarios(NMHDR *pNMHDR, LRESULT *pResult);

	afx_msg void OnEditarCostosPrevios();
	afx_msg void OnEditarPersonal();
	afx_msg void OnEditarVarios();
	CListCtrlSize m_LCAIU;
	CListCtrlSize m_LCSubtotal;
	CListCtrlSize m_LCResultados;
	LRESULT OnEditLista(WPARAM wParam, LPARAM lParam);
	void UpdateTotal();
	afx_msg void OnEnKillfocusEduracion();
	CStaticSeparator m_SSubTotal;
	CStaticSeparator m_SAIU;
	CStaticSeparator m_SResultados;
	afx_msg void OnBnClickedCuniontemporal();
	afx_msg void OnEnKillfocusEconsorciados();
	afx_msg void OnLvnKeydownLcostosprevios(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLpersonal(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownLvarios(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLvarios(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLPresupuesto(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLCostosPrevios(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLPersonal(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndEditLabelLAIU(NMHDR *pNMHDR, LRESULT *pResult);
	void OnFileSave();
	void OnUpdateFileSave(CCmdUI *pCmdUI);
	void OnFileSaveAs(UINT id);
	void OnFileSendMail();
	void OnFileSendMailRange(UINT id);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
public:
	CEditXP m_EVerificacion;
	afx_msg void OnEnKillfocusEdit1();
	CStatic m_SObjetoVerificacion;
	CButton m_BIr;
};


