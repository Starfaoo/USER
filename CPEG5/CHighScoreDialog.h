#pragma once
#include "afxdialogex.h"

class CHighScoreDialog : public CDialogEx
{
    DECLARE_DYNAMIC(CHighScoreDialog)

public:
    CHighScoreDialog(CWnd* pParent = nullptr);
    virtual ~CHighScoreDialog();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_HIGHSCORE_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    DECLARE_MESSAGE_MAP()

public:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedClearHighscore();
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg void OnLvnItemchangedScoreList(NMHDR* pNMHDR, LRESULT* pResult);

private:
    void LoadScores();
};
