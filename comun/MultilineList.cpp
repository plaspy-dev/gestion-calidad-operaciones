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

#include "stdafx.h"
#include "MultilineList.h"

// width of the internal borders used between cells/cols/rows
#define GRID_WIDTH              1

// spacing inside cells between the text and the cell borders
#define INNER_PADDING           2

// # pixels to scroll horizontally when using arrows
#define HORZSCROLL_PIXELS       25

IMPLEMENT_DYNAMIC(CMultilineList, CListCtrlSize)
BEGIN_MESSAGE_MAP(CMultilineList, CListCtrlSize)
   ON_WM_ERASEBKGND()
   ON_WM_PAINT()
   ON_WM_SIZE()
   ON_WM_VSCROLL()
   ON_WM_MOUSEWHEEL()
   ON_WM_HSCROLL()
   ON_WM_LBUTTONDOWN()
   ON_NOTIFY(HDN_ENDTRACKA, 0, &CMultilineList::OnHdnEndtrack)
   ON_NOTIFY(HDN_ENDTRACKW, 0, &CMultilineList::OnHdnEndtrack)
   ON_NOTIFY(HDN_TRACKA, 0, &CMultilineList::OnHdnTrack)
   ON_NOTIFY(HDN_TRACKW, 0, &CMultilineList::OnHdnTrack)
   ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

////////////////////////////////////////////////////////////////////////////////
//                                  PUBLIC
////////////////////////////////////////////////////////////////////////////////

CMultilineList::CMultilineList()
: m_viewYPos(0),
  m_viewXPos(0)
{
}

CMultilineList::~CMultilineList()
{
}

int CMultilineList::HitTest(_In_ CPoint pt, _In_opt_ UINT* pFlags /*= NULL*/) const {

	int result = -1;

	// ensure point is inside content area
	CRect cr;
	GetContentRect(cr);
	if (cr.PtInRect(pt))
	{
		// convert to list coords
		int listYPos = m_viewYPos + (pt.y - cr.top);

		// walk through the rows until we find one at the specified vertical location
		int row = 0;
		for (int yPos = 0; row < GetItemCount(); row++)
		{
			yPos+=m_rowHeights[row];
			if (yPos > listYPos)
			{
				break;
			}
		}

		// did we find a row?
		if (row < GetItemCount())
		{
			result = row;
		}
	}
	return result;
}

void CMultilineList::EnsureRowIsVisible(int row)
{
   ASSERT(row >= 0);
   ASSERT(row < GetItemCount());

   // ensure row heights are up to date
   CalculateRowHeights();

   // find top coord of specified row
   int rowYPos = 0;
   for (int _row = 0; _row < GetItemCount(); _row++)
   {
      if (_row == row)
      {
         break;
      }
      else
      {
         rowYPos += m_rowHeights[_row];
      }
   }

   // height of specified row
   int rowHeight = m_rowHeights[row];

   // content rect
   CRect cr;
   GetContentRect(cr);

   // top of row is above visible area
   if (rowYPos < m_viewYPos)
   {
      // scroll up so that top of view is the top of the row
      m_viewYPos = rowYPos;

      // update
      Invalidate(FALSE);
      UpdateChildControls();
   }
   // bottom of row is below visible area
   else if ((rowYPos + rowHeight) > (m_viewYPos + cr.Height()))
   {
      // assuming row is smaller than the viewable area,
      // scroll down so that bottom of view includes the bottom of the row
      if (rowHeight < cr.Height())
      {
         m_viewYPos += ((rowYPos + rowHeight) - (m_viewYPos + cr.Height()));
      }
      else
      {
         // if row is taller than the viewable area, then just scroll so
         // the top of the view is at the top of the row
         m_viewYPos = rowYPos;
      }

      // update
      Invalidate(FALSE);
      UpdateChildControls();
   }
}

void CMultilineList::PreSubclassWindow()
{
   PrepareOffscreenSurface();

   // create GDI objects used in rendering
   m_gridPen.CreatePen(PS_SOLID,GRID_WIDTH,GetSysColor(COLOR_WINDOWTEXT));

   // create default font matching parent's font
   LOGFONT lf;
   GetParent()->GetFont()->GetLogFont(&lf);
   m_defaultFont.CreateFontIndirect(&lf);
   lf.lfWeight = FW_BOLD;
   m_headerFont.CreateFontIndirect(&lf);
   CListCtrlSize::PreSubclassWindow();
}

