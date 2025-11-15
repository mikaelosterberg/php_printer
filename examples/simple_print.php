<?php
/**
 * Simple PHP Printer Example
 *
 * This example demonstrates basic printing functionality
 * Works on both Windows and Linux/Unix with CUPS
 */

// Open the default printer (or specify a printer name)
$printer = printer_open();
if (!$printer) {
    die("Failed to open printer\n");
}

echo "Printer opened successfully\n";

// Set some options
printer_set_option($printer, PRINTER_COPIES, 1);
printer_set_option($printer, PRINTER_TITLE, "PHP Test Document");
printer_set_option($printer, PRINTER_ORIENTATION, PRINTER_ORIENTATION_PORTRAIT);

echo "Printer options set\n";

// Print some text directly
$content = "Hello from PHP Printer Extension!\n";
$content .= "This is a test document.\n";
$content .= "PHP Version: " . PHP_VERSION . "\n";
$content .= "Date: " . date('Y-m-d H:i:s') . "\n";

if (printer_write($printer, $content)) {
    echo "Document printed successfully\n";
} else {
    echo "Failed to print document\n";
}

// Close the printer
printer_close($printer);
echo "Printer closed\n";
?>
