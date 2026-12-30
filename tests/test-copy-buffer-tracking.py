"""Exercise sorted tracked_copy_buffers hazard detection and coalescing without a GPU.

Extracts the copy-buffer hazard tracking helpers directly from
libs/vkd3d/command.c and runs deterministic edge-case tests plus a randomized
differential fuzz suite against the original O(N) linear-scan reference.
"""

import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile
import unittest

TESTS = Path(__file__).resolve().parent
REPO = TESTS.parent
COMMAND_C = REPO / "libs" / "vkd3d" / "command.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class CopyBufferTracking(unittest.TestCase):
    def test_sorted_copy_buffer_tracking(self):
        command_text = COMMAND_C.read_text()
        code = "".join([
            extract(command_text, r"^static bool vkd3d_tracked_buffer_ranges_may_alias\(.*?^\}"),
            extract(command_text, r"^static unsigned int vkd3d_tracked_copy_buffer_lower_bound\(.*?^\}"),
            extract(command_text, r"^static bool d3d12_command_list_check_copy_buffer_hazard\(.*?^\}"),
            extract(command_text, r"^static void d3d12_command_list_check_and_resolve_copy_buffer_hazard\(.*?^\}"),
            extract(command_text, r"^static void d3d12_command_list_mark_copy_buffer_write_stage\(.*?^\}"),
            extract(command_text, r"^static void d3d12_command_list_mark_copy_buffer_write\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "copy_buffer_funcs.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O2"))
            source = TESTS / "barriers" / "copy_buffer_tracking.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra",
                            "-Werror", "-UNDEBUG",
                            "-I", directory, str(source),
                            "-o", str(out / "copy_buffer_tracking")],
                           check=True)
            subprocess.run([str(out / "copy_buffer_tracking")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