void CMultilineList::OnSize(UINT nType, int cx, int cy)
{
   CListCtrlSize::OnSize(nType, cx, cy);
   UpdateChildControls();
}

void CMultilineList::UpdateChildControls()
{
	CalculateRowHeights();
   // get content rect
   CRect contentRect;
   GetContentRect(contentRect);

   // compute height of the entire list
   int totalHeight = 0;
   for (int i=0; i<GetItemCount(); i++)
   {
      totalHeight += m_rowHeights[i];
   }

   // should the vert scrollbar be enabled?
   SCROLLINFO si;
   ZeroMemory(&si,sizeof(SCROLLINFO));
   si.cbSize = sizeof(SCROLLINFO);
   si.fMask = SIF_ALL;
   GetScrollInfo(SB_VERT, &si);

   if (totalHeight <= contentRect.Height())
   {
	   si.nPos=0;
	   si.nMax=0;
	   SetScrollInfo(SB_VERT, &si,true);
   }
   else
   {
      // correct values for scrollbar
      int nMin = 0;
      int nMax = totalHeight;
      int nPage = contentRect.Height();
      int nPos = m_viewYPos;

      // if any of the values are different, update scrollbar
      if ((nMin != si.nMin) ||
          (nMax != si.nMax) ||
          (nPage != si.nPage) ||
          (nPos != si.nPos))
      {
         si.nMin = nMin;
         si.nMax = nMax;
         si.nPage = nPage;
         si.nPos = nPos;
		 SetScrollInfo(SB_VERT, &si);
      }
   }

   // compute total width of the list
   int totalWidth = 0;
   for (int col = 0; col < GetColumnCount(); col++)
   {
		totalWidth+=GetColumnWidth(col);
   }

   // get current scrollbar values
   ZeroMemory(&si,sizeof(SCROLLINFO));
   si.cbSize = sizeof(SCROLLINFO);
   si.fMask = SIF_ALL;
   GetScrollInfo(SB_HORZ, &si);

   // should horz scrollbar be enabled?
   if (totalWidth <= contentRect.Width())
   {
      // ensure its disabled and hidden
	   si.nPos=0;
		si.nMax=0;
	  SetScrollInfo(SB_HORZ, &si, true);
   }
   else
   {
      // correct values for scrollbar
      int nMin = 0;
      int nMax = totalWidth;
      int nPage = contentRect.Width();
      int nPos = m_viewXPos;

      // if any of the values are different, update scrollbar
      if ((nMin != si.nMin) ||
          (nMax != si.nMax) ||
          (nPage != si.nPage) ||
          (nPos != si.nPos))
      {
         si.nMin = nMin;
         si.nMax = nMax;
         si.nPage = nPage;
         si.nPos = nPos;

         SetScrollInfo(SB_HORZ, &si);
      }
   }
}

void CMultilineList::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) {

	GetItemRect(lpDrawItemStruct->itemID, &lpDrawItemStruct->rcItem, LVIR_BOUNDS);
	CListCtrlSize::DrawItem(lpDrawItemStruct);
}

BOOL CMultilineList::GetItemRect(_In_ int nItem, _Out_ LPRECT lpRect, _In_ UINT nCode) const {

	CListCtrlSize::GetItemRect(nItem, lpRect, nCode);
	if(nItem>=GetItemCount())
		return TRUE;

	// find top coord of specified row
	CRect rect;
	m_wndHeader.GetWindowRect(rect);
	int rowYPos = rect.Height();
	for (int _row = 0; _row < GetItemCount(); _row++)
	{
		if (_row == nItem)
		{
			break;
		}
		else
		{
			rowYPos += m_rowHeights[_row];
		}
	}

	// height of specified row
	lpRect->top= rowYPos;
	lpRect->bottom= lpRect->top + m_rowHeights[nItem];
	return TRUE;
}

