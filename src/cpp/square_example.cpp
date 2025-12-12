#include "square_example.h"

namespace nb = nanobind;

void cpu_square(nb::ndarray<float, nb::ndim<1>, nb::c_contig> input,
                     nb::ndarray<float, nb::ndim<1>, nb::c_contig> output) {
    
    // Request raw C pointers for fast access
    auto r_input = input.view();
    auto r_output = output.view();

    size_t size = r_input.shape(0);

    // OpenMP Parallel Loop
    #pragma omp parallel for
    for (size_t i = 0; i < size; ++i) {
        r_output(i) = r_input(i) * r_input(i);
    }
}

NB_MODULE(my_ml_project_core, m) {
    m.def("cpu_square", &cpu_square, "Squares elements in parallel using OpenMP");
}