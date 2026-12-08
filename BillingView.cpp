#include "WorkshopApp.h"

// ----------------------------------------------------------------------------
// 5. Billing View (الفواتير والمالية) - SQLite Integrated
// ----------------------------------------------------------------------------
wxPanel* MainFrame::CreateBillingView(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent, wxID_ANY);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    // Header & Summary Metrics Panel
    wxBoxSizer* topBarSizer = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* title = new wxStaticText(panel, wxID_ANY, L"سجل الفواتير والدفعات المالية");
    wxFont f = title->GetFont(); f.SetWeight(wxFONTWEIGHT_BOLD); f.SetPointSize(13);
    title->SetFont(f);

    topBarSizer->Add(title, 0, wxALIGN_CENTER_VERTICAL | wxALL, 10);
    topBarSizer->AddStretchSpacer();
    
    wxButton* refreshBtn = new wxButton(panel, wxID_ANY, L"تحديث البيانات المالية");
    topBarSizer->Add(refreshBtn, 0, wxALL, 8);
    mainSizer->Add(topBarSizer, 0, wxEXPAND | wxALL, 5);

    // Invoices Grid
    wxGrid* billGrid = new wxGrid(panel, wxID_ANY);
    billGrid->CreateGrid(0, 6); // Start empty, populate from DB
    billGrid->SetColLabelValue(0, L"رقم الفاتورة");
    billGrid->SetColLabelValue(1, L"اسم الزبون");
    billGrid->SetColLabelValue(2, L"نوع الطلب / القطعة");
    billGrid->SetColLabelValue(3, L"المدفوع (العربون)");
    billGrid->SetColLabelValue(4, L"تاريخ الطلب");
    billGrid->SetColLabelValue(5, L"الحالة المالية");

    // Lambda to load financial records from SQLite
    auto LoadBillingData = [billGrid]() {
        int rows = billGrid->GetNumberRows();
        if (rows > 0) {
            billGrid->DeleteRows(0, rows);
        }

        try {
            // Opened as READONLY since tables are already created at app startup in WorkshopApp.cpp
            SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);

            SQLite::Statement query(db, 
                "SELECT o.id, c.name, o.item_type, o.deposit, o.order_date, o.financial_status "
                "FROM Orders o LEFT JOIN Customers c ON o.customer_id = c.id ORDER BY o.id DESC"
            );

            int rowIdx = 0;
            while (query.executeStep()) {
                billGrid->AppendRows(1);
                
                wxString invId = wxString::Format(L"INV-%d", query.getColumn(0).getInt());
                
                // Safe handling if customer name is NULL
                wxString custName = L"زبون عام";
                if (!query.getColumn(1).isNull()) {
                    custName = wxString::FromUTF8(query.getColumn(1).getString());
                }

                wxString itemType = wxString::FromUTF8(query.getColumn(2).getString());
                wxString deposit = wxString::Format(L"$%.2f", query.getColumn(3).getDouble());
                wxString orderDate = wxString::FromUTF8(query.getColumn(4).getString());
                wxString finStatus = wxString::FromUTF8(query.getColumn(5).getString());

                billGrid->SetCellValue(rowIdx, 0, invId);
                billGrid->SetCellValue(rowIdx, 1, custName);
                billGrid->SetCellValue(rowIdx, 2, itemType);
                billGrid->SetCellValue(rowIdx, 3, deposit);
                billGrid->SetCellValue(rowIdx, 4, orderDate);
                billGrid->SetCellValue(rowIdx, 5, finStatus);
                rowIdx++;
            }

            if (rowIdx == 0) {
                billGrid->AppendRows(1);
                billGrid->SetCellValue(0, 1, L"لا توجد فواتير أو دفعات مسجلة حالياً");
            }
        }
        catch (std::exception& e) {
            billGrid->AppendRows(1);
            billGrid->SetCellValue(0, 1, L"خطأ في تحميل البيانات المالية");
        }
        billGrid->AutoSizeColumns();
    };

    // Initial load
    LoadBillingData();

    // Bind refresh button
    refreshBtn->Bind(wxEVT_BUTTON, [LoadBillingData](wxCommandEvent&) {
        LoadBillingData();
    });

    mainSizer->Add(billGrid, 1, wxEXPAND | wxALL, 10);
    panel->SetSizer(mainSizer);
    return panel;
}