BOOL CMultilineList::GetSubItemRect(_In_ int iItem, _In_ int iSubItem, _In_ int nArea, _Out_ CRect& ref) const {

	CListCtrlSize::GetSubItemRect(iItem, iSubItem, nArea, ref);

	if(iItem>=GetItemCount())
		return TRUE;

	ASSERT(iItem >= 0);
	// find top coord of specified row
	CRect rect;
	m_wndHeader.GetWindowRect(rect);
	int rowYPos = rect.Height();
	for (int _row = 0; _row < GetItemCount(); _row++)
	{
		if (_row == iItem)
		{
			break;
		}
		else
		{
			rowYPos += m_rowHeights[_row];
		}
	}

	// height of specified row
	ref.top= rowYPos;
	ref.bottom= ref.top + m_rowHeights[iItem];
	return TRUE;
}

void CMultilineList::CalculateRowHeights()
{
   CFont * origFont = m_offscreenDC.SelectObject(&m_defaultFont);
   CBitmap * origBitmap = m_offscreenDC.SelectObject(&m_offscreenBitmap);

   while(m_rowHeights.GetCount()>GetItemCount())
	   m_rowHeights.RemoveAt(m_rowHeights.GetCount()-1);

   for(int i=m_rowHeights.GetCount(); i<GetItemCount(); i++)
	   m_rowHeights.Add(0);

   // for all rows
   for (int row = 0; row < GetItemCount(); row++)
   {
      // if a row height is not already available for this row
      
     int rowHeight = 0;

     // compute heights of each cell, finding the tallest one
     for (int col = 0; col < GetColumnCount(); col++)
     {
		 CString texto= GetItemText(row, col);
		 if(texto.IsEmpty())
			 texto=" ";
		 CRect textRect; // (0,0,GetColumnWidth(col),0);

		GetSubItemRect(row, col, LVIR_LABEL, textRect);
		textRect= CRect(0,0,textRect.Width(),0);
        textRect.DeflateRect(INNER_PADDING,INNER_PADDING);
        int origRight = textRect.right;

        // compute cell height
        m_offscreenDC.DrawTextEx(texto,textRect,
           DT_CALCRECT|DT_LEFT|DT_NOPREFIX|DT_TOP|DT_WORDBREAK,
           NULL);

        textRect.right = origRight;
        textRect.InflateRect(INNER_PADDING,INNER_PADDING);
        textRect.bottom += GRID_WIDTH;

        if (textRect.bottom > rowHeight)
        {
           rowHeight = textRect.bottom;
        }
      }
         // store row height
		 m_rowHeights[row] = rowHeight;
   }

   m_offscreenDC.SelectObject(origBitmap);
   m_offscreenDC.SelectObject(origFont);
}


void CMultilineList::GetContentRect(CRect & r) const
{
	GetClientRect(r);
	CRect rect;
	m_wndHeader.GetWindowRect(rect);
	r.top+=rect.Height();
}

BOOL CMultilineList::OnEraseBkgnd(CDC* pDC)
{
   return TRUE;
}

void CMultilineList::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
   CListCtrlSize::OnVScroll(nSBCode, nPos, pScrollBar);

   CalculateRowHeights();

   // get content rect
   CRect cr;
   GetContentRect(cr);

   if ((nSBCode == SB_THUMBPOSITION) ||
       (nSBCode == SB_THUMBTRACK))
   {
      // set pos to specified absolute pos
      m_viewYPos = nPos;
   }

   else if (nSBCode == SB_PAGEUP)
   {
      // set pos up by 1 page
      m_viewYPos -= cr.Height();
   }

   else if (nSBCode == SB_PAGEDOWN)
   {  
      // compute height of the entire list
      int totalHeight = 0;
      int iRowHeights;
      for (iRowHeights = 0; iRowHeights<m_rowHeights.GetCount(); ++iRowHeights)
      {
         totalHeight += m_rowHeights[iRowHeights];
      }

      // move down by 1 page or to end if there's less
      // than one page remaining outside the view
      int remainingSpace = totalHeight - (m_viewYPos + cr.Height());
      if (remainingSpace < cr.Height())
      {
         m_viewYPos += remainingSpace;
      }
      else
      {
         m_viewYPos += cr.Height();
      }
   }

   else if ((nSBCode == SB_LINEUP) || (nSBCode == SB_LINEDOWN))
   {
      // determine top visible row
      int y1 = 0;
      int row = 0;
      for (int yPos = 0; row < GetItemCount(); row++)
      {
         int thisRowHeight = m_rowHeights[row];

         if ((yPos + thisRowHeight) > m_viewYPos)
         {
            break;
         }
         else
         {
            yPos += thisRowHeight;
         }
      }

      // determine remaining height in list (including and after the top visible row)
      int remainingHeight = 0;
      for (int row2 = row; row2 < GetItemCount(); row2++)
      {
         remainingHeight += m_rowHeights[row2];
      }

      // for scrolling up, use one row above the top visible row
      if (nSBCode == SB_LINEUP)
      {
         row--;
         if (row < 0)
            row = 0;
      }

      // move by the height of the top row
	  int deltaY = m_rowHeights.IsEmpty() ? 0 : m_rowHeights[row];
      if (nSBCode == SB_LINEUP)
      {
         deltaY *= -1;
      }

      // assuming there's more to scroll (or if we're scrolling up)
      if (remainingHeight > cr.Height() || (nSBCode == SB_LINEUP))
      {
         m_viewYPos += deltaY;

         if (m_viewYPos < 0)
         {
            m_viewYPos = 0;
         }
      }
   }

   // limit upward scrolling
   if (m_viewYPos < 0)
   {
      m_viewYPos = 0;
   }

   // update
   Invalidate(TRUE);
   UpdateChildControls();
}

