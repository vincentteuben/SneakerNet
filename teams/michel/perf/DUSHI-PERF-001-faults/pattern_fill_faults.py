F='src/graphics/rgb565_span.h'
BLOCK='''        __builtin_memcpy(out,&word,sizeof(word));
        __builtin_memcpy(out+2,&word,sizeof(word));
        __builtin_memcpy(out+4,&word,sizeof(word));
        __builtin_memcpy(out+6,&word,sizeof(word));'''
PRE='''    if(reinterpret_cast<uintptr_t>(dst)&3u){
        *dst++=a;--count;
        const uint16_t t=a;a=b;b=t;
    }'''
MUTS=[
 ('the third pair of a step is not stored',F,BLOCK,BLOCK.replace('        __builtin_memcpy(out+4,&word,sizeof(word));\n','')),
 ('the fourth pair of a step is stored over the third',F,BLOCK,BLOCK.replace('out+6','out+4')),
 ('the fourth pair of a step is stored one pixel further',F,BLOCK,BLOCK.replace('out+6','out+7')),
 ('the second pair of a step is stored one pixel early',F,BLOCK,BLOCK.replace('out+2','out+1')),
 ('a step of eight needs nine pixels (slower only)',F,'for(;count>=8;count-=8,out+=8){','for(;count>8;count-=8,out+=8){'),
 ('a step of eight is taken with seven pixels left',F,'for(;count>=8;count-=8,out+=8){','for(;count>=7;count-=8,out+=8){'),
 ('a step of eight counts six pixels',F,'for(;count>=8;count-=8,out+=8){','for(;count>=8;count-=6,out+=8){'),
 ('a step of eight moves on six pixels',F,'for(;count>=8;count-=8,out+=8){','for(;count>=8;count-=8,out+=6){'),
 ('a step of eight moves on ten pixels',F,'for(;count>=8;count-=8,out+=8){','for(;count>=8;count-=8,out+=10){'),
 ('the pairs after the steps of eight are not stored',F,'    for(;count>=2;count-=2,out+=2)__builtin_memcpy(out,&word,sizeof(word));\n','\n'),
 ('the last pair is not stored',F,'    for(;count>=2;count-=2,out+=2)__builtin_memcpy(out,&word,sizeof(word));','    for(;count>2;count-=2,out+=2)__builtin_memcpy(out,&word,sizeof(word));'),
 ('a pair is stored for one pixel',F,'    for(;count>=2;count-=2,out+=2)__builtin_memcpy(out,&word,sizeof(word));','    for(;count>=1;count-=2,out+=2)__builtin_memcpy(out,&word,sizeof(word));'),
 ('the last odd pixel is not stored',F,'    if(count)*out=a;\n','\n'),
 ('the last odd pixel gets the second colour',F,'    if(count)*out=a;','    if(count)*out=b;'),
 ('after an odd base the colours are not swapped',F,PRE,PRE.replace('        const uint16_t t=a;a=b;b=t;\n','')),
 ('the pixel at an odd base gets the second colour',F,PRE,PRE.replace('*dst++=a;','*dst++=b;')),
 ('the pixel at an odd base is not counted',F,PRE,PRE.replace('*dst++=a;--count;','*dst++=a;')),
 ('the pixel at an odd base is not stored',F,PRE,PRE.replace('*dst++=a;--count;','++dst;--count;')),
 ('an odd base is not noticed',F,PRE,PRE.replace('&3u','&1u')),
 ('the pair is built the other way round',F,'const uint16_t pair[2]={a,b};','const uint16_t pair[2]={b,a};'),
]
