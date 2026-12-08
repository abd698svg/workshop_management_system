#include "WorkshopApp.h"

// ----------------------------------------------------------------------------
// 4. Orders View (إدارة الطلبات والإنتاج) - SQLite Integrated
// ----------------------------------------------------------------------------
wxPanel* MainFrame::CreateOrdersView(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent, wxID_ANY);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    // Header Toolbar
    wxBoxSizer* toolSizer = new wxBoxSizer(wxHORIZONTAL);
    wxButton* newOrderBtn = new wxButton(panel, wxID_ANY, L"+ إنشاء طلب تفصيل جديد");
    
    // Stage Filter Choice
    wxArrayString stageChoices;
    stageChoices.Add(L"جميع المراحل النشطة");
    stageChoices.Add(L"القص والإعداد");
    stageChoices.Add(L"الخياطة والتجميع");
    stageChoices.Add(L"التطريز والتركيب");
    stageChoices.Add(L"فحص الجودة (QC)");
    stageChoices.Add(L"التكوية والتغليف");
    stageChoices.Add(L"جاهز للتسليم النهائي");
    
    wxChoice* filterChoice = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, stageChoices);
    filterChoice->SetSelection(0);

    toolSizer->Add(newOrderBtn, 0, wxALL, 5);
    toolSizer->AddStretchSpacer();
    toolSizer->Add(new wxStaticText(panel, wxID_ANY, L"تصفية حسب المرحلة: "), 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 5);
    toolSizer->Add(filterChoice, 0, wxALL, 5);
    
    mainSizer->Add(toolSizer, 0, wxEXPAND | wxALL, 10);

    // Orders Queue DataView List Control
    wxDataViewListCtrl* ordersList = new wxDataViewListCtrl(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxDV_ROW_LINES);
    ordersList->AppendTextColumn(L"رقم الطلب", wxDATAVIEW_CELL_INERT, 90);
    ordersList->AppendTextColumn(L"اسم الزبون", wxDATAVIEW_CELL_INERT, 150);
    ordersList->AppendTextColumn(L"نوع القطعة", wxDATAVIEW_CELL_INERT, 160);
    ordersList->AppendTextColumn(L"مرحلة الإنتاج", wxDATAVIEW_CELL_INERT, 140);
    ordersList->AppendTextColumn(L"تاريخ الطلب", wxDATAVIEW_CELL_INERT, 110);
    ordersList->AppendTextColumn(L"موعد التسليم", wxDATAVIEW_CELL_INERT, 110);
    ordersList->AppendTextColumn(L"الحالة المالية", wxDATAVIEW_CELL_INERT, 110);

    // Helper lambda to load orders from SQLite with optional stage filtering
    auto LoadOrdersData = [ordersList](const wxString& stageFilter = L"") {
        ordersList->DeleteAllItems();
        try {
            SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
            
            wxString sql = 
                "SELECT o.id, c.name, o.item_type, o.stage, o.order_date, o.delivery_date, o.financial_status "
                "FROM Orders o LEFT JOIN Customers c ON o.customer_id = c.id";
            
            if (!stageFilter.IsEmpty() && stageFilter != L"جميع المراحل النشطة") {
                sql += " WHERE o.stage = ?";
            }

            SQLite::Statement query(db, std::string(sql.utf8_string()));
            if (!stageFilter.IsEmpty() && stageFilter != L"جميع المراحل النشطة") {
                query.bind(1, std::string(stageFilter.utf8_string()));
            }

            while (query.executeStep()) {
                wxVector<wxVariant> row;
                row.push_back(wxString::Format(L"ORD-%d", query.getColumn(0).getInt()));
                
                wxString custName = L"زبون عام";
                if (!query.getColumn(1).isNull()) {
                    custName = wxString::FromUTF8(query.getColumn(1).getString());
                }
                row.push_back(custName);
                
                row.push_back(wxString::FromUTF8(query.getColumn(2).getString()));
                row.push_back(wxString::FromUTF8(query.getColumn(3).getString()));
                row.push_back(wxString::FromUTF8(query.getColumn(4).getString()));
                row.push_back(wxString::FromUTF8(query.getColumn(5).getString()));
                row.push_back(wxString::FromUTF8(query.getColumn(6).getString()));

                ordersList->AppendItem(row);
            }
        }
        catch (...) {}
    };

    LoadOrdersData();

    filterChoice->Bind(wxEVT_CHOICE, [LoadOrdersData, filterChoice](wxCommandEvent&) {
        LoadOrdersData(filterChoice->GetStringSelection());
    });

    newOrderBtn->Bind(wxEVT_BUTTON, [this, LoadOrdersData, filterChoice](wxCommandEvent&) {
        AddOrderDialog dlg(this);
        if (dlg.ShowModal() == wxID_OK) {
            LoadOrdersData(filterChoice->GetStringSelection());
        }
    });

    mainSizer->Add(ordersList, 1, wxEXPAND | wxALL, 10);
    panel->SetSizer(mainSizer);
    return panel;
}
