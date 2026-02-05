#include "rvv.h"

float dot_rvv(const float* x, const float* y, size_t n)
{
    size_t vlmax = __riscv_vsetvlmax_e32m1();

    float final_res = 0.0f;
    vfloat32m8_t vx, vy, vmult;
    vfloat32m1_t vres = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);

    for(size_t vl; n > 0; n -= vl, x += vl, y += vl)
    {
        vl = __riscv_vsetvl_e32m8(n);

        vx = __riscv_vle32_v_f32m8(x, vl);
        vy = __riscv_vle32_v_f32m8(y, vl);

        vmult = __riscv_vfmul_vv_f32m8(vx, vy, vl);
        
        vres = __riscv_vfredosum_vs_f32m8_f32m1(vmult, vres, vl);
    }

    final_res = __riscv_vfmv_f_s_f32m1_f32(vres);

    return final_res;

    // size_t vlmax = __riscv_vsetvlmax_e32m1();

    // float final_res = 0.0f;

    // vfloat32m1_t vres = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);

    // vfloat32m1_t vx, vy, vmult;
    // vfloat32m1_t vx2, vy2, vmult2;
    // vfloat32m1_t vx3, vy3, vmult3;
    // vfloat32m1_t vx4, vy4, vmult4;

    // for(size_t vl; n >= 4 * vlmax; n -= 4 * vlmax, x += 4 * vlmax, y += 4 * vlmax)
    // {
    //     vl = __riscv_vsetvl_e32m1(n);

    //     vx = __riscv_vle32_v_f32m1(x, vl);
    //     vy = __riscv_vle32_v_f32m1(y, vl);

    //     vx2 = __riscv_vle32_v_f32m1(x + vl, vl);
    //     vy2 = __riscv_vle32_v_f32m1(y + vl, vl);

    //     vx3 = __riscv_vle32_v_f32m1(x + 2*vl, vl);
    //     vy3 = __riscv_vle32_v_f32m1(y + 2*vl, vl);

    //     vx4 = __riscv_vle32_v_f32m1(x + 3*vl, vl);
    //     vy4 = __riscv_vle32_v_f32m1(y + 3*vl, vl);

    //     vmult = __riscv_vfmul_vv_f32m1(vx, vy, vl);
    //     vmult2 = __riscv_vfmul_vv_f32m1(vx2, vy2, vl);
    //     vmult3 = __riscv_vfmul_vv_f32m1(vx3, vy3, vl);
    //     vmult4 = __riscv_vfmul_vv_f32m1(vx4, vy4, vl);
        
    //     vres = __riscv_vfredosum_vs_f32m1_f32m1(vmult, vres, vl);
    //     vres = __riscv_vfredosum_vs_f32m1_f32m1(vmult2, vres, vl);
    //     vres = __riscv_vfredosum_vs_f32m1_f32m1(vmult3, vres, vl);
    //     vres = __riscv_vfredosum_vs_f32m1_f32m1(vmult4, vres, vl);
    // }

    // for(size_t vl; n > 0; n -= vl, x += vl, y += vl)
    // {
    //     vl = __riscv_vsetvl_e32m1(n);

    //     vx = __riscv_vle32_v_f32m1(x, vl);
    //     vy = __riscv_vle32_v_f32m1(y, vl);

    //     vmult = __riscv_vfmul_vv_f32m1(vx, vy, vl);

    //     vres = __riscv_vfredosum_vs_f32m1_f32m1(vmult, vres, vl);
    // }

    // final_res = __riscv_vfmv_f_s_f32m1_f32(vres);

    // return final_res;

    // size_t vlmax = __riscv_vsetvlmax_e32m1();


    // float final_res = 0.0f;

    // vfloat32m1_t vx, vy;

    // vfloat32m1_t vres = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);
    // vfloat32m1_t vres2 = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);
    // vfloat32m1_t vres3 = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);
    // vfloat32m1_t vres4 = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);

    // vfloat32m1_t vres_f = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);

    // for(size_t vl; n >= 4 * vlmax; n -= 4 * vlmax, x += 4 * vlmax, y += 4 * vlmax)
    // {
    //     vl = vlmax;

    //     vx = __riscv_vle32_v_f32m1(x, vl);
    //     vy = __riscv_vle32_v_f32m1(y, vl);
    //     vres = __riscv_vfmacc_vv_f32m1(vres, vx, vy, vl);

    //     vx = __riscv_vle32_v_f32m1(x + vl, vl);
    //     vy = __riscv_vle32_v_f32m1(y + vl, vl);
    //     vres2 =  __riscv_vfmacc_vv_f32m1(vres2, vx, vy, vl);

    //     vx = __riscv_vle32_v_f32m1(x + 2*vl, vl);
    //     vy = __riscv_vle32_v_f32m1(y + 2*vl, vl);
    //     vres3 =  __riscv_vfmacc_vv_f32m1(vres3, vx, vy, vl);

    //     vx = __riscv_vle32_v_f32m1(x + 3*vl, vl);
    //     vy = __riscv_vle32_v_f32m1(y + 3*vl, vl);
    //     vres4 =  __riscv_vfmacc_vv_f32m1(vres4, vx, vy, vl);
    // }

    // vres = __riscv_vfadd_vv_f32m1(vres, vres2, vlmax);
    // vres = __riscv_vfadd_vv_f32m1(vres, vres3, vlmax);
    // vres = __riscv_vfadd_vv_f32m1(vres, vres4, vlmax);

    // for(size_t vl; n > 0; n -= vl, x += vl, y += vl)
    // {
    //     vl = __riscv_vsetvl_e32m1(n);

    //     vx = __riscv_vle32_v_f32m1(x, vl);
    //     vy = __riscv_vle32_v_f32m1(y, vl);

    //     vres = __riscv_vfmacc_vv_f32m1(vres, vx, vy, vl);
    // }

    // vres_f = __riscv_vfredosum_vs_f32m1_f32m1(vres, vres_f, vlmax);

    // final_res = __riscv_vfmv_f_s_f32m1_f32(vres_f);

    // return final_res;
}
