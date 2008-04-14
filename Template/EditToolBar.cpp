#include "StdAfx.h"
#include "EditToolBar.h"

CEditToolBar::CEditToolBar(void)
{
}

CEditToolBar::~CEditToolBar(void)
{
}

BEGIN_MESSAGE_MAP(CEditToolBar, CEditXP)
	ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

void CEditToolBar::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	lpwndpos->y+= lpwndpos->cy/2;
	lpwndpos->cy=::GetSystemMetrics(SM_CXHTHUMB)+4;
	lpwndpos->y-=lpwndpos->cy/2;
	CEditXP::OnWindowPosChanging(lpwndpos);

	CRect editRect;
	int width = GetSystemMetrics( SM_CXSMICON );
	GetClientRect(editRect);
	editRect.left+=3;
	editRect.top+=3;
	editRect.right-=3;
	SetRect( &editRect );
}
