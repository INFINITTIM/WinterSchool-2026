#include "rvv.h"

float dot_rvv(const float* x, const float* y, size_t n)
{
    size_t vlmax = __riscv_vsetvlmax_e32m1();

    float final_res = 0.0f;
    vfloat32m2_t vx, vy, vmult;
    vfloat32m1_t vres = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);

    for(size_t vl; n > 0; n -= vl, x += vl, y += vl)
    {
        vl = __riscv_vsetvl_e32m2(n);

        vx = __riscv_vle32_v_f32m2(x, vl);
        vy = __riscv_vle32_v_f32m2(y, vl);

        vmult = __riscv_vfmul_vv_f32m2(vx, vy, vl);
        
        vres = __riscv_vfredosum_vs_f32m2_f32m1(vmult, vres, vl);
    }

    final_res = __riscv_vfmv_f_s_f32m1_f32(vres);

    return final_res;
}
