//CHighScoreDialog.cpp
#include "pch.h"
#include "CPEG5.h"
#include "afxdialogex.h"
#include "CHighScoreDialog.h"
#include "GameSetup.h"
#include <fstream>
#include <sstream>
#include <string>

IMPLEMENT_DYNAMIC(CHighScoreDialog, CDialogEx)

CHighScoreDialog::CHighScoreDialog(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_HIGHSCORE_DIALOG, pParent)
{
}

CHighScoreDialog::~CHighScoreDialog()
{
}

void CHighScoreDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CHighScoreDialog, CDialogEx)
    ON_BN_CLICKED(IDC_CLEAR_HIGHSCORE, &CHighScoreDialog::OnBnClickedClearHighscore)
    ON_WM_SHOWWINDOW()
    ON_NOTIFY(LVN_ITEMCHANGED, IDC_SCORE_LIST, &CHighScoreDialog::OnLvnItemchangedScoreList)
END_MESSAGE_MAP()

BOOL CHighScoreDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_SCORE_LIST);
    if (!pList) return TRUE;

    // Force report view + grid
    pList->ModifyStyle(0, LVS_REPORT);
    pList->SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    // Define columns
    pList->InsertColumn(0, _T("Player Name"), LVCFMT_LEFT, 180);
    pList->InsertColumn(1, _T("Score"), LVCFMT_CENTER, 80);

    // Add some sample rows
    int nItem = pList->InsertItem(0, _T("TestPlayer"));
    pList->SetItemText(nItem, 1, _T("99"));

    nItem = pList->InsertItem(1, _T("Faruq"));
    pList->SetItemText(nItem, 1, _T("3"));

    return TRUE;
}


void CHighScoreDialog::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CDialogEx::OnShowWindow(bShow, nStatus);
    if (bShow)
        LoadScores();
}

void CHighScoreDialog::LoadScores()
{
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_SCORE_LIST);
    if (!pList) return;

    pList->DeleteAllItems();
    while (pList->DeleteColumn(0)); // Remove old columns if any

    pList->InsertColumn(0, _T("Player Name"), LVCFMT_LEFT, 180);
    pList->InsertColumn(1, _T("Score"), LVCFMT_CENTER, 80);


    std::ifstream file("highscores.csv", std::ios::binary);
    if (!file.is_open())
    {
        MessageBox(_T("Could not open highscores.csv"), _T("Error"), MB_OK | MB_ICONERROR);
        return;
    }

    std::string line;
    int index = 0;

    // Handle BOM if present
    if (file.peek() == 0xEF)
    {
        unsigned char bom[3];
        file.read(reinterpret_cast<char*>(bom), 3);
    }

    while (std::getline(file, line))
    {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string name, score, lives, date;

        std::getline(ss, name, ',');
        std::getline(ss, score, ',');
        std::getline(ss, lives, ','); // ignored
        std::getline(ss, date, ',');  // ignored

        auto trim = [](std::string& s) {
            s.erase(0, s.find_first_not_of(" \t\r\n"));
            s.erase(s.find_last_not_of(" \t\r\n") + 1);
            };

        trim(name);
        trim(score);

        if (name.empty()) continue;

        CString cName(name.c_str());
        CString cScore(score.c_str());

        int nItem = pList->InsertItem(index, cName);     // inserts name (column 0)
        pList->SetItemText(nItem, 1, cScore);            // inserts score (column 1)
        
  /*      CString dbg;
        dbg.Format(_T("Parsed: %s | %s"), cName, cScore);
        AfxMessageBox(dbg);*/


        index++;
    }

    file.close();

    pList->SetColumnWidth(0, LVSCW_AUTOSIZE_USEHEADER);
    pList->SetColumnWidth(1, LVSCW_AUTOSIZE_USEHEADER);
}

void CHighScoreDialog::OnBnClickedClearHighscore()
{
    if (MessageBox(_T("Are you sure you want to clear all high scores?"),
        _T("Confirm"), MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    std::ofstream file("highscores.csv", std::ofstream::trunc);
    if (!file.is_open())
    {
        MessageBox(_T("Failed to clear highscores.csv"), _T("Error"), MB_OK | MB_ICONERROR);
        return;
    }
    file.close();

    LoadScores();

    MessageBox(_T("High scores cleared successfully!"),
        _T("Done"), MB_OK | MB_ICONINFORMATION);
}

void CHighScoreDialog::OnLvnItemchangedScoreList(NMHDR* pNMHDR, LRESULT* pResult)
{
    *pResult = 0;
}
