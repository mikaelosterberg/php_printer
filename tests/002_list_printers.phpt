--TEST--
Test printer_list function
--SKIPIF--
<?php if (!extension_loaded("printer")) print "skip"; ?>
--FILE--
<?php
$printers = printer_list(PRINTER_ENUM_LOCAL);
var_dump(is_array($printers));
echo "Printer list function works\n";
?>
--EXPECT--
bool(true)
Printer list function works
