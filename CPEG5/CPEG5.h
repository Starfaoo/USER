
// CPEG5.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CCPEG5App:
// See CPEG5.cpp for the implementation of this class
//

class CCPEG5App : public CWinApp
{
public:
	CCPEG5App();

// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation

	
};

extern CCPEG5App theApp;
