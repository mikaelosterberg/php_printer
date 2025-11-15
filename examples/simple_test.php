#!/usr/bin/env php
<?php
/**
 * Simple test script for CUPS printer extension
 *
 * Usage: php simple_test.php [printer_name]
 */

// Check if extension is loaded
if (!extension_loaded('printer')) {
    die("Error: printer extension is not loaded.\n" .
        "Please install and enable the extension in php.ini\n");
}

echo "PHP Printer Extension - CUPS Test\n";
echo "==================================\n\n";

// Get printer name from command line or use default
$printer_name = isset($argv[1]) ? $argv[1] : null;

try {
    // List available printers
    echo "Available printers:\n";
    $printers = printer_list(PRINTER_ENUM_LOCAL);

    if (empty($printers)) {
        die("No printers found. Please configure printers in CUPS.\n");
    }

    foreach ($printers as $idx => $printer) {
        $default = isset($printer['IS_DEFAULT']) && $printer['IS_DEFAULT'] ? " [DEFAULT]" : "";
        echo sprintf("  %d. %s%s\n", $idx + 1, $printer['NAME'], $default);
    }
    echo "\n";

    // Open printer
    echo "Opening printer connection...\n";
    if ($printer_name) {
        echo "  Using specified printer: $printer_name\n";
        $handle = printer_open($printer_name);
    } else {
        echo "  Using default printer\n";
        $handle = printer_open();
    }

    if (!$handle) {
        die("Failed to open printer!\n");
    }

    // Get printer info
    $name = printer_get_option($handle, PRINTER_DEVICENAME);
    echo "  Connected to: $name\n\n";

    // Set options
    echo "Setting print options...\n";
    printer_set_option($handle, PRINTER_TITLE, "PHP Printer Test");
    printer_set_option($handle, PRINTER_COPIES, 1);
    printer_set_option($handle, PRINTER_ORIENTATION, PRINTER_ORIENTATION_PORTRAIT);
    printer_set_option($handle, PRINTER_PAPER_FORMAT, PRINTER_FORMAT_A4);

    // Create test document
    echo "Creating test document...\n";
    $content = str_repeat("=", 60) . "\n";
    $content .= "PHP PRINTER EXTENSION - TEST DOCUMENT\n";
    $content .= str_repeat("=", 60) . "\n\n";
    $content .= "This is a test print from the PHP printer extension.\n\n";
    $content .= "Printer: $name\n";
    $content .= "Date: " . date('Y-m-d H:i:s') . "\n";
    $content .= "PHP Version: " . PHP_VERSION . "\n\n";
    $content .= "If you can read this, the CUPS integration is working!\n\n";
    $content .= str_repeat("=", 60) . "\n";

    // Print the document
    echo "Submitting print job...\n";
    if (printer_write($handle, $content)) {
        echo "✓ Print job submitted successfully!\n";
    } else {
        echo "✗ Failed to submit print job\n";
    }

    // Close printer
    printer_close($handle);
    echo "\nTest completed!\n";

} catch (Exception $e) {
    echo "Error: " . $e->getMessage() . "\n";
    exit(1);
}
?>
