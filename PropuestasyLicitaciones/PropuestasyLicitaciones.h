// PropuestasyLicitaciones.h : main header file for the PropuestasyLicitaciones DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
# include <Conector/Conector.h>
# include <JPrint/JPrint.h>
// CPropuestasyLicitacionesApp
// See PropuestasyLicitaciones.cpp for the implementation of this class
//

class CPropuestasyLicitacionesApp : public CWinApp
{
public:
	CPropuestasyLicitacionesApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
