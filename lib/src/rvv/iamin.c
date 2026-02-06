#include "rvv.h"
#include <float.h>

int iamin_rvv(size_t n, const float* x)
{
    int min_index = 0;
    float min_element = fabsf(x[0]);

    size_t vlmax = __riscv_vsetvlmax_e32m1();

    vfloat32m8_t vx, vabs;

    vfloat32m1_t find_min_on_segment = __riscv_vfmv_v_f_f32m1(FLT_MAX, vlmax);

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

    // size_t vlmax = __riscv_vsetvlmax_e32m4();
    // // создаём вектор минимальных значений
    // vfloat32m4_t v_min_val = __riscv_vfmv_v_f_f32m4(FLT_MAX, vlmax);
    // // создаём вектор минимальных индексов 
    // vuint32m4_t v_min_idx  = __riscv_vmv_v_x_u32m4(0, vlmax);
    // // глобальное смещение от начала вектора x 
    // uint32_t offset = 0;

    // for (size_t vl, remaining = n; remaining > 0; remaining -= vl, x += vl, offset += vl) {
    //     vl = __riscv_vsetvl_e32m4(remaining);

    //     // кладём данные в векторные регистры и берём их модуль
    //     vfloat32m4_t vx   = __riscv_vle32_v_f32m4(x, vl);
    //     vfloat32m4_t vabs = __riscv_vfabs_v_f32m4(vx, vl);

    //     //создаём маску которая содержит в себе 1 если вабс_i < в_мин_вал_i и 1 если нет
    //     vbool8_t mask = __riscv_vmflt_vv_f32m4_b8(vabs, v_min_val, vl);
    //     // изменяем в_мин_вал (если маска = 1 то тогда вабс иначе вмин)
    //     // иначе говоря есил маска = 1 то есть новое значение меньше текущего минимума то мы меняем его
    //     // на новое значение если нет то оставляем 
    //     v_min_val = __riscv_vmerge_vvm_f32m4(vabs, v_min_val, mask, vl);

    //     // вектор индексов всех от 0 до n-1
    //     vuint32m4_t indices = __riscv_vid_v_u32m4(vl);
    //     // делаем чтобы индексы были глобалньые а не только в данном сегменте размера vl
    //     indices = __riscv_vadd_vx_u32m4(indices, offset, vl);
    //     // аналогично находим мин_индекс если маска = 1 то тогда новое значение по данному индексу в пачке
    //     //минимальных меньше чем предыдущее и тогда в пачку мин индексов мы ставим новый индекс то есть индекс
    //     // данного нового значения
    //     v_min_idx = __riscv_vmerge_vvm_u32m4(indices, v_min_idx, mask, vl);
    // }

    // // по итогу мы получили векторы (пачки) мин индексов и мин элементов по данным индексам относительно
    // // локального индекса в данном векторе то есть мы как будто бы проходили с трафаретом размера vlmax
    // // забирая элементы в первый раз и в дальнейшем сравния с новыми наводя на них и если меньше то тогда эти
    // // элементы вставали на место предыдущих и аналогично с индексами

    // // создаем вектор для редуцирующего минимума и находим самый минимальный элемент из минимумов
    // vfloat32m1_t red = __riscv_vfmv_s_f_f32m1(FLT_MAX, vlmax);
    // red = __riscv_vfredmin_vs_f32m4_f32m1(v_min_val, red, vlmax);
    // // это и есть наш глобальный минимум
    // float global_min = __riscv_vfmv_f_s_f32m1_f32(red);

    // // далее создаём маску сравнения с нашим глобальным минимумом
    // // то есть для определения места в нашем "трафарете" (формочке) векторе нашего самого минимального элемента
    // vbool8_t mask = __riscv_vmfeq_vf_f32m4_b8(v_min_val, global_min, vlmax);

    // // создаём вектор для редуцирующего минимума и находим самый минимальный индекс минимального элемента
    // vuint32m1_t idx_red = __riscv_vmv_s_x_u32m1(n, vlmax);
    // // редукция с маской то есть если маска = 1 то элемент участвует в редукции - находим минимальный индекс
    // // минимального элемента
    // idx_red = __riscv_vredminu_vs_u32m4_u32m1_m(mask, v_min_idx, idx_red, vlmax);

    // // выводим минимальный индекс минимального элемента
    // return __riscv_vmv_x_s_u32m1_u32(idx_red);
}
