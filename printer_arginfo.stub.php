<?php

/** @generate-function-entries */

/**
 * Open a connection to a printer
 *
 * @param string|null $printername The name of the printer to open (null for default)
 * @return resource|false Returns a printer handle or false on failure
 */
function printer_open(?string $printername = null) {}

/**
 * Close the printer connection
 *
 * @param resource $handle The printer handle
 * @return bool Returns true on success or false on failure
 */
function printer_close($handle): bool {}

/**
 * Write data directly to the printer
 *
 * @param resource $handle The printer handle
 * @param string $content The content to write
 * @return bool Returns true on success or false on failure
 */
function printer_write($handle, string $content): bool {}

/**
 * List available printers
 *
 * @param int $enumtype The type of printers to enumerate
 * @param string|null $name Optional server name
 * @param int $level Information level (1, 2, 4, or 5)
 * @return array|false Array of printer information or false on failure
 */
function printer_list(int $enumtype, ?string $name = null, int $level = 1): array|false {}

/**
 * Set a printer option
 *
 * @param resource $handle The printer handle
 * @param int $option The option to set
 * @param mixed $value The value to set
 * @return bool Returns true on success or false on failure
 */
function printer_set_option($handle, int $option, mixed $value): bool {}

/**
 * Get a printer option
 *
 * @param resource $handle The printer handle
 * @param int $option The option to get
 * @return mixed The option value or false on failure
 */
function printer_get_option($handle, int $option): mixed {}

/**
 * Create a device context
 *
 * @param resource $handle The printer handle
 * @return bool Returns true on success or false on failure
 */
function printer_create_dc($handle): bool {}

/**
 * Delete a device context
 *
 * @param resource $handle The printer handle
 * @return bool Returns true on success or false on failure
 */
function printer_delete_dc($handle): bool {}

/**
 * Start a new document
 *
 * @param resource $handle The printer handle
 * @param string|null $docname Optional document name
 * @return bool Returns true on success or false on failure
 */
function printer_start_doc($handle, ?string $docname = null): bool {}

/**
 * End the current document
 *
 * @param resource $handle The printer handle
 * @return bool Returns true on success or false on failure
 */
function printer_end_doc($handle): bool {}

/**
 * Start a new page
 *
 * @param resource $handle The printer handle
 * @return bool Returns true on success or false on failure
 */
function printer_start_page($handle): bool {}

/**
 * End the current page
 *
 * @param resource $handle The printer handle
 * @return bool Returns true on success or false on failure
 */
function printer_end_page($handle): bool {}

/**
 * Create a pen
 *
 * @param int $style Pen style
 * @param int $width Pen width
 * @param string $color Color in hexadecimal format (RRGGBB)
 * @return resource|false Pen handle or false on failure
 */
function printer_create_pen(int $style, int $width, string $color) {}

/**
 * Delete a pen
 *
 * @param resource $pen The pen handle
 * @return bool Returns true on success
 */
function printer_delete_pen($pen): bool {}

/**
 * Select a pen into the device context
 *
 * @param resource $handle The printer handle
 * @param resource $pen The pen handle
 * @return bool Returns true on success
 */
function printer_select_pen($handle, $pen): bool {}

/**
 * Create a brush
 *
 * @param int $style Brush style
 * @param string $color Color in hexadecimal format or bitmap path
 * @return resource|false Brush handle or false on failure
 */
function printer_create_brush(int $style, string $color) {}

/**
 * Delete a brush
 *
 * @param resource $brush The brush handle
 * @return bool Returns true on success
 */
function printer_delete_brush($brush): bool {}

/**
 * Select a brush into the device context
 *
 * @param resource $handle The printer handle
 * @param resource $brush The brush handle
 * @return bool Returns true on success
 */
function printer_select_brush($handle, $brush): bool {}

/**
 * Create a font
 *
 * @param string $face Font face name
 * @param int $height Font height
 * @param int $width Font width
 * @param int $weight Font weight
 * @param bool $italic Italic flag
 * @param bool $underline Underline flag
 * @param bool $strikeout Strikeout flag
 * @param int $orientation Font orientation
 * @return resource|false Font handle or false on failure
 */
function printer_create_font(string $face, int $height, int $width, int $weight, bool $italic, bool $underline, bool $strikeout, int $orientation) {}

/**
 * Delete a font
 *
 * @param resource $font The font handle
 * @return bool Returns true on success
 */
function printer_delete_font($font): bool {}

