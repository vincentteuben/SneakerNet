F='src/core/graphics.cpp'
ALIGN='''    if (left && (reinterpret_cast<uintptr_t>(dst) & 3u)) {
        *dst = blend(*dst);
        ++dst;
        --left;
    }
    // Interface frames are mostly flat'''
MUTS=[
 ('the frame is never brought to a four-byte boundary',F,ALIGN,ALIGN.replace('if (left && (reinterpret_cast<uintptr_t>(dst) & 3u)) {','if (false) {')),
 ('the pixel before the boundary is skipped unblended',F,ALIGN,ALIGN.replace('        *dst = blend(*dst);\n','')),
 ('the pixel before the boundary is blended but not stepped over',F,ALIGN,ALIGN.replace('        ++dst;\n        --left;\n','')),
 ('second pixel of a pair gets the blend of the first',F,'const uint16_t mixed_second = second == first ? mixed_first : blend(second);','const uint16_t mixed_second = mixed_first;'),
 ('a pair on its own: second pixel written with the first blend',F,'            dst[1] = mixed_second;\n            dst += 2;','            dst[1] = mixed_first;\n            dst += 2;'),
 ('a pair on its own is left as it was',F,'            dst[0] = mixed_first;\n            dst[1] = mixed_second;\n            dst += 2;','            dst += 2;'),
 ('the next pair is read even when the frame has ended',F,'if (left < 4 || pixel_pair(dst + 2) != pair) {','if (pixel_pair(dst + 2) != pair) {'),
 ('the run may reach one pair past the frame',F,'const size_t pairs = 2 + pair_run(dst + 4, left / 2 - 2, pair);','const size_t pairs = 2 + pair_run(dst + 4, left / 2 - 1, pair);'),
 ('the run stops one pair early',F,'const size_t pairs = 2 + pair_run(dst + 4, left / 2 - 2, pair);','const size_t pairs = 2 + pair_run(dst + 4, left / 2 - 3, pair);'),
 ('the run is counted one pair short',F,'const size_t pairs = 2 + pair_run(dst + 4, left / 2 - 2, pair);','const size_t pairs = 1 + pair_run(dst + 4, left / 2 - 2, pair);'),
 ('a run is written only when both its colours change',F,'if (mixed_first != first || mixed_second != second) {','if (mixed_first != first && mixed_second != second) {'),
 ('a run is written only when its first colour changes',F,'if (mixed_first != first || mixed_second != second) {','if (mixed_first != first) {'),
 ('a dither is written as one colour',F,'if (mixed_first == mixed_second) {\n                span_fill','if (true) {\n                span_fill'),
 ('a dither is written with the first blend twice',F,'                    dst[2 * i + 1] = mixed_second;','                    dst[2 * i + 1] = mixed_first;'),
 ('a dither run is written one pair short',F,'for (size_t i = 0; i < pairs; ++i) {\n                    dst[2 * i] = mixed_first;','for (size_t i = 0; i + 1 < pairs; ++i) {\n                    dst[2 * i] = mixed_first;'),
 ('a flat run is filled one pixel short',F,'span_fill(dst, static_cast<int>(2 * pairs), mixed_first);','span_fill(dst, static_cast<int>(2 * pairs) - 1, mixed_first);'),
 ('a flat run is filled one pixel long',F,'span_fill(dst, static_cast<int>(2 * pairs), mixed_first);','span_fill(dst, static_cast<int>(2 * pairs) + 1, mixed_first);'),
 ('the last pair of a run is blended again',F,'        dst += 2 * pairs;\n        left -= 2 * pairs;','        dst += 2 * pairs - 2;\n        left -= 2 * pairs - 2;'),
 ('the last odd pixel is forgotten',F,'    if (left) *dst = blend(*dst);\n    damage(0, 0, width_, height_);','    damage(0, 0, width_, height_);'),
 ('a last whole pair is forgotten',F,'    while (left >= 2) {\n        const uint16_t first = dst[0], second = dst[1];','    while (left > 2) {\n        const uint16_t first = dst[0], second = dst[1];'),
 ('pair_run: the fourth pair of a step is not compared',F,'           pixel_pair(aligned + 2 * n + 4) == pair &&\n           pixel_pair(aligned + 2 * n + 6) == pair) n += 4;','           pixel_pair(aligned + 2 * n + 4) == pair) n += 4;'),
 ('pair_run: the second pair of a step is not compared',F,'    while (count - n >= 4 && pixel_pair(aligned + 2 * n) == pair &&\n           pixel_pair(aligned + 2 * n + 2) == pair &&','    while (count - n >= 4 && pixel_pair(aligned + 2 * n) == pair &&'),
 ('pair_run: a step of four with three pairs left',F,'    while (count - n >= 4 && pixel_pair(aligned + 2 * n) == pair &&','    while (count - n >= 3 && pixel_pair(aligned + 2 * n) == pair &&'),
 ('pair_run: one pair past the count',F,'    while (n < count && pixel_pair(aligned + 2 * n) == pair) ++n;','    while (n <= count && pixel_pair(aligned + 2 * n) == pair) ++n;'),
 ('pair_run: the single pairs after the steps are not counted',F,'    while (n < count && pixel_pair(aligned + 2 * n) == pair) ++n;\n    return n;','    return n;'),
 ('blend: colour and pixel swapped',F,'return pixel == color ? pixel : mix565(pixel, color, amount);','return pixel == color ? pixel : mix565(color, pixel, amount);'),
 ('blend: a pixel next to the colour is taken for it',F,'return pixel == color ? pixel : mix565(pixel, color, amount);','return (pixel | 1) == (color | 1) ? pixel : mix565(pixel, color, amount);'),
 ('no damage reported',F,'    if (left) *dst = blend(*dst);\n    damage(0, 0, width_, height_);','    if (left) *dst = blend(*dst);'),
]
