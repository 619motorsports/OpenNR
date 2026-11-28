/********************************************************************
 *                                                                  *
 * THIS FILE IS PART OF THE OggVorbis SOFTWARE CODEC SOURCE CODE.   *
 * USE, DISTRIBUTION AND REPRODUCTION OF THIS LIBRARY SOURCE IS     *
 * GOVERNED BY A BSD-STYLE SOURCE LICENSE INCLUDED WITH THIS SOURCE *
 * IN 'COPYING'. PLEASE READ THESE TERMS BEFORE DISTRIBUTING.       *
 *                                                                  *
 * THE OggVorbis SOURCE CODE IS (C) COPYRIGHT 1994-2001             *
 * by the XIPHOPHORUS Company http://www.xiph.org/                  *

 ********************************************************************

  function: Direct Form II IIR filters, plus some specializations

 ********************************************************************/

/* LPC is actually a degenerate case of form I/II filters, but we need
   both */

#include <ogg/ogg.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "iir.h"

void IIR_init(IIR_state *s,int stages,float gain, float *A, float *B){
  memset(s,0,sizeof(IIR_state));
  s->stages=stages;
  s->gain=1.f/gain;
  s->coeff_A=static_cast<float*>(_ogg_malloc(stages*sizeof(float)));
  s->coeff_B=static_cast<float*>(_ogg_malloc((stages+1)*sizeof(float)));
  s->z_A=static_cast<float*>(_ogg_calloc(stages*2,sizeof(float)));

  memcpy(s->coeff_A,A,stages*sizeof(float));
  memcpy(s->coeff_B,B,(stages+1)*sizeof(float));
}

void IIR_clear(IIR_state *s){
  if(s){
    _ogg_free(s->coeff_A);
    _ogg_free(s->coeff_B);
    _ogg_free(s->z_A);
    memset(s,0,sizeof(IIR_state));
  }
}

void IIR_reset(IIR_state *s){
  memset(s->z_A,0,sizeof(float)*s->stages*2);
}

float IIR_filter(IIR_state *s,float in){
  int stages=s->stages,i;
  float newA= in*s->gain;
  float newB=0;
  float *zA=s->z_A+s->ring;

  for(i=0;i<stages;i++){
    newA+= s->coeff_A[i] * zA[i];
    newB+= s->coeff_B[i] * zA[i];
  }
  newB+=newA*s->coeff_B[stages];

  zA[0]=zA[stages]=newA;
  if(++s->ring>=stages)s->ring=0;
  return(newB);
}

/* this assumes the symmetrical structure of the feed-forward stage of
   a typical bandpass to save multiplies */
float IIR_filter_Band(IIR_state *s,float in){
  int stages=s->stages,i;
  int stages2=stages>>1;
  float newA= in*s->gain;
  float newB=0;
  float *zA=s->z_A+s->ring;

  newA+= s->coeff_A[0] * zA[0];
  for(i=1;i<stages2;i++){
    newA+= s->coeff_A[i] * zA[i];
    newB+= s->coeff_B[i] * (zA[i]-zA[stages-i]);
  }
  newB+= s->coeff_B[i] * zA[i];
  for(;i<stages;i++)
    newA+= s->coeff_A[i] * zA[i];

  newB+=newA-zA[0];

  zA[0]=zA[stages]=newA;
  if(++s->ring>=stages)s->ring=0;
  return(newB);
}

