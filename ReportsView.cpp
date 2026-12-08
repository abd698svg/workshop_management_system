#include "WorkshopApp.h"

// ----------------------------------------------------------------------------
// 6. Reports View (التقارير والإحصائيات) - SQLite Integrated
// ----------------------------------------------------------------------------
wxPanel* MainFrame::CreateReportsView(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent, wxID_ANY);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticText* header = new wxStaticText(panel, wxID_ANY, L"التقارير المالية والإنتاجية الشاملة");
    wxFont f = header->GetFont(); f.SetWeight(wxFONTWEIGHT_BOLD); f.SetPointSize(14);
    header->SetFont(f);
    mainSizer->Add(header, 0, wxALL, 15);

    // Fetch summary analytics from SQLite
    int totalOrders = 0;
    int totalCustomers = 0;
    int totalInventoryItems = 0;
    double totalDeposits = 0.0;

    try {
        SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
        
        // Count total orders
        SQLite::Statement qOrders(db, "SELECT COUNT(*) FROM Orders");
        if (qOrders.executeStep()) totalOrders = qOrders.getColumn(0).getInt();

        // Count total customers
        SQLite::Statement qCust(db, "SELECT COUNT(*) FROM Customers");
        if (qCust.executeStep()) totalCustomers = qCust.getColumn(0).getInt();

        // Count total inventory items
        SQLite::Statement qInv(db, "SELECT COUNT(*) FROM Inventory");
        if (qInv.executeStep()) totalInventoryItems = qInv.getColumn(0).getInt();

        // Sum total deposits/revenue collected
        SQLite::Statement qRev(db, "SELECT COALESCE(SUM(deposit), 0) FROM Orders");
        if (qRev.executeStep()) totalDeposits = qRev.getColumn(0).getDouble();
    }
    catch (...) {}

    // Summary Statistics Cards Layout
    wxGridSizer* statsSizer = new wxGridSizer(1, 4, 10, 10);

    auto createStatCard = [panel](const wxString& title, const wxString& val, const wxColour& col) {
        wxPanel* card = new wxPanel(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_SIMPLE);
        card->SetBackgroundColour(col);
        wxBoxSizer* sz = new wxBoxSizer(wxVERTICAL);
        
        wxStaticText* vTxt = new wxStaticText(card, wxID_ANY, val);
        wxFont vf = vTxt->GetFont(); vf.SetPointSize(18); vf.SetWeight(wxFONTWEIGHT_BOLD);
        vTxt->SetFont(vf);
        
        wxStaticText* tTxt = new wxStaticText(card, wxID_ANY, title);
        
        sz->Add(vTxt, 0, wxALIGN_CENTER | wxTOP, 10);
        sz->Add(tTxt, 0, wxALIGN_CENTER | wxALL, 10);
        card->SetSizer(sz);
        return card;
    };

    statsSizer->Add(createStatCard(L"إجمالي الطلبات المسجلة", wxString::Format(L"%d", totalOrders), wxColour(240, 240, 255)), 1, wxEXPAND);
    statsSizer->Add(createStatCard(L"إجمالي العملاء", wxString::Format(L"%d", totalCustomers), wxColour(240, 255, 240)), 1, wxEXPAND);
    statsSizer->Add(createStatCard(L"مواد المخزون المسجلة", wxString::Format(L"%d", totalInventoryItems), wxColour(255, 245, 230)), 1, wxEXPAND);
    statsSizer->Add(createStatCard(L"إجمالي السيولة (العربونات)", wxString::Format(L"$%.2f", totalDeposits), wxColour(255, 235, 235)), 1, wxEXPAND);

    mainSizer->Add(statsSizer, 0, wxEXPAND | wxLEFT | wxRIGHT, 15);

    // Report Actions Grid
    wxStaticText* actionsTitle = new wxStaticText(panel, wxID_ANY, L"أدوات التقارير والتحليل:");
    mainSizer->Add(actionsTitle, 0, wxTOP | wxLEFT | wxRIGHT, 15);

    wxGridSizer* reportButtons = new wxGridSizer(2, 2, 15, 15);
    
    wxButton* btnReportSales = new wxButton(panel, wxID_ANY, L"📊 تقرير ملخص الإيرادات والمبيعات");
    wxButton* btnReportStock = new wxButton(panel, wxID_ANY, L"📦 تقرير حالة المخزون والمواد المنخفضة");
    wxButton* btnReportCust  = new wxButton(panel, wxID_ANY, L"👥 تقرير سجل العملاء والقياسات");
    wxButton* btnReportExport = new wxButton(panel, wxID_ANY, L"💾 تصدير قاعدة البيانات (SQLite Backup)");

    reportButtons->Add(btnReportSales, 1, wxEXPAND);
    reportButtons->Add(btnReportStock, 1, wxEXPAND);
    reportButtons->Add(btnReportCust, 1, wxEXPAND);
    reportButtons->Add(btnReportExport, 1, wxEXPAND);

    mainSizer->Add(reportButtons, 0, wxEXPAND | wxALL, 15);

    // Event Bindings for Reports
    btnReportSales->Bind(wxEVT_BUTTON, [totalOrders, totalDeposits](wxCommandEvent&) {
        wxString msg = wxString::Format(
            L"تقرير الإيرادات المالية:\n\n- إجمالي عدد الطلبات: %d\n- إجمالي السيولة المحصلة (عربونات): $%.2f",
            totalOrders, totalDeposits
        );
        wxMessageBox(msg, L"تقرير المبيعات", wxICON_INFORMATION);
    });

    btnReportStock->Bind(wxEVT_BUTTON, [](wxCommandEvent&) {
        try {
            SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
            SQLite::Statement query(db, "SELECT name, stock, unit FROM Inventory WHERE stock <= alert_level");
            
            wxString lowItems = L"المواد التي وصلت لحد النقص أو نفذت:\n\n";
            int count = 0;
            while (query.executeStep()) {
                lowItems += wxString::Format(L"- %s (المتبقي: %.1f %s)\n", 
                    wxString::FromUTF8(query.getColumn(0).getString()),
                    query.getColumn(1).getDouble(),
                    wxString::FromUTF8(query.getColumn(2).getString())
                );
                count++;
            }

            if (count == 0) lowItems = L"ممتاز! جميع مواد المخزون في مستويات آمنة ولا توجد أي تنبيهات نقص.";
            wxMessageBox(lowItems, L"تقرير تنبيهات المخزون", wxICON_INFORMATION);
        } catch (...) {
            wxMessageBox(L"تعذر قراءة بيانات المخزون.", L"خطأ", wxICON_ERROR);
        }
    });

    btnReportCust->Bind(wxEVT_BUTTON, [totalCustomers](wxCommandEvent&) {
        wxMessageBox(wxString::Format(L"إجمالي عدد العملاء المسجلين في النظام: %d زبون.\nيمكنك استعراض قياسات كل زبون من شاشة العملاء والقياسات (CRM).", totalCustomers), L"تقرير العملاء", wxICON_INFORMATION);
    });

    btnReportExport->Bind(wxEVT_BUTTON, [](wxCommandEvent&) {
        wxMessageBox(L"قاعدة البيانات المحلية مسجلة بصيغة SQLite بالملف:\nworkshop.db\n\nيمكنك نسخ هذا الملف احتياطياً في أي وقت للحفاظ على البيانات آمنة.", L"معلومات النسخ الاحتياطي", wxICON_INFORMATION);
    });

    panel->SetSizer(mainSizer);
    return panel;
}
