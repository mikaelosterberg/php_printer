--TEST--
Test printer constants are defined
--SKIPIF--
<?php if (!extension_loaded("printer")) print "skip"; ?>
--FILE--
<?php
$constants = [
    'PRINTER_COPIES',
    'PRINTER_MODE',
    'PRINTER_TITLE',
    'PRINTER_ORIENTATION',
    'PRINTER_RESOLUTION_Y',
    'PRINTER_RESOLUTION_X',
    'PRINTER_PAPER_FORMAT',
    'PRINTER_FORMAT_A4',
    'PRINTER_FORMAT_LETTER',
    'PRINTER_ORIENTATION_PORTRAIT',
    'PRINTER_ORIENTATION_LANDSCAPE'
];

$all_defined = true;
foreach ($constants as $const) {
    if (!defined($const)) {
        echo "$const is not defined\n";
        $all_defined = false;
    }
}

if ($all_defined) {
    echo "All printer constants are defined\n";
}
?>
--EXPECT--
All printer constants are defined