void CMultilineList::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
   CListCtrlSize::OnHScroll(nSBCode, nPos, pScrollBar);

   // compute total width of the list
   int totalWidth = 0;
   for (int col = 0; col < GetColumnCount(); col++)
   {    
      totalWidth += GetColumnWidth(col);
   }

   if ((nSBCode == SB_THUMBPOSITION) ||
       (nSBCode == SB_THUMBTRACK))
   {
      // set pos to specified absolute pos
      m_viewXPos = nPos;
   }

   else if (nSBCode == SB_PAGELEFT)
   {
      CRect cr;
      GetContentRect(cr);

      // set pos up by left 1 page
      m_viewXPos -= cr.Width();
   }

   else if (nSBCode == SB_PAGERIGHT)
   {
      CRect cr;
      GetContentRect(cr);
      
      // move right by 1 page or to end if there's less
      // than one page remaining outside the view
      int remainingSpace = totalWidth - (m_viewXPos + cr.Width());
      if (remainingSpace < cr.Width())
      {
         m_viewXPos += remainingSpace;
      }
      else
      {
         m_viewXPos += cr.Width();
      }
   }

   else if (nSBCode == SB_LINELEFT)
   {      
      // set pos left by constant amount
      m_viewXPos -= HORZSCROLL_PIXELS;
   }

   else if (nSBCode == SB_LINERIGHT)
   {
      CRect cr;
      GetContentRect(cr);

      // don't scroll right unless there's more to scroll to
      if ((totalWidth - m_viewXPos) > cr.Width())
      {
         // set pos right by constant amount
         m_viewXPos += HORZSCROLL_PIXELS;
      }
   }

   // limit scrolling
   if (m_viewXPos < 0)
   {
      m_viewXPos = 0;
   }

   Invalidate(TRUE);
   UpdateChildControls();
}

BOOL CMultilineList::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
   // scroll up/down 1 line when mouse-wheel is used
   if (zDelta < 0)
   {
      OnVScroll(SB_LINEDOWN,0,NULL);
   }
   else
   {
      OnVScroll(SB_LINEUP,0,NULL);
   }

   return CListCtrlSize::OnMouseWheel(nFlags, zDelta, pt);
}

void CMultilineList::OnLButtonDown(UINT nFlags, CPoint point)
{
	// CListCtrlSize::OnLButtonDown(nFlags, point);
   // on click, select the row which was clicked on
	CalculateRowHeights();

	SetFocus();
   int old=SelectedIndex;
   SetItemState(old, NULL, LVIS_SELECTED);
   SelectedIndex= HitTest(point);

   Invalidate(FALSE);
   UpdateChildControls();

   // ensure the selected row is visible
   if (SelectedIndex >= 0)
   {
      EnsureRowIsVisible(SelectedIndex);
   }
   // sent notification message to parent window
   GetParent()->PostMessage(WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(),LBN_SELCHANGE),(LPARAM)GetSafeHwnd());
}

