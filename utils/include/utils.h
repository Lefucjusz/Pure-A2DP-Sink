#pragma once

#define UTILS_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define UTILS_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define UTILS_CLAMP(x, a, b) UTILS_MAX(a, UTILS_MIN(x, b))

#define UTILS_CEIL_DIV(value, multiple) (((value) + (multiple) - 1) / (multiple))
