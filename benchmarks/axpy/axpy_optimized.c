/*************************************************************************
* Optimized Vectorized AXPY Kernel
* Based on the original RiVEC AXPY implementation
*
* Original author: Jesus Labarta
* Barcelona Supercomputing Center
*
* Optimization:
* Configure the maximum vector length (VLMAX) outside the main loop.
*************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <stddef.h>

#ifdef USE_RISCV_VECTOR
#include <riscv_vector.h>
#include "../../common/vector_defines.h"
#endif

/*************************************************************************/

#ifndef USE_RISCV_VECTOR

// Implementación escalar original
void axpy_serial(double a, double *dx, double *dy, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        dy[i] += a * dx[i];
    }
}

#else

// Implementación vectorial optimizada
void axpy_vector(double a, double *dx, double *dy, int n)
{
    if (n <= 0) {
        return;
    }

    size_t i = 0;
    size_t total = (size_t)n;

    // OPTIMIZACIÓN 1:
    // Obtener VLMAX una sola vez, antes del bucle.
    size_t vlmax = __riscv_vsetvlmax_e64m1();

    // Procesar bloques completos de VLMAX elementos.
    for (; total - i >= vlmax; i += vlmax) {

        // Cargar los vectores.
        vfloat64m1_t v_dx = _MM_LOAD_f64(&dx[i], vlmax);
        vfloat64m1_t v_dy = _MM_LOAD_f64(&dy[i], vlmax);

        // AXPY: dy = a * dx + dy
        vfloat64m1_t v_res =
            _MM_MACC_VF_f64(v_dy, a, v_dx, vlmax);

        // Guardar el resultado.
        _MM_STORE_f64(&dy[i], v_res, vlmax);
    }

    // Procesar los elementos restantes, si los hay.
    if (i < total) {

        size_t vl = __riscv_vsetvl_e64m1(total - i);

        vfloat64m1_t v_dx = _MM_LOAD_f64(&dx[i], vl);
        vfloat64m1_t v_dy = _MM_LOAD_f64(&dy[i], vl);

        vfloat64m1_t v_res =
            _MM_MACC_VF_f64(v_dy, a, v_dx, vl);

        _MM_STORE_f64(&dy[i], v_res, vl);
    }
}

#endif