void CMultilineList::OnPaint()
{
	CPaintDC dc(this);

	// ensure offscreen rendering surface is ready
	if (!PrepareOffscreenSurface())
		return;

   // ensure GDI objects are ready and match current system preferences

   LOGPEN lp;
   m_gridPen.GetLogPen(&lp);
   if (lp.lopnColor != GetSysColor(COLOR_WINDOWTEXT))
   {
      m_gridPen.DeleteObject();
      m_gridPen.CreatePen(PS_SOLID,GRID_WIDTH,GetSysColor(COLOR_WINDOWTEXT));
   }

   // ensure row height calculations are up to date
   CalculateRowHeights();

   // get content area (client area minus child controls)
   CRect cr;
   GetClientRect(cr);

   CFont * origFont = m_offscreenDC.SelectObject(&m_defaultFont);
   CBitmap * origBitmap = m_offscreenDC.SelectObject(&m_offscreenBitmap);

   // render the content area
   CRect renderRect;
   GetContentRect(renderRect);
   RenderContent(m_offscreenDC,renderRect);

   // blt the rendered content from the offscreen area to the window
   dc.BitBlt(renderRect.left,renderRect.top,
      renderRect.Width(),renderRect.Height(),
      &m_offscreenDC,
      renderRect.left,renderRect.top,
      SRCCOPY);

   m_offscreenDC.SelectObject(origBitmap);
   m_offscreenDC.SelectObject(origFont);
}

BOOL CMultilineList::PrepareOffscreenSurface()
{
   CRect wr;
   GetWindowRect(wr);
   CSize ws = wr.Size();

   // not yet created or the size has changed
   if ((m_offscreenBitmap.GetSafeHandle() == NULL) ||
       (m_offscreenBitmapSize != ws))
   {
      CDC * pDC = GetDC();

      // create offscreen DC if necessary
      if (m_offscreenDC.GetSafeHdc() == NULL)
      {
         if (!m_offscreenDC.CreateCompatibleDC(pDC))
            return FALSE;
      }

      // delete existing bitmap (if there is one)
      if (m_offscreenBitmap.GetSafeHandle() != NULL)
      {
         m_offscreenBitmap.DeleteObject();
      }

      // create new bitmap sized to the window
      if (!m_offscreenBitmap.CreateCompatibleBitmap(pDC,ws.cx,ws.cy))
         return FALSE;

      // store the new size
      m_offscreenBitmapSize = ws;

      ReleaseDC(pDC);
   }

   return TRUE;
}

