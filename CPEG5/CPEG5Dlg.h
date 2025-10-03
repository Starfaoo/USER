// CPEG5Dlg.h : header file
//

#pragma once

#include <afxwin.h>
#include <string>
#include "GameSetup.h"


// CCPEG5Dlg dialog
class CCPEG5Dlg : public CDialogEx
{
    DECLARE_DYNAMIC(CCPEG5Dlg)

public:
    CCPEG5Dlg(CString playerName, int lives, int questions, CWnd* pParent = nullptr);
    virtual ~CCPEG5Dlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_CPEG5_DIALOG };
#endif

protected:  
    virtual void DoDataExchange(CDataExchange* pDX);          // DDX/DDV support
    virtual BOOL OnInitDialog();
    virtual void OnCancel() override;


    //new
    void ShowDicePanel(BOOL show);
    void ShowQuestionPanel(BOOL show);
    /*new*/


    // Message map functions
    afx_msg void OnBnClickedRollDiceButton();
    afx_msg void OnBnClickedSubmitButton();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();

    // Helper to update UI
    void UpdateUI();

    // Member variables
    int m_maxLives;
    int m_maxQuestions;
    CString m_PlayerName;
    GameSetup* m_pGame;

    HICON m_hIcon;

    DECLARE_MESSAGE_MAP()
public:
   /* afx_msg void OnBnClickedPanelDice();
    afx_msg void OnBnClickedCancel();*/
};



