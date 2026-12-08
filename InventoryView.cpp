#include "WorkshopApp.h"

// ----------------------------------------------------------------------------
// 2. Inventory View (المخزون والمواد الخام) - SQLite Integrated
// ----------------------------------------------------------------------------
wxPanel* MainFrame::CreateInventoryView(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent, wxID_ANY);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    // Action Toolbar
    wxBoxSizer* toolSizer = new wxBoxSizer(wxHORIZONTAL);
    wxButton* addBtn = new wxButton(panel, wxID_ANY, L"+ إضافة مادة / قماش جديد");
    wxTextCtrl* searchCtrl = new wxTextCtrl(panel, wxID_ANY, L"", wxDefaultPosition, wxSize(250, -1));
    searchCtrl->SetHint(L"بحث في المخزون...");
    
    toolSizer->Add(addBtn, 0, wxALL, 5);
    toolSizer->AddStretchSpacer();
    toolSizer->Add(searchCtrl, 0, wxALL, 5);
    mainSizer->Add(toolSizer, 0, wxEXPAND | wxALL, 10);

    // Material Data List Control
    wxDataViewListCtrl* dataView = new wxDataViewListCtrl(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxDV_ROW_LINES);
    dataView->AppendTextColumn(L"رمز المادة (SKU)", wxDATAVIEW_CELL_INERT, 120);
    dataView->AppendTextColumn(L"اسم المادة / القماش", wxDATAVIEW_CELL_INERT, 180);
    dataView->AppendTextColumn(L"الفئة", wxDATAVIEW_CELL_INERT, 120);
    dataView->AppendTextColumn(L"الكمية المتاحة", wxDATAVIEW_CELL_INERT, 100);
    dataView->AppendTextColumn(L"الوحدة", wxDATAVIEW_CELL_INERT, 80);
    dataView->AppendTextColumn(L"مستوى التنبيه", wxDATAVIEW_CELL_INERT, 100);
    dataView->AppendTextColumn(L"حالة المخزون", wxDATAVIEW_CELL_INERT, 120);

    // Lambda or helper function to load / reload inventory data from SQLite
    auto LoadInventoryData = [dataView](const wxString& filter = L"") {
        dataView->DeleteAllItems();
        try {
            SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
            
            wxString sql = "SELECT sku, name, category, stock, unit, alert_level FROM Inventory";
            if (!filter.IsEmpty()) {
                sql += " WHERE name LIKE ? OR sku LIKE ? OR category LIKE ?";
            }

            SQLite::Statement query(db, std::string(sql.utf8_string()));
            if (!filter.IsEmpty()) {
                std::string param = "%" + std::string(filter.utf8_string()) + "%";
                query.bind(1, param);
                query.bind(2, param);
                query.bind(3, param);
            }

            while (query.executeStep()) {
                wxVector<wxVariant> row;
                row.push_back(wxString::FromUTF8(query.getColumn(0).getString())); // SKU
                row.push_back(wxString::FromUTF8(query.getColumn(1).getString())); // Name
                row.push_back(wxString::FromUTF8(query.getColumn(2).getString())); // Category
                row.push_back(query.getColumn(3).getDouble());                     // Stock
                row.push_back(wxString::FromUTF8(query.getColumn(4).getString())); // Unit
                row.push_back(query.getColumn(5).getDouble());                     // Alert Level
                
                double stock = query.getColumn(3).getDouble();
                double alert = query.getColumn(5).getDouble();
                
                if (stock <= 0)
                    row.push_back(L"نفذ المخزون");
                else if (stock <= alert)
                    row.push_back(L"منخفض جداً");
                else
                    row.push_back(L"متوفر");

                dataView->AppendItem(row);
            }
        }
        catch (std::exception& e) {
            // Handle or log database exception if needed
        }
    };

    // Initial load of data from DB
    LoadInventoryData();

    // Event binding for search filter as user types
    searchCtrl->Bind(wxEVT_TEXT, [LoadInventoryData, searchCtrl](wxCommandEvent&) {
        LoadInventoryData(searchCtrl->GetValue());
    });

    // Event binding for add item button (opens dialog and reloads list upon success)
    addBtn->Bind(wxEVT_BUTTON, [this, LoadInventoryData](wxCommandEvent&) {
        AddInventoryDialog dlg(this);
        if (dlg.ShowModal() == wxID_OK) {
            LoadInventoryData(); // Refresh list after adding item
        }
    });

    mainSizer->Add(dataView, 1, wxEXPAND | wxALL, 10);
    panel->SetSizer(mainSizer);
    return panel;
}
