#pragma once
#include <nanobind/nanobind.h>
#include <nanobind/ndarray.h>

namespace nb = nanobind;

void cpu_square(nb::ndarray<float, nb::ndim<1>, nb::c_contig> input,
                nb::ndarray<float, nb::ndim<1>, nb::c_contig> output);

#ifdef ENABLE_GPU
void gpu_square(nb::ndarray<float, nb::ndim<1>, nb::c_contig> input,
                nb::ndarray<float, nb::ndim<1>, nb::c_contig> output);
#endif