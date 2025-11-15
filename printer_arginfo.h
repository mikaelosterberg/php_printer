/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: (manual generation for PHP 8.4 compatibility) */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_printer_open, 0, 0, MAY_BE_RESOURCE|MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, printername, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_close, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_write, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, content, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_printer_list, 0, 1, MAY_BE_ARRAY|MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO(0, enumtype, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, name, IS_STRING, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, level, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_set_option, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, option, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_get_option, 0, 2, IS_MIXED, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, option, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_create_dc, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
ZEND_END_ARG_INFO()

#define arginfo_printer_delete_dc arginfo_printer_create_dc

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_start_doc, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, docname, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_printer_end_doc arginfo_printer_create_dc
#define arginfo_printer_start_page arginfo_printer_create_dc
#define arginfo_printer_end_page arginfo_printer_create_dc

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_printer_create_pen, 0, 3, MAY_BE_RESOURCE|MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO(0, style, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, color, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_delete_pen, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, pen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_select_pen, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_INFO(0, pen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_printer_create_brush, 0, 2, MAY_BE_RESOURCE|MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO(0, style, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, color, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_delete_brush, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, brush)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_select_brush, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_INFO(0, brush)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_printer_create_font, 0, 8, MAY_BE_RESOURCE|MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO(0, face, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, weight, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, italic, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, underline, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, strikeout, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, orientation, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_delete_font, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, font)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_select_font, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_INFO(0, font)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_logical_fontheight, 0, 2, IS_LONG, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_draw_roundrect, 0, 7, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, ul_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ul_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lr_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lr_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_draw_rectangle, 0, 5, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, ul_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ul_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lr_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lr_y, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_printer_draw_elipse arginfo_printer_draw_rectangle

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_draw_text, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_draw_line, 0, 5, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, from_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, from_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, to_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, to_y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_draw_chord, 0, 9, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, rec_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rec_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rec_x1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rec_y1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rad_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rad_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rad_x1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rad_y1, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_printer_draw_pie arginfo_printer_draw_chord

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_printer_draw_bmp, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, handle)
	ZEND_ARG_TYPE_INFO(0, filename, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, width, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, height, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_printer_abort arginfo_printer_create_dc


ZEND_FUNCTION(printer_open);
ZEND_FUNCTION(printer_close);
ZEND_FUNCTION(printer_write);
ZEND_FUNCTION(printer_list);
ZEND_FUNCTION(printer_set_option);
ZEND_FUNCTION(printer_get_option);
ZEND_FUNCTION(printer_create_dc);
ZEND_FUNCTION(printer_delete_dc);
ZEND_FUNCTION(printer_start_doc);
ZEND_FUNCTION(printer_end_doc);
ZEND_FUNCTION(printer_start_page);
ZEND_FUNCTION(printer_end_page);
ZEND_FUNCTION(printer_create_pen);
ZEND_FUNCTION(printer_delete_pen);
ZEND_FUNCTION(printer_select_pen);
ZEND_FUNCTION(printer_create_brush);
ZEND_FUNCTION(printer_delete_brush);
ZEND_FUNCTION(printer_select_brush);
ZEND_FUNCTION(printer_create_font);
ZEND_FUNCTION(printer_delete_font);
ZEND_FUNCTION(printer_select_font);
ZEND_FUNCTION(printer_logical_fontheight);
ZEND_FUNCTION(printer_draw_roundrect);
ZEND_FUNCTION(printer_draw_rectangle);
ZEND_FUNCTION(printer_draw_text);
ZEND_FUNCTION(printer_draw_elipse);
ZEND_FUNCTION(printer_draw_line);
ZEND_FUNCTION(printer_draw_chord);
ZEND_FUNCTION(printer_draw_pie);
ZEND_FUNCTION(printer_draw_bmp);
ZEND_FUNCTION(printer_abort);


static const zend_function_entry ext_functions[] = {
	ZEND_FE(printer_open, arginfo_printer_open)
	ZEND_FE(printer_close, arginfo_printer_close)
	ZEND_FE(printer_write, arginfo_printer_write)
	ZEND_FE(printer_list, arginfo_printer_list)
	ZEND_FE(printer_set_option, arginfo_printer_set_option)
	ZEND_FE(printer_get_option, arginfo_printer_get_option)
	ZEND_FE(printer_create_dc, arginfo_printer_create_dc)
	ZEND_FE(printer_delete_dc, arginfo_printer_delete_dc)
	ZEND_FE(printer_start_doc, arginfo_printer_start_doc)
	ZEND_FE(printer_end_doc, arginfo_printer_end_doc)
	ZEND_FE(printer_start_page, arginfo_printer_start_page)
	ZEND_FE(printer_end_page, arginfo_printer_end_page)
	ZEND_FE(printer_create_pen, arginfo_printer_create_pen)
	ZEND_FE(printer_delete_pen, arginfo_printer_delete_pen)
	ZEND_FE(printer_select_pen, arginfo_printer_select_pen)
	ZEND_FE(printer_create_brush, arginfo_printer_create_brush)
	ZEND_FE(printer_delete_brush, arginfo_printer_delete_brush)
	ZEND_FE(printer_select_brush, arginfo_printer_select_brush)
	ZEND_FE(printer_create_font, arginfo_printer_create_font)
	ZEND_FE(printer_delete_font, arginfo_printer_delete_font)
	ZEND_FE(printer_select_font, arginfo_printer_select_font)
	ZEND_FE(printer_logical_fontheight, arginfo_printer_logical_fontheight)
	ZEND_FE(printer_draw_roundrect, arginfo_printer_draw_roundrect)
	ZEND_FE(printer_draw_rectangle, arginfo_printer_draw_rectangle)
	ZEND_FE(printer_draw_text, arginfo_printer_draw_text)
	ZEND_FE(printer_draw_elipse, arginfo_printer_draw_elipse)
	ZEND_FE(printer_draw_line, arginfo_printer_draw_line)
	ZEND_FE(printer_draw_chord, arginfo_printer_draw_chord)
	ZEND_FE(printer_draw_pie, arginfo_printer_draw_pie)
	ZEND_FE(printer_draw_bmp, arginfo_printer_draw_bmp)
	ZEND_FE(printer_abort, arginfo_printer_abort)
	ZEND_FE_END
};
