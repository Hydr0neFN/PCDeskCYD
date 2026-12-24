/*******************************************************************************
 * Size: 28 px
 * Bpp: 4
 * Opts: --font materialdesignicons-webfont.ttf --size 28 --bpp 4 --format lvgl --range 0xF0335=>0xEA80 -o font_light_28.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#ifndef FONT_LIGHT_28
#define FONT_LIGHT_28 1
#endif

#if FONT_LIGHT_28

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+EA80 "" */
    0x0, 0xff, 0xe5, 0x9d, 0x77, 0xfb, 0xa9, 0x0,
    0x3f, 0xab, 0x14, 0x40, 0x2, 0xb7, 0x40, 0x1f,
    0x62, 0x80, 0x7e, 0x5d, 0x0, 0xea, 0x30, 0xf,
    0xf1, 0x50, 0x4, 0x8a, 0x1, 0xff, 0xc0, 0x54,
    0x0, 0x78, 0x7, 0xff, 0xb, 0xc0, 0x8, 0x1,
    0xff, 0xc2, 0x40, 0x10, 0xf, 0xfe, 0x20, 0x80,
    0x7f, 0xf1, 0x84, 0x3, 0xff, 0x88, 0x20, 0x80,
    0x1f, 0xfc, 0x23, 0x0, 0x70, 0x7, 0xff, 0xa,
    0x40, 0xa, 0x60, 0x1f, 0xfc, 0x3, 0x50, 0xb,
    0x84, 0x3, 0xfc, 0x3c, 0x1, 0x8b, 0x8, 0x3,
    0xf1, 0x61, 0x0, 0x71, 0x38, 0x7, 0xe7, 0x20,
    0xf, 0xfe, 0x69, 0x80, 0x7f, 0xf1, 0x6d, 0x9b,
    0xf4, 0x0, 0x7e, 0x29, 0x9f, 0xc4, 0x1, 0xfc,
    0x24, 0x5e, 0x10, 0xf, 0xf3, 0x6e, 0xfa, 0x40,
    0x3f, 0xc4, 0x1, 0xed, 0x0, 0xff, 0x2f, 0x6e,
    0xee, 0x50, 0xe
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 448, .box_w = 18, .box_h = 25, .ofs_x = 5, .ofs_y = -2}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/



/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 60032, .range_length = 1, .glyph_id_start = 1,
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
const lv_font_t font_light_28 = {
#else
lv_font_t font_light_28 = {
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



#endif /*#if FONT_LIGHT_28*/

