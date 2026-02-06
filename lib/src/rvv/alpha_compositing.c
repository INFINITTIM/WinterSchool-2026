#include "rvv.h"

void alpha_compositing_rvv(uint8_t* foreground, uint8_t* background, float alpha, uint8_t* dst, int width, int height, int channels) 
{
    // all index final image
    int index_full_image =  width * height * channels; 

    // (1 - alpha)
    float inv_alpha = 1.0f - alpha;

    // for every pixels in final image 
    for (size_t vl; index_full_image > 0; index_full_image -= vl, foreground += vl, background += vl, dst += vl)
    {
        // create vl 
        vl = __riscv_vsetvl_e8m1(index_full_image);

        // vector regs for back... and fore... images
        vuint8m1_t vf = __riscv_vle8_v_u8m1(foreground, vl);
        vuint8m1_t vb = __riscv_vle8_v_u8m1(background, vl);

        // conversation for math operations
        size_t vl_16_2 = __riscv_vsetvl_e16m2(vl);
        vuint16m2_t vf_16 = __riscv_vwcvtu_x_x_v_u16m2(vf, vl_16_2);
        vuint16m2_t vb_16 = __riscv_vwcvtu_x_x_v_u16m2(vb, vl_16_2);
        size_t vl_32_4 = __riscv_vsetvl_e32m4(vl_16_2);
        vfloat32m4_t vf_32= __riscv_vfwcvt_f_xu_v_f32m4(vf_16, vl_32_4);
        vfloat32m4_t vb_32 = __riscv_vfwcvt_f_xu_v_f32m4(vb_16, vl_32_4);

        //mult on alpha and 1 - alpha
        vfloat32m4_t valpha = __riscv_vfmul_vf_f32m4(vf_32, alpha, vl_32_4);
        vfloat32m4_t vantialpha = __riscv_vfmul_vf_f32m4(vb_32, inv_alpha, vl_32_4);

        // res added together
        vfloat32m4_t vres = __riscv_vfadd_vv_f32m4(valpha, vantialpha, vl_32_4);

        //conversations for comeback
        size_t vl_16_2_down = __riscv_vsetvl_e16m2(vl_32_4);
        vuint16m2_t vresint = __riscv_vfncvt_rtz_xu_f_w_u16m2(vres, vl_16_2_down);
        size_t vl_8_1_down = __riscv_vsetvl_e8m1(vl_16_2_down);
        vuint8m1_t vreesss = __riscv_vncvt_x_x_w_u8m1(vresint, vl_8_1_down);

        // res
        __riscv_vse8_v_u8m1(dst, vreesss, vl_8_1_down);
    }
}