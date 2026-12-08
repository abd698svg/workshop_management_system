#include "WorkshopApp.h"

// ----------------------------------------------------------------------------
// 3. CRM View (العملاء والقياسات) - SQLite Integrated
// ----------------------------------------------------------------------------
wxPanel* MainFrame::CreateCRMView(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent, wxID_ANY);
    wxSplitterWindow* splitter = new wxSplitterWindow(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSP_3D);

    // Left Side: Customer List Panel
    wxPanel* leftPanel = new wxPanel(splitter, wxID_ANY);
    wxBoxSizer* leftSizer = new wxBoxSizer(wxVERTICAL);
    
    wxButton* addCustBtn = new wxButton(leftPanel, wxID_ANY, L"+ إضافة زبون جديد");
    wxListBox* customerList = new wxListBox(leftPanel, wxID_ANY);
    
    leftSizer->Add(addCustBtn, 0, wxEXPAND | wxALL, 5);
    leftSizer->Add(customerList, 1, wxEXPAND | wxALL, 5);
    leftPanel->SetSizer(leftSizer);

    // Right Side: Detailed Measurements Card Panel
    wxPanel* rightPanel = new wxPanel(splitter, wxID_ANY);
    wxBoxSizer* rightSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticText* nameTitle = new wxStaticText(rightPanel, wxID_ANY, L"اختر زبوناً لعرض القياسات والتفاصيل");
    wxFont f = nameTitle->GetFont(); f.SetWeight(wxFONTWEIGHT_BOLD); f.SetPointSize(12);
    nameTitle->SetFont(f);
    rightSizer->Add(nameTitle, 0, wxALL, 10);

    // Grid for Tailoring Measurements
    wxGrid* mGrid = new wxGrid(rightPanel, wxID_ANY);
    mGrid->CreateGrid(8, 2);
    mGrid->SetColLabelValue(0, L"نوع القياس");
    mGrid->SetColLabelValue(1, L"القيمة (سم)");

    // Initial default placeholder values
    wxArrayString measureNames = { L"محيط الصدر", L"محيط الخصر", L"عرض الكتفين", L"طول الكم", L"طول الثوب / الجاكيت", L"محيط الرقبة", L"طول البنطال", L"محيط الفخذ" };
    for (size_t i = 0; i < measureNames.size(); ++i) {
        mGrid->SetCellValue(i, 0, measureNames[i]);
        mGrid->SetCellValue(i, 1, L"0");
    }
    mGrid->AutoSizeColumns();
    rightSizer->Add(mGrid, 1, wxEXPAND | wxALL, 10);

    wxButton* saveMBtn = new wxButton(rightPanel, wxID_ANY, L"حفظ وتحديث القياسات الحالية");
    rightSizer->Add(saveMBtn, 0, wxALIGN_LEFT | wxALL, 10);
    rightPanel->SetSizer(rightSizer);

    // Helper structure to map listbox index to database customer ID
    std::vector<int> customerIds;
    int currentSelectedCustId = -1;

    // Load Customers into ListBox from SQLite
    auto LoadCustomers = [&customerIds, customerList]() {
        customerList->Clear();
        customerIds.clear();
        try {
            SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
            SQLite::Statement query(db, "SELECT id, name, phone FROM Customers ORDER BY name ASC");
            while (query.executeStep()) {
                int id = query.getColumn(0).getInt();
                std::string name = query.getColumn(1).getString();
                std::string phone = query.getColumn(2).getString();
                
                wxString displayText = wxString::FromUTF8(name) + (phone.empty() ? L"" : L" - " + wxString::FromUTF8(phone));
                customerList->Append(displayText);
                customerIds.push_back(id);
            }
        }
        catch (...) {}
    };

    LoadCustomers();

    // Event: When a customer is selected from the list, load their measurements from SQLite
    customerList->Bind(wxEVT_LISTBOX, [customerList, &customerIds, &currentSelectedCustId, mGrid, nameTitle](wxCommandEvent& event) {
        int sel = customerList->GetSelection();
        if (sel == wxNOT_FOUND || sel >= (int)customerIds.size()) return;

        currentSelectedCustId = customerIds[sel];
        wxString custName = customerList->GetString(sel);
        nameTitle->SetLabel(L"قياسات الزبون: " + custName);

        try {
            SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
            SQLite::Statement query(db, "SELECT chest, waist, shoulders, sleeve, length, neck, pants_length, thigh FROM Measurements WHERE customer_id = ?");
            query.bind(1, currentSelectedCustId);

            if (query.executeStep()) {
                mGrid->SetCellValue(0, 1, wxString::Format(L"%.1f", query.getColumn(0).getDouble()));
                mGrid->SetCellValue(1, 1, wxString::Format(L"%.1f", query.getColumn(1).getDouble()));
                mGrid->SetCellValue(2, 1, wxString::Format(L"%.1f", query.getColumn(2).getDouble()));
                mGrid->SetCellValue(3, 1, wxString::Format(L"%.1f", query.getColumn(3).getDouble()));
                mGrid->SetCellValue(4, 1, wxString::Format(L"%.1f", query.getColumn(4).getDouble()));
                mGrid->SetCellValue(5, 1, wxString::Format(L"%.1f", query.getColumn(5).getDouble()));
                mGrid->SetCellValue(6, 1, wxString::Format(L"%.1f", query.getColumn(6).getDouble()));
                mGrid->SetCellValue(7, 1, wxString::Format(L"%.1f", query.getColumn(7).getDouble()));
            } else {
                for (int i = 0; i < 8; ++i) mGrid->SetCellValue(i, 1, L"0");
            }
        } catch (...) {}
    });

    // Event: Save & Update Measurements Button
    saveMBtn->Bind(wxEVT_BUTTON, [&currentSelectedCustId, mGrid](wxCommandEvent&) {
        if (currentSelectedCustId == -1) {
            wxMessageBox(L"الرجاء اختيار زبون أولاً لتحديث قياساته.", L"تنبيه", wxICON_WARNING);
            return;
        }

        double vals[8] = {0};
        for (int i = 0; i < 8; ++i) {
            mGrid->GetCellValue(i, 1).ToDouble(&vals[i]);
        }

        try {
            SQLite::Database db("workshop.db", SQLite::OPEN_READWRITE);
            
            SQLite::Statement query(db, 
                "INSERT OR REPLACE INTO Measurements (customer_id, chest, waist, shoulders, sleeve, length, neck, pants_length, thigh) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"
            );
            query.bind(1, currentSelectedCustId);
            for (int i = 0; i < 8; ++i) {
                query.bind(i + 2, vals[i]);
            }
            query.exec();

            wxMessageBox(L"تم حفظ القياسات بنجاح!", L"عملية ناجحة", wxICON_INFORMATION);
        }
        catch (std::exception& e) {
            wxMessageBox(wxString::Format(L"فشل حفظ القياسات:\n%s", wxString::FromUTF8(e.what())), L"خطأ", wxICON_ERROR);
        }
    });

    // Event: Add Customer Button Click
    addCustBtn->Bind(wxEVT_BUTTON, [this, LoadCustomers](wxCommandEvent&) {
        AddCustomerDialog dlg(this);
        if (dlg.ShowModal() == wxID_OK) {
            LoadCustomers();
        }
    });

    splitter->SplitVertically(leftPanel, rightPanel, 350);
    
    wxBoxSizer* panelSizer = new wxBoxSizer(wxVERTICAL);
    panelSizer->Add(splitter, 1, wxEXPAND);
    panel->SetSizer(panelSizer);
    return panel;
}
