#pragma once

#include <math.h>
#include <lsr/core/type.h>

NAMESPACE_BEGIN

// Global inf definition
const Float INF = 1e18;

// Block size for parallel rendering
const int BLOCK = 16;

// Self-intersection hack number
const Float ITS_DELTA = 1e-3;
const Float ITS_EPS = 1e-6;

const Float PI = 3.14159265358979323846;
const Float _2PI = PI * 2.0;
const Float INV_PI = 1.0 / PI;
const Float INV_2PI = 0.5 / PI;

NAMESPACE_END