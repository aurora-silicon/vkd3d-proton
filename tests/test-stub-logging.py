"""Exercise thread-safe FIXME_ONCE and per-frame stub logging without a GPU.

Complete function definitions are extracted directly from libs/vkd3d/command.c
and compiled against the real include/private/vkd3d_debug.h and vkd3d_atomic.h.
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
INCLUDE_PRIVATE = REPO / "include" / "private"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class StubLogging(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.command_text = COMMAND_C.read_text()

    def _run_mode(self, extra_defs):
        code = "".join([
            extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_SetSamplePositions\(.*?^\}"),
            extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_SetProtectedResourceSession\(.*?^\}"),
            extract(self.command_text, r"^VKD3D_METHODENTRY\(void\) d3d12_command_queue_SetMarker\(.*?^\}"),
            extract(self.command_text, r"^VKD3D_METHODENTRY\(void\) d3d12_command_queue_BeginEvent\(.*?^\}"),
            extract(self.command_text, r"^VKD3D_METHODENTRY\(void\) d3d12_command_queue_EndEvent\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)
            (out / "vkd3d_common.h").write_text("/* stub */\n")

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "state" / "stub_logging.c"
            binary = out / "stub_logging"
            subprocess.run([*cc, *flags, *extra_defs,
                            "-std=c11", "-Wall", "-Wextra", "-Wdeclaration-after-statement",
                            "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, "-I", str(INCLUDE_PRIVATE),
                            str(source), "-pthread", "-o", str(binary)],
                           check=True)
            subprocess.run([str(binary)], cwd=out, check=True)

    def test_release_no_trace_messages(self):
        self._run_mode(["-DVKD3D_NO_TRACE_MESSAGES"])

    def test_debug_with_trace_messages(self):
        self._run_mode([])

    def test_no_debug_messages(self):
        self._run_mode(["-DVKD3D_NO_TRACE_MESSAGES", "-DVKD3D_NO_DEBUG_MESSAGES"])


if __name__ == "__main__":
    unittest.main()
