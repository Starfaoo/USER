// CAdminDialog.cpp  (REPLACE your current file with this)
// Uses explicit UTF-8 <-> UTF-16 conversions to avoid ATL macro issues.

#include "pch.h"
#include "CPEG5.h"
#include "CAdminDialog.h"
#include "afxdialogex.h"
#include "FileWrite.h"

#include <windows.h>   // MultiByteToWideChar / WideCharToMultiByte
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

IMPLEMENT_DYNAMIC(CAdminDialog, CDialogEx)

// --- Helper converters ----------------------------------------------------
// Convert UTF-8 std::string -> CString (UTF-16)
static CString Utf8ToCString(const std::string& utf8)
{
    if (utf8.empty()) return CString();

    int wideLen = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), (int)utf8.size(), nullptr, 0);
    if (wideLen <= 0) return CString();
    std::wstring w;
    w.resize(wideLen);
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), (int)utf8.size(), &w[0], wideLen);
    // w currently contains characters without a terminating null at the end of the requested sized buffer
    return CString(w.c_str());
}

// Convert CString (UTF-16) -> UTF-8 std::string
static std::string CStringToUtf8(const CString& cs)
{
    const wchar_t* wstr = cs.GetString();
    if (!wstr || wcslen(wstr) == 0) return std::string();

    int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0) return std::string();
    std::string out;
    out.resize(utf8Len - 1); // exclude trailing null
    WideCharToMultiByte(CP_UTF8, 0, wstr, -1, &out[0], utf8Len, nullptr, nullptr);
    return out;
}

// --------------------------------------------------------------------------

CAdminDialog::CAdminDialog(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_ADMIN_DIALOG, pParent)
{
}

CAdminDialog::~CAdminDialog() {}

void CAdminDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_ADMIN_Q_EDIT, m_editQuestion);
    DDX_Control(pDX, IDC_ADMIN_A_EDIT, m_editAnswer);
    DDX_Control(pDX, IDC_ADMIN_TABLE_EDIT, m_editTableSingle);

    DDX_Control(pDX, IDC_ADMIN_IMPORT_FILE_EDIT, m_editImportFile);
    DDX_Control(pDX, IDC_ADMIN_IMPORT_DEST_EDIT, m_editImportDest);

    DDX_Control(pDX, IDC_ADMIN_REMOVE_ROW_EDIT, m_editRemoveRow);
    DDX_Control(pDX, IDC_ADMIN_REMOVE_TABLE_EDIT, m_editRemoveTable);

    DDX_Control(pDX, IDC_ADMIN_PREVIEW_LIST, m_previewList);
    DDX_Control(pDX, IDC_ADMIN_STATUS_STATIC, m_statusStatic);
}

BEGIN_MESSAGE_MAP(CAdminDialog, CDialogEx)
    ON_BN_CLICKED(IDC_ADMIN_ADD_SINGLE_BTN, &CAdminDialog::OnBnClickedAddSingle)
    ON_BN_CLICKED(IDC_ADMIN_BROWSE_BTN, &CAdminDialog::OnBnClickedBrowseImport)
    ON_BN_CLICKED(IDC_ADMIN_IMPORT_SUBMIT_BTN, &CAdminDialog::OnBnClickedImportSubmit)
    ON_BN_CLICKED(IDC_ADMIN_REMOVE_BTN, &CAdminDialog::OnBnClickedRemove)
    ON_NOTIFY(LVN_ITEMCHANGED, IDC_ADMIN_PREVIEW_LIST, &CAdminDialog::OnLvnItemchangedAdminPreviewList)
    ON_STN_CLICKED(IDC_ADMIN_STATUS_STATIC, &CAdminDialog::OnStnClickedAdminStatusStatic)
END_MESSAGE_MAP()

BOOL CAdminDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // Prepare preview list columns (ID, Question, Answer)
    m_previewList.InsertColumn(0, _T("ID"), LVCFMT_LEFT, 60);
    m_previewList.InsertColumn(1, _T("Question"), LVCFMT_LEFT, 300);
    m_previewList.InsertColumn(2, _T("Answer"), LVCFMT_LEFT, 150);
    m_previewList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    return TRUE;
}

