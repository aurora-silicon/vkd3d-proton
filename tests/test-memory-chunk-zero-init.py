"""Exercise zero-initialized chunk suballocation and virgin watermark tracking
without a GPU.

Complete function definitions are extracted directly from libs/vkd3d/memory.c.
A missing or ambiguous definition fails the test.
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
MEMORY_C = REPO / "libs" / "vkd3d" / "memory.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class MemoryChunkZeroInit(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.memory_text = MEMORY_C.read_text()

    def test_allocate_memory_requests_zeroed_chunks_for_default_heap(self):
        self.assertIn("bool prefer_zeroed_chunk = needs_command_clear &&", self.memory_text)
        self.assertIn("vkd3d_normalize_heap_type(&info->heap_properties) == D3D12_HEAP_TYPE_DEFAULT &&",
                      self.memory_text)
        self.assertIn("!VKD3D_CONFIG_FLAG_IS_SET(DAMAGE_NOT_ZEROED_ALLOCATIONS) &&",
                      self.memory_text)
        self.assertIn("vkd3d_driver_can_zero_clear_alloc(device, true);", self.memory_text)
        self.assertIn("if (SUCCEEDED(hr) && suballoc_is_zeroed)", self.memory_text)

    def test_chunk_virgin_high_water_and_suballocation(self):
        code = "".join([
            extract(self.memory_text, r"^static void vkd3d_memory_chunk_insert_range\(.*?^\}"),
            extract(self.memory_text, r"^static void vkd3d_memory_chunk_remove_range\(.*?^\}"),
            extract(self.memory_text, r"^enum vkd3d_memory_chunk_alloc_mode\n\{.*?^\};"),
            extract(self.memory_text, r"^static HRESULT vkd3d_memory_chunk_allocate_range\(.*?^\}"),
            extract(self.memory_text, r"^static size_t vkd3d_memory_chunk_find_range\(.*?^\}"),
            extract(self.memory_text, r"^static void vkd3d_memory_chunk_free_range\(.*?^\}"),
            extract(self.memory_text, r"^static bool vkd3d_memory_chunk_is_free\(.*?^\}"),
            extract(self.memory_text, r"^static HRESULT vkd3d_memory_chunk_create\(.*?^\}"),
            extract(self.memory_text, r"^static HRESULT vkd3d_memory_allocator_try_add_chunk\(.*?^\}"),
            extract(self.memory_text, r"^static bool vkd3d_memory_chunk_matches_request\(.*?^\}"),
            extract(self.memory_text, r"^static HRESULT vkd3d_memory_allocator_try_suballocate_memory\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "memory" / "chunk_zero_init.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra",
                            "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source),
                            "-o", str(out / "chunk_zero_init")],
                           check=True)
            subprocess.run([str(out / "chunk_zero_init")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
