// CPEG5Dlg.cpp : implementation file
//
#include "pch.h"
#include "framework.h"
#include "CPEG5.h"
#include "CPEG5Dlg.h"
#include "afxdialogex.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static std::string CStringToStd(const CString& s) {
    CT2CA psz(s);
    return std::string(psz);
}

IMPLEMENT_DYNAMIC(CCPEG5Dlg, CDialogEx)

CCPEG5Dlg::CCPEG5Dlg(CString playerName, int lives, int questions, CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_CPEG5_DIALOG, pParent),
    m_PlayerName(playerName),
    m_maxLives(lives),
    m_maxQuestions(questions),
    m_pGame(nullptr)
{
}

CCPEG5Dlg::~CCPEG5Dlg()
{
    delete m_pGame;
}

void CCPEG5Dlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCPEG5Dlg, CDialogEx)
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BUTTON1, &CCPEG5Dlg::OnBnClickedRollDiceButton)
    ON_BN_CLICKED(IDC_SUBMIT_BUTTON, &CCPEG5Dlg::OnBnClickedSubmitButton)
    /*ON_BN_CLICKED(IDCANCEL, &CCPEG5Dlg::OnBnClickedCancel)*/
END_MESSAGE_MAP()

void CCPEG5Dlg::ShowDicePanel(BOOL show)
{
    BOOL bShow = show ? SW_SHOW : SW_HIDE;
    GetDlgItem(IDC_PANEL_DICE)->ShowWindow(bShow);
    GetDlgItem(IDC_BUTTON1)->ShowWindow(bShow);
}

void CCPEG5Dlg::ShowQuestionPanel(BOOL show)
{
    BOOL bShow = show ? SW_SHOW : SW_HIDE;
    GetDlgItem(IDC_PANEL_QUESTION)->ShowWindow(bShow);
    GetDlgItem(IDC_QUESTION_TEXT)->ShowWindow(bShow);
    GetDlgItem(IDC_ANSWER_EDIT)->ShowWindow(bShow);
    GetDlgItem(IDC_SUBMIT_BUTTON)->ShowWindow(bShow);
    GetDlgItem(IDC_CATEGORY_TEXT)->ShowWindow(bShow);
}

BOOL CCPEG5Dlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 🔹 Load and set window icon
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    // 🔹 Add Minimize & Maximize buttons (ensure window style supports them)
    LONG lStyle = GetWindowLong(m_hWnd, GWL_STYLE);
    lStyle |= WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU;
    SetWindowLong(m_hWnd, GWL_STYLE, lStyle);

    // 🔹 Maximize window on startup
    //ShowWindow(SW_MAXIMIZE);

    // 🔹 Setup Game
    m_pGame = new GameSetup(CStringToStd(m_PlayerName), m_maxLives, m_maxQuestions);
    m_pGame->initializeData();

    // 🔹 Set title and initial UI state
    SetWindowText(_T("Trivial Pursuit - ") + m_PlayerName);
    ShowDicePanel(TRUE);
    ShowQuestionPanel(FALSE);

    return TRUE;
}

void CCPEG5Dlg::UpdateUI()
{
    if (!m_pGame) return;

    CString scoreText;
    scoreText.Format(_T("%d / %d"), m_pGame->getScore(), m_maxQuestions);
    SetDlgItemText(IDC_SCORE_VALUE, scoreText);

    CString livesText;
    livesText.Format(_T("%d"), m_pGame->getLivesLeft());
    SetDlgItemText(IDC_LIVES_VALUE, livesText);

    SetDlgItemText(IDC_CATEGORY_TEXT, CString(m_pGame->getLastCategory().c_str()));
    SetDlgItemText(IDC_QUESTION_TEXT, CString(m_pGame->getLastQuestion().c_str()));
    SetDlgItemText(IDC_ANSWER_EDIT, _T(""));
}

void CCPEG5Dlg::OnBnClickedRollDiceButton()
{
    m_pGame->rollAndAskQuestion();
    UpdateUI();

    // Switch panels
    ShowDicePanel(FALSE);
    ShowQuestionPanel(TRUE);

    GetDlgItem(IDC_ANSWER_EDIT)->SetFocus();
}

void CCPEG5Dlg::OnBnClickedSubmitButton()
{
    CString userAnswer;
    GetDlgItemText(IDC_ANSWER_EDIT, userAnswer);

    if (userAnswer.IsEmpty()) {
        MessageBox(_T("Please enter an answer."), _T("Warning"), MB_OK | MB_ICONWARNING);
        return;
    }

    if (m_pGame->checkUserAnswer(CStringToStd(userAnswer))) {
        MessageBox(_T("Correct!"), _T("Result"), MB_OK | MB_ICONINFORMATION);
    }
    else {
        CString feedback;
        feedback.Format(_T("Incorrect. The correct answer was: %s"), CString(m_pGame->getLastAnswer().c_str()));
        MessageBox(feedback, _T("Result"), MB_OK | MB_ICONEXCLAMATION);
    }

    UpdateUI();

    if (m_pGame->isGameOver()) {
        m_pGame->saveHighScore();

        CString finalMsg = (m_pGame->getLivesLeft() > 0)
            ? _T("Congratulations! You won!")
            : _T("Game Over. Better luck next time!");

        MessageBox(finalMsg, _T("Game Over"), MB_OK | MB_ICONINFORMATION);
        EndDialog(IDOK);
    }
    else {
        // Back to Dice Roll screen
        ShowQuestionPanel(FALSE);
        ShowDicePanel(TRUE);
    }
}

void CCPEG5Dlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialogEx::OnPaint();
    }
}

HCURSOR CCPEG5Dlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

void CCPEG5Dlg::OnCancel()
{
    if (AfxMessageBox(_T("Are you sure you want to quit the game and return to the main menu?"),
        MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        EndDialog(IDCANCEL);
    }
}

//void CCPEG5Dlg::OnBnClickedCancel()
//{
//    // TODO: Add your control notification handler code here
//    CDialogEx::OnCancel();
//}
