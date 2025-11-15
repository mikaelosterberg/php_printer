<?php
/**
 * List Available Printers Example
 *
 * This example demonstrates how to enumerate available printers
 */

echo "Available Printers:\n";
echo str_repeat("=", 60) . "\n\n";

// On Windows, you can use different enum types
// On Linux/CUPS, this lists all available CUPS destinations
$printers = printer_list(PRINTER_ENUM_LOCAL);

if (!$printers || empty($printers)) {
    echo "No printers found.\n";
    exit(1);
}

foreach ($printers as $index => $printer) {
    echo "Printer #" . ($index + 1) . ":\n";
    foreach ($printer as $key => $value) {
        if (is_bool($value)) {
            $value = $value ? 'Yes' : 'No';
        }
        echo "  $key: $value\n";
    }
    echo "\n";
}

echo "Total printers found: " . count($printers) . "\n";
?>
