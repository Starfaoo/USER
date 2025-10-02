// CStartDialog.cpp : implementation file
//
#include "pch.h"
#include "CPEG5.h"
#include "afxdialogex.h"
#include "CStartDialog.h"
#include "resource.h"

IMPLEMENT_DYNAMIC(CStartDialog, CDialogEx)

CStartDialog::CStartDialog(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_START_DIALOG, pParent)
{
}

BOOL CStartDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();
   /* ShowWindow(SW_MAXIMIZE);   */// 🚀 Start maximized
    return TRUE;
}


void CStartDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_PLAYERNAME_EDIT, m_playerName);
}


BEGIN_MESSAGE_MAP(CStartDialog, CDialogEx)
    ON_BN_CLICKED(IDC_START_BUTTON, &CStartDialog::OnBnClickedStartButton)
END_MESSAGE_MAP()


// CStartDialog message handlers
void CStartDialog::OnBnClickedStartButton()
{
    UpdateData(TRUE); // Get data from controls
    if (m_playerName.IsEmpty()) {
        MessageBox(_T("Please enter your name."), _T("Input Required"), MB_OK | MB_ICONWARNING);
            return;
        }
        EndDialog(IDOK);
    }

