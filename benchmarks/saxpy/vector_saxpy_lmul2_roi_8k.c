#include <riscv_vector.h>
#include <stddef.h>
#include <stdio.h>
#include <math.h>
#include <gem5/m5ops.h>

#define N 8192

float input[N] = {-0.4325648115282207, -1.6655843782380970, 0.1253323064748307,
                  0.2876764203585489,  -1.1464713506814637, 1.1909154656429988,
                  1.1891642016521031,  -0.0376332765933176, 0.3272923614086541,
                  0.1746391428209245,  -0.1867085776814394, 0.7257905482933027,
                  -0.5883165430141887, 2.1831858181971011,  -0.1363958830865957,
                  0.1139313135208096,  1.0667682113591888,  0.0592814605236053,
                  -0.0956484054836690, -0.8323494636500225, 0.2944108163926404,
                  -1.3361818579378040, 0.7143245518189522,  1.6235620644462707,
                  -0.6917757017022868, 0.8579966728282626,  1.2540014216025324,
                  -1.5937295764474768, -1.4409644319010200, 0.5711476236581780,
                  -0.3998855777153632};

float output_golden[N] = {
    1.7491401329284098,  0.1325982188803279,  0.3252281811989881,
    -0.7938091410349637, 0.3149236145048914,  -0.5272704888029532,
    0.9322666565031119,  1.1646643544607362,  -2.0456694357357357,
    -0.6443728590041911, 1.7410657940825480,  0.4867684246821860,
    1.0488288293660140,  1.4885752747099299,  1.2705014969484090,
    -1.8561241921210170, 2.1343209047321410,  1.4358467535865909,
    -0.9173023332875400, -1.1060770780029008, 0.8105708062681296,
    0.6985430696369063,  -0.4015827425012831, 1.2687512030669628,
    -0.7836083053674872, 0.2132664971465569,  0.7878984786088954,
    0.8966819356782295,  -0.1869172943544062, 1.0131816724341454,
    0.2484350696132857};

float output[N] = {
    1.7491401329284098,  0.1325982188803279,  0.3252281811989881,
    -0.7938091410349637, 0.3149236145048914,  -0.5272704888029532,
    0.9322666565031119,  1.1646643544607362,  -2.0456694357357357,
    -0.6443728590041911, 1.7410657940825480,  0.4867684246821860,
    1.0488288293660140,  1.4885752747099299,  1.2705014969484090,
    -1.8561241921210170, 2.1343209047321410,  1.4358467535865909,
    -0.9173023332875400, -1.1060770780029008, 0.8105708062681296,
    0.6985430696369063,  -0.4015827425012831, 1.2687512030669628,
    -0.7836083053674872, 0.2132664971465569,  0.7878984786088954,
    0.8966819356782295,  -0.1869172943544062, 1.0131816724341454,
    0.2484350696132857};

void saxpy_golden(size_t n, const float a, const float *x, float *y) {
  for (size_t i = 0; i < n; ++i) {
    y[i] = a * x[i] + y[i];
  }
}

#ifdef INTRINSICS
void saxpy_vec(size_t n, const float a, const float *x, float *y) {

    // Obtener la longitud vectorial máxima una sola vez
    size_t vl = __riscv_vsetvlmax_e32m2();

    // Procesar los grupos completos de elementos
    while (n >= vl) {

        vfloat32m2_t vx = __riscv_vle32_v_f32m2(x, vl);
        vfloat32m2_t vy = __riscv_vle32_v_f32m2(y, vl);

        vy = __riscv_vfmacc_vf_f32m2(vy, a, vx, vl);

        __riscv_vse32_v_f32m2(y, vy, vl);

        n -= vl;
        x += vl;
        y += vl;
    }

    // Procesar los elementos restantes
    if (n > 0) {

        size_t tail_vl = __riscv_vsetvl_e32m2(n);

        vfloat32m2_t vx = __riscv_vle32_v_f32m2(x, tail_vl);
        vfloat32m2_t vy = __riscv_vle32_v_f32m2(y, tail_vl);

        vy = __riscv_vfmacc_vf_f32m2(vy, a, vx, tail_vl);

        __riscv_vse32_v_f32m2(y, vy, tail_vl);
    }
}
#else
// reference https://github.com/riscv/riscv-v-spec/blob/master/example/saxpy.s
void saxpy_vec(size_t n, float a, const float *x, float *y);
#endif

int fp_eq(float reference, float actual, float relErr)
{
  // if near zero, do absolute error instead.
  float absErr = relErr * ((fabsf(reference) > relErr) ? fabsf(reference) : relErr);
  return fabsf(actual - reference) < absErr;
}

 // modificación 1
unsigned long read_instret(void)
{
  unsigned long instret;
  asm volatile ("rdinstret %0" : "=r" (instret));
  return instret;
}
//

int main() {

// Inicializar los arrays con datos para los 8192 elementos
for (size_t i = 0; i < N; i++) {
    input[i] = (float)((i % 101) + 1) * 0.01f;
    output[i] = (float)((i % 37) + 1) * 0.02f;
    output_golden[i] = output[i];
}
  saxpy_golden(N, 55.66, input, output_golden);
  

  m5_reset_stats(0,0);
  
  unsigned long start = read_instret();
  
  saxpy_vec(N,55.66,input,output);
  
  unsigned long stop= read_instret();
  
  m5_dump_stats(0,0);
  
  
  int pass = 1;
  for (int i = 0; i < N; i++) {
    if (!fp_eq(output_golden[i], output[i], 1e-6)) {
      printf("fail, %f=!%f\n", output_golden[i], output[i]);
      pass = 0;
    }
  }
  printf("saxpy_vec used %lu instruction(s) to evaluate %d element(s).\n", stop - start, N); // modificacion 4
  if (pass)
    printf("pass\n");
  return (pass == 0);
}


