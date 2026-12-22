# Deliberate faults in the clamp of dushi/fenix-clamp. The last entry is the clamp of main and must pass.
F='src/graphics/fenix/fenix3d.cpp'
C='float clamp(float x,float low,float high){return fminf(fmaxf(x,low),high);}'
MUTS=[
 ('a NaN becomes high, not low',F,C,'float clamp(float x,float low,float high){return fmaxf(fminf(x,high),low);}'),
 ('nothing is kept below high',F,C,'float clamp(float x,float low,float high){(void)high;return fmaxf(x,low);}'),
 ('nothing is kept above low',F,C,'float clamp(float x,float low,float high){(void)low;return fminf(x,high);}'),
 ('low and high are swapped',F,C,'float clamp(float x,float low,float high){return fminf(fmaxf(x,high),low);}'),
 ('nothing is clamped',F,C,'float clamp(float x,float low,float high){(void)low;(void)high;return x;}'),
 ('a NaN stays a NaN',F,C,'float clamp(float x,float low,float high){return x!=x?x:fminf(fmaxf(x,low),high);}'),
]
MUTS.append(('the clamp of main, as it was (must pass)',F,C,'float clamp(float x,float low,float high){return x>low?(x<high?x:high):low;}'))
