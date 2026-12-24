/*******************************************************************************
 * Size: 28 px
 * Bpp: 4
 * Opts: --font materialdesignicons-webfont.ttf --size 28 --bpp 4 --format lvgl --range 0xF0717=>0xE9CA -o font_ac_28.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#ifndef FONT_AC_28
#define FONT_AC_28 1
#endif

#if FONT_AC_28

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+E9CA "" */
    0x0, 0xff, 0xe9, 0x1f, 0x19, 0xb8, 0xc0, 0x3f,
    0xf8, 0x9a, 0x39, 0x81, 0xd0, 0xf, 0xfe, 0x26,
    0x88, 0x0, 0x74, 0x3, 0xfe, 0x20, 0xc, 0x7a,
    0x0, 0xa3, 0x0, 0xc4, 0x1, 0x8b, 0xb4, 0x40,
    0x30, 0x80, 0x18, 0x3, 0x16, 0xf1, 0x80, 0x8,
    0x41, 0x0, 0x3f, 0xf8, 0x8, 0x2, 0x60, 0x4c,
    0x21, 0xc2, 0x0, 0x29, 0x0, 0x49, 0x0, 0x6,
    0x80, 0xc, 0x51, 0x22, 0x9, 0xcf, 0x1a, 0x80,
    0x4, 0xd8, 0x7e, 0x30, 0x4, 0xcb, 0x1, 0x18,
    0x1, 0xe, 0x3, 0x32, 0x10, 0x78, 0x0, 0x32,
    0x6, 0x37, 0xdc, 0xf2, 0x80, 0x1b, 0xd9, 0x9c,
    0xc0, 0x5, 0xe9, 0xbf, 0x70, 0xc, 0x30, 0x0,
    0x81, 0x0, 0xa0, 0x1, 0x22, 0x1, 0xff, 0xe8,
    0x18, 0x0, 0x40, 0x80, 0x6, 0x0, 0x12, 0x20,
    0x19, 0xbe, 0xe7, 0x94, 0x0, 0xde, 0xcc, 0xf6,
    0x0, 0x2f, 0x4d, 0xfb, 0xe0, 0x23, 0x0, 0x21,
    0xc0, 0x66, 0x42, 0xd, 0x2, 0xc, 0x81, 0x97,
    0x22, 0x7, 0xcf, 0x1a, 0x80, 0x4, 0xd9, 0x7f,
    0x40, 0x4, 0xd0, 0xb0, 0x85, 0x8, 0x0, 0xa4,
    0x1, 0x24, 0x0, 0x1e, 0x0, 0x38, 0x81, 0x8,
    0x20, 0x7, 0xff, 0x1, 0x40, 0x88, 0x0, 0x2e,
    0xd2, 0x0, 0xcc, 0x0, 0x60, 0xe, 0xed, 0x30,
    0xc, 0x40, 0x18, 0xe8, 0x1, 0x46, 0x1, 0x84,
    0x3, 0xfe, 0xd1, 0x0, 0xe, 0x80, 0x7f, 0xf1,
    0x34, 0x73, 0x3, 0xa0, 0x1f, 0xfc, 0x43, 0xe3,
    0x37, 0x18, 0x7, 0xe0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 448, .box_w = 22, .box_h = 25, .ofs_x = 3, .ofs_y = -2}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/



/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 59850, .range_length = 1, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 4,
    .kern_classes = 0,
    .bitmap_format = 1,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t font_ac_28 = {
#else
lv_font_t font_ac_28 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 25,          /*The maximum line height required by the font*/
    .base_line = 2,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = 0,
    .underline_thickness = 0,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if FONT_AC_28*/

