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
   | Refactored for PHP 8.4 with CUPS support                            |
   +----------------------------------------------------------------------+
*/

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "php_ini.h"
#include "ext/standard/info.h"
#include "php_printer.h"
#include "printer_arginfo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(ZTS) && defined(COMPILE_DL_PRINTER)
ZEND_TSRMLS_CACHE_DEFINE()
#endif

ZEND_DECLARE_MODULE_GLOBALS(printer)

/* Module entry */
zend_module_entry printer_module_entry = {
	STANDARD_MODULE_HEADER,
	"printer",
	ext_functions,
	PHP_MINIT(printer),
	PHP_MSHUTDOWN(printer),
	NULL,
	NULL,
	PHP_MINFO(printer),
	PHP_PRINTER_VERSION,
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_PRINTER
ZEND_GET_MODULE(printer)
#endif

/* INI entries */
PHP_INI_BEGIN()
	STD_PHP_INI_ENTRY("printer.default_printer", "", PHP_INI_ALL, OnUpdateString, default_printer, zend_printer_globals, printer_globals)
PHP_INI_END()

/* Forward declarations */
static void php_printer_init_globals(zend_printer_globals *printer_globals);
static void php_printer_dtor(zend_resource *rsrc);

#ifdef HAVE_WINDOWS_PRINTER
static void php_printer_pen_dtor(zend_resource *rsrc);
static void php_printer_brush_dtor(zend_resource *rsrc);
static void php_printer_font_dtor(zend_resource *rsrc);
static char *php_printer_get_default_printer_win(void);
static COLORREF hex_to_rgb(const char *hex);
static char *rgb_to_hex(COLORREF rgb);
#endif

#ifdef HAVE_CUPS_PRINTER
static char *php_printer_get_default_printer_cups(void);
#endif

/* Module initialization */
PHP_MINIT_FUNCTION(printer)
{
	/* Initialize globals */
	php_printer_init_globals(&printer_globals);

	/* Register INI entries */
	REGISTER_INI_ENTRIES();

	/* Register resource types */
	PRINTER_G(le_printer) = zend_register_list_destructors_ex(
		php_printer_dtor, NULL, le_printer_name, module_number
	);

#ifdef HAVE_WINDOWS_PRINTER
	PRINTER_G(le_pen) = zend_register_list_destructors_ex(
		php_printer_pen_dtor, NULL, le_pen_name, module_number
	);

	PRINTER_G(le_brush) = zend_register_list_destructors_ex(
		php_printer_brush_dtor, NULL, le_brush_name, module_number
	);

	PRINTER_G(le_font) = zend_register_list_destructors_ex(
		php_printer_font_dtor, NULL, le_font_name, module_number
	);
#endif

	/* Register constants */
	REGISTER_LONG_CONSTANT("PRINTER_COPIES", PRINTER_OPTION_COPIES, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_MODE", PRINTER_OPTION_MODE, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TITLE", PRINTER_OPTION_TITLE, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ORIENTATION", PRINTER_OPTION_ORIENTATION, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_RESOLUTION_Y", PRINTER_OPTION_YRESOLUTION, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_RESOLUTION_X", PRINTER_OPTION_XRESOLUTION, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PAPER_FORMAT", PRINTER_OPTION_PAPER_FORMAT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PAPER_LENGTH", PRINTER_OPTION_PAPER_LENGTH, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PAPER_WIDTH", PRINTER_OPTION_PAPER_WIDTH, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_SCALE", PRINTER_OPTION_SCALE, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BACKGROUND_COLOR", PRINTER_OPTION_BG_COLOR, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TEXT_COLOR", PRINTER_OPTION_TEXT_COLOR, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TEXT_ALIGN", PRINTER_OPTION_TEXT_ALIGN, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_DEVICENAME", PRINTER_OPTION_DEVICENAME, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_DRIVERVERSION", PRINTER_OPTION_DRIVER_VERSION, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_OUTPUT_FILE", PRINTER_OPTION_OUTPUT_FILE, CONST_CS | CONST_PERSISTENT);

#ifdef HAVE_WINDOWS_PRINTER
	/* Paper formats */
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_CUSTOM", 0, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_LETTER", DMPAPER_LETTER, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_LEGAL", DMPAPER_LEGAL, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_A3", DMPAPER_A3, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_A4", DMPAPER_A4, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_A5", DMPAPER_A5, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_B4", DMPAPER_B4, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_B5", DMPAPER_B5, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_FOLIO", DMPAPER_FOLIO, CONST_CS | CONST_PERSISTENT);

	/* Orientations */
	REGISTER_LONG_CONSTANT("PRINTER_ORIENTATION_PORTRAIT", DMORIENT_PORTRAIT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ORIENTATION_LANDSCAPE", DMORIENT_LANDSCAPE, CONST_CS | CONST_PERSISTENT);

	/* Text alignment */
	REGISTER_LONG_CONSTANT("PRINTER_TA_BASELINE", TA_BASELINE, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TA_BOTTOM", TA_BOTTOM, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TA_TOP", TA_TOP, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TA_CENTER", TA_CENTER, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TA_LEFT", TA_LEFT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_TA_RIGHT", TA_RIGHT, CONST_CS | CONST_PERSISTENT);

	/* Pen styles */
	REGISTER_LONG_CONSTANT("PRINTER_PEN_SOLID", PS_SOLID, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PEN_DASH", PS_DASH, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PEN_DOT", PS_DOT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PEN_DASHDOT", PS_DASHDOT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PEN_DASHDOTDOT", PS_DASHDOTDOT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_PEN_INVISIBLE", PS_NULL, CONST_CS | CONST_PERSISTENT);

	/* Brush styles */
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_SOLID", -1, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_CUSTOM", -2, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_DIAGONAL", HS_BDIAGONAL, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_CROSS", HS_CROSS, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_DIAGCROSS", HS_DIAGCROSS, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_FDIAGONAL", HS_FDIAGONAL, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_HORIZONTAL", HS_HORIZONTAL, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_BRUSH_VERTICAL", HS_VERTICAL, CONST_CS | CONST_PERSISTENT);

	/* Font weights */
	REGISTER_LONG_CONSTANT("PRINTER_FW_THIN", FW_THIN, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FW_ULTRALIGHT", FW_ULTRALIGHT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FW_LIGHT", FW_LIGHT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FW_NORMAL", FW_NORMAL, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FW_MEDIUM", FW_MEDIUM, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FW_BOLD", FW_BOLD, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FW_ULTRABOLD", FW_ULTRABOLD, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FW_HEAVY", FW_HEAVY, CONST_CS | CONST_PERSISTENT);

	/* Enum printer flags */
	REGISTER_LONG_CONSTANT("PRINTER_ENUM_LOCAL", PRINTER_ENUM_LOCAL, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ENUM_NAME", PRINTER_ENUM_NAME, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ENUM_SHARED", PRINTER_ENUM_SHARED, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ENUM_DEFAULT", PRINTER_ENUM_DEFAULT, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ENUM_CONNECTIONS", PRINTER_ENUM_CONNECTIONS, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ENUM_NETWORK", PRINTER_ENUM_NETWORK, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ENUM_REMOTE", PRINTER_ENUM_REMOTE, CONST_CS | CONST_PERSISTENT);
#endif

#ifdef HAVE_CUPS_PRINTER
	/* Paper formats (CUPS equivalents) */
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_CUSTOM", 0, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_LETTER", 1, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_LEGAL", 2, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_A3", 3, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_A4", 4, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_A5", 5, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_B4", 6, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_B5", 7, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_FORMAT_FOLIO", 8, CONST_CS | CONST_PERSISTENT);

	/* Orientations */
	REGISTER_LONG_CONSTANT("PRINTER_ORIENTATION_PORTRAIT", 1, CONST_CS | CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("PRINTER_ORIENTATION_LANDSCAPE", 2, CONST_CS | CONST_PERSISTENT);
#endif

	return SUCCESS;
}

/* Module shutdown */
PHP_MSHUTDOWN_FUNCTION(printer)
{
	UNREGISTER_INI_ENTRIES();
	return SUCCESS;
}

/* Module info */
PHP_MINFO_FUNCTION(printer)
{
	php_info_print_table_start();
	php_info_print_table_header(2, "Printer Support", "enabled");
	php_info_print_table_row(2, "Version", PHP_PRINTER_VERSION);

#ifdef HAVE_WINDOWS_PRINTER
	php_info_print_table_row(2, "Platform", "Windows (GDI)");
#elif defined(HAVE_CUPS_PRINTER)
	php_info_print_table_row(2, "Platform", "Unix/Linux (CUPS)");
	php_info_print_table_row(2, "CUPS Server", cupsServer());
#endif

	if (PRINTER_G(default_printer) && strlen(PRINTER_G(default_printer)) > 0) {
		php_info_print_table_row(2, "Default Printer", PRINTER_G(default_printer));
	} else {
		char *def_printer = php_printer_get_default_printer();
		php_info_print_table_row(2, "Default Printer", def_printer ? def_printer : "not detected");
		if (def_printer) efree(def_printer);
	}

	php_info_print_table_end();
	DISPLAY_INI_ENTRIES();
}

/* Initialize globals */
static void php_printer_init_globals(zend_printer_globals *printer_globals)
{
	memset(printer_globals, 0, sizeof(zend_printer_globals));
	printer_globals->default_printer = NULL;
}

/* Get default printer (cross-platform) */
char *php_printer_get_default_printer(void)
{
#ifdef HAVE_WINDOWS_PRINTER
	return php_printer_get_default_printer_win();
#elif defined(HAVE_CUPS_PRINTER)
	return php_printer_get_default_printer_cups();
#else
	return NULL;
#endif
}

#ifdef HAVE_WINDOWS_PRINTER
/* Windows-specific: Get default printer */
static char *php_printer_get_default_printer_win(void)
{
	PRINTER_INFO_2A *printer = NULL;
	DWORD need = 0, received = 0;
	char *printer_name = NULL;

	/* Modern method for all Windows versions */
	EnumPrintersA(PRINTER_ENUM_DEFAULT, NULL, 2, NULL, 0, &need, &received);
	if (need > 0) {
		printer = (PRINTER_INFO_2A *)emalloc(need);
		if (EnumPrintersA(PRINTER_ENUM_DEFAULT, NULL, 2, (LPBYTE)printer, need, &need, &received)) {
			if (received > 0 && printer->pPrinterName) {
				printer_name = estrdup(printer->pPrinterName);
			}
		}
		efree(printer);
	}

	return printer_name;
}

/* Windows-specific: Convert hex color to RGB */
static COLORREF hex_to_rgb(const char *hex)
{
	int r = 0, g = 0, b = 0;

	if (!hex) {
		return RGB(0, 0, 0);
	}

	if (strlen(hex) < 6) {
		return RGB(0, 0, 0);
	}

	sscanf(hex, "%02x%02x%02x", &r, &g, &b);
	return RGB(r, g, b);
}

/* Windows-specific: Convert RGB to hex color */
static char *rgb_to_hex(COLORREF rgb)
{
	char *string = emalloc(8);
	snprintf(string, 7, "%02x%02x%02x",
		GetRValue(rgb), GetGValue(rgb), GetBValue(rgb));
	string[6] = '\0';
	return string;
}
#endif

#ifdef HAVE_CUPS_PRINTER
/* CUPS-specific: Get default printer */
static char *php_printer_get_default_printer_cups(void)
{
	cups_dest_t *dests = NULL;
	int num_dests = 0;
	cups_dest_t *dest = NULL;
	char *printer_name = NULL;

	num_dests = cupsGetDests(&dests);
	if (num_dests > 0) {
		dest = cupsGetDest(NULL, NULL, num_dests, dests);
		if (dest) {
			printer_name = estrdup(dest->name);
		}
		cupsFreeDests(num_dests, dests);
	}

	return printer_name;
}
#endif

/* Resource destructor for printer */
static void php_printer_dtor(zend_resource *rsrc)
{
	php_printer *printer = (php_printer *)rsrc->ptr;

	if (!printer) {
		return;
	}

#ifdef HAVE_WINDOWS_PRINTER
	if (printer->handle) {
		ClosePrinter(printer->handle);
	}
	if (printer->dc) {
		DeleteDC(printer->dc);
	}
	if (printer->pi2) {
		if (printer->pi2->pDevMode) {
			efree(printer->pi2->pDevMode);
		}
		efree(printer->pi2);
	}
#endif

#ifdef HAVE_CUPS_PRINTER
	if (printer->dest) {
		cupsFreeDests(1, printer->dest);
		printer->dest = NULL;
	}
	if (printer->options) {
		cupsFreeOptions(printer->num_options, printer->options);
		printer->options = NULL;
		printer->num_options = 0;
	}
	if (printer->http) {
		httpClose(printer->http);
		printer->http = NULL;
	}
	if (printer->tempfile) {
		unlink(printer->tempfile);
		efree(printer->tempfile);
		printer->tempfile = NULL;
	}
	if (printer->fp) {
		fclose(printer->fp);
		printer->fp = NULL;
	}
#endif

	if (printer->name) efree(printer->name);
	if (printer->title) efree(printer->title);
	if (printer->mode) efree(printer->mode);
	if (printer->output_file) efree(printer->output_file);

	efree(printer);
}

#ifdef HAVE_WINDOWS_PRINTER
/* Windows-specific: Resource destructors */
static void php_printer_pen_dtor(zend_resource *rsrc)
{
	php_printer_pen *pen = (php_printer_pen *)rsrc->ptr;
	if (pen) {
		if (pen->pen) {
			DeleteObject(pen->pen);
		}
		efree(pen);
	}
}

static void php_printer_brush_dtor(zend_resource *rsrc)
{
	php_printer_brush *brush = (php_printer_brush *)rsrc->ptr;
	if (brush) {
		if (brush->brush) {
			DeleteObject(brush->brush);
		}
		efree(brush);
	}
}

static void php_printer_font_dtor(zend_resource *rsrc)
{
	php_printer_font *font = (php_printer_font *)rsrc->ptr;
	if (font) {
		if (font->font) {
			DeleteObject(font->font);
		}
		efree(font);
	}
}
#endif

/* ===== PHP Function Implementations ===== */

/* {{{ proto resource|false printer_open([string $printername])
   Open a connection to a printer */
PHP_FUNCTION(printer_open)
{
	char *printer_name = NULL;
	size_t printer_name_len = 0;
	php_printer *printer = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STRING_OR_NULL(printer_name, printer_name_len)
	ZEND_PARSE_PARAMETERS_END();

	/* Allocate printer structure */
	printer = ecalloc(1, sizeof(php_printer));

	/* Determine printer name */
	if (printer_name && printer_name_len > 0) {
		printer->name = estrdup(printer_name);
	} else if (PRINTER_G(default_printer) && strlen(PRINTER_G(default_printer)) > 0) {
		printer->name = estrdup(PRINTER_G(default_printer));
	} else {
		char *def_printer = php_printer_get_default_printer();
		if (def_printer) {
			printer->name = def_printer;
		} else {
			efree(printer);
			php_error_docref(NULL, E_WARNING, "No printer specified and no default printer found");
			RETURN_FALSE;
		}
	}

	/* Set defaults */
	printer->title = estrdup("PHP Generated Document");
	printer->mode = estrdup("RAW");
	printer->copies = 1;
	printer->orientation = 1; /* Portrait */

#ifdef HAVE_WINDOWS_PRINTER
	/* Open Windows printer */
	if (!OpenPrinterA(printer->name, &printer->handle, NULL)) {
		php_error_docref(NULL, E_WARNING, "Failed to open printer '%s': %d", printer->name, GetLastError());
		if (printer->name) efree(printer->name);
		if (printer->title) efree(printer->title);
		if (printer->mode) efree(printer->mode);
		efree(printer);
		RETURN_FALSE;
	}

	/* Get printer information */
	printer->pi2 = ecalloc(1, sizeof(PRINTER_INFO_2));
	DWORD needed = DocumentPropertiesA(NULL, NULL, printer->name, NULL, NULL, 0);
	if (needed > 0) {
		printer->pi2->pDevMode = emalloc(needed);
		if (!printer->pi2->pDevMode) {
			php_error_docref(NULL, E_WARNING, "Memory allocation failed");
			ClosePrinter(printer->handle);
			if (printer->pi2) efree(printer->pi2);
			if (printer->name) efree(printer->name);
			if (printer->title) efree(printer->title);
			if (printer->mode) efree(printer->mode);
			efree(printer);
			RETURN_FALSE;
		}
		if (DocumentPropertiesA(NULL, printer->handle, printer->name,
			printer->pi2->pDevMode, NULL, DM_OUT_BUFFER) != IDOK) {
			php_error_docref(NULL, E_WARNING, "Failed to get document properties");
			efree(printer->pi2->pDevMode);
			printer->pi2->pDevMode = NULL;
		}
	}

	/* Create device context */
	printer->dc = CreateDCA(NULL, printer->name, NULL,
		printer->pi2 ? printer->pi2->pDevMode : NULL);

	/* Initialize DOCINFO */
	printer->info.cbSize = sizeof(DOCINFO);
	printer->info.lpszDocName = printer->title;
	printer->info.lpszOutput = NULL;
	printer->info.lpszDatatype = printer->mode;
	printer->info.fwType = 0;
#endif

#ifdef HAVE_CUPS_PRINTER
	/* Get CUPS destination */
	cups_dest_t *dests = NULL;
	int num_dests = cupsGetDests(&dests);
	cups_dest_t *found_dest = NULL;

	if (num_dests > 0) {
		found_dest = cupsGetDest(printer->name, NULL, num_dests, dests);
	}

	if (!found_dest) {
		php_error_docref(NULL, E_WARNING, "Printer '%s' not found", printer->name);
		if (num_dests > 0) {
			cupsFreeDests(num_dests, dests);
		}
		if (printer->name) efree(printer->name);
		if (printer->title) efree(printer->title);
		if (printer->mode) efree(printer->mode);
		efree(printer);
		RETURN_FALSE;
	}

	/* Copy the destination */
	printer->dest = cupsCopyDest(found_dest, 0, NULL);
	cupsFreeDests(num_dests, dests);

	printer->num_options = 0;
	printer->options = NULL;
	printer->job_id = 0;
	printer->http = NULL;
	printer->tempfile = NULL;
	printer->fp = NULL;
#endif

	RETURN_RES(zend_register_resource(printer, PRINTER_G(le_printer)));
}
/* }}} */

/* {{{ proto bool printer_close(resource $handle)
   Close the printer connection */
PHP_FUNCTION(printer_close)
{
	zval *zprinter;
	php_printer *printer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zprinter)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	zend_list_close(Z_RES_P(zprinter));
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_write(resource $handle, string $content)
   Write data directly to the printer */
PHP_FUNCTION(printer_write)
{
	zval *zprinter;
	php_printer *printer;
	char *content;
	size_t content_len;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_STRING(content, content_len)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

#ifdef HAVE_WINDOWS_PRINTER
	DOC_INFO_1A docinfo;
	DWORD written = 0;

	docinfo.pDocName = printer->title;
	docinfo.pOutputFile = printer->output_file;
	docinfo.pDatatype = printer->mode;

	if (!StartDocPrinterA(printer->handle, 1, (LPBYTE)&docinfo)) {
		php_error_docref(NULL, E_WARNING, "Failed to start document: %d", GetLastError());
		RETURN_FALSE;
	}

	if (!StartPagePrinter(printer->handle)) {
		php_error_docref(NULL, E_WARNING, "Failed to start page: %d", GetLastError());
		EndDocPrinter(printer->handle);
		RETURN_FALSE;
	}

	if (!WritePrinter(printer->handle, content, content_len, &written)) {
		php_error_docref(NULL, E_WARNING, "Failed to write to printer: %d", GetLastError());
		EndPagePrinter(printer->handle);
		EndDocPrinter(printer->handle);
		RETURN_FALSE;
	}

	EndPagePrinter(printer->handle);
	EndDocPrinter(printer->handle);
#endif

#ifdef HAVE_CUPS_PRINTER
	/* Create a temporary file */
	char *tempfile = estrdup("/tmp/phpprinter_XXXXXX");
	int fd = mkstemp(tempfile);
	if (fd == -1) {
		php_error_docref(NULL, E_WARNING, "Failed to create temporary file");
		efree(tempfile);
		RETURN_FALSE;
	}

	/* Write content to temp file */
	if (write(fd, content, content_len) != (ssize_t)content_len) {
		php_error_docref(NULL, E_WARNING, "Failed to write to temporary file");
		close(fd);
		unlink(tempfile);
		efree(tempfile);
		RETURN_FALSE;
	}
	close(fd);

	/* Print the file */
	int job_id = cupsPrintFile(printer->dest->name, tempfile,
		printer->title, printer->num_options, printer->options);

	unlink(tempfile);
	efree(tempfile);

	if (job_id == 0) {
		php_error_docref(NULL, E_WARNING, "Failed to print: %s", cupsLastErrorString());
		RETURN_FALSE;
	}
#endif

	RETURN_TRUE;
}
/* }}} */

/* {{{ proto array|false printer_list(int $enumtype [, string $name [, int $level]])
   List available printers */
PHP_FUNCTION(printer_list)
{
	zend_long enumtype = 0;
	char *name = NULL;
	size_t name_len = 0;
	zend_long level = 1;

	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_LONG(enumtype)
		Z_PARAM_OPTIONAL
		Z_PARAM_STRING_OR_NULL(name, name_len)
		Z_PARAM_LONG(level)
	ZEND_PARSE_PARAMETERS_END();

	array_init(return_value);

#ifdef HAVE_WINDOWS_PRINTER
	DWORD needed = 0, returned = 0;
	BYTE *buffer = NULL;

	/* First call to get required buffer size */
	EnumPrintersA(enumtype, name, level, NULL, 0, &needed, &returned);

	if (needed == 0) {
		/* No printers found, return empty array */
		return;
	}

	/* Allocate buffer and enumerate printers */
	buffer = (BYTE *)emalloc(needed);
	if (!EnumPrintersA(enumtype, name, level, buffer, needed, &needed, &returned)) {
		php_error_docref(NULL, E_WARNING, "Failed to enumerate printers: %d", GetLastError());
		efree(buffer);
		RETURN_FALSE;
	}

	for (DWORD i = 0; i < returned; i++) {
		zval printer_info;
		array_init(&printer_info);

		if (level == 1) {
			PRINTER_INFO_1A *p1 = &((PRINTER_INFO_1A *)buffer)[i];
			if (p1->pName) add_assoc_string(&printer_info, "NAME", p1->pName);
			if (p1->pDescription) add_assoc_string(&printer_info, "DESCRIPTION", p1->pDescription);
			if (p1->pComment) add_assoc_string(&printer_info, "COMMENT", p1->pComment);
		} else if (level == 2) {
			PRINTER_INFO_2A *p2 = &((PRINTER_INFO_2A *)buffer)[i];
			if (p2->pServerName) add_assoc_string(&printer_info, "SERVERNAME", p2->pServerName);
			if (p2->pPrinterName) add_assoc_string(&printer_info, "PRINTERNAME", p2->pPrinterName);
			if (p2->pShareName) add_assoc_string(&printer_info, "SHARENAME", p2->pShareName);
			if (p2->pPortName) add_assoc_string(&printer_info, "PORTNAME", p2->pPortName);
			if (p2->pDriverName) add_assoc_string(&printer_info, "DRIVERNAME", p2->pDriverName);
			if (p2->pComment) add_assoc_string(&printer_info, "COMMENT", p2->pComment);
			if (p2->pLocation) add_assoc_string(&printer_info, "LOCATION", p2->pLocation);
			add_assoc_long(&printer_info, "ATTRIBUTES", p2->Attributes);
			add_assoc_long(&printer_info, "PRIORITY", p2->Priority);
			add_assoc_long(&printer_info, "STATUS", p2->Status);
			add_assoc_long(&printer_info, "CJOBS", p2->cJobs);
		}

		add_next_index_zval(return_value, &printer_info);
	}

	efree(buffer);
#endif

#ifdef HAVE_CUPS_PRINTER
	cups_dest_t *dests = NULL;
	int num_dests = cupsGetDests(&dests);

	for (int i = 0; i < num_dests; i++) {
		zval printer_info;
		array_init(&printer_info);

		add_assoc_string(&printer_info, "NAME", dests[i].name);
		if (dests[i].instance) {
			add_assoc_string(&printer_info, "INSTANCE", dests[i].instance);
		}
		add_assoc_bool(&printer_info, "IS_DEFAULT", dests[i].is_default);

		/* Add printer options/attributes */
		for (int j = 0; j < dests[i].num_options; j++) {
			add_assoc_string(&printer_info, dests[i].options[j].name,
				dests[i].options[j].value);
		}

		add_next_index_zval(return_value, &printer_info);
	}

	cupsFreeDests(num_dests, dests);
#endif
}
/* }}} */

/* Note: The following functions (printer_set_option, printer_get_option, and drawing functions)
 * are primarily Windows-specific. On CUPS/Linux systems, some options can be set through
 * CUPS options, but drawing functions (DC, pens, brushes, fonts) are not supported.
 * These will return appropriate errors on non-Windows platforms.
 */

/* Stub implementations for remaining functions - To be continued in next part */

/* {{{ proto bool printer_set_option(resource $handle, int $option, mixed $value) */
PHP_FUNCTION(printer_set_option)
{
	zval *zprinter, *value;
	php_printer *printer;
	zend_long option;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(option)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	switch (option) {
		case PRINTER_OPTION_COPIES:
			convert_to_long(value);
			printer->copies = Z_LVAL_P(value);
#ifdef HAVE_WINDOWS_PRINTER
			if (printer->pi2 && printer->pi2->pDevMode) {
				printer->pi2->pDevMode->dmCopies = (short)Z_LVAL_P(value);
				printer->dmModifiedFields |= DM_COPIES;
			}
#endif
#ifdef HAVE_CUPS_PRINTER
			char copies_str[32];
			snprintf(copies_str, sizeof(copies_str), "%ld", Z_LVAL_P(value));
			printer->num_options = cupsAddOption("copies", copies_str,
				printer->num_options, &printer->options);
#endif
			break;

		case PRINTER_OPTION_TITLE:
			convert_to_string(value);
			if (printer->title) efree(printer->title);
			printer->title = estrdup(Z_STRVAL_P(value));
			break;

		case PRINTER_OPTION_MODE:
			convert_to_string(value);
			if (printer->mode) efree(printer->mode);
			printer->mode = estrdup(Z_STRVAL_P(value));
			break;

		case PRINTER_OPTION_OUTPUT_FILE:
			convert_to_string(value);
			if (printer->output_file) efree(printer->output_file);
			printer->output_file = estrdup(Z_STRVAL_P(value));
			break;

		case PRINTER_OPTION_ORIENTATION:
			convert_to_long(value);
			printer->orientation = Z_LVAL_P(value);
#ifdef HAVE_WINDOWS_PRINTER
			if (printer->pi2 && printer->pi2->pDevMode) {
				printer->pi2->pDevMode->dmOrientation = (short)Z_LVAL_P(value);
				printer->dmModifiedFields |= DM_ORIENTATION;
			}
#endif
#ifdef HAVE_CUPS_PRINTER
			const char *orient_str = (Z_LVAL_P(value) == 2) ? "landscape" : "portrait";
			printer->num_options = cupsAddOption("orientation-requested", orient_str,
				printer->num_options, &printer->options);
#endif
			break;

		/* Add more options as needed */
		default:
			php_error_docref(NULL, E_WARNING, "Unknown option %ld", option);
			RETURN_FALSE;
	}

	RETURN_TRUE;
}
/* }}} */

/* {{{ proto mixed printer_get_option(resource $handle, int $option) */
PHP_FUNCTION(printer_get_option)
{
	zval *zprinter;
	php_printer *printer;
	zend_long option;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(option)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	switch (option) {
		case PRINTER_OPTION_COPIES:
			RETURN_LONG(printer->copies);

		case PRINTER_OPTION_TITLE:
			if (printer->title) {
				RETURN_STRING(printer->title);
			}
			RETURN_NULL();

		case PRINTER_OPTION_MODE:
			if (printer->mode) {
				RETURN_STRING(printer->mode);
			}
			RETURN_NULL();

		case PRINTER_OPTION_DEVICENAME:
			if (printer->name) {
				RETURN_STRING(printer->name);
			}
			RETURN_NULL();

		case PRINTER_OPTION_OUTPUT_FILE:
			if (printer->output_file) {
				RETURN_STRING(printer->output_file);
			}
			RETURN_NULL();

		case PRINTER_OPTION_ORIENTATION:
			RETURN_LONG(printer->orientation);

		default:
			php_error_docref(NULL, E_WARNING, "Unknown option %ld", option);
			RETURN_FALSE;
	}
}
/* }}} */

/* Windows-only functions */
#ifdef HAVE_WINDOWS_PRINTER

/* {{{ proto bool printer_create_dc(resource $handle) */
PHP_FUNCTION(printer_create_dc)
{
	zval *zprinter;
	php_printer *printer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zprinter)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (printer->dc) {
		DeleteDC(printer->dc);
	}

	printer->dc = CreateDCA(NULL, printer->name, NULL,
		printer->pi2 ? printer->pi2->pDevMode : NULL);

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "Failed to create device context");
		RETURN_FALSE;
	}

	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_delete_dc(resource $handle) */
PHP_FUNCTION(printer_delete_dc)
{
	zval *zprinter;
	php_printer *printer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zprinter)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (printer->dc) {
		DeleteDC(printer->dc);
		printer->dc = NULL;
		RETURN_TRUE;
	}

	php_error_docref(NULL, E_WARNING, "No device context to delete");
	RETURN_FALSE;
}
/* }}} */

/* {{{ proto bool printer_start_doc(resource $handle [, string $docname]) */
PHP_FUNCTION(printer_start_doc)
{
	zval *zprinter;
	php_printer *printer;
	char *docname = NULL;
	size_t docname_len = 0;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_OPTIONAL
		Z_PARAM_STRING_OR_NULL(docname, docname_len)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (docname && docname_len > 0) {
		if (printer->title) efree(printer->title);
		printer->title = estrdup(docname);
		printer->info.lpszDocName = printer->title;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	if (StartDocA(printer->dc, &printer->info) <= 0) {
		php_error_docref(NULL, E_WARNING, "Failed to start document: %d", GetLastError());
		RETURN_FALSE;
	}

	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_end_doc(resource $handle) */
PHP_FUNCTION(printer_end_doc)
{
	zval *zprinter;
	php_printer *printer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zprinter)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	if (EndDoc(printer->dc) <= 0) {
		php_error_docref(NULL, E_WARNING, "Failed to end document: %d", GetLastError());
		RETURN_FALSE;
	}

	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_start_page(resource $handle) */
PHP_FUNCTION(printer_start_page)
{
	zval *zprinter;
	php_printer *printer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zprinter)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	if (StartPage(printer->dc) <= 0) {
		php_error_docref(NULL, E_WARNING, "Failed to start page: %d", GetLastError());
		RETURN_FALSE;
	}

	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_end_page(resource $handle) */
PHP_FUNCTION(printer_end_page)
{
	zval *zprinter;
	php_printer *printer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zprinter)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	if (EndPage(printer->dc) <= 0) {
		php_error_docref(NULL, E_WARNING, "Failed to end page: %d", GetLastError());
		RETURN_FALSE;
	}

	RETURN_TRUE;
}
/* }}} */

/* Pen, Brush, Font functions and drawing functions would continue here... */
/* For brevity, I'll include a few key ones */

/* {{{ proto resource|false printer_create_pen(int $style, int $width, string $color) */
PHP_FUNCTION(printer_create_pen)
{
	zend_long style, width;
	char *color;
	size_t color_len;
	php_printer_pen *pen;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(style)
		Z_PARAM_LONG(width)
		Z_PARAM_STRING(color, color_len)
	ZEND_PARSE_PARAMETERS_END();

	pen = ecalloc(1, sizeof(php_printer_pen));
	pen->pen = CreatePen(style, width, hex_to_rgb(color));

	if (!pen->pen) {
		efree(pen);
		RETURN_FALSE;
	}

	RETURN_RES(zend_register_resource(pen, PRINTER_G(le_pen)));
}
/* }}} */

/* {{{ proto bool printer_delete_pen(resource $pen) */
PHP_FUNCTION(printer_delete_pen)
{
	zval *zpen;
	php_printer_pen *pen;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zpen)
	ZEND_PARSE_PARAMETERS_END();

	if ((pen = (php_printer_pen *)zend_fetch_resource(Z_RES_P(zpen),
		le_pen_name, PRINTER_G(le_pen))) == NULL) {
		RETURN_FALSE;
	}

	zend_list_close(Z_RES_P(zpen));
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_select_pen(resource $handle, resource $pen) */
PHP_FUNCTION(printer_select_pen)
{
	zval *zprinter, *zpen;
	php_printer *printer;
	php_printer_pen *pen;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_RESOURCE(zpen)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if ((pen = (php_printer_pen *)zend_fetch_resource(Z_RES_P(zpen),
		le_pen_name, PRINTER_G(le_pen))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	SelectObject(printer->dc, pen->pen);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto resource|false printer_create_brush(int $style, string $color) */
PHP_FUNCTION(printer_create_brush)
{
	zend_long style;
	char *color;
	size_t color_len;
	php_printer_brush *brush;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(style)
		Z_PARAM_STRING(color, color_len)
	ZEND_PARSE_PARAMETERS_END();

	brush = ecalloc(1, sizeof(php_printer_brush));

	if (style == -1) { /* BRUSH_SOLID */
		brush->brush = CreateSolidBrush(hex_to_rgb(color));
	} else if (style == -2) { /* BRUSH_CUSTOM */
		/* Load bitmap pattern */
		HBITMAP bmp = (HBITMAP)LoadImageA(NULL, color, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
		if (bmp) {
			brush->brush = CreatePatternBrush(bmp);
			DeleteObject(bmp);
		}
	} else {
		brush->brush = CreateHatchBrush(style, hex_to_rgb(color));
	}

	if (!brush->brush) {
		efree(brush);
		RETURN_FALSE;
	}

	RETURN_RES(zend_register_resource(brush, PRINTER_G(le_brush)));
}
/* }}} */

/* {{{ proto bool printer_delete_brush(resource $brush) */
PHP_FUNCTION(printer_delete_brush)
{
	zval *zbrush;
	php_printer_brush *brush;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zbrush)
	ZEND_PARSE_PARAMETERS_END();

	if ((brush = (php_printer_brush *)zend_fetch_resource(Z_RES_P(zbrush),
		le_brush_name, PRINTER_G(le_brush))) == NULL) {
		RETURN_FALSE;
	}

	zend_list_close(Z_RES_P(zbrush));
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_select_brush(resource $handle, resource $brush) */
PHP_FUNCTION(printer_select_brush)
{
	zval *zprinter, *zbrush;
	php_printer *printer;
	php_printer_brush *brush;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_RESOURCE(zbrush)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if ((brush = (php_printer_brush *)zend_fetch_resource(Z_RES_P(zbrush),
		le_brush_name, PRINTER_G(le_brush))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	SelectObject(printer->dc, brush->brush);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto resource|false printer_create_font(string $face, int $height, int $width, int $weight, bool $italic, bool $underline, bool $strikeout, int $orientation) */
PHP_FUNCTION(printer_create_font)
{
	char *face;
	size_t face_len;
	zend_long height, width, weight, orientation;
	zend_bool italic, underline, strikeout;
	php_printer_font *font;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_STRING(face, face_len)
		Z_PARAM_LONG(height)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(weight)
		Z_PARAM_BOOL(italic)
		Z_PARAM_BOOL(underline)
		Z_PARAM_BOOL(strikeout)
		Z_PARAM_LONG(orientation)
	ZEND_PARSE_PARAMETERS_END();

	font = ecalloc(1, sizeof(php_printer_font));
	font->font = CreateFontA(height, width, orientation, orientation, weight,
		italic, underline, strikeout, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_ROMAN, face);

	if (!font->font) {
		efree(font);
		RETURN_FALSE;
	}

	RETURN_RES(zend_register_resource(font, PRINTER_G(le_font)));
}
/* }}} */

/* {{{ proto bool printer_delete_font(resource $font) */
PHP_FUNCTION(printer_delete_font)
{
	zval *zfont;
	php_printer_font *font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zfont)
	ZEND_PARSE_PARAMETERS_END();

	if ((font = (php_printer_font *)zend_fetch_resource(Z_RES_P(zfont),
		le_font_name, PRINTER_G(le_font))) == NULL) {
		RETURN_FALSE;
	}

	zend_list_close(Z_RES_P(zfont));
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_select_font(resource $handle, resource $font) */
PHP_FUNCTION(printer_select_font)
{
	zval *zprinter, *zfont;
	php_printer *printer;
	php_printer_font *font;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_RESOURCE(zfont)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if ((font = (php_printer_font *)zend_fetch_resource(Z_RES_P(zfont),
		le_font_name, PRINTER_G(le_font))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	SelectObject(printer->dc, font->font);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto int printer_logical_fontheight(resource $handle, int $height) */
PHP_FUNCTION(printer_logical_fontheight)
{
	zval *zprinter;
	php_printer *printer;
	zend_long height;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_LONG(0);
	}

	int logical_height = MulDiv(height, GetDeviceCaps(printer->dc, LOGPIXELSY), 72);
	RETURN_LONG(logical_height);
}
/* }}} */

/* Drawing functions */

/* {{{ proto bool printer_draw_roundrect(resource $handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y, int $width, int $height) */
PHP_FUNCTION(printer_draw_roundrect)
{
	zval *zprinter;
	php_printer *printer;
	zend_long ul_x, ul_y, lr_x, lr_y, width, height;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(ul_x)
		Z_PARAM_LONG(ul_y)
		Z_PARAM_LONG(lr_x)
		Z_PARAM_LONG(lr_y)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	RoundRect(printer->dc, ul_x, ul_y, lr_x, lr_y, width, height);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_draw_rectangle(resource $handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y) */
PHP_FUNCTION(printer_draw_rectangle)
{
	zval *zprinter;
	php_printer *printer;
	zend_long ul_x, ul_y, lr_x, lr_y;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(ul_x)
		Z_PARAM_LONG(ul_y)
		Z_PARAM_LONG(lr_x)
		Z_PARAM_LONG(lr_y)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	Rectangle(printer->dc, ul_x, ul_y, lr_x, lr_y);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_draw_text(resource $handle, string $text, int $x, int $y) */
PHP_FUNCTION(printer_draw_text)
{
	zval *zprinter;
	php_printer *printer;
	char *text;
	size_t text_len;
	zend_long x, y;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_STRING(text, text_len)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	ExtTextOutA(printer->dc, x, y, ETO_OPAQUE, NULL, text, text_len, NULL);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_draw_elipse(resource $handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y) */
PHP_FUNCTION(printer_draw_elipse)
{
	zval *zprinter;
	php_printer *printer;
	zend_long ul_x, ul_y, lr_x, lr_y;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(ul_x)
		Z_PARAM_LONG(ul_y)
		Z_PARAM_LONG(lr_x)
		Z_PARAM_LONG(lr_y)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	Ellipse(printer->dc, ul_x, ul_y, lr_x, lr_y);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_draw_line(resource $handle, int $from_x, int $from_y, int $to_x, int $to_y) */
PHP_FUNCTION(printer_draw_line)
{
	zval *zprinter;
	php_printer *printer;
	zend_long from_x, from_y, to_x, to_y;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(from_x)
		Z_PARAM_LONG(from_y)
		Z_PARAM_LONG(to_x)
		Z_PARAM_LONG(to_y)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	MoveToEx(printer->dc, from_x, from_y, NULL);
	LineTo(printer->dc, to_x, to_y);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_draw_chord(resource $handle, int $rec_x, int $rec_y, int $rec_x1, int $rec_y1, int $rad_x, int $rad_y, int $rad_x1, int $rad_y1) */
PHP_FUNCTION(printer_draw_chord)
{
	zval *zprinter;
	php_printer *printer;
	zend_long rec_x, rec_y, rec_x1, rec_y1, rad_x, rad_y, rad_x1, rad_y1;

	ZEND_PARSE_PARAMETERS_START(9, 9)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(rec_x)
		Z_PARAM_LONG(rec_y)
		Z_PARAM_LONG(rec_x1)
		Z_PARAM_LONG(rec_y1)
		Z_PARAM_LONG(rad_x)
		Z_PARAM_LONG(rad_y)
		Z_PARAM_LONG(rad_x1)
		Z_PARAM_LONG(rad_y1)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	Chord(printer->dc, rec_x, rec_y, rec_x1, rec_y1, rad_x, rad_y, rad_x1, rad_y1);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_draw_pie(resource $handle, int $rec_x, int $rec_y, int $rec_x1, int $rec_y1, int $rad_x, int $rad_y, int $rad_x1, int $rad_y1) */
PHP_FUNCTION(printer_draw_pie)
{
	zval *zprinter;
	php_printer *printer;
	zend_long rec_x, rec_y, rec_x1, rec_y1, rad_x, rad_y, rad_x1, rad_y1;

	ZEND_PARSE_PARAMETERS_START(9, 9)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_LONG(rec_x)
		Z_PARAM_LONG(rec_y)
		Z_PARAM_LONG(rec_x1)
		Z_PARAM_LONG(rec_y1)
		Z_PARAM_LONG(rad_x)
		Z_PARAM_LONG(rad_y)
		Z_PARAM_LONG(rad_x1)
		Z_PARAM_LONG(rad_y1)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	Pie(printer->dc, rec_x, rec_y, rec_x1, rec_y1, rad_x, rad_y, rad_x1, rad_y1);
	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_draw_bmp(resource $handle, string $filename, int $x, int $y [, int $width [, int $height]]) */
PHP_FUNCTION(printer_draw_bmp)
{
	zval *zprinter;
	php_printer *printer;
	char *filename;
	size_t filename_len;
	zend_long x, y;
	zend_long width = 0, height = 0;
	bool use_dimensions = false;

	ZEND_PARSE_PARAMETERS_START(4, 6)
		Z_PARAM_RESOURCE(zprinter)
		Z_PARAM_STRING(filename, filename_len)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	use_dimensions = (ZEND_NUM_ARGS() == 6);

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->dc) {
		php_error_docref(NULL, E_WARNING, "No device context available");
		RETURN_FALSE;
	}

	HBITMAP hbmp = (HBITMAP)LoadImageA(NULL, filename, IMAGE_BITMAP, 0, 0,
		LR_CREATEDIBSECTION | LR_LOADFROMFILE);

	if (!hbmp) {
		php_error_docref(NULL, E_WARNING, "Failed to load bitmap '%s'", filename);
		RETURN_FALSE;
	}

	BITMAP bmp_info;
	if (!GetObject(hbmp, sizeof(BITMAP), &bmp_info)) {
		DeleteObject(hbmp);
		php_error_docref(NULL, E_WARNING, "Failed to get bitmap information");
		RETURN_FALSE;
	}

	HDC memdc = CreateCompatibleDC(printer->dc);
	if (!memdc) {
		DeleteObject(hbmp);
		RETURN_FALSE;
	}

	HGDIOBJ old_bmp = SelectObject(memdc, hbmp);

	BOOL result;
	if (use_dimensions && width > 0 && height > 0) {
		result = StretchBlt(printer->dc, x, y, width, height, memdc, 0, 0,
			bmp_info.bmWidth, bmp_info.bmHeight, SRCCOPY);
	} else {
		result = BitBlt(printer->dc, x, y, bmp_info.bmWidth, bmp_info.bmHeight,
			memdc, 0, 0, SRCCOPY);
	}

	SelectObject(memdc, old_bmp);
	DeleteDC(memdc);
	DeleteObject(hbmp);

	if (!result) {
		php_error_docref(NULL, E_WARNING, "Failed to draw bitmap");
		RETURN_FALSE;
	}

	RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool printer_abort(resource $handle) */
PHP_FUNCTION(printer_abort)
{
	zval *zprinter;
	php_printer *printer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_RESOURCE(zprinter)
	ZEND_PARSE_PARAMETERS_END();

	if ((printer = (php_printer *)zend_fetch_resource(Z_RES_P(zprinter),
		le_printer_name, PRINTER_G(le_printer))) == NULL) {
		RETURN_FALSE;
	}

	if (!printer->handle) {
		php_error_docref(NULL, E_WARNING, "No printer handle available");
		RETURN_FALSE;
	}

	AbortPrinter(printer->handle);
	RETURN_TRUE;
}
/* }}} */

#else
/* Non-Windows stubs for GDI functions */
PHP_FUNCTION(printer_create_dc) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_delete_dc) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_start_doc) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_end_doc) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_start_page) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_end_page) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_create_pen) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_delete_pen) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_select_pen) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_create_brush) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_delete_brush) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_select_brush) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_create_font) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_delete_font) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_select_font) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_logical_fontheight) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_LONG(0); }
PHP_FUNCTION(printer_draw_roundrect) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_draw_rectangle) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_draw_text) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_draw_elipse) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_draw_line) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_draw_chord) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_draw_pie) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_draw_bmp) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
PHP_FUNCTION(printer_abort) { php_error_docref(NULL, E_WARNING, "Function not supported on this platform"); RETURN_FALSE; }
#endif

/*
 * Local variables:
 * tab-width: 4
 * c-basic-offset: 4
 * End:
 * vim600: noet sw=4 ts=4 fdm=marker
 * vim<600: noet sw=4 ts=4
 */
