#pragma once
#include <componentes/Componentes.h>

class CEditToolBar : public CEditXP
{
public:
	CEditToolBar(void);
public:
	~CEditToolBar(void);
public:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
};
