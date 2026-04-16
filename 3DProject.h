
// 3DProject.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CMy3DProjectApp:
// See 3DProject.cpp for the implementation of this class
//

class CMy3DProjectApp : public CWinApp
{
public:
	CMy3DProjectApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
	afx_msg void OnArchivoSalir();
};

extern CMy3DProjectApp theApp;
