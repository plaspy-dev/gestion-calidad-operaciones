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
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
};
