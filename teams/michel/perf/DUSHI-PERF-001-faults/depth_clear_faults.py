F='src/graphics/fenix/fenix3d.cpp'
BLOCK='''        depth[0]=FLT_MAX;depth[1]=FLT_MAX;depth[2]=FLT_MAX;depth[3]=FLT_MAX;
        depth[4]=FLT_MAX;depth[5]=FLT_MAX;depth[6]=FLT_MAX;depth[7]=FLT_MAX;'''
MUTS=[
 ('the depth is not cleared at all',F,'if(clear)clear_far(depth,pixels);','if(clear&&false)clear_far(depth,pixels);'),
 ('the depth is cleared even when the caller keeps it',F,'if(clear)clear_far(depth,pixels);','if(clear||true)clear_far(depth,pixels);'),
 ('the whole capacity is cleared, not the surface',F,'if(clear)clear_far(depth,pixels);','if(clear)clear_far(depth,capacity);'),
 ('one float too few',F,'float* const end=depth+count;','float* const end=depth+count-1;'),
 ('one float too many',F,'float* const end=depth+count;','float* const end=depth+count+1;'),
 ('the rest after the steps of eight is not cleared',F,'    while(depth<end)*depth++=FLT_MAX;\n','\n'),
 ('the rest is cleared except its last float',F,'    while(depth<end)*depth++=FLT_MAX;','    while(depth+1<end)*depth++=FLT_MAX;'),
 ('the rest is cleared to near',F,'    while(depth<end)*depth++=FLT_MAX;','    while(depth<end)*depth++=0;'),
 ('a step of eight needs nine floats (slower only)',F,'for(;end-depth>=8;depth+=8){','for(;end-depth>8;depth+=8){'),
 ('a step of eight is taken with seven floats left',F,'for(;end-depth>=8;depth+=8){','for(;end-depth>=7;depth+=8){'),
 ('the sixth float of a step is skipped',F,BLOCK,BLOCK.replace('depth[5]=FLT_MAX;','')),
 ('the first float of a step is skipped',F,BLOCK,BLOCK.replace('depth[0]=FLT_MAX;','')),
 ('the last float of a step is stored one further',F,BLOCK,BLOCK.replace('depth[7]=FLT_MAX;','depth[8]=FLT_MAX;')),
 ('a step moves on nine floats',F,'for(;end-depth>=8;depth+=8){','for(;end-depth>=8;depth+=9){'),
 ('a step moves on seven floats (slower only)',F,'for(;end-depth>=8;depth+=8){','for(;end-depth>=8;depth+=7){'),
 ('a step of eight clears to near',F,BLOCK,BLOCK.replace('depth[3]=FLT_MAX;','depth[3]=0;')),
]
