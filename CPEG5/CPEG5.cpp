// CPEG5.cpp : Defines the class behaviors for the application.
//
#include "pch.h"
#include "framework.h"
#include "CPEG5.h"
#include "CPEG5Dlg.h"
#include "CStartDialog.h"
 #include "CMainMenuDialog.h" // Commented out admin menu

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CCPEG5App
//BEGIN_MESSAGE_MAP(CCPEG5App, CWinApp)
//    ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
//END_MESSAGE_MAP()

// CCPEG5App construction
CCPEG5App::CCPEG5App()
{
    m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;
}

CCPEG5App theApp;

//old
//BOOL CCPEG5App::InitInstance()
//{
//    CWinApp::InitInstance();
//    AfxEnableControlContainer();
//    CShellManager* pShellManager = new CShellManager;
//    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
//
//    // 1. Show Start Dialog to get name only
//    CStartDialog startDlg;
//    if (startDlg.DoModal() != IDOK) {
//        if (pShellManager != nullptr) delete pShellManager;
//        return FALSE; // User cancelled
//    }
//
//    // Retrieve player name only
//    CString playerName = startDlg.GetPlayerName();
//    int lives = 3;        // Hardcoded
//    int questions = 10;   // Hardcoded
//
//    // 2. Directly show game dialog
//    CCPEG5Dlg gameDlg(playerName, lives, questions);
//    m_pMainWnd = &gameDlg;
//    gameDlg.DoModal();
//
//    if (pShellManager != nullptr) delete pShellManager;
//    return FALSE;
//}
//

//new
BOOL CCPEG5App::InitInstance()
{
    CWinApp::InitInstance();
    AfxEnableControlContainer();

    CShellManager* pShellManager = new CShellManager;
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

    // 1. Start Dialog
    CStartDialog startDlg;
    if (startDlg.DoModal() != IDOK)
    {
        delete pShellManager;
        return FALSE; // Cancel → quit app
    }

    CString playerName = startDlg.GetPlayerName();
    int lives = 3;
    int questions = 10;

    bool exitApp = false;

    // 2. Menu/Game loop
    while (!exitApp)
    {
        CMainMenuDialog menuDlg(playerName, lives, questions);
        INT_PTR nResponse = menuDlg.DoModal();

        if (nResponse == ID_START_GAME)
        {
            // Start game
            CCPEG5Dlg gameDlg(menuDlg.GetPlayerName(),
                              menuDlg.GetMaxLives(),
                              menuDlg.GetMaxQuestions());

            INT_PTR gameResponse = gameDlg.DoModal();

            if (gameResponse == IDCANCEL || gameResponse == IDOK)
            {
                // Back to menu
                continue;
            }
        }
        else if (nResponse == IDCANCEL)
        {
            // Exit menu → quit app
            exitApp = true;
        }
    }

    delete pShellManager;
    return FALSE; // Quit app
}



int CCPEG5App::ExitInstance()
{
    // If you created any custom resources, clean them here
    // e.g. delete pointers, close files, etc.

    return CWinApp::ExitInstance(); // Always call base class implementation
}

