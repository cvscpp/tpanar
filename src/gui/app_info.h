/*
 * TPanar - Digital Audio Workstation
 * Copyright (C) 2025  Miroslav Shaltev
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/string.h>
#include <wx/stdpaths.h>
#include <filesystem>
#include <optional>

namespace tpanar_ns {

inline wxString app_display_name()
{
    return "TPanar";
}

inline wxString app_version_string()
{
#ifdef PACKAGE_VERSION
    return wxString::FromUTF8(PACKAGE_VERSION);
#else
    return "dev";
#endif
}

inline wxString app_window_title()
{
    return app_display_name() + " " + app_version_string();
}

inline wxString app_license_name()
{
    return "GNU General Public License v3.0 or later";
}

inline wxString app_startup_text()
{
    return
        "License\n"
        "This program is free software: you can redistribute it and/or modify it under the terms "
        "of the GNU General Public License as published by the Free Software Foundation, either "
        "version 3 of the License, or (at your option) any later version.\n\n"
        "Disclaimer\n"
        "TPanar is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; "
        "without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. "
        "Use it at your own risk and review generated or edited audio/material before relying on it in production.";
}

inline std::optional<wxImage> load_logo_image()
{
    namespace fs = std::filesystem;

    const fs::path exe_path(wxStandardPaths::Get().GetExecutablePath().ToStdString());
    const fs::path exe_dir = exe_path.parent_path();
    const fs::path resources_dir(wxStandardPaths::Get().GetResourcesDir().ToStdString());
    const fs::path cwd = fs::current_path();
    const fs::path logo_name = fs::path("imgs") / "tpanar.png";

    const fs::path candidates[] = {
        cwd / logo_name,
        exe_dir / logo_name,
        exe_dir / ".." / logo_name,
        exe_dir / ".." / "share" / "tpanar" / logo_name,
        resources_dir / logo_name,
        fs::path("/usr/local/share/tpanar") / logo_name,
        fs::path("/usr/share/tpanar") / logo_name,
    };

    for (const fs::path& candidate : candidates) {
        const fs::path normalized = candidate.lexically_normal();
        if (!fs::exists(normalized)) {
            continue;
        }

        wxImage image;
        if (image.LoadFile(wxString::FromUTF8(normalized.string()), wxBITMAP_TYPE_PNG)) {
            return image;
        }
    }

    return std::nullopt;
}

inline wxBitmap scaled_logo_bitmap(const wxImage& image, int width, int height)
{
    wxImage scaled = image.Copy();
    scaled.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
    return wxBitmap(scaled);
}

} // namespace tpanar_ns
