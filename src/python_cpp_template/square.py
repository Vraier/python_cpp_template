from . import _core
import numpy as np
import warnings

def square(arr, device="cpu"):
    """
    Computes the element-wise square of an array using optimized C++ backend.
    """
    arr = np.asarray(arr, dtype=np.float32)
    output = np.empty_like(arr)

    if device == "cpu":
        _core.cpu_square(arr, output)
    
    elif device == "gpu":
        if hasattr(_core, "gpu_square"):
            _core.gpu_square(arr, output)
        else:
            warnings.warn("GPU support not compiled. Falling back to CPU.")
            _core.cpu_square(arr, output)
            
    return output