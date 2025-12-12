import numpy as np
import pytest
import python_cpp_template

def test_cpu_square():
    data = np.array([1, 2, 3], dtype=np.float32)
    expected = np.array([1, 4, 9], dtype=np.float32)
    result = python_cpp_template.square(data, device="cpu")
    np.testing.assert_allclose(result, expected)