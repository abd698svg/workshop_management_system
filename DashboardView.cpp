#include "WorkshopApp.h"

// ----------------------------------------------------------------------------
// 1. Dashboard Screen (لوحة التحكم) - SQLite Integrated
// ----------------------------------------------------------------------------
wxPanel* MainFrame::CreateDashboardView(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent, wxID_ANY);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    // Title
    wxStaticText* header = new wxStaticText(panel, wxID_ANY, L"لوحة التحكم والملخص اليومي");
    wxFont headerFont = header->GetFont();
    headerFont.SetPointSize(16);
    headerFont.SetWeight(wxFONTWEIGHT_BOLD);
    header->SetFont(headerFont);
    mainSizer->Add(header, 0, wxALL, 15);

    // Default KPI variables
    int activeOrdersCount = 0;
    int readyOrdersCount = 0;
    double totalRevenue = 0.0;
    int lowStockCount = 0;

    // Fetch real metrics from SQLite database
    try {
        SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
        
        // 1. Active orders count (orders not yet delivered)
        SQLite::Statement q1(db, "SELECT COUNT(*) FROM Orders WHERE stage != 'تم التسليم'");
        if (q1.executeStep()) {
            activeOrdersCount = q1.getColumn(0).getInt();
        }

        // 2. Ready for delivery count
        SQLite::Statement q2(db, "SELECT COUNT(*) FROM Orders WHERE stage = 'جاهز للتسليم النهائي'");
        if (q2.executeStep()) {
            readyOrdersCount = q2.getColumn(0).getInt();
        }

        // 3. Low stock material alert count
        SQLite::Statement q3(db, "SELECT COUNT(*) FROM Inventory WHERE stock <= alert_level");
        if (q3.executeStep()) {
            lowStockCount = q3.getColumn(0).getInt();
        }

        // 4. Total revenue sum from invoices/payments
        SQLite::Statement q4(db, "SELECT COALESCE(SUM(deposit), 0) FROM Orders");
        if (q4.executeStep()) {
            totalRevenue = q4.getColumn(0).getDouble();
        }
    }
    catch (std::exception& e) {
        // If tables are not yet created or DB is locked, default values remain 0
    }

    // KPI Summary Cards Sizer
    wxGridSizer* kpiSizer = new wxGridSizer(1, 4, 10, 10);

    auto createKpiCard = [panel](const wxString& title, const wxString& value, const wxColour& bg) {
        wxPanel* card = new wxPanel(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_SIMPLE);
        card->SetBackgroundColour(bg);
        wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
        
        wxStaticText* valTxt = new wxStaticText(card, wxID_ANY, value);
        wxFont valFont = valTxt->GetFont();
        valFont.SetPointSize(20);
        valFont.SetWeight(wxFONTWEIGHT_BOLD);
        valTxt->SetFont(valFont);
        
        wxStaticText* titleTxt = new wxStaticText(card, wxID_ANY, title);
        
        sizer->Add(valTxt, 0, wxALIGN_CENTER | wxTOP, 10);
        sizer->Add(titleTxt, 0, wxALIGN_CENTER | wxALL, 10);
        card->SetSizer(sizer);
        return card;
    };

	// ==> modify the colors
    kpiSizer->Add(createKpiCard(L"طلبات قيد التنفيذ", wxString::Format(L"%d", activeOrdersCount), wxColour(220, 245, 255)), 1, wxEXPAND);
    kpiSizer->Add(createKpiCard(L"طلبات جاهزة للتسليم", wxString::Format(L"%d", readyOrdersCount), wxColour(220, 255, 220)), 1, wxEXPAND);
    kpiSizer->Add(createKpiCard(L"إيرادات العربونات", wxString::Format(L"$%.2f", totalRevenue), wxColour(255, 250, 205)), 1, wxEXPAND);
    kpiSizer->Add(createKpiCard(L"تنبيهات نقص المواد", wxString::Format(L"%d", lowStockCount), wxColour(255, 220, 220)), 1, wxEXPAND);

    mainSizer->Add(kpiSizer, 0, wxEXPAND | wxLEFT | wxRIGHT, 15);

    // Workflow Pipeline Overview Grid
    wxStaticText* tableTitle = new wxStaticText(panel, wxID_ANY, L"الطلبات النشطة في خط الإنتاج:");
    mainSizer->Add(tableTitle, 0, wxTOP | wxLEFT | wxRIGHT, 15);

    wxGrid* grid = new wxGrid(panel, wxID_ANY);
    grid->CreateGrid(0, 4); // Start with 0 rows, append dynamically from SQL
    grid->SetColLabelValue(0, L"رقم الطلب");
    grid->SetColLabelValue(1, L"نوع القطعة");
    grid->SetColLabelValue(2, L"مرحلة الإنتاج الحالية");
    grid->SetColLabelValue(3, L"موعد التسليم");

    // Populate grid rows from SQLite Orders table
    try {
        SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
        SQLite::Statement query(db, "SELECT id, item_type, stage, delivery_date FROM Orders WHERE stage != 'تم التسليم'");
        
        int rowIdx = 0;
        while (query.executeStep()) {
            grid->AppendRows(1);
            grid->SetCellValue(rowIdx, 0, wxString::Format(L"ORD-%d", query.getColumn(0).getInt()));
            grid->SetCellValue(rowIdx, 1, wxString::FromUTF8(query.getColumn(1).getString()));
            grid->SetCellValue(rowIdx, 2, wxString::FromUTF8(query.getColumn(2).getString()));
            grid->SetCellValue(rowIdx, 3, wxString::FromUTF8(query.getColumn(3).getString()));
            rowIdx++;
        }
        
        if (rowIdx == 0) {
            grid->AppendRows(1);
            grid->SetCellValue(0, 0, L"-");
            grid->SetCellValue(0, 1, L"لا توجد طلبات نشطة حالياً في الورشة");
            grid->SetCellValue(0, 2, L"-");
            grid->SetCellValue(0, 3, L"-");
        }
    }
    catch (...) {
        grid->AppendRows(1);
        grid->SetCellValue(0, 1, L"خطأ في الاتصال بقاعدة البيانات");
    }
    
    grid->AutoSizeColumns();
    mainSizer->Add(grid, 1, wxEXPAND | wxALL, 15);

    panel->SetSizer(mainSizer);
    return panel;
}
