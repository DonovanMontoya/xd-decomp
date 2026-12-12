#ifndef HSD_MATH_SUPPORT_H
#define HSD_MATH_SUPPORT_H
#ifdef __cplusplus
extern "C" {
#endif
extern float __float_nan[], __float_min[], __float_epsilon[];
#ifdef __cplusplus
}
#endif
/* MSL float classification and reciprocal-square-root refinement used by XD.
 * The particle renderer materializes the float in the square-root inline before
 * testing its bits. Other units pass the float to the classifier by value. */
#ifdef HSD_SQRT_CLASSIFY_LOCAL
#define HSD_CLASSIFY_WORD bits
static inline int hsdFloatClassifyBits(int bits) {
#else
#define HSD_CLASSIFY_WORD (*(int*)&value)
static inline int hsdFloatClassify(float value) {
#endif
    const int exponent = 0x7f800000;
    const int mantissa = 0x007fffff;
    switch (HSD_CLASSIFY_WORD & exponent) {
    case exponent: if (HSD_CLASSIFY_WORD & mantissa) return 1; else return 2;
    case 0: if (HSD_CLASSIFY_WORD & mantissa) return 5; else return 3;
    default: return 4;
    }
}

#undef HSD_CLASSIFY_WORD

static inline float hsdSqrt(float value) {
#ifdef HSD_SQRT_ZERO
    if (value > HSD_SQRT_ZERO) {
#else
    if (value > 0.0f) {
#endif
        double guess = __frsqrte((double)value);
        guess = 0.5 * guess * (3.0 - guess * guess * value);
        guess = 0.5 * guess * (3.0 - guess * guess * value);
        guess = 0.5 * guess * (3.0 - guess * guess * value);
        return (float)(value * guess);
    } else if (value < 0.0) {
        return __float_nan[0];
#ifdef HSD_SQRT_CLASSIFY_LOCAL
    } else {
        union { float number; int bits; } input;
        input.number = value;
        if (hsdFloatClassifyBits(input.bits) == 1) return __float_nan[0];
#else
    } else if (hsdFloatClassify(value) == 1) {
        return __float_nan[0];
#endif
    }
    return value;
}


#endif
