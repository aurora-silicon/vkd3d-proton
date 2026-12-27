"""Exercise sparse queue assignment, direct VkBindSparseInfo waits, non-shared
signal waiter elision, and wait_mutex concurrency without a GPU.

Complete function definitions are extracted directly from libs/vkd3d/command.c.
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
COMMAND_C = REPO / "libs" / "vkd3d" / "command.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class SparseQueueSync(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.command_text = COMMAND_C.read_text()

    def test_bind_sparse_direct_waits_signal_elision_and_sparse_queue_alloc(self):
        self.assertNotIn("VKD3D_WAIT_SEMAPHORES_SPARSE_INIT", self.command_text)
        self.assertIn("command_queue->sparse.init_timeline_value = max(command_queue->sparse.init_timeline_value,",
                      self.command_text)
        self.assertIn("if (d3d12_command_queue_signal_needs_flush_waiters(queue, submission.signal.fence))",
                      self.command_text)
        self.assertIn("queue->sparse_vkd3d_queue = d3d12_device_allocate_sparse_vkd3d_queue(device);",
                      self.command_text)
        self.assertIn("d3d12_device_unmap_sparse_vkd3d_queue(command_queue->sparse_vkd3d_queue);",
                      self.command_text)

    def test_sparse_queue_allocation_waits_and_concurrency(self):
        code = "".join([
            extract(self.command_text, r"^VkQueue vkd3d_queue_acquire\(.*?^\}"),
            extract(self.command_text, r"^void vkd3d_queue_release\(.*?^\}"),
            extract(self.command_text, r"^void vkd3d_queue_drain\(.*?^\}"),
            extract(self.command_text, r"^static void vkd3d_queue_add_wait_locked\(.*?^\}"),
            extract(self.command_text, r"^void vkd3d_queue_add_wait\(.*?^\}"),
            extract(self.command_text, r"^void vkd3d_add_wait_to_all_queues\(.*?^\}"),
            extract(self.command_text, r"^struct vkd3d_queue \*d3d12_device_allocate_vkd3d_queue\(.*?^\}"),
            extract(self.command_text, r"^void d3d12_device_unmap_vkd3d_queue\(.*?^\}"),
            extract(self.command_text, r"^struct vkd3d_queue \*d3d12_device_allocate_sparse_vkd3d_queue\(.*?^\}"),
            extract(self.command_text, r"^void d3d12_device_unmap_sparse_vkd3d_queue\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_queue_add_wait_semaphores\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_queue_eliminate_completed_waits\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_queue_gather_wait_semaphores_locked\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_queue_finalize_waits\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_queue_flush_waiters\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_queue_signal_needs_flush_waiters\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_queue_flush_bind_sparse\([^;]*?\n\{.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "queue" / "sparse_queue_sync.c"
            subprocess.run([*cc, *flags, "-std=c11", "-pthread", "-Wall", "-Wextra",
                            "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source),
                            "-o", str(out / "sparse_queue_sync")],
                           check=True)
            subprocess.run([str(out / "sparse_queue_sync")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
