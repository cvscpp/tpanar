/*
 * TPanar - Digital Drums Recording Workstation
 * Copyright (C) 2026  Miroslav Shaltev
 */

#include <wx/wxprec.h>
#include <wx/app.h>
#include <wx/button.h>
#include <wx/dialog.h>
#include <wx/msgdlg.h>
#include <wx/statbmp.h>
#include <wx/stattext.h>
#include <wx/strconv.h>
#include <wx/sizer.h>
#include <wx/textctrl.h>
#include <wx/wxcrtbase.h>
#include <locale.h>

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "gui/app_info.h"
#include "gui/wx_main_window.h"
#include "core/engine.h"

namespace tpanar_ns {

class StartupDialog : public wxDialog {
public:
    explicit StartupDialog(wxWindow* parent)
        : wxDialog(parent,
                   wxID_ANY,
                   app_window_title(),
                   wxDefaultPosition,
                   wxDefaultSize,
                   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER)
    {
        SetMinSize(wxSize(560, 520));
        wxBoxSizer* root = new wxBoxSizer(wxVERTICAL);

        if (std::optional<wxImage> logo_image = load_logo_image(); logo_image && logo_image->IsOk()) {
            wxStaticBitmap* logo = new wxStaticBitmap(this, wxID_ANY, scaled_logo_bitmap(*logo_image, 180, 180));
            root->Add(logo, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP | wxLEFT | wxRIGHT, 20);

            wxIcon logo_icon;
            logo_icon.CopyFromBitmap(wxBitmap(*logo_image));
            if (logo_icon.IsOk()) {
                SetIcon(logo_icon);
            }
        }

        wxStaticText* title = new wxStaticText(this, wxID_ANY, app_display_name());
        wxFont title_font = title->GetFont();
        title_font.SetPointSize(title_font.GetPointSize() + 6);
        title_font.SetWeight(wxFONTWEIGHT_BOLD);
        title->SetFont(title_font);
        root->Add(title, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, 12);

        wxStaticText* version = new wxStaticText(this, wxID_ANY, "Version " + app_version_string());
        root->Add(version, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, 6);

        wxStaticText* license = new wxStaticText(this, wxID_ANY, app_license_name());
        root->Add(license, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP | wxBOTTOM, 10);

        wxTextCtrl* info = new wxTextCtrl(this,
                                          wxID_ANY,
                                          app_startup_text(),
                                          wxDefaultPosition,
                                          wxSize(520, 220),
                                          wxTE_MULTILINE | wxTE_READONLY | wxTE_BESTWRAP | wxBORDER_THEME);
        info->SetMinSize(wxSize(520, 220));
        root->Add(info, 1, wxEXPAND | wxLEFT | wxRIGHT, 20);

        wxButton* continue_btn = new wxButton(this, wxID_OK, "Continue");
        continue_btn->SetDefault();
        root->Add(continue_btn, 0, wxALIGN_CENTER_HORIZONTAL | wxALL, 20);

        SetSizerAndFit(root);
        Centre();
    }
};

class TPanarApp : public wxApp {
public:
    virtual bool OnInit() override;

    virtual void SetCLocale() override {}

    virtual bool Initialize(int& argc, wxChar** argv) override {
        setenv("LANG", "C.UTF-8", 1);
        setenv("LC_ALL", "C.UTF-8", 1);
        setlocale(LC_ALL, "C.UTF-8");
        
        bool ok = wxApp::Initialize(argc, argv);
        
        wxUpdateLocaleIsUtf8();
        wxConvCurrent = &wxConvUTF8;
        return ok;
    }

private:
    Engine* m_engine = nullptr;
    WxMainWindow* m_window = nullptr;
};

wxIMPLEMENT_APP(TPanarApp);

bool TPanarApp::OnInit() {
    if (!wxApp::OnInit())
        return false;

    try {
        wxInitAllImageHandlers();
        SetAppDisplayName(app_display_name());

        StartupDialog startup(nullptr);
        if (startup.ShowModal() != wxID_OK) {
            return false;
        }

        m_engine = new Engine();

        if (!m_engine->initialize()) {
            delete m_engine;
            return false;
        }
        m_window = new WxMainWindow(1280, 800, app_window_title(), *m_engine);
        m_window->Show(true);

        return true;
    }
    catch (const std::exception& e) {
        wxMessageBox(wxString::Format("Fatal error: %s", e.what()), "Error", wxOK | wxICON_ERROR);
        return false;
    }
}

} // namespace tpanar_ns

int main(int argc, char** argv) {
    setenv("LANG", "C.UTF-8", 1);
    setenv("LC_ALL", "C.UTF-8", 1);
    setlocale(LC_ALL, "C.UTF-8");
    
    return wxEntry(argc, argv);
}
