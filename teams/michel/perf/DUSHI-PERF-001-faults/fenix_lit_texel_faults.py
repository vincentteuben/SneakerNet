# Deliberate faults in the lit-texel cache that main got with #74 (src/graphics/fenix/fenix3d.cpp).
# On main two of the six fail a test; with the fixtures of dushi/fenix-clamp all six do.
F='src/graphics/fenix/fenix3d.cpp'
L='if(raw!=last_raw){last_raw=raw;lit=modulate_color(raw,light);}'
MUTS=[
 ('the lit colour is not renewed when the texel changes',F,L,'if(raw!=last_raw){last_raw=raw;}'),
 ('the lit colour is renewed only once',F,L,'if(raw!=last_raw&&!lit){last_raw=raw;lit=modulate_color(raw,light);}'),
 ('the texel that was lit is not remembered',F,L,'if(raw!=last_raw){lit=modulate_color(raw,light);}'),
 ('the first texel of a row counts as lit black',F,'uint16_t last_raw=0,lit=0;','uint16_t last_raw=0,lit=0x1234;'),
 ('the lit colour is kept from the row before',F,'uint16_t last_raw=0,lit=0;','static uint16_t last_raw=0,lit=0;'),
 ('texels are not lit at all',F,L,'if(raw!=last_raw){last_raw=raw;lit=raw;}'),
]
