#include <nanobind/nanobind.h>

#include "square_example.h"

NB_MODULE(_core, m) {
    m.doc() = "Backend C++/CUDA module for python_cpp_template";

    m.def("cpu_square", &cpu_square, "Compute square on CPU");

#ifdef ENABLE_GPU
    m.def("gpu_square", &gpu_square, "Compute square on GPU");
#endif
}