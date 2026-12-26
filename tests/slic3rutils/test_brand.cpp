#include <catch2/catch_message.hpp>
#include <catch2/catch_test_macros.hpp>

#include "slic3r/GUI/I18N.hpp"

#include <string>
#include <utility>
#include <vector>

#include <wx/string.h>

// Source strings and translations keep the OrcaSlicer name; the user must see PhrozenOrca.
TEST_CASE("Shown text carries the Phrozen product name", "[Phrozen][I18N]")
{
    const std::vector<std::pair<std::string, std::string>> cases = {
        {"Welcome to Orca Slicer", "Welcome to Phrozen Orca"},
        {"About OrcaSlicer", "About PhrozenOrca"},
        {"Orca YOLO Flow Calibration", "PhrozenOrca YOLO Flow Calibration"},
        {"with OrcaSlicer so that Orca can open", "with PhrozenOrca so that PhrozenOrca can open"},
        {"\nOrca will cap the jerk. Orca", "\nPhrozenOrca will cap the jerk. PhrozenOrca"},
        // A Basque suffix on the name.
        {"Orcak gogoratuko du", "PhrozenOrcak gogoratuko du"},
        {"replaces it with the OrcaSliced Combo", "replaces it with the 3DBenchy"},
        // Already branded, other products, and file extensions.
        {"Phrozen Orca and PhrozenOrca", "Phrozen Orca and PhrozenOrca"},
        {"Export to OrcaCloud or Orca Cloud", "Export to OrcaCloud or Orca Cloud"},
        {"Orca Arena X1 Carbon", "Orca Arena X1 Carbon"},
        {"*.orca_printer", "*.orca_printer"},
        {"", ""},
    };
    for (const auto& [source, shown] : cases) {
        INFO(source);
        const wxString once = Slic3r::GUI::I18N::brand(wxString::FromUTF8(source.c_str()));
        CHECK(std::string(once.ToUTF8().data()) == shown);
        // Text can pass through a translation call twice.
        CHECK(Slic3r::GUI::I18N::brand(once) == once);
    }
}
