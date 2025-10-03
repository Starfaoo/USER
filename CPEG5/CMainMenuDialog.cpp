// CMainMenuDialog.cpp : implementation file
//

#include "pch.h"
#include "CPEG5.h"
#include "afxdialogex.h"
#include "CMainMenuDialog.h"
#include "CPEG5Dlg.h" 
#include "CHighScoreDialog.h"
#include "CAdminDialog.h"   // add this include


//#include "CAdminDialog.h"      // <-- ADD
//#include "CHighScoreDialog.h"  // <-- ADD

// CMainMenuDialog dialog

IMPLEMENT_DYNAMIC(CMainMenuDialog, CDialogEx)

CMainMenuDialog::CMainMenuDialog(CString playerName, int lives, int questions, CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_MAIN_MENU, pParent),
    m_PlayerName(playerName),
    m_maxLives(lives),          // <-- ADD
    m_maxQuestions(questions)   // <-- ADD
{
}

CMainMenuDialog::~CMainMenuDialog()
{
}

void CMainMenuDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMainMenuDialog, CDialogEx)
    ON_BN_CLICKED(IDC_PLAY_BUTTON, &CMainMenuDialog::OnBnClickedPlayButton)
    ON_BN_CLICKED(IDC_ADMIN_BUTTON, &CMainMenuDialog::OnBnClickedAdminButton)
    ON_BN_CLICKED(IDC_HIGHSCORE_BUTTON, &CMainMenuDialog::OnBnClickedHighscoreButton)
    ON_BN_CLICKED(IDC_EXIT_BUTTON, &CMainMenuDialog::OnBnClickedExitButton)
    ON_STN_CLICKED(IDC_STATIC_WELCOME, &CMainMenuDialog::OnStnClickedStaticWelcome)
END_MESSAGE_MAP()





//BOOL CMainMenuDialog::OnInitDialog()
//{
//    CDialogEx::OnInitDialog();
//
//    ShowWindow(SW_SHOWMAXIMIZED); // Maximize on start
//
//    // Optional: personalize title
//    CString caption;
//    caption.Format(_T("Welcome, %s!"), m_PlayerName);
//    SetWindowText(caption);
//
//    return TRUE;
//}
// CMainMenuDialog message handlers

void CMainMenuDialog::OnBnClickedPlayButton()
{
    // Close the menu and signal to the app to start the game
    EndDialog(ID_START_GAME);
}

void CMainMenuDialog::OnBnClickedAdminButton()
{
    CAdminDialog adminDlg(this);
    adminDlg.DoModal();
}



//void CMainMenuDialog::OnBnClickedAdminButton2()
//{
//    
//    CAdminDialog adminDlg(this);
//    adminDlg.DoModal();// TODO: Add your control notification handler code here
//}

void CMainMenuDialog::OnBnClickedHighscoreButton()
{
    CHighScoreDialog dlg(this);
    dlg.DoModal();
}


void CMainMenuDialog::OnBnClickedExitButton()
{
    //EndDialog(IDCANCEL); // ✅ This matches your InitInstance condition
    OnCancel();
}



// In CMainMenuDialog.cpp

void CMainMenuDialog::OnCancel()
{
    // This line shows the "Are you sure..." pop-up.
    if (AfxMessageBox(_T("Are you sure you want to exit the application?"),
        MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        // This is the CRUCIAL line that runs ONLY if you click "Yes".
        // EndDialog() is the correct way to close this modal dialog.
        // It returns IDCANCEL to the main application loop, which then quits.
        EndDialog(IDCANCEL);
    }
}


void CMainMenuDialog::OnStnClickedStaticWelcome()
{
    // TODO: Add your control notification handler code here
}