void CMultilineList::RenderContent(CDC & dc, CRect & r)
{
   dc.FillRect(r,CBrush::FromHandle(GetSysColorBrush(COLOR_WINDOW)));

   if (GetItemCount() <= 0)
   {
	   COLORREF clrText = ::GetSysColor(COLOR_HIGHLIGHT);
	   COLORREF clrTextBk = ::GetSysColor(COLOR_WINDOW);

	   // Save dc state
	   int nSavedDC = dc.SaveDC();

	   CRect rc;
	   GetWindowRect(&rc);
	   ScreenToClient(&rc);
	   dc.FillRect(rc, &CBrush(clrTextBk));

	   CRect rcH;
	   m_wndHeader.GetClientRect(rcH);
	   rc.top += rcH.bottom+5;

	   dc.SetTextColor(clrText);
	   dc.SetBkColor(clrTextBk);
	   dc.SelectStockObject(ANSI_VAR_FONT);
	   dc.DrawText(m_szVacia, rc, DT_CENTER| DT_WORDBREAK | DT_NOPREFIX | DT_NOCLIP);
	   dc.RestoreDC(nSavedDC);
	   return;
   }

   dc.SetBkMode(TRANSPARENT);
   dc.SetTextColor(GetSysColor(COLOR_WINDOWTEXT));

   CPen * origPen = dc.SelectObject(&m_gridPen);

   int y1 = 0;
   int row = 0;

   // determine top visible row and setup y1 to be the top of its rendering area
   for (int yPos = 0; row < GetItemCount(); row++)
   {
      int thisRowHeight = m_rowHeights[row];

      if ((yPos + thisRowHeight) > m_viewYPos)
      {
         y1 = r.top - (m_viewYPos - yPos);
         break;
      }
      else
      {
         yPos += thisRowHeight;
      }
   }

   int firstRenderedRow = row;
   DRAWITEMSTRUCT lpDrawItemStruct;
   lpDrawItemStruct.CtlID= GetDlgCtrlID();
   lpDrawItemStruct.hDC= dc;
   CRect rect;
	// for each row
   for (; (row < GetItemCount()) && (y1 <= r.bottom); row++)
   {
	   CRect rcHighlight;
	   GetItemRect(row, rcHighlight, LVIR_BOUNDS);

	   if (row == SelectedIndex && ((GetFocus() == this) || (GetStyle() & LVS_SHOWSELALWAYS)))
	   {
		   CRect bgRect(rcHighlight);
		   bgRect.InflateRect(INNER_PADDING,INNER_PADDING);
		   bgRect.bottom = bgRect.top + m_rowHeights[row] + GRID_WIDTH;
		   bgRect.top += GRID_WIDTH;
		   dc.SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));
		   dc.FillSolidRect(bgRect, HLS_TRANSFORM( ::GetSysColor(COLOR_HIGHLIGHT),  +80, -66));
		   // dc.SetTextColor(GetSysColor(COLOR_HIGHLIGHTTEXT));
		   dc.SetTextColor(GetSysColor(COLOR_WINDOWTEXT));
	   }
	   else
	   {
		   // else, ensure text color is set to the non-selected color
		   dc.SetTextColor(GetSysColor(COLOR_WINDOWTEXT));
	   }

		// start with zero height
	   int oldy= y1;
      int y2 = y1;
	  int x1=r.left-m_viewXPos;
	  
		// for each column
      for (int col = 0; (col < GetColumnCount()); col++)
      {
		  int x2 = x1 + GetColumnWidth(col);

		  GetSubItemRect(row, col, LVIR_LABEL, rect);
		  x1= rect.left;
		  x2= rect.right;
		  y1= rect.top;
		  y2= rect.bottom;

		  CRect textRect(x1,y1,x2,y1);

		  // determine the required size of the text, given the column width         
		  textRect.DeflateRect(INNER_PADDING,INNER_PADDING);
		  int origRight = textRect.right;
		  dc.DrawTextEx(GetItemText(row, col),textRect,
			  DT_CALCRECT|DT_LEFT|DT_NOPREFIX|DT_TOP|DT_WORDBREAK,
			  NULL);

		  textRect.right = origRight;

			// if this row is selected, fill in the background with the selection color and
			// set the text color

         textRect.bottom += INNER_PADDING;
         textRect.bottom += GRID_WIDTH;

			// ensure tallest cell is stored
         if (textRect.bottom > y2)
         {
            y2 = textRect.bottom;
         }

		 LV_COLUMN lvc;
		 lvc.mask = LVCF_FMT | LVCF_WIDTH;
		 GetColumn(col, &lvc);

		 UINT nJustify = DT_LEFT;
		 switch(lvc.fmt & LVCFMT_JUSTIFYMASK)
		 {
			 case LVCFMT_RIGHT:
				 nJustify = DT_RIGHT;
				 break;
			 case LVCFMT_CENTER:
				 nJustify = DT_CENTER;
				 break;
			 default:
				 break;
		 }

			// render the cell text
         dc.DrawTextEx(GetItemText(row, col),textRect,
            nJustify |DT_NOPREFIX|DT_TOP|DT_WORDBREAK,
            NULL);

         x1 = x2;
      }
	  if ( GetItemState(row, LVIS_FOCUSED) & LVIS_FOCUSED && (GetFocus() == this)) {

		  CPen pen, *oldpen;
		  pen.CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_HIGHLIGHT));
		  oldpen= dc.SelectObject(&pen);
		  dc.SelectObject(::GetStockObject (NULL_BRUSH));
		  rcHighlight.DeflateRect(0,0,0,1);
		  dc.Rectangle(rcHighlight);
		  dc.SelectObject(oldpen);
	  }
      y1 = y2;
   }

   dc.SelectObject(origPen);
}

