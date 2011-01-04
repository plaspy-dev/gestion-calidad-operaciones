#include "StdAfx.h"
#include "ColorListCtrl.h"

IMPLEMENT_DYNAMIC(CColorListCtrl, CListCtrlXP)

class CColorItem {
public:
	CColorItem(COLORREF color, bool negrilla) {

		m_dwColor= color;
		m_bNegrilla= negrilla;
	}
	COLORREF m_dwColor;
	bool  m_bNegrilla;
};

CColorListCtrl::CColorListCtrl(void)
{
}

CColorListCtrl::~CColorListCtrl(void)
{
	POSITION pos;
	DWORD_PTR key;
	CColorItem *valor;

	for (pos = m_pMapaDeColores.GetStartPosition(); pos != NULL;)
	{
		m_pMapaDeColores.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		delete valor;
	}
}

DWORD CColorListCtrl::GetColorText(int fila) {

	CColorItem *item=(CColorItem *) m_pMapaDeColores.GetValueAt((void *)fila);
	return item ? item->m_dwColor : 0;
}

void CColorListCtrl::SetColorText(int fila, COLORREF color, bool negrilla/*= false */) {

	m_pMapaDeColores[(void *)fila]= new CColorItem(color, negrilla);
}

void CColorListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) {

	CColorItem *colores= (CColorItem *)m_pMapaDeColores.GetValueAt((void *)lpDrawItemStruct->itemID);
	if(!colores) {
	
		CListCtrlXP::DrawItem(lpDrawItemStruct);
		return;
	}
	
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rcItem(lpDrawItemStruct->rcItem);
	int nItem = lpDrawItemStruct->itemID;
	CImageList* pImageList;

	// Save dc state
	int nSavedDC = pDC->SaveDC();

	// Get item image and state info
	LV_ITEM lvi;
	lvi.mask = LVIF_IMAGE | LVIF_STATE;
	lvi.iItem = nItem;
	lvi.iSubItem = 0;
	lvi.stateMask = 0xFFFF;
	GetItem(&lvi);

	// Should the item be highlighted
	BOOL bHighlight =((lvi.state & LVIS_DROPHILITED)
		|| ( (lvi.state & LVIS_SELECTED)
		&& ((GetFocus() == this)
		|| (GetStyle() & LVS_SHOWSELALWAYS)
		)
		)
		);


	pDC->SetTextColor(colores->m_dwColor);
	CFont *oldfont;
	if(colores->m_bNegrilla) {

		oldfont= pDC->GetCurrentFont();
		LOGFONT lg;
		oldfont->GetLogFont(&lg);
		lg.lfWeight= FW_BOLD;
		CFont fuente;
		fuente.CreateFontIndirect(&lg);
		oldfont= pDC->SelectObject(&fuente);
	}

	// Get rectangles for drawing
	CRect rcBounds, rcLabel, rcIcon;
	GetItemRect(nItem, rcBounds, LVIR_BOUNDS);
	GetItemRect(nItem, rcLabel, LVIR_LABEL);
	GetItemRect(nItem, rcIcon, LVIR_ICON);
	CRect rcCol( rcBounds );

	CString sLabel = GetItemText( nItem, 0 );

	// Labels are offset by a certain amount  
	// This offset is related to the width of a space character
	int offset = pDC->GetTextExtent(_T(" "), 1 ).cx*2;

	CRect rcHighlight=rcItem;
	CRect rcWnd;

	// Draw the background color
	if( bHighlight )
	{
		pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));
		pDC->FillSolidRect(rcHighlight, HLS_TRANSFORM( ::GetSysColor(COLOR_HIGHLIGHT),  +80, -66));
	}
	else
		pDC->FillSolidRect(rcHighlight, ::GetSysColor(COLOR_WINDOW));

	// Set clip region
	rcCol.right = rcCol.left + GetColumnWidth(0);
	CRgn rgn;
	rgn.CreateRectRgnIndirect(&rcCol);
	pDC->SelectClipRgn(&rgn);
	rgn.DeleteObject();

	// Draw state icon
	if (lvi.state & LVIS_STATEIMAGEMASK)
	{
		int nImage = ((lvi.state & LVIS_STATEIMAGEMASK)>>12) - 1 ;
		pImageList = GetImageList(LVSIL_STATE);
		if (pImageList)
		{
			pImageList->Draw(pDC, nImage,
				CPoint(rcCol.left, rcCol.top), ILD_TRANSPARENT);
		}
	}

	// Draw normal and overlay icon
	pImageList = GetImageList(LVSIL_SMALL);
	if (pImageList)
	{
		UINT nOvlImageMask=lvi.state & LVIS_OVERLAYMASK;
		pImageList->Draw(pDC, lvi.iImage, 
			CPoint(rcIcon.left, rcIcon.top),
			(bHighlight?ILD_BLEND50:0) | ILD_TRANSPARENT | nOvlImageMask );
	}

	// Draw item label - Column 0
	rcLabel.left += offset/2;
	rcLabel.right -= offset;

	LV_COLUMN lvc;
	lvc.mask = LVCF_FMT | LVCF_WIDTH;
	GetColumn(0, &lvc);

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
	if(rcLabel.Height()>25) // es una linea multiple
		nJustify|=DT_WORDBREAK | DT_END_ELLIPSIS;
	else nJustify|=DT_SINGLELINE;

	pDC->DrawText(sLabel,-1,rcLabel,nJustify | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);


	// Draw labels for remaining columns


	rcBounds.right = rcHighlight.right > rcBounds.right ? rcHighlight.right :
		rcBounds.right;
	rgn.CreateRectRgnIndirect(&rcBounds);
	pDC->SelectClipRgn(&rgn);

	for(int nColumn = 1; GetColumn(nColumn, &lvc); nColumn++)
	{
		rcCol.left = rcCol.right;
		rcCol.right += lvc.cx;

		sLabel = GetItemText(nItem, nColumn);
		if (sLabel.GetLength() == 0)
			continue;

		// Get the text justification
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
		if(rcLabel.Height()>25) // es una linea multiple
			nJustify|=DT_WORDBREAK;
		else nJustify|=DT_SINGLELINE;

		rcLabel = rcCol;
		rcLabel.left += offset;
		rcLabel.right -= offset;

		pDC->DrawText(sLabel, -1, rcLabel, nJustify | DT_NOPREFIX | DT_VCENTER | DT_END_ELLIPSIS);
	}

	if (lvi.state & LVIS_FOCUSED && (GetFocus() == this)) {

		CPen pen, *oldpen;
		pen.CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_HIGHLIGHT));
		oldpen= pDC->SelectObject(&pen);
		pDC->SelectObject(::GetStockObject (NULL_BRUSH));
		rcHighlight.DeflateRect(0,0,0,1);
		pDC->Rectangle(rcHighlight);
		pDC->SelectObject(oldpen);
	}

	if(colores->m_bNegrilla) 
		pDC->SelectObject(oldfont);
	pDC->RestoreDC( nSavedDC );
}

