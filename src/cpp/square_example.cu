#ifdef ENABLE_GPU
#include "ops.h"
#include <cuda_runtime.h>

// NOTE: i have no idead whether this works and what is does, as i cant compile cuda
__global__ void square_kernel(const float* in, float* out, int n) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out[i] = in[i] * in[i];
}

void gpu_square(nb::ndarray<float, nb::ndim<1>, nb::c_contig> input,
                nb::ndarray<float, nb::ndim<1>, nb::c_contig> output) {
    
    size_t size = input.size();
    
    // NOTE: In a real project, you need to manage memory!
    // This assumes the pointers are already device pointers OR 
    // that you are using Unified Memory (Managed).
    // For simplicity, we just launch assuming accessibility.
    
    const float* d_in = input.data();
    float* d_out = output.data();

    int threads = 256;
    int blocks = (size + threads - 1) / threads;

    square_kernel<<<blocks, threads>>>(d_in, d_out, size);
    
    cudaDeviceSynchronize();
}
#endif