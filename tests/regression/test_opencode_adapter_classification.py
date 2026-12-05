import unittest
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "scripts"))
from opencode_adapter import OpenCodeAdapter


class TestOpenCodeAdapterClassification(unittest.TestCase):
    def setUp(self):
        # detect_failure is instance method; classify_error is static
        self.adapter = OpenCodeAdapter.__new__(OpenCodeAdapter)

    def test_auth_401_classified_as_auth_error(self):
        result = {
            "exit_code": 0,  # exit code 0 NAO deve mascarar erro
            "has_error": True,
            "timed_out": False,
            "events": [{
                "type": "error",
                "sessionID": "ses_test",
                "error": {
                    "name": "APIError",
                    "data": {
                        "message": "User not found.",
                        "statusCode": 401,
                        "responseBody": "{\"error\":{\"message\":\"User not found.\",\"code\":401}}"
                    }
                }
            }]
        }
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertIsNotNone(err)
        self.assertEqual(err["class"], "auth_error")
        self.assertIn("User not found", err["message"])

    def test_model_not_found_classified_as_model_unavailable(self):
        result = {
            "exit_code": 0,
            "has_error": True,
            "timed_out": False,
            "events": [{
                "type": "error",
                "sessionID": "ses_test2",
                "error": {
                    "name": "UnknownError",
                    "data": {"message": "Model not found: opencode-go/kimi-k3.1-pro."}
                }
            }]
        }
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertEqual(err["class"], "model_unavailable")

    def test_provider_model_not_found_name(self):
        result = {
            "exit_code": 1,
            "has_error": True,
            "timed_out": False,
            "events": [{
                "type": "error",
                "sessionID": "ses_test3",
                "error": {"name": "ProviderModelNotFoundError", "data": {"message": "ProviderModelNotFoundError"}}
            }]
        }
        err = OpenCodeAdapter.classify_error(result)
        self.assertEqual(err["class"], "model_unavailable")

    def test_exit_code_zero_with_has_error_is_failure(self):
        result = {"exit_code": 0, "has_error": True, "timed_out": False, "events": [{"type": "error", "error": {"name": "X", "data": {"message": "boom"}}}]}
        self.assertTrue(self.adapter.detect_failure(result))

    def test_success_exit_0_no_error(self):
        result = {"exit_code": 0, "has_error": False, "timed_out": False,
                  "events": [{"type": "step_finish", "sessionID": "ses_real"}],
                  "session_id": "ses_real"}
        self.assertFalse(self.adapter.detect_failure(result))
        self.assertIsNone(OpenCodeAdapter.classify_error(result))

    def test_exit_zero_with_events_but_no_session_id_is_session_lost(self):
        result = {"exit_code": 0, "has_error": False, "timed_out": False,
                  "events": [{"type": "step_finish"}], "session_id": None}
        self.assertTrue(self.adapter.detect_failure(result))
        self.assertEqual(OpenCodeAdapter.classify_error(result)["class"], "session_lost")

    def test_timeout_classified(self):
        result = {"exit_code": -1, "has_error": False, "timed_out": True, "events": []}
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertEqual(err["class"], "timeout")

    def test_nonzero_exit_without_error_event(self):
        result = {"exit_code": 2, "has_error": False, "timed_out": False, "events": [], "stderr": "boom", "stdout": ""}
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertEqual(err["class"], "mcp_error")

    def test_missing_result_is_failure(self):
        self.assertTrue(self.adapter.detect_failure(None))
        err = OpenCodeAdapter.classify_error(None)
        self.assertEqual(err["class"], "mcp_error")

    def test_exit_zero_without_events_is_session_lost(self):
        """CLI saiu 0 sem nenhum evento JSON: sessao nunca criada."""
        result = {
            "exit_code": 0,
            "has_error": False,
            "timed_out": False,
            "events": [],
            "session_id": None,
            "stdout": "",
            "stderr": "NotFoundError: Session not found",
        }
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertEqual(err["class"], "session_lost")

    def test_exit_zero_without_session_id_is_failure(self):
        result = {
            "exit_code": 0,
            "has_error": False,
            "timed_out": False,
            "events": [],
            "session_id": None,
        }
        self.assertTrue(self.adapter.detect_failure(result))
        self.assertEqual(OpenCodeAdapter.classify_error(result)["class"], "session_lost")

    def test_failure_before_session_creation_is_session_lost(self):
        result = {
            "exit_code": 0,
            "has_error": False,
            "timed_out": False,
            "events": [],
            "session_id": None,
            "stdout": "",
            "stderr": "Session not found: ses_fake",
        }
        self.assertTrue(self.adapter.detect_failure(result))
        self.assertEqual(OpenCodeAdapter.classify_error(result)["class"], "session_lost")

    def test_success_with_real_session_is_not_failure(self):
        result = {
            "exit_code": 0,
            "has_error": False,
            "timed_out": False,
            "events": [{"type": "step_finish", "sessionID": "ses_real_1"}],
            "session_id": "ses_real_1",
        }
        self.assertFalse(self.adapter.detect_failure(result))
        self.assertIsNone(OpenCodeAdapter.classify_error(result))

    def test_finish_none_is_failure_even_with_session(self):
        """finish=None nunca e sucesso, mesmo com sessao real."""
        result = {
            "exit_code": 0,
            "has_error": True,
            "timed_out": False,
            "events": [{"type": "text", "part": {"text": "parcial"}}],
            "session_id": "ses_real_finish_none",
            "finish": None,
        }
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertIsNotNone(err)
        self.assertEqual(err["class"], "mcp_error")
        self.assertIn("finish", err["message"])

    def test_empty_response_with_session_is_failure(self):
        """Resposta vazia nunca e sucesso (sem evento e sem texto)."""
        result = {
            "exit_code": 0,
            "has_error": False,
            "timed_out": False,
            "events": [],
            "session_id": "ses_real_empty",
            "text": "",
            "finish": "stop",
        }
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertIsNotNone(err)
        self.assertEqual(err["class"], "mcp_error")
        self.assertIn("vazia", err["message"])

    def test_finish_not_stop_is_failure(self):
        result = {
            "exit_code": 0,
            "has_error": False,
            "timed_out": False,
            "events": [{"type": "text", "part": {"text": "ok"}}],
            "session_id": "ses_real_2",
            "finish": "length",
        }
        self.assertTrue(self.adapter.detect_failure(result))
        err = OpenCodeAdapter.classify_error(result)
        self.assertEqual(err["class"], "mcp_error")
        self.assertIn("stop", err["message"])


if __name__ == "__main__":
    unittest.main()