BOOL CColorListCtrl::DeleteItem(_In_ int nItem) {

	CColorItem *item=(CColorItem *) m_pMapaDeColores.GetValueAt((void *)nItem);
	if(item) {
		delete item;
		m_pMapaDeColores.RemoveKey((void *)nItem);
	}

	for(int i=nItem+1; i<GetItemCount(); i++) {
	
		item=(CColorItem *) m_pMapaDeColores.GetValueAt((void *)i);
		if(item) {
			m_pMapaDeColores.RemoveKey((void *)i);
			m_pMapaDeColores[(void *)(i-1)]= item;
		}
	}
	return CListCtrlXP::DeleteItem(nItem);
}

BOOL CColorListCtrl::DeleteAllItems() {

	POSITION pos;
	DWORD_PTR key;
	CColorItem *valor;

	for (pos = m_pMapaDeColores.GetStartPosition(); pos != NULL;)
	{
		m_pMapaDeColores.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		delete valor;
	}
	m_pMapaDeColores.RemoveAll();
	return CListCtrlXP::DeleteAllItems();
}

int	CColorListCtrl::InsertItem(int nItem,LPCTSTR lpszItem) {

	CColorItem *item;
	for(int i=GetItemCount()-1; i>=nItem; i--) {

		item=(CColorItem *) m_pMapaDeColores.GetValueAt((void *)i);
		if(item) {
			m_pMapaDeColores.RemoveKey((void *)i);
			m_pMapaDeColores[(void *)(i+1)]= item;
		}
	}
	return CListCtrlXP::InsertItem(nItem, lpszItem);
}
