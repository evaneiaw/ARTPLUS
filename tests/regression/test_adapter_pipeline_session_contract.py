import sys
import unittest
from pathlib import Path
from unittest import mock

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "scripts"))
import opencode_adapter as oc  # noqa: E402
from opencode_adapter import OpenCodeAdapter  # noqa: E402


class _FakeStream:
    def readline(self):
        return ""

    def close(self):
        pass


class _FakeProc:
    def __init__(self):
        self.returncode = 0
        self.stdout = _FakeStream()
        self.stderr = _FakeStream()

    def poll(self):
        return 0

    def terminate(self):
        pass

    def wait(self, timeout=None):
        return 0

    def kill(self):
        pass


class TestAdapterPipelineSessionContract(unittest.TestCase):
    """Contrato entre o session-id interno do pipeline e a sessao real do OpenCode.

    O `session_id` que o auto_pipeline passa ao adapter e um identificador de
    rastreamento interno (ex.: `ses_F-999_gate_zero_0`), NAO uma sessao OpenCode
    ja existente. Ele nunca deve virar `--session`.
    """

    def setUp(self):
        self.adapter = OpenCodeAdapter(root=REPO, timeout=5)

    def tearDown(self):
        self.adapter.close()

    def _start_with_fakes(self, **kwargs):
        captured = {}

        def fake_popen(args, **popen_kwargs):
            captured["args"] = list(args)
            return _FakeProc()

        with mock.patch.object(oc, "OPENCODE_PS1", Path(sys.executable)), \
             mock.patch.object(oc.subprocess, "Popen", fake_popen), \
             mock.patch.object(OpenCodeAdapter, "_wait_for_session_start",
                               lambda self, startup_timeout: "ses_real_opencode"):
            ok, psid, real_sid = self.adapter.start_agent(
                "orquestrador", "prompt", **kwargs)
        return ok, psid, real_sid, captured.get("args")

    def test_build_args_never_adds_session(self):
        args = self.adapter._build_args("orquestrador", "prompt")
        self.assertNotIn("--session", args)

    def test_internal_pipeline_session_is_not_sent_as_session(self):
        ok, psid, real_sid, args = self._start_with_fakes(
            session_id="ses_F-999_gate_zero_0")
        self.assertTrue(ok)
        self.assertEqual(psid, "ses_F-999_gate_zero_0")
        self.assertEqual(real_sid, "ses_real_opencode")
        self.assertNotIn("--session", args)
        self.assertNotIn("ses_F-999_gate_zero_0", args)

    def test_resume_with_real_session_sends_session(self):
        ok, psid, real_sid, args = self._start_with_fakes(
            session_id="ses_F-999_gate_zero_1",
            resume_real_session_id="ses_real_previous_42")
        self.assertTrue(ok)
        self.assertEqual(psid, "ses_F-999_gate_zero_1")
        self.assertEqual(real_sid, "ses_real_opencode")
        self.assertIn("--session", args)
        idx = args.index("--session")
        self.assertEqual(args[idx + 1], "ses_real_previous_42")
        # O id interno nao pode aparecer como valor de --session.
        self.assertNotEqual(args[idx + 1], "ses_F-999_gate_zero_1")

    def test_resume_with_internal_id_is_rejected(self):
        with mock.patch.object(oc.subprocess, "Popen",
                               side_effect=AssertionError("Popen nao deveria ser chamado")):
            ok, psid, real_sid = self.adapter.start_agent(
                "orquestrador", "prompt",
                session_id="ses_F-999_gate_zero_0",
                resume_real_session_id="ses_F-999_gate_zero_0")
        self.assertFalse(ok)
        self.assertEqual(psid, "ses_F-999_gate_zero_0")
        self.assertIsNone(real_sid)

    def test_resume_with_invalid_format_is_rejected(self):
        with mock.patch.object(oc.subprocess, "Popen",
                               side_effect=AssertionError("Popen nao deveria ser chamado")):
            ok, _psid, real_sid = self.adapter.start_agent(
                "orquestrador", "prompt",
                session_id="ses_internal_1",
                resume_real_session_id="not-a-session-id")
        self.assertFalse(ok)
        self.assertIsNone(real_sid)


if __name__ == "__main__":
    unittest.main()
