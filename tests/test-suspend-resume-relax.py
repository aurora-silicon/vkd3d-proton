"""Exercise multi-RT relaxed RESUMING indexing in d3d12_command_list_BeginRenderPass().

Extracts d3d12_command_list_BeginRenderPass() from libs/vkd3d/command.c, then
compiles and runs it against exact-sized heap render-target arrays under both
-O2 and ASan+UBSan.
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


class SuspendResumeRelax(unittest.TestCase):
    def test_multi_rt_relaxed_resume(self):
        cmd_text = COMMAND_C.read_text()

        extracted = extract(
            cmd_text,
            r"^static void STDMETHODCALLTYPE d3d12_command_list_BeginRenderPass\(.*?^\}",
        )

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "extracted_sr.h").write_text(extracted)

            cc = shlex.split(os.environ.get("CC", "cc"))
            source = TESTS / "state" / "suspend_resume_relax.c"

            exe_o2 = out / "suspend_resume_relax_o2"
            subprocess.run([
                *cc, "-O2", "-std=c11",
                "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                "-I", directory, str(source), "-o", str(exe_o2),
            ], check=True)
            subprocess.run([str(exe_o2)], cwd=out, check=True)
            print("All multi-RT relaxed resume tests passed (O2).")

            exe_san = out / "suspend_resume_relax_san"
            san_cmd = [
                *cc, "-O1", "-g", "-std=c11",
                "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                "-I", directory, str(source), "-o", str(exe_san),
            ]
            res = subprocess.run(san_cmd, capture_output=True, text=True)
            if res.returncode == 0:
                subprocess.run([str(exe_san)], cwd=out, check=True)
                print("All multi-RT relaxed resume tests passed (ASan+UBSan).")
            else:
                self.fail(
                    f"ASan+UBSan build failed (rc={res.returncode}):\n{res.stderr}"
                )


if __name__ == "__main__":
    unittest.main()
