#include "rvv.h"

float nrm2_rvv(size_t n, const float* x)
{
    float* start_x = x;
    size_t start_n = n;

    float scale = 0.0f;

    size_t vlmax = __riscv_vsetvlmax_e32m1();

    vfloat32m1_t find_max_on_segment = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);

    for(size_t vl; n > 0; n -= vl, x += vl)
    {
        vl = __riscv_vsetvl_e32m2(n);

        vfloat32m2_t vx = __riscv_vle32_v_f32m2(x, vl);

        vfloat32m2_t vabs = __riscv_vfabs_v_f32m2(vx, vl);
        
        find_max_on_segment = __riscv_vfredmax_vs_f32m2_f32m1(vabs, find_max_on_segment, vl);

        float max_element = __riscv_vfmv_f_s_f32m1_f32(find_max_on_segment);

        if (max_element > scale)
        {
            scale = max_element;
        }
    }

    float ssq = 0.0f;

    x = start_x;
    n = start_n;

    float div_scale = 1/scale;

    vfloat32m1_t vfinalsum = __riscv_vfmv_v_f_f32m1(0.0f, vlmax);

    for(size_t vl; n > 0; x += vl, n -= vl)
    {
        vl = __riscv_vsetvl_e32m2(n);

        vfloat32m2_t vx = __riscv_vle32_v_f32m2(x, vl);

        vfloat32m2_t vabs = __riscv_vfabs_v_f32m2(vx, vl);

        vfloat32m2_t vnorm = __riscv_vfmul_vf_f32m2(vabs, div_scale, vl);

        vfloat32m2_t vsqnorm = __riscv_vfmul_vv_f32m2(vnorm, vnorm, vl);

        vfinalsum = __riscv_vfredosum_vs_f32m2_f32m1(vsqnorm, vfinalsum, vl);
    }
    
     ssq = __riscv_vfmv_f_s_f32m1_f32(vfinalsum);

    return scale * sqrtf(ssq);
}