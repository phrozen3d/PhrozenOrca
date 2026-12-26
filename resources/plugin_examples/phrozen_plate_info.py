# /// script
# requires-python = ">=3.12"
#
# [tool.orcaslicer.plugin]
# name = "Phrozen Plate Info"
# description = "Example: shows the size and triangle count of each object. It changes nothing."
# author = "Phrozen"
# version = "1.0.0"
# type = "script"
# ///
"""Phrozen Plate Info -- example of a plugin that only reads the project.

Run it from the Plugins dialog. It shows one message with the objects of the open project. It does
not change the model, the settings or the G-code, so no slicing warning appears.
"""
import orca


def describe(obj):
    low, high = obj.bounding_box().min, obj.bounding_box().max
    size = " x ".join("%.1f" % (high[i] - low[i]) for i in range(3))
    return "%s: %s mm, %d triangles, %d copies" % (
        obj.name or "(unnamed)", size, obj.facets_count(), obj.instance_count())


class PlateInfo(orca.script.ScriptPluginCapabilityBase):
    def get_name(self):
        return "Phrozen Plate Info"

    def execute(self):
        objects = orca.host.model().objects()
        text = "\n".join(describe(obj) for obj in objects) or "The project has no objects."
        orca.host.ui.message(text, "Phrozen Plate Info")
        return orca.ExecutionResult.success("%d object(s)" % len(objects))


@orca.plugin
class PlateInfoPackage(orca.base):
    def register_capabilities(self):
        orca.register_capability(PlateInfo)
