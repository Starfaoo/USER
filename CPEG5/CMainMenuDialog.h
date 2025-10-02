//CMainMenuDialog.h

#pragma once
#include "afxdialogex.h"
#include "resource.h"

// Custom dialog result codes
#define ID_START_GAME (IDOK + 1)

// CMainMenuDialog dialog
class CMainMenuDialog : public CDialogEx
{
    DECLARE_DYNAMIC(CMainMenuDialog)

public:
    // Constructor now accepts player name and game settings
    CMainMenuDialog(CString playerName, int lives, int questions, CWnd* pParent = nullptr);
    virtual ~CMainMenuDialog();

    // Dialog Data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_MAIN_MENU };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    //virtual BOOL OnInitDialog(); // 🟢 Added for maximize
    virtual void OnCancel(); 

    DECLARE_MESSAGE_MAP()

private:
    CString m_PlayerName;
    int m_maxLives;
    int m_maxQuestions;

public:
    // Button handlers
    afx_msg void OnBnClickedPlayButton();
    afx_msg void OnBnClickedAdminButton();
    afx_msg void OnBnClickedHighscoreButton();
    afx_msg void OnBnClickedExitButton();

   /* afx_msg void OnBnClickedHighscoreButton();*/

    // Accessors for game settings
    CString GetPlayerName() const { return m_PlayerName; }
    int GetMaxLives() const { return m_maxLives; }
    int GetMaxQuestions() const { return m_maxQuestions; }
    afx_msg void OnBnClickedAdminButton2();
    afx_msg void OnStnClickedStaticWelcome();
};

