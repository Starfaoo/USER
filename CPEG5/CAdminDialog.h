//CAdminDialog.h


#pragma once
#include "afxdialogex.h"
#include "resource.h"
#include <vector>
#include <string>
#include "Delete.h"    // uses Delete::deleteRow
#include "FileWrite.h" // the helper above

// CAdminDialog dialog
class CAdminDialog : public CDialogEx
{
    DECLARE_DYNAMIC(CAdminDialog)

public:
    CAdminDialog(CWnd* pParent = nullptr);
    virtual ~CAdminDialog();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ADMIN_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog() override;
    DECLARE_MESSAGE_MAP()

private:
    // controls
    CEdit   m_editQuestion;
    CEdit   m_editAnswer;
    CEdit   m_editTableSingle;

    CEdit   m_editImportFile;    // shows chosen import path
    CEdit   m_editImportDest;    // destination csv for import

    CEdit   m_editRemoveRow;
    CEdit   m_editRemoveTable;

    CListCtrl m_previewList;
    CStatic   m_statusStatic;

    CString m_importFilePath; // the path chosen by Browse

    // helpers
    void RefreshPreview(const CString& csvPath); // show last few rows
    bool EnsureCsvExtension(std::string& dest);

public:
    // handlers
    afx_msg void OnBnClickedAddSingle();
    afx_msg void OnBnClickedBrowseImport();
    afx_msg void OnBnClickedImportSubmit();
    afx_msg void OnBnClickedRemove();
    afx_msg void OnLvnItemchangedAdminPreviewList(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnStnClickedAdminStatusStatic();
};
