// main.cpp
#include <string>
#include <wx/wx.h>
#include <wx/grid.h>
#include "ExpressionParser.h"

class CalcFrame : public wxFrame {
public:
    CalcFrame()
        : wxFrame(nullptr, wxID_ANY, "Calculator", wxDefaultPosition, wxSize(320, 420))
    {
        auto *root = new wxPanel(this);
        auto *vbox = new wxBoxSizer(wxVERTICAL);

        display = new wxTextCtrl(root, wxID_ANY, "", wxDefaultPosition, wxDefaultSize,
                                 wxTE_RIGHT | wxTE_READONLY);
        display->SetFont(wxFontInfo(20).Family(wxFONTFAMILY_MODERN));
        vbox->Add(display, 0, wxEXPAND | wxALL, 10);

        const wxString keys[] = {
            "C",  "BKSP",  "(",  ")",
            "7",  "8",  "9",  "/",
            "4",  "5",  "6",  "*",
            "1",  "2",  "3",  "-",
            "0",  ".",  "=",  "+"
        };

        auto *grid = new wxGridSizer(5, 4, 6, 6);
        for (auto &k : keys) {
            auto *btn = new wxButton(root, wxID_ANY, k, wxDefaultPosition, wxSize(60, 50));
            btn->SetFont(wxFontInfo(14));
            grid->Add(btn, 1, wxEXPAND);
            btn->Bind(wxEVT_BUTTON, &CalcFrame::OnButton, this);
        }
        vbox->Add(grid, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);

        root->SetSizerAndFit(vbox);
        Centre();
    }

private:
    wxTextCtrl *display = nullptr;

    void OnButton(wxCommandEvent& e) {
        wxString k = static_cast<wxButton*>(e.GetEventObject())->GetLabel();

        if (k == "C") {             // clear all
            display->Clear();
            return;
        }
        if (k == "BKSP") {             // backspace
            auto s = display->GetValue();
            if (!s.empty()) {
                s.RemoveLast();
                display->ChangeValue(s);
            }
            return;
        }
        if (k == "=") {
            std::string s = display->GetValue().ToStdString();
            ExpressionParser parser(s);    

            double result = parser.parse(); 
            display->ChangeValue(std::to_string(result));
            return;
        }
        // default: just append key label
        display->AppendText(k);
    }
};

class CalcApp : public wxApp {
public:
    bool OnInit() override {
        auto *f = new CalcFrame();
        f->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(CalcApp);

