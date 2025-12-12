import numpy as np
import python_cpp_template
import time

def main():
    N = 100_000_000
    print(f"Generating data with {N:,} elements...")
    data = np.random.randn(N).astype(np.float32)

    print("\nRunning on CPU")
    start = time.time()
    res_cpu = python_cpp_template.square(data, device="cpu")
    end = time.time()
    print(f"Time: {end - start:.4f} seconds")

    print("\nRunning on GPU")
    start = time.time()
    res_gpu = python_cpp_template.square(data, device="gpu")
    end = time.time()
    print(f"Time: {end - start:.4f} seconds")

if __name__ == "__main__":
    main()