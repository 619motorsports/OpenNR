#ifndef _OS_H
#define _OS_H
/********************************************************************
 *                                                                  *
 * THIS FILE IS PART OF THE OggVorbis SOFTWARE CODEC SOURCE CODE.   *
 * USE, DISTRIBUTION AND REPRODUCTION OF THIS LIBRARY SOURCE IS     *
 * GOVERNED BY A BSD-STYLE SOURCE LICENSE INCLUDED WITH THIS SOURCE *
 * IN 'COPYING'. PLEASE READ THESE TERMS BEFORE DISTRIBUTING.       *
 *                                                                  *
 * THE OggVorbis SOURCE CODE IS (C) COPYRIGHT 1994-2001             *
 * by the XIPHOPHORUS Company http://www.xiph.org/                  *
 *                                                                  *
 ********************************************************************

 function: #ifdef jail to whip a few platforms into the UNIX ideal.

 ********************************************************************/

#include <math.h>
#ifdef _WIN32
#include <malloc.h>
#else
#include <stdlib.h>
#include <alloca.h>
#include <string.h>
#ifndef _strdup
#define _strdup strdup
#endif
#endif
#include <ogg/os_types.h>

#define STIN static __inline
#ifndef M_PI
#define M_PI (3.1415926536f)
#endif
#ifdef _WIN32
#define rint(x) (floor(static_cast<double>((x)+0.5f)))
#endif
#define NO_FLOAT_MATH_LIB
#define FAST_HYPOT(a,b) sqrt(static_cast<double>((a)*(a)+(b)*(b)))
#ifndef min
#define min(x,y) ((x)>(y)?(y):(x))
#endif
#ifndef max
#define max(x,y) ((x)<(y)?(y):(x))
#endif
#define VORBIS_FPU_CONTROL
typedef ogg_int16_t vorbis_fpu_control;
// The historical Win32 functions leave the caller's x87 control word unchanged.
static __inline void vorbis_fpu_setround(vorbis_fpu_control *){}
static __inline void vorbis_fpu_restore(vorbis_fpu_control){}
#endif