/**
 * Select a font into the device context
 *
 * @param resource $handle The printer handle
 * @param resource $font The font handle
 * @return bool Returns true on success
 */
function printer_select_font($handle, $font): bool {}

/**
 * Get logical font height
 *
 * @param resource $handle The printer handle
 * @param int $height Desired height in points
 * @return int Logical font height in device units
 */
function printer_logical_fontheight($handle, int $height): int {}

/**
 * Draw a rounded rectangle
 *
 * @param resource $handle The printer handle
 * @param int $ul_x Upper-left X coordinate
 * @param int $ul_y Upper-left Y coordinate
 * @param int $lr_x Lower-right X coordinate
 * @param int $lr_y Lower-right Y coordinate
 * @param int $width Corner width
 * @param int $height Corner height
 * @return bool Returns true on success
 */
function printer_draw_roundrect($handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y, int $width, int $height): bool {}

/**
 * Draw a rectangle
 *
 * @param resource $handle The printer handle
 * @param int $ul_x Upper-left X coordinate
 * @param int $ul_y Upper-left Y coordinate
 * @param int $lr_x Lower-right X coordinate
 * @param int $lr_y Lower-right Y coordinate
 * @return bool Returns true on success
 */
function printer_draw_rectangle($handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y): bool {}

/**
 * Draw an ellipse
 *
 * @param resource $handle The printer handle
 * @param int $ul_x Upper-left X coordinate
 * @param int $ul_y Upper-left Y coordinate
 * @param int $lr_x Lower-right X coordinate
 * @param int $lr_y Lower-right Y coordinate
 * @return bool Returns true on success
 */
function printer_draw_elipse($handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y): bool {}

/**
 * Draw text
 *
 * @param resource $handle The printer handle
 * @param string $text Text to draw
 * @param int $x X coordinate
 * @param int $y Y coordinate
 * @return bool Returns true on success
 */
function printer_draw_text($handle, string $text, int $x, int $y): bool {}

/**
 * Draw a line
 *
 * @param resource $handle The printer handle
 * @param int $from_x Starting X coordinate
 * @param int $from_y Starting Y coordinate
 * @param int $to_x Ending X coordinate
 * @param int $to_y Ending Y coordinate
 * @return bool Returns true on success
 */
function printer_draw_line($handle, int $from_x, int $from_y, int $to_x, int $to_y): bool {}

/**
 * Draw a chord
 *
 * @param resource $handle The printer handle
 * @param int $rec_x Rectangle X coordinate
 * @param int $rec_y Rectangle Y coordinate
 * @param int $rec_x1 Rectangle X1 coordinate
 * @param int $rec_y1 Rectangle Y1 coordinate
 * @param int $rad_x Radial X coordinate
 * @param int $rad_y Radial Y coordinate
 * @param int $rad_x1 Radial X1 coordinate
 * @param int $rad_y1 Radial Y1 coordinate
 * @return bool Returns true on success
 */
function printer_draw_chord($handle, int $rec_x, int $rec_y, int $rec_x1, int $rec_y1, int $rad_x, int $rad_y, int $rad_x1, int $rad_y1): bool {}

/**
 * Draw a pie
 *
 * @param resource $handle The printer handle
 * @param int $rec_x Rectangle X coordinate
 * @param int $rec_y Rectangle Y coordinate
 * @param int $rec_x1 Rectangle X1 coordinate
 * @param int $rec_y1 Rectangle Y1 coordinate
 * @param int $rad_x Radial X coordinate
 * @param int $rad_y Radial Y coordinate
 * @param int $rad_x1 Radial X1 coordinate
 * @param int $rad_y1 Radial Y1 coordinate
 * @return bool Returns true on success
 */
function printer_draw_pie($handle, int $rec_x, int $rec_y, int $rec_x1, int $rec_y1, int $rad_x, int $rad_y, int $rad_x1, int $rad_y1): bool {}

/**
 * Draw a bitmap
 *
 * @param resource $handle The printer handle
 * @param string $filename Path to bitmap file
 * @param int $x X coordinate
 * @param int $y Y coordinate
 * @param int|null $width Optional width (scaled)
 * @param int|null $height Optional height (scaled)
 * @return bool Returns true on success or false on failure
 */
function printer_draw_bmp($handle, string $filename, int $x, int $y, ?int $width = null, ?int $height = null): bool {}

/**
 * Abort the current print job
 *
 * @param resource $handle The printer handle
 * @return bool Returns true on success
 */
function printer_abort($handle): bool {}
