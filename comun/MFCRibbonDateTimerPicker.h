#pragma once

class CMFCRibbonDateTimerPicker;

class CMFCRibbonDateTimeCtrl : public CDateTimeCtrl
{
	friend class CMFCRibbonDateTimerPicker;
	// Construction
public:
	CMFCRibbonDateTimeCtrl(CMFCRibbonDateTimerPicker& edit);

	// Attributes
protected:
	CMFCRibbonDateTimerPicker& m_edit;
	BOOL m_bTracked;
	BOOL m_bIsHighlighted;
	BOOL m_bIsContextMenu;
	CString m_strOldText;

	// Overrides
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	// Implementation
public:
	virtual ~CMFCRibbonDateTimeCtrl();

protected:
	//{{AFX_MSG(CMFCRibbonRichEditCtrl)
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


// CMFCRibbonDateTimerPicker

class __declspec(dllexport) CMFCRibbonDateTimerPicker : public CMFCRibbonButton
{
	friend class CMFCRibbonDateTimeCtrl;
	DECLARE_DYNAMIC(CMFCRibbonDateTimerPicker)

public:
	CMFCRibbonDateTimerPicker(UINT nID, int nWidth, LPCTSTR lpszLabel = NULL, int nImage = -1);
	virtual ~CMFCRibbonDateTimerPicker();

protected:
	CMFCRibbonDateTimerPicker();

	// Attributes:
public:
	void GetTime(COleDateTime &tiempo);
	void SetTime(const COleDateTime &tiempo);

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

	virtual CMFCRibbonDateTimeCtrl* CreateEdit(CWnd* pWndParent, DWORD dwEditStyle);

	virtual void OnEnable(BOOL bEnable);
	virtual void DropDownList() {}
	virtual BOOL OnKey(BOOL bIsMenuKey);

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
	int  m_nLabelImageWidth;

	BOOL m_bHasDropDownList;
	BOOL m_bIsEditFocused;

	CString m_strEdit;
	CMFCRibbonDateTimeCtrl* m_pWndDateTime;
};


