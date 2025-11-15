<?php
/**
 * Advanced Printing Example (Windows only)
 *
 * This example demonstrates advanced printing features with device context,
 * fonts, pens, brushes, and drawing functions.
 *
 * Note: These features are only available on Windows.
 */

// Check if we're on Windows
if (!function_exists('printer_create_dc') ||
    (printer_create_dc($printer = printer_open()) === false)) {
    die("This example requires Windows GDI functionality\n");
}

// Open printer
$printer = printer_open();
if (!$printer) {
    die("Failed to open printer\n");
}

echo "Setting up advanced printing job...\n";

// Set printer options
printer_set_option($printer, PRINTER_TITLE, "Advanced PHP Print Job");
printer_set_option($printer, PRINTER_ORIENTATION, PRINTER_ORIENTATION_PORTRAIT);
printer_set_option($printer, PRINTER_PAPER_FORMAT, PRINTER_FORMAT_A4);

// Create device context
if (!printer_create_dc($printer)) {
    printer_close($printer);
    die("Failed to create device context\n");
}

// Create drawing objects
$pen = printer_create_pen(PRINTER_PEN_SOLID, 2, "000000");
$brush = printer_create_brush(PRINTER_BRUSH_SOLID, "0000FF");
$font = printer_create_font("Arial",
    printer_logical_fontheight($printer, 14),
    0, PRINTER_FW_NORMAL, false, false, false, 0);

// Start the document
printer_start_doc($printer, "Advanced Drawing Example");
printer_start_page($printer);

// Select objects into DC
printer_select_pen($printer, $pen);
printer_select_brush($printer, $brush);
printer_select_font($printer, $font);

// Set text color and background
printer_set_option($printer, PRINTER_TEXT_COLOR, "FF0000");
printer_set_option($printer, PRINTER_BACKGROUND_COLOR, "FFFFFF");

// Draw shapes and text
printer_draw_text($printer, "Advanced PHP Printer Extension", 100, 100);
printer_draw_rectangle($printer, 100, 150, 400, 250);
printer_draw_elipse($printer, 100, 300, 400, 450);
printer_draw_line($printer, 100, 500, 400, 500);
printer_draw_roundrect($printer, 100, 550, 400, 650, 20, 20);

// Create a larger font for title
$title_font = printer_create_font("Times New Roman",
    printer_logical_fontheight($printer, 24),
    0, PRINTER_FW_BOLD, false, true, false, 0);

printer_select_font($printer, $title_font);
printer_draw_text($printer, "Demonstration of Drawing Functions", 100, 700);

// End the page and document
printer_end_page($printer);
printer_end_doc($printer);

// Clean up
printer_delete_font($title_font);
printer_delete_font($font);
printer_delete_brush($brush);
printer_delete_pen($pen);
printer_delete_dc($printer);
printer_close($printer);

echo "Advanced print job completed successfully!\n";
?>
