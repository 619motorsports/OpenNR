#pragma once
#if defined(__APPLE__)
#include <alloca.h>
#include <stdlib.h>
#else
#include_next <malloc.h>
#endif
