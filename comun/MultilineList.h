#pragma once

/*
 * CMultilineList custom control
 * Copyright (C) 2006 Dave Calkins (coder1024@gmail.com)
 *
 * This library is free software; you can redistribute it and/or modify it under
 * the terms of the GNU Lesser General Public License as published by the Free
 * Software Foundation; either version 2.1 of the License, or (at your option)
 * any later version.
 *
 * This library is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library; if not, write to the
 *
 *   Free Software Foundation, Inc.
 *   59 Temple Place, Suite 330
 *   Boston, MA 02111-1307 USA 
 *
 */

//******************************************************************************
// REVISION HISTORY
//------------------------------------------------------------------------------
// 2006.09.04 - initial release
//******************************************************************************

#include <map>
#include <utility>
# include <Componentes/Componentes.h>

// default column width in pixels; this is used if width for a column is
// not specified
#define DEFAULT_COLUMN_WIDTH 100

/**
 * A custom control which provides a multi-column list with varying row heights,
 * allowing multi-line text in the cells.  Cell text is wrapped as necessary and
 * may contain '\n' chars which will force line breaks.
 *
 * To use, set the overall size (# cols, # rows), the column headings, and widths
 * and then set individual cell text.
 *
 * When the current row selection changes, this control will send a WM_COMMAND
 * message to its parent with the LBN_SELCHANGE code.  i.e., it notifies its parent
 * of selection changes using the same technique used by the standard list box.
 *
 * There are 2 ways to use this control in your code.
 *
 * 1) You can create the control dynamically by adding an instance of this class
 *    to your parent window class and then calling Create() with the desired
 *    geometry
 * 2) You can also use the VS dialog editor to allow you to visually place the
 *    control.  To do this, create a custom control, position and size as
 *    desired, and then set the Class property to "CMultilineList" (without the
 *    double-quotes).  You can then right-click on the control and select
 *    "Add Variable" and then use that added variable in your code.
 */
class __declspec(dllexport) CMultilineList : public CListCtrlSize
{
public:

   CMultilineList();
	virtual ~CMultilineList();

   /**
    * Ensure the specified row is visible
    * @param row the row number [0...N-1]
    */
   void EnsureRowIsVisible(int row);

public: // windows message handlers

   /// called to erase the background
   afx_msg BOOL OnEraseBkgnd(CDC* pDC);

   /// called to paint the contents of the window
   afx_msg void OnPaint();

   /// called when the window has been resized
   afx_msg void OnSize(UINT nType, int cx, int cy);

   /// called when scrolling occurs using the vertical scrollbar
   afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

   /// called when scrolling occurs using the horizontal scrollbar
   afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

   /// called in response to mouse-wheel
   afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

   /// called when user clicks in the window
   afx_msg void OnLButtonDown(UINT nFlags, CPoint point);

protected:

   /// called at initialization
   virtual void PreSubclassWindow();

   // tracks the position of the top left of the visible area (# pixels relative to top and left of the list)
   int m_viewYPos;
   int m_viewXPos;

   /// maps row# to row height in pixels; values are invalidated by removing them; all values in here are valid
   CUIntArray m_rowHeights;

   // the below provide an offscreen rendering surface, allowing us to render
   // to that surface and then blt the resultant image into the window's DC
   CDC     m_offscreenDC;
   CBitmap m_offscreenBitmap;
   CSize   m_offscreenBitmapSize;

   // misc GDI objects used when rendering
   CPen m_gridPen;
   CFont m_defaultFont;
   CFont m_headerFont;

   /// ensures the offscreen drawing surface is available and sized to the window's client area
   BOOL PrepareOffscreenSurface();

   /// updates the state of the child controls to match the state of this control
   void UpdateChildControls();

   /// ensures a complete set of valid row heights is available
   void CalculateRowHeights();

   /// calcuates the content area rect in window client coords
   void GetContentRect(CRect & r) const;

   /// renders the content area (client area minus the border, header control, and scroll bar)
   void RenderContent(CDC & dc, CRect & r);

   DECLARE_DYNAMIC(CMultilineList)
   DECLARE_MESSAGE_MAP()
   virtual void RealUpdateSize();
public:
	afx_msg void OnHdnEndtrack(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnHdnTrack(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL GetSubItemRect(_In_ int iItem, _In_ int iSubItem, _In_ int nArea, _Out_ CRect& ref) const;
	virtual BOOL GetItemRect(_In_ int nItem, _Out_ LPRECT lpRect, _In_ UINT nCode) const;
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	virtual int HitTest(_In_ CPoint pt, _In_opt_ UINT* pFlags = NULL) const;

	BOOL DeleteItem(int nItem);
	BOOL DeleteAllItems();
	virtual BOOL SetItemText(int nItem,int nSubItem,LPCTSTR lpszText);
	virtual int InsertItem(int nItem,LPCTSTR lpszItem);
	virtual int InsertItem(int nItem,LPCTSTR lpszItem,int nImage);
	int	AddItem(LPCTSTR lpszItem);
};


