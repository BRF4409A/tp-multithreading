import unittest

from numpy.testing import assert_allclose

from tp_multithreading.task import Task


class TestTask(unittest.TestCase):
    def test_ax_equals_b(self):
        t = Task()
        t.work()
        assert_allclose(t.a @ t.x, t.b)

    def test_json_serialization(self):
        a = Task()
        txt = a.to_json()
        b = Task.from_json(txt)
        self.assertEqual(a, b)