void CMultilineList::RealUpdateSize() {
	
	CRect rect,rectthis;
	GetWindowRect(&rectthis);
	GetParent()->ScreenToClient(&rectthis);
	m_sizeDelta.cy= rectthis.bottom;
	m_sizeDelta.cx= rectthis.right;

	SetRedraw(false);
	GetParent()->SetRedraw(false);
	MoveWindow(rectthis.left, rectthis.top,m_sizeMin.cx, m_sizeMin.cy);
	AutoSizeColumns();

	if( GetItemCount()) {
		
		CalculateRowHeights();
		GetItemRect(0, &rect, LVIR_BOUNDS);

		int alto=0;
		for(int i=0; i<GetItemCount(); i++) {

			alto+= m_rowHeights[i];
		}
		CRect rectheader;
		GetHeaderCtrl().GetWindowRect(rectheader);
		alto+=rectheader.Height();
		alto+= 7*GetItemCount();
		int count= alto;

		if(m_sizeMax.cy!=-1 && count>m_sizeMax.cy) 
			count= m_sizeMax.cy;
		if( count< m_sizeMin.cy)
			count= m_sizeMin.cy;
		int ancho=rect.Width()+10;

		if( m_sizeMax.cx!=-1 && ancho>m_sizeMax.cx) 
			ancho= m_sizeMax.cx;
		if( ancho< m_sizeMin.cx)
			ancho= m_sizeMin.cx;
		rectthis.bottom= rectthis.top+count;
		rectthis.right= rectthis.left+ancho;
	} else {
		rectthis.bottom= rectthis.top + m_sizeMin.cy;
		rectthis.right= rectthis.left+ m_sizeMin.cx;
	}
	m_sizeDelta.cy-= rectthis.bottom;
	m_sizeDelta.cx-= rectthis.right;

	MoveWindow(rectthis);
	SetRedraw(true);
	GetParent()->SetRedraw(true);
	UpdateCtrlItems();
	GetParent()->RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE  | RDW_ALLCHILDREN);

	for(int i=0; i<m_pArrayControles.GetCount(); i++) {
		CWnd *control= (CWnd *) m_pArrayControles[i];
		if( control && ::IsWindow(*control) && control->IsWindowVisible()) {
			int row, col;
			GetCurrentPos(col, row);
			CRect rect;
			EnsureVisible(row,true);
			GetSubItemRect(row,col,LVIR_LABEL,rect);
			control->MoveWindow( rect.left, rect.top, rect.Width(), rect.Height());
		}
	}
	GetParent()->RedrawWindow();
}

void CMultilineList::OnHdnEndtrack(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	UpdateChildControls();

	/*SCROLLINFO si;
	ZeroMemory(&si,sizeof(SCROLLINFO));
	si.cbSize = sizeof(SCROLLINFO);
	si.fMask = SIF_POS;
	GetScrollInfo(SB_HORZ, &si);
	m_viewXPos= si.nPos;

	GetScrollInfo(SB_HORZ, &si);
	m_viewYPos= si.nPos;*/

	Invalidate(TRUE);
	*pResult = 0;
}

void CMultilineList::OnHdnTrack(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	Invalidate(TRUE);
	UpdateChildControls();
	*pResult = 0;
}

void CMultilineList::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Agregue aquí su código de controlador de mensajes o llame al valor predeterminado
	CListCtrlSize::OnLButtonUp(nFlags, point);
}


BOOL CMultilineList::DeleteItem(int nItem) {

	CWaitCursor wait;
	BOOL retorno= CListCtrlSize::DeleteItem(nItem);
	UpdateChildControls();
	return retorno;
}

BOOL CMultilineList::DeleteAllItems() {

	BOOL retorno= CListCtrlSize::DeleteAllItems();
	UpdateChildControls();
	return retorno;
}

BOOL CMultilineList::SetItemText(int nItem,int nSubItem,LPCTSTR lpszText) {

	BOOL retorno= CListCtrlSize::SetItemText(nItem,nSubItem,lpszText);
	UpdateChildControls();
	return retorno;
}

int CMultilineList::InsertItem(int nItem,LPCTSTR lpszItem) {

	int retorno= CListCtrlSize::InsertItem(nItem,lpszItem);
	UpdateChildControls();
	return retorno;
}

int CMultilineList::InsertItem(int nItem,LPCTSTR lpszItem,int nImage) {

	int retorno= CListCtrlSize::InsertItem(nItem,lpszItem,nImage);
	UpdateChildControls();
	return retorno;
}

int	CMultilineList::AddItem(LPCTSTR lpszItem) {

	int retorno= CListCtrlSize::AddItem(lpszItem);
	UpdateChildControls();
	return retorno;
}