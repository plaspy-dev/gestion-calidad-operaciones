// ComprasYServicios.h : main header file for the ComprasYServicios DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
# include <Conector/Conector.h>
# include <JPrint/JPrint.h>

// CComprasYServiciosApp
// See ComprasYServicios.cpp for the implementation of this class
//

class CComprasYServiciosApp : public CWinApp
{
public:
	CComprasYServiciosApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
