# /// script
# requires-python = ">=3.12"
#
# [tool.orcaslicer.plugin]
# name = "Phrozen G-code Stamp"
# description = "Example: adds one comment line to the exported G-code."
# author = "Phrozen"
# version = "1.0.0"
# type = "slicing-pipeline"
# ///
"""Phrozen G-code Stamp -- example of a plugin that changes the exported G-code.

It adds one comment line after the first line of the exported file. The printer ignores comments,
so the print does not change. The type is "slicing-pipeline", so Phrozen Orca shows a warning and
asks for permission before it enables the plugin.

- The step can run more than once for one slice: a file export and an upload each use their own copy.
- The G-code preview does not show the added line. The preview uses the file from before this step.
- Change the text in the plugin settings ("stamp_text").
"""
import orca
import json

_DEFAULTS = {
    "stamp_text": "processed by the Phrozen G-code Stamp example plugin",
}


def _stamp_text(self):
    try:
        text = json.loads(self.get_config())["stamp_text"]
    except (AttributeError, TypeError, ValueError, KeyError):
        text = _DEFAULTS["stamp_text"]
    return str(text).replace("\n", " ").strip() or _DEFAULTS["stamp_text"]


class GCodeStamp(orca.slicing.SlicingPipelineCapabilityBase):
    def get_name(self):
        return "G-code Stamp"

    def get_default_config(self):
        return _DEFAULTS

    def execute(self, ctx):
        # Only act at the post-process seam; at every geometry step this is a no-op.
        if ctx.step != orca.slicing.Step.psGCodePostProcess:
            return orca.ExecutionResult.success()
        if not ctx.gcode_path:
            return orca.ExecutionResult.success("G-code Stamp: no gcode_path, nothing to do")

        comment = "; " + _stamp_text(self) + " (host=" + (ctx.host or "?") + ")\n"

        # Keep the first line first, because the printer firmware can expect it there. Bytes keep the
        # line endings and every other character of the file unchanged.
        with open(ctx.gcode_path, "rb") as f:
            first, newline, rest = f.read().partition(b"\n")
        with open(ctx.gcode_path, "wb") as f:
            f.write(first + (newline or b"\n") + comment.encode("utf-8") + rest)

        return orca.ExecutionResult.success(
            "G-code Stamp: stamped '" + (ctx.output_name or ctx.gcode_path) + "'")


@orca.plugin
class GCodeStampPackage(orca.base):
    def register_capabilities(self):
        orca.register_capability(GCodeStamp)