// Ensure csv path ends with .csv
bool CAdminDialog::EnsureCsvExtension(std::string& dest) {
    if (dest.find(".csv") == std::string::npos) {
        dest += ".csv";
    }
    return true;
}

void CAdminDialog::RefreshPreview(const CString& csvPath)
{
    m_previewList.DeleteAllItems();

    if (csvPath.IsEmpty()) {
        m_statusStatic.SetWindowText(_T("No file selected."));
        return;
    }

    // Convert UI CString -> UTF-8 path
    std::string pathUtf8 = CStringToUtf8(csvPath);

    std::ifstream in(pathUtf8, std::ios::binary);
    if (!in.is_open()) {
        m_statusStatic.SetWindowText(_T("Unable to open file."));
        return;
    }

    std::string line;
    std::vector<std::string> rows;
    while (std::getline(in, line)) {
        if (!line.empty()) rows.push_back(line);
    }
    in.close();

    // show last up to 10 rows
    int start = (int)rows.size() - 10;
    if (start < 0) start = 0;
    int idx = 0;

    for (size_t i = start; i < rows.size(); ++i) {
        // parse CSV line (rudimentary but supports quoted fields)
        std::vector<std::string> parts;
        std::string cur;
        bool inQuotes = false;
        for (char c : rows[i]) {
            if (c == '"') { inQuotes = !inQuotes; cur.push_back(c); }
            else if (c == ',' && !inQuotes) { parts.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        if (!cur.empty()) parts.push_back(cur);

        std::string sid = (parts.size() >= 1) ? parts[0] : "";
        std::string sq = (parts.size() >= 2) ? parts[1] : "";
        std::string sa = (parts.size() >= 3) ? parts[2] : "";

        // strip surrounding quotes if present
        if (sq.size() >= 2 && sq.front() == '"' && sq.back() == '"') sq = sq.substr(1, sq.size() - 2);
        if (sa.size() >= 2 && sa.front() == '"' && sa.back() == '"') sa = sa.substr(1, sa.size() - 2);
        if (sid.size() >= 2 && sid.front() == '"' && sid.back() == '"') sid = sid.substr(1, sid.size() - 2);

        // Convert UTF-8 fields to CString (wide)
        CString csid = Utf8ToCString(sid);
        CString csq = Utf8ToCString(sq);
        CString csa = Utf8ToCString(sa);

        m_previewList.InsertItem(idx, csid);
        m_previewList.SetItemText(idx, 1, csq);
        m_previewList.SetItemText(idx, 2, csa);
        ++idx;
    }

    CString statusMsg;
    statusMsg.Format(_T("Showing %d rows (last up to 10)."), idx);
    m_statusStatic.SetWindowText(statusMsg);
}

// ---------------------- Handlers ----------------------

void CAdminDialog::OnBnClickedAddSingle()
{
    CString cQ, cA, cTable;
    m_editQuestion.GetWindowText(cQ);
    m_editAnswer.GetWindowText(cA);
    m_editTableSingle.GetWindowText(cTable);

    if (cQ.IsEmpty() || cA.IsEmpty() || cTable.IsEmpty()) {
        AfxMessageBox(_T("Please fill Question, Answer and Table fields."));
        return;
    }

    // Convert inputs to UTF-8 std::string
    std::string q = CStringToUtf8(cQ);
    std::string a = CStringToUtf8(cA);
    std::string table = CStringToUtf8(cTable);
    EnsureCsvExtension(table);

    if (FileWrite::addQuestion(table, q, a)) {
        int lastId = -1; std::string lastQ, lastA;
        FileWrite::readLastRow(table, lastId, lastQ, lastA);

        CString msg;
        CString csDest = Utf8ToCString(table);
        msg.Format(_T("Added successfully. Last row ID: %d\nFile: %s"), lastId, csDest.GetString());
        AfxMessageBox(msg);

        // refresh preview
        RefreshPreview(csDest);
    }
    else {
        AfxMessageBox(_T("Failed to add question. Check file permissions or path."));
    }
}

void CAdminDialog::OnBnClickedBrowseImport()
{
    CFileDialog dlg(TRUE, _T("csv"), NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, _T("CSV Files (*.csv)|*.csv||"));
    if (dlg.DoModal() == IDOK) {
        m_importFilePath = dlg.GetPathName();
        m_editImportFile.SetWindowText(m_importFilePath);
    }
}

void CAdminDialog::OnBnClickedImportSubmit()
{
    CString cSource; m_editImportFile.GetWindowText(cSource);
    CString cDest;   m_editImportDest.GetWindowText(cDest);

    if (cSource.IsEmpty() || cDest.IsEmpty()) {
        AfxMessageBox(_T("Choose import file and destination CSV."));
        return;
    }

    std::string source = CStringToUtf8(cSource);
    std::string dest = CStringToUtf8(cDest);
    EnsureCsvExtension(dest);

    std::ifstream in(source, std::ios::binary);
    if (!in.is_open()) { AfxMessageBox(_T("Cannot open source CSV.")); return; }

    std::vector<std::string> qs, as;
    std::string line;
    bool firstLine = true;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        // Skip header if it looks like header (contains alpha in first cell)
        if (firstLine) {
            bool looksLikeHeader = false;
            for (char c : line) {
                if (std::isalpha((unsigned char)c)) { looksLikeHeader = true; break; }
            }
            if (looksLikeHeader) { firstLine = false; continue; }
        }
        firstLine = false;

        // parse CSV row
        std::vector<std::string> parts;
        std::string cur; bool inQuotes = false;
        for (char c : line) {
            if (c == '"') { inQuotes = !inQuotes; cur.push_back(c); }
            else if (c == ',' && !inQuotes) { parts.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        if (!cur.empty()) parts.push_back(cur);

        if (parts.size() >= 3) {
            std::string q = parts[1];
            std::string a = parts[2];
            if (q.size() >= 2 && q.front() == '"' && q.back() == '"') q = q.substr(1, q.size() - 2);
            if (a.size() >= 2 && a.front() == '"' && a.back() == '"') a = a.substr(1, a.size() - 2);
            qs.push_back(q); as.push_back(a);
        }
        else if (parts.size() == 2) {
            qs.push_back(parts[0]); as.push_back(parts[1]);
        }
        else {
            // skip malformed
        }
    }
    in.close();

    if (qs.empty()) { AfxMessageBox(_T("No valid rows found in import file.")); return; }

    if (!FileWrite::addMultiple(dest, qs, as)) {
        AfxMessageBox(_T("Failed to import data to destination file."));
        return;
    }

    CString csDest = Utf8ToCString(dest);
    CString msg;
    msg.Format(_T("Imported %d rows to %s"), (int)qs.size(), csDest.GetString());
    AfxMessageBox(msg);
    RefreshPreview(csDest);
}

void CAdminDialog::OnBnClickedRemove()
{
    CString cRow, cTable;
    m_editRemoveRow.GetWindowText(cRow);
    m_editRemoveTable.GetWindowText(cTable);
    int rowId = _ttoi(cRow);
    if (rowId <= 0 || cTable.IsEmpty()) {
        AfxMessageBox(_T("Enter a valid row ID and table name."));
        return;
    }
    std::string table = CStringToUtf8(cTable);
    if (table.find(".csv") == std::string::npos) table += ".csv";

    Delete del;
    if (del.deleteRow(rowId, table)) {
        AfxMessageBox(_T("Row removed successfully."));
        RefreshPreview(Utf8ToCString(table));
    }
    else {
        AfxMessageBox(_T("Failed to remove row. Ensure id exists and file path is correct."));
    }
}

void CAdminDialog::OnLvnItemchangedAdminPreviewList(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
    // TODO: Add your control notification handler code here
    *pResult = 0;
}

void CAdminDialog::OnStnClickedAdminStatusStatic()
{
    // TODO: Add your control notification handler code here
}
