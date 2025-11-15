--TEST--
Check if printer extension is loaded
--SKIPIF--
<?php if (!extension_loaded("printer")) print "skip"; ?>
--FILE--
<?php
echo "printer extension is loaded\n";
var_dump(extension_loaded('printer'));
?>
--EXPECT--
printer extension is loaded
bool(true)
