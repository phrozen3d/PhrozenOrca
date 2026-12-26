#include <catch2/catch_test_macros.hpp>

#include "libslic3r/Config.hpp"
#include "libslic3r/Model.hpp"
#include "libslic3r/Print.hpp"
#include "libslic3r/PrintBase.hpp"
#include "libslic3r/PrintConfig.hpp"

#include "test_helpers.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace Slic3r;
using namespace Slic3r::Test;

namespace {

struct Verdict { bool blocked; bool warned; };

// Two cubes, one per filament. `types` and `temps` use the config syntax.
Verdict validate_pair(const std::string &printer_model, const std::string &types, const std::string &temps)
{
    DynamicPrintConfig config = multifilament_config(2, {
        { "printer_model", printer_model },
        { "filament_type", types },
        { "nozzle_temperature", temps },
        { "nozzle_temperature_range_low", "0,0" },  // 0: use the range of the material type
        { "nozzle_temperature_range_high", "0,0" },
        { "enable_prime_tower", "0" },
        { "layer_change_gcode", "G92 E0\n" }, // validate() relative-E reset
    });
    const std::vector<std::vector<ConfigBase::SetDeserializeItem>> overrides { { { "extruder", 1 } }, { { "extruder", 2 } } };
    Print print;
    Model model;
    init_print({ cube(20), cube(20) }, print, model, config, &overrides);
    std::vector<StringObjectException> warnings;
    const StringObjectException error = print.validate(&warnings);
    const auto is_temp = [](const StringObjectException &e) { return e.type == STRING_EXCEPT_FILAMENTS_DIFFERENT_TEMP; };
    return { is_temp(error), std::any_of(warnings.begin(), warnings.end(), is_temp) };
}

} // namespace

TEST_CASE("PLA with PETG only warns on a Phrozen printer", "[MultiFilament][Phrozen]")
{
    const Verdict v = validate_pair("Phrozen Arco", "PLA;PETG", "220,255");
    CHECK_FALSE(v.blocked);
    CHECK(v.warned);
}

TEST_CASE("PLA with PETG stays blocked on other printers", "[MultiFilament][Phrozen]")
{
    CHECK(validate_pair("Generic", "PLA;PETG", "220,255").blocked);
}

TEST_CASE("PLA with ABS stays blocked on a Phrozen printer", "[MultiFilament][Phrozen]")
{
    CHECK(validate_pair("Phrozen Arco", "PLA;ABS", "220,260").blocked);
}
