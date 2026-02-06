#include "rvv.h"

void fabsf_rvv(const float* src, float* dst, size_t n)
{
    uint32_t t = 0x7fffffff;
    for(size_t vi; n > 0; n -=vi, src += vi, dst += vi)
    {
        vi = __riscv_vsetvl_e32m8(n);

        vfloat32m8_t vfloat = __riscv_vle32_v_f32m8(src, vi);

        vint32m8_t vint = __riscv_vreinterpret_v_f32m8_i32m8(vfloat);

        vint32m8_t vint_new =__riscv_vand_vx_i32m8(vint, t, vi);

        vfloat32m8_t vdst = __riscv_vreinterpret_v_i32m8_f32m8(vint_new);

        __riscv_vse32_v_f32m8(dst, vdst, vi);
    }
}
