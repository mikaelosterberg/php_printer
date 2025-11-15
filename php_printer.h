/*
   +----------------------------------------------------------------------+
   | PHP Printer Extension                                                |
   +----------------------------------------------------------------------+
   | Copyright (c) 1997-2003 The PHP Group                                |
   | Copyright (c) 2024 - Refactored for PHP 8.4                         |
   +----------------------------------------------------------------------+
   | This source file is subject to version 3.01 of the PHP license,      |
   | that is bundled with this package in the file LICENSE, and is        |
   | available through the world-wide-web at the following url:           |
   | https://www.php.net/license/3_01.txt                                 |
   | If you did not receive a copy of the PHP license and are unable to   |
   | obtain it through the world-wide-web, please send a note to          |
   | license@php.net so we can mail you a copy immediately.               |
   +----------------------------------------------------------------------+
   | Original Authors: Frank M. Kromann    <frank@kromann.info>           |
   |                   Daniel Beulshausen  <daniel@php4win.de>            |
   |                   Philippe MAES       <luckyluke@dlfp.org>           |
   | Refactored for PHP 8.4 and CUPS support                             |
   +----------------------------------------------------------------------+
*/

#ifndef PHP_PRINTER_H
#define PHP_PRINTER_H

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "php_ini.h"
#include "ext/standard/info.h"

extern zend_module_entry printer_module_entry;
#define phpext_printer_ptr &printer_module_entry

#define PHP_PRINTER_VERSION "1.0.0"

/* Module functions */
PHP_MINIT_FUNCTION(printer);
PHP_MSHUTDOWN_FUNCTION(printer);
PHP_MINFO_FUNCTION(printer);

/* Printer functions */
PHP_FUNCTION(printer_open);
PHP_FUNCTION(printer_close);
PHP_FUNCTION(printer_write);
PHP_FUNCTION(printer_list);
PHP_FUNCTION(printer_set_option);
PHP_FUNCTION(printer_get_option);
PHP_FUNCTION(printer_create_dc);
PHP_FUNCTION(printer_delete_dc);
PHP_FUNCTION(printer_start_doc);
PHP_FUNCTION(printer_end_doc);
PHP_FUNCTION(printer_start_page);
PHP_FUNCTION(printer_end_page);
PHP_FUNCTION(printer_create_pen);
PHP_FUNCTION(printer_delete_pen);
PHP_FUNCTION(printer_select_pen);
PHP_FUNCTION(printer_create_brush);
PHP_FUNCTION(printer_delete_brush);
PHP_FUNCTION(printer_select_brush);
PHP_FUNCTION(printer_create_font);
PHP_FUNCTION(printer_delete_font);
PHP_FUNCTION(printer_select_font);
PHP_FUNCTION(printer_logical_fontheight);
PHP_FUNCTION(printer_draw_roundrect);
PHP_FUNCTION(printer_draw_rectangle);
PHP_FUNCTION(printer_draw_text);
PHP_FUNCTION(printer_draw_elipse);
PHP_FUNCTION(printer_draw_line);
PHP_FUNCTION(printer_draw_chord);
PHP_FUNCTION(printer_draw_pie);
PHP_FUNCTION(printer_draw_bmp);
PHP_FUNCTION(printer_abort);

/* Platform-specific includes and definitions */
#if defined(PHP_WIN32) || defined(_WIN32) || defined(WIN32)
    #include <windows.h>
    #include <wingdi.h>
    #include <winspool.h>
    #define HAVE_WINDOWS_PRINTER 1
#elif defined(HAVE_CUPS)
    #include <cups/cups.h>
    #include <cups/ppd.h>
    #define HAVE_CUPS_PRINTER 1
#endif

/* Resource types */
#define le_printer_name "Printer Handle"
#define le_pen_name "Printer Pen"
#define le_brush_name "Printer Brush"
#define le_font_name "Printer Font"

/* Printer option constants */
#define PRINTER_OPTION_COPIES           0
#define PRINTER_OPTION_MODE             1
#define PRINTER_OPTION_TITLE            2
#define PRINTER_OPTION_ORIENTATION      3
#define PRINTER_OPTION_YRESOLUTION      4
#define PRINTER_OPTION_XRESOLUTION      5
#define PRINTER_OPTION_PAPER_FORMAT     6
#define PRINTER_OPTION_PAPER_LENGTH     7
#define PRINTER_OPTION_PAPER_WIDTH      8
#define PRINTER_OPTION_SCALE            9
#define PRINTER_OPTION_BG_COLOR         10
#define PRINTER_OPTION_TEXT_COLOR       11
#define PRINTER_OPTION_TEXT_ALIGN       12
#define PRINTER_OPTION_DEVICENAME       13
#define PRINTER_OPTION_DRIVER_VERSION   14
#define PRINTER_OPTION_OUTPUT_FILE      15

/* Cross-platform printer structure */
typedef struct _php_printer {
    char *name;               /* Printer name */
    char *title;              /* Document title */
    char *mode;               /* Print mode/datatype */
    char *output_file;        /* Output file path */
    int copies;               /* Number of copies */
    int orientation;          /* Page orientation */
    int paper_format;         /* Paper format */
    int paper_width;          /* Paper width */
    int paper_height;         /* Paper height */
    void *platform_data;      /* Platform-specific data */

#ifdef HAVE_WINDOWS_PRINTER
    HANDLE handle;            /* Windows printer handle */
    HDC dc;                   /* Device context */
    PRINTER_INFO_2 *pi2;      /* Printer info structure */
    DOCINFO info;             /* Document info */
    DWORD dmModifiedFields;   /* Modified DEVMODE fields */
#endif

#ifdef HAVE_CUPS_PRINTER
    cups_dest_t *dest;        /* CUPS destination */
    int num_options;          /* Number of options */
    cups_option_t *options;   /* CUPS options array */
    int job_id;               /* Current job ID */
    http_t *http;             /* HTTP connection */
    char *tempfile;           /* Temporary file for document */
    FILE *fp;                 /* File pointer for writing */
#endif
} php_printer;

/* GDI object structures for Windows */
#ifdef HAVE_WINDOWS_PRINTER
typedef struct _php_printer_pen {
    HPEN pen;
} php_printer_pen;

typedef struct _php_printer_brush {
    HBRUSH brush;
} php_printer_brush;

typedef struct _php_printer_font {
    HFONT font;
} php_printer_font;
#endif

/* Module globals */
ZEND_BEGIN_MODULE_GLOBALS(printer)
    char *default_printer;
    int le_printer;
    int le_pen;
    int le_brush;
    int le_font;
ZEND_END_MODULE_GLOBALS(printer)

ZEND_EXTERN_MODULE_GLOBALS(printer)

#define PRINTER_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(printer, v)

/* Helper functions */
char *php_printer_get_default_printer(void);
void php_printer_rsrc_dtor(zend_resource *rsrc);

#ifdef HAVE_WINDOWS_PRINTER
void php_printer_pen_dtor(zend_resource *rsrc);
void php_printer_brush_dtor(zend_resource *rsrc);
void php_printer_font_dtor(zend_resource *rsrc);
#endif

#if defined(ZTS) && defined(COMPILE_DL_PRINTER)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif /* PHP_PRINTER_H */

/*
 * Local variables:
 * tab-width: 4
 * c-basic-offset: 4
 * End:
 * vim600: sw=4 ts=4 fdm=marker
 * vim<600: sw=4 ts=4
 */
