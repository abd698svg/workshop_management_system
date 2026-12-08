#include "WorkshopApp.h"

// ----------------------------------------------------------------------------
// 1. Add Order Dialog Implementation
// ----------------------------------------------------------------------------
AddOrderDialog::AddOrderDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, L"إضافة طلب تفصيل جديد", wxDefaultPosition, wxSize(440, 380), wxDEFAULT_DIALOG_STYLE) {
    
    SetLayoutDirection(wxLayout_RightToLeft);

    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    wxFlexGridSizer* form = new wxFlexGridSizer(6, 2, 10, 10);

    m_itemCtrl = new wxTextCtrl(this, wxID_ANY);
    m_deliveryCtrl = new wxTextCtrl(this, wxID_ANY, L"2026-11-30");
    m_depositCtrl = new wxTextCtrl(this, wxID_ANY, L"0.0");
    
    // Stage Choice
    wxArrayString stages;
    stages.Add(L"القص والإعداد");
    stages.Add(L"الخياطة والتجميع");
    stages.Add(L"التطريز والتركيب");
    stages.Add(L"فحص الجودة (QC)");
    stages.Add(L"التكوية والتغليف");
    stages.Add(L"جاهز للتسليم النهائي");
    m_stageChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, stages);
    m_stageChoice->SetSelection(0);

    // Financial status choice
    wxArrayString finStatuses;
    finStatuses.Add(L"مدفوع عربون");
    finStatuses.Add(L"متبقي رصيد");
    finStatuses.Add(L"مدفوع بالكامل");
    m_finChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, finStatuses);
    m_finChoice->SetSelection(0);

    // Populate customer selection dropdown
    m_custChoice = new wxChoice(this, wxID_ANY);
    LoadCustomersIntoChoice();

    form->Add(new wxStaticText(this, wxID_ANY, L"اختر الزبون:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_custChoice, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"نوع القطعة المطلوبة:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_itemCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"مرحلة الإنتاج الابتدائية:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_stageChoice, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"موعد التسليم المتوقع:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_deliveryCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"العربون / المدفوع ($):"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_depositCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"الحالة المالية:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_finChoice, 1, wxEXPAND);

    form->AddGrowableCol(1, 1);
    sizer->Add(form, 1, wxEXPAND | wxALL, 15);

    wxSizer* btnSizer = CreateButtonSizer(wxOK | wxCANCEL);
    sizer->Add(btnSizer, 0, wxEXPAND | wxALL, 10);

    FindWindow(wxID_OK)->Bind(wxEVT_BUTTON, &AddOrderDialog::OnOK, this);
    SetSizer(sizer);
}

void AddOrderDialog::LoadCustomersIntoChoice() {
    m_custChoice->Clear();
    m_customerIds.clear();
    try {
        SQLite::Database db("workshop.db", SQLite::OPEN_READONLY);
        SQLite::Statement query(db, "SELECT id, name FROM Customers ORDER BY name ASC");
        while (query.executeStep()) {
            int id = query.getColumn(0).getInt();
            std::string name = query.getColumn(1).getString();
            m_custChoice->Append(wxString::FromUTF8(name));
            m_customerIds.push_back(id);
        }
    } catch (...) {}

    if (m_custChoice->GetCount() > 0) {
        m_custChoice->SetSelection(0);
    } else {
        m_custChoice->Append(L"لا توجد عملاء مسجلين (أضف زبوناً أولاً)");
        m_custChoice->SetSelection(0);
    }
}

void AddOrderDialog::OnOK(wxCommandEvent& event) {
    int custSel = m_custChoice->GetSelection();
    if (custSel == wxNOT_FOUND || m_customerIds.empty()) {
        wxMessageBox(L"الرجاء اختيار زبون صحيح أو إضافة زبون جديد أولاً.", L"تنبيه", wxICON_WARNING);
        return;
    }

    int customerId = m_customerIds[custSel];
    wxString itemType = m_itemCtrl->GetValue();
    wxString stage = m_stageChoice->GetStringSelection();
    wxString deliveryDate = m_deliveryCtrl->GetValue();
    wxString finStatus = m_finChoice->GetStringSelection();
    double deposit = 0.0;
    m_depositCtrl->GetValue().ToDouble(&deposit);

    if (itemType.IsEmpty()) {
        wxMessageBox(L"الرجاء إدخال نوع القطعة المطلوبة.", L"خطأ", wxICON_WARNING);
        return;
    }

    try {
        SQLite::Database db("workshop.db", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        
        SQLite::Statement query(db, "INSERT INTO Orders (customer_id, item_type, stage, delivery_date, deposit, financial_status) VALUES (?, ?, ?, ?, ?, ?)");
        query.bind(1, customerId);
        query.bind(2, std::string(itemType.utf8_string()));
        query.bind(3, std::string(stage.utf8_string()));
        query.bind(4, std::string(deliveryDate.utf8_string()));
        query.bind(5, deposit);
        query.bind(6, std::string(finStatus.utf8_string()));
        query.exec();

        EndModal(wxID_OK);
    }
    catch (std::exception& e) {
        wxMessageBox(wxString::Format(L"فشل حفظ الطلب في قاعدة البيانات:\n%s", wxString::FromUTF8(e.what())), L"خطأ SQL", wxICON_ERROR);
    }
}


// ----------------------------------------------------------------------------
// 2. Add Customer Dialog Implementation
// ----------------------------------------------------------------------------
AddCustomerDialog::AddCustomerDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, L"إضافة زبون جديد", wxDefaultPosition, wxSize(400, 260), wxDEFAULT_DIALOG_STYLE) {
    
    SetLayoutDirection(wxLayout_RightToLeft);

    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    wxFlexGridSizer* form = new wxFlexGridSizer(3, 2, 10, 10);

    m_nameCtrl = new wxTextCtrl(this, wxID_ANY);
    m_phoneCtrl = new wxTextCtrl(this, wxID_ANY);
    m_notesCtrl = new wxTextCtrl(this, wxID_ANY);

    form->Add(new wxStaticText(this, wxID_ANY, L"اسم الزبون الكامل:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_nameCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"رقم الهاتف:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_phoneCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"ملاحظات تفضيلية:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_notesCtrl, 1, wxEXPAND);

    form->AddGrowableCol(1, 1);
    sizer->Add(form, 1, wxEXPAND | wxALL, 15);

    wxSizer* btnSizer = CreateButtonSizer(wxOK | wxCANCEL);
    sizer->Add(btnSizer, 0, wxEXPAND | wxALL, 10);

    FindWindow(wxID_OK)->Bind(wxEVT_BUTTON, &AddCustomerDialog::OnOK, this);
    SetSizer(sizer);
}

void AddCustomerDialog::OnOK(wxCommandEvent& event) {
    wxString name = m_nameCtrl->GetValue();
    wxString phone = m_phoneCtrl->GetValue();
    wxString notes = m_notesCtrl->GetValue();

    if (name.IsEmpty()) {
        wxMessageBox(L"الرجاء إدخال اسم الزبون على الأقل.", L"تنبيه", wxICON_WARNING);
        return;
    }

    try {
        SQLite::Database db("workshop.db", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        
        SQLite::Statement query(db, "INSERT INTO Customers (name, phone, notes) VALUES (?, ?, ?)");
        query.bind(1, std::string(name.utf8_string()));
        query.bind(2, std::string(phone.utf8_string()));
        query.bind(3, std::string(notes.utf8_string()));
        query.exec();

        // Initialize blank measurement row for the new customer
        int newCustId = (int)db.getLastInsertRowid();
        SQLite::Statement mQuery(db, "INSERT INTO Measurements (customer_id) VALUES (?)");
        mQuery.bind(1, newCustId);
        mQuery.exec();

        EndModal(wxID_OK);
    }
    catch (std::exception& e) {
        wxMessageBox(wxString::Format(L"خطأ في حفظ الزبون:\n%s", wxString::FromUTF8(e.what())), L"خطأ قاعدة البيانات", wxICON_ERROR);
    }
}


// ----------------------------------------------------------------------------
// 3. Add Inventory Dialog Implementation
// ----------------------------------------------------------------------------
AddInventoryDialog::AddInventoryDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, L"إضافة مادة جديدة للمخزون", wxDefaultPosition, wxSize(400, 320), wxDEFAULT_DIALOG_STYLE) {
    
    SetLayoutDirection(wxLayout_RightToLeft);

    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    wxFlexGridSizer* form = new wxFlexGridSizer(5, 2, 10, 10);

    m_skuCtrl = new wxTextCtrl(this, wxID_ANY);
    m_nameCtrl = new wxTextCtrl(this, wxID_ANY);
    
    wxArrayString choices; 
    choices.Add(L"أقمشة"); 
    choices.Add(L"مستلزمات خياطة"); 
    choices.Add(L"إكسسوارات");
    m_categoryChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, choices);
    m_categoryChoice->SetSelection(0);

    m_stockCtrl = new wxTextCtrl(this, wxID_ANY, L"0.0");
    m_unitCtrl = new wxTextCtrl(this, wxID_ANY, L"متر");
    m_alertCtrl = new wxTextCtrl(this, wxID_ANY, L"10.0");

    form->Add(new wxStaticText(this, wxID_ANY, L"رمز المادة (SKU):"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_skuCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"اسم المادة / القماش:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_nameCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"الفئة:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_categoryChoice, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"الكمية الأوليّة:"), 0, wxALIGN_CENTER_VERTICAL);
    form->Add(m_stockCtrl, 1, wxEXPAND);

    form->Add(new wxStaticText(this, wxID_ANY, L"حدة التنبيه والوحدة:"), 0, wxALIGN_CENTER_VERTICAL);
    wxBoxSizer* unitSizer = new wxBoxSizer(wxHORIZONTAL);
    unitSizer->Add(m_alertCtrl, 1, wxEXPAND | wxRIGHT, 5);
    unitSizer->Add(m_unitCtrl, 1, wxEXPAND);
    form->Add(unitSizer, 1, wxEXPAND);

    form->AddGrowableCol(1, 1);
    sizer->Add(form, 1, wxEXPAND | wxALL, 15);

    wxSizer* btnSizer = CreateButtonSizer(wxOK | wxCANCEL);
    sizer->Add(btnSizer, 0, wxEXPAND | wxALL, 10);

    FindWindow(wxID_OK)->Bind(wxEVT_BUTTON, &AddInventoryDialog::OnOK, this);
    SetSizer(sizer);
}

void AddInventoryDialog::OnOK(wxCommandEvent& event) {
    wxString sku = m_skuCtrl->GetValue();
    wxString name = m_nameCtrl->GetValue();
    wxString category = m_categoryChoice->GetStringSelection();
    double stock = 0.0, alert = 10.0;
    
    m_stockCtrl->GetValue().ToDouble(&stock);
    m_alertCtrl->GetValue().ToDouble(&alert);
    wxString unit = m_unitCtrl->GetValue();

    if (sku.IsEmpty() || name.IsEmpty()) {
        wxMessageBox(L"الرجاء إدخال رمز ورقم المادة بشكل صحيح.", L"خطأ في الإدخال", wxICON_WARNING);
        return;
    }

    try {
        SQLite::Database db("workshop.db", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
        SQLite::Statement query(db, "INSERT INTO Inventory (sku, name, category, stock, unit, alert_level) VALUES (?, ?, ?, ?, ?, ?)");
        
        query.bind(1, std::string(sku.utf8_string()));
        query.bind(2, std::string(name.utf8_string()));
        query.bind(3, std::string(category.utf8_string()));
        query.bind(4, stock);
        query.bind(5, std::string(unit.utf8_string()));
        query.bind(6, alert);
        
        query.exec();
        EndModal(wxID_OK);
    }
    catch (std::exception& e) {
        wxMessageBox(wxString::Format(L"فشل حفظ المادة في قاعدة البيانات:\n%s", wxString::FromUTF8(e.what())), L"خطأ SQL", wxICON_ERROR);
    }
}
