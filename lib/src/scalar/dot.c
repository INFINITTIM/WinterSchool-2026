#include <scalar.h>

float dot_scalar(const float* x, const float* y, size_t n)
{
    int i = 0;
    float dot = 0.0f;

    while(i < n) {
        dot += y[i] * x[i];
        i++;
    }
    return dot;


    /*
    float sum0 = 0.0f, sum1 = 0.0f, sum2 = 0.0f, sum3 = 0.0f;
    size_t i = 0;

    while (i + 3 < n) {
        sum0 += x[i]     * y[i];
        sum1 += x[i + 1] * y[i + 1];
        sum2 += x[i + 2] * y[i + 2];
        sum3 += x[i + 3] * y[i + 3];
        i += 4;
    }

    float total = sum0 + sum1 + sum2 + sum3;

    while (i < n) {
        total += x[i] * y[i];
        i++;
    }

    return total;
    */

    // float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    // float s4 = 0, s5 = 0, s6 = 0, s7 = 0;
    // size_t i = 0;

    // while (i + 7 < n) {
    //     s0 += x[i]     * y[i];
    //     s1 += x[i+1]   * y[i+1];
    //     s2 += x[i+2]   * y[i+2];
    //     s3 += x[i+3]   * y[i+3];
    //     s4 += x[i+4]   * y[i+4];
    //     s5 += x[i+5]   * y[i+5];
    //     s6 += x[i+6]   * y[i+6];
    //     s7 += x[i+7]   * y[i+7];

    //     i += 8;
    // }

    // float total = s0 + s1 + s2 + s3 + s4 + s5 + s6 + s7;

    // while (i < n) {
    //     total += x[i] * y[i];
    //     i++;
    // }

    // return total;
}
