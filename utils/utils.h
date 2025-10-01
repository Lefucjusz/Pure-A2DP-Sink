#pragma once

#define UTILS_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define UTILS_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define UTILS_CLAMP(x, a, b) UTILS_MAX(a, UTILS_MIN(x, b))
#define UTILS_MAP(x, in_min, in_max, out_min, out_max) (((((x) - (in_min)) * ((out_max) - (out_min))) / ((in_max) - (in_min))) + (out_min))
