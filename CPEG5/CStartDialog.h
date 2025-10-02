//cStartDialog.h

#pragma once
#include <afxwin.h>

class CStartDialog : public CDialogEx
{
    DECLARE_DYNAMIC(CStartDialog)

public:
    CStartDialog(CWnd* pParent = nullptr);

    CString GetPlayerName() const { return m_playerName; }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    CString m_playerName;

    afx_msg void OnBnClickedStartButton();
    virtual BOOL OnInitDialog();



    DECLARE_MESSAGE_MAP()
};

        