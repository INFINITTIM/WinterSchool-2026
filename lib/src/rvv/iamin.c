#include "rvv.h"

int iamin_rvv(size_t n, const float* x)
{
    int min_index = 0;
    float min_element = fabsf(x[0]);

    size_t vlmax = __riscv_vsetvlmax_e32m1();

    vfloat32m8_t vx, vabs;

    vfloat32m1_t find_min_on_segment = __riscv_vfmv_v_f_f32m1(100000000.0f, vlmax);

    size_t iter = 0;
    size_t itermin = 0;
    size_t itervl = 0;
    float* min_serment_ptr = x;

    for (size_t vl; n > 0; x += vl, n -= vl, iter += vl) 
    {
        vl = __riscv_vsetvl_e32m8(n);

        vx = __riscv_vle32_v_f32m8(x, vl);

        vabs = __riscv_vfabs_v_f32m8(vx, vl);

        find_min_on_segment = __riscv_vfredmin_vs_f32m8_f32m1(vabs, find_min_on_segment, vl);

        float segment_min_res = __riscv_vfmv_f_s_f32m1_f32(find_min_on_segment);

        if(min_element > segment_min_res)
        {
            min_element = segment_min_res;
            itermin = iter;
            itervl = vl;
            min_serment_ptr = x;
        }
    }

    for (size_t i = 0; i < itervl; i++)
    {
        if (fabsf(min_serment_ptr[i]) == min_element)
        {
            min_index = itermin + i;
            break;
        }
    }
    return min_index;
}
