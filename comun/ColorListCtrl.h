#pragma once
#include <componentes/Componentes.h>

class __declspec(dllexport) CColorListCtrl : public CListCtrlXP
{
	DECLARE_DYNAMIC(CColorListCtrl)
	CMapPtrToPtr	m_pMapaDeColores;
public:
	CColorListCtrl(void);
	~CColorListCtrl(void);
	void SetColorText(int fila, COLORREF color, bool negrilla= false );
	DWORD GetColorText(int fila);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	BOOL DeleteItem(_In_ int nItem);
	BOOL DeleteAllItems();
	int		InsertItem(int nItem,LPCTSTR lpszItem);
};
