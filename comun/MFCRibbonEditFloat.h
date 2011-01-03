#pragma once

// CMFCRibbonEditFloatFloat
class CMFCRibbonEditFloatCtrl;

class __declspec(dllexport) CMFCRibbonEditFloat : public CMFCRibbonButton
{
	friend class CMFCRibbonEditFloatCtrl;

	DECLARE_DYNCREATE(CMFCRibbonEditFloat)

	// Construction:
public:
	CMFCRibbonEditFloat(UINT nID, int nWidth, LPCTSTR lpszLabel = NULL, int nImage = -1);
	virtual ~CMFCRibbonEditFloat();

protected:
	CMFCRibbonEditFloat();

	// Attributes:
public:
	CString GetEditText() const { return m_strEdit; };
	void SetNumber(CString strText);
	void SetEditText(CString strText);
	CString GetNumber();

	void SetTextAlign(int nAlign); // ES_LEFT, ES_CENTER or ES_RIGHT
	int GetTextAlign() const { return m_nAlign; }

	int GetWidth(BOOL bInFloatyMode = FALSE) const { return bInFloatyMode ? m_nWidthFloaty : m_nWidth; }
	void SetWidth(int nWidth, BOOL bInFloatyMode = FALSE);

	// Overrides
public:
	virtual BOOL HasLargeMode() const { return FALSE; }
	virtual BOOL HasCompactMode() const { return TRUE; }

	virtual CSize GetIntermediateSize(CDC* pDC);
	virtual CSize GetCompactSize(CDC* pDC);

	virtual void Redraw();
	virtual void OnHighlight(BOOL bHighlight);

	virtual BOOL IsHighlighted() const { return m_bIsHighlighted || m_bIsEditFocused; }
	virtual BOOL HasFocus() const { return m_bIsEditFocused; }

	virtual void OnDraw(CDC* pDC);
	virtual void OnDrawOnList(CDC* pDC, CString strText, int nTextOffset, CRect rect, BOOL bIsSelected, BOOL bHighlighted);

	virtual void OnDrawLabelAndImage(CDC* pDC);

	virtual void OnLButtonDown(CPoint point);
	virtual void OnLButtonUp(CPoint point);

	virtual void CopyFrom(const CMFCRibbonBaseElement& src);

	virtual BOOL CanBeStretched() { return FALSE; }

	virtual void OnAfterChangeRect(CDC* pDC);
	virtual void OnShow(BOOL bShow);

	virtual CMFCRibbonEditFloatCtrl* CreateEdit(CWnd* pWndParent, DWORD dwEditStyle);

	virtual void OnEnable(BOOL bEnable);
	virtual void DropDownList() {}
	virtual BOOL OnKey(BOOL bIsMenuKey);

	virtual void OnRTLChanged(BOOL bIsRTL);
	virtual void DestroyCtrl();

	virtual BOOL SetACCData(CWnd* pParent, CAccessibilityData& data);	

	// Operations:
protected:
	void CommonInit ();
	void RepositionRibbonEditCtrl ();


	// Attributes:
protected:
	int  m_nWidth;
	int  m_nWidthFloaty;
	int  m_nMin;
	int  m_nMax;
	int  m_nAlign;
	int  m_nLabelImageWidth;

	BOOL m_bHasDropDownList;
	BOOL m_bIsEditFocused;

	CString m_strEdit;
	CMFCRibbonEditFloatCtrl* m_pWndEdit;
};

/////////////////////////////////////////////////////////////////////////////
// CMFCRibbonEditFloatCtrl

class CMFCRibbonEditFloatCtrl : public CEditFloat
{
	friend class CMFCRibbonEditFloat;

	// Construction
public:
	CMFCRibbonEditFloatCtrl(CMFCRibbonEditFloat& edit);

	// Attributes
protected:
	CMFCRibbonEditFloat& m_edit;
	BOOL m_bTracked;
	BOOL m_bIsHighlighted;
	BOOL m_bIsContextMenu;
	CString m_strOldText;

	// Overrides
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	// Implementation
public:
	virtual ~CMFCRibbonEditFloatCtrl();

protected:
	//{{AFX_MSG(CMFCRibbonEditFloatCtrl)
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM,LPARAM);
	afx_msg void OnChange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	BOOL ProcessClipboardAccelerators(UINT nChar);
};


