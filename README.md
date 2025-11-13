# php_printer
php_printer extension for Windows builds of PHP

## PHP 8.4 Support

This extension has been **upgraded to support PHP 8.4**! The source code has been completely modernized to use the latest Zend Engine API.

### What's Changed

The extension source has been updated from PHP 5.6 to PHP 8.4 with the following improvements:

- ✅ Modern argument parsing with `zend_parse_parameters()`
- ✅ Updated zval handling (no more double pointers)
- ✅ PHP 8.x resource management API
- ✅ Removed deprecated TSRMLS macros
- ✅ Modern string and array handling
- ✅ Full argument info declarations for better reflection support
- ✅ Updated for PHP 8.4 compatibility

### Building the Extension

To build this extension for PHP 8.4 on Windows, you'll need:
- PHP 8.4 development files
- Visual Studio or compatible C compiler
- Windows SDK

The source code is located in: `src/vc11/x86/php-5.6.35-src/ext/printer/`

### Legacy Versions

The repository still contains the original PHP 5.6.35 binaries for those who need them:
- `php_printer - php 5.6.35_nts 32bit.zip`
- `php_printer - php 5.6.35_ts 32bit.zip`

## Disclaimer

Use these at your own risk. No warranties or guarantees are provided that these are bug free, but they have been tested in development environments.
