#ifndef WORKSHOP_APP_H
#define WORKSHOP_APP_H

#include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/dataview.h>
#include <wx/grid.h>
#include <wx/splitter.h>
#include <vector>
#include <SQLiteCpp/SQLiteCpp.h>

class WorkshopApp : public wxApp {
public:
    virtual bool OnInit() override;
};

class MainFrame : public wxFrame {
public:
    MainFrame(const wxString& title);

private:
    wxNotebook* m_notebook;

    // The 6 Main Screen Views
    wxPanel* CreateDashboardView(wxWindow* parent);
    wxPanel* CreateInventoryView(wxWindow* parent);
    wxPanel* CreateCRMView(wxWindow* parent);
    wxPanel* CreateOrdersView(wxWindow* parent);
    wxPanel* CreateBillingView(wxWindow* parent);
    wxPanel* CreateReportsView(wxWindow* parent);
};

// Dialogs
class AddOrderDialog : public wxDialog {
public:
    AddOrderDialog(wxWindow* parent);
private:
    void OnOK(wxCommandEvent& event);
    void LoadCustomersIntoChoice();
    wxChoice* m_custChoice;
    wxTextCtrl* m_itemCtrl;
    wxChoice* m_stageChoice;
    wxTextCtrl* m_deliveryCtrl;
    wxTextCtrl* m_depositCtrl;
    wxChoice* m_finChoice;
    std::vector<int> m_customerIds;
};

class AddCustomerDialog : public wxDialog {
public:
    AddCustomerDialog(wxWindow* parent);
private:
    void OnOK(wxCommandEvent& event);
    wxTextCtrl* m_nameCtrl;
    wxTextCtrl* m_phoneCtrl;
    wxTextCtrl* m_notesCtrl;
};

class AddInventoryDialog : public wxDialog {
public:
    AddInventoryDialog(wxWindow* parent);
private:
    void OnOK(wxCommandEvent& event);
    wxTextCtrl* m_skuCtrl;
    wxTextCtrl* m_nameCtrl;
    wxChoice* m_categoryChoice;
    wxTextCtrl* m_stockCtrl;
    wxTextCtrl* m_unitCtrl;
    wxTextCtrl* m_alertCtrl;
};

#endif // WORKSHOP_APP_H
