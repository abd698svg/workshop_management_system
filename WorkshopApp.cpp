#include "WorkshopApp.h"

wxIMPLEMENT_APP(WorkshopApp);

// Application Initialization & SQLite Table Setup
bool WorkshopApp::OnInit() {
    try {
        // Open or create local SQLite database file
        SQLite::Database db("workshop.db", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);

        // Create all necessary database tables if they don't already exist
        db.exec(
            "CREATE TABLE IF NOT EXISTS Customers ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "name TEXT NOT NULL, "
            "phone TEXT, "
            "notes TEXT);"

            "CREATE TABLE IF NOT EXISTS Measurements ("
            "customer_id INTEGER PRIMARY KEY, "
            "chest REAL DEFAULT 0, "
            "waist REAL DEFAULT 0, "
            "shoulders REAL DEFAULT 0, "
            "sleeve REAL DEFAULT 0, "
            "length REAL DEFAULT 0, "
            "neck REAL DEFAULT 0, "
            "pants_length REAL DEFAULT 0, "
            "thigh REAL DEFAULT 0);"

            "CREATE TABLE IF NOT EXISTS Inventory ("
            "sku TEXT PRIMARY KEY, "
            "name TEXT NOT NULL, "
            "category TEXT, "
            "stock REAL, "
            "unit TEXT, "
            "alert_level REAL);"

            "CREATE TABLE IF NOT EXISTS Orders ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "customer_id INTEGER, "
            "item_type TEXT NOT NULL, "
            "stage TEXT, "
            "order_date TEXT DEFAULT (date('now')), "
            "delivery_date TEXT, "
            "deposit REAL DEFAULT 0, "
            "financial_status TEXT);"
        );
    }
    catch (std::exception& e) {
        wxMessageBox(wxString::FromUTF8(e.what()), L"خطأ في قاعدة البيانات", wxICON_ERROR);
        return false;
    }

    MainFrame* frame = new MainFrame(L"نظام إدارة ورشة الخياطة والملابس v1.0");
    frame->SetSize(1280, 800);
    frame->Center();
    frame->Show(true);
    return true;
}

// ----------------------------------------------------------------------------
// MainFrame Constructor (Assembles the 6 Notebook Tabs)
// ----------------------------------------------------------------------------
MainFrame::MainFrame(const wxString& title)
    : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE) {
    
    // Enable Right-to-Left layout for the main frame and notebook
    SetLayoutDirection(wxLayout_RightToLeft);

    // Create central notebook tab container
    m_notebook = new wxNotebook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNB_TOP);
    m_notebook->SetLayoutDirection(wxLayout_RightToLeft);

    // Add the 6 screens with localized Arabic labels
    m_notebook->AddPage(CreateDashboardView(m_notebook), L"لوحة التحكم");
    m_notebook->AddPage(CreateInventoryView(m_notebook), L"المخزون والمواد الخام");
    m_notebook->AddPage(CreateCRMView(m_notebook), L"العملاء والقياسات");
    m_notebook->AddPage(CreateOrdersView(m_notebook), L"إدارة الطلبات والإنتاج");
    m_notebook->AddPage(CreateBillingView(m_notebook), L"الفواتير والمالية");
    m_notebook->AddPage(CreateReportsView(m_notebook), L"التقارير والإحصائيات");

    // Status Bar
    CreateStatusBar(2);
    SetStatusText(L"النظام جاهز", 0);
    SetStatusText(L"المستخدم: مدير الورشة", 1);
}
