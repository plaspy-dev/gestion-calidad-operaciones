// RealizacionDeProducto.h : main header file for the RealizacionDeProducto DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
# include <JPrint/JPrint.h>

// CRealizacionDeProductoApp
// See RealizacionDeProducto.cpp for the implementation of this class
//

class CRealizacionDeProductoApp : public CWinApp
{
public:
	CRealizacionDeProductoApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
