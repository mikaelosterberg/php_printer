# PHP Printer Extension for PHP 8.4+

A cross-platform PHP extension for printer support, compatible with PHP 8.4 and later versions. This extension provides comprehensive printing functionality on both **Windows** (using GDI) and **Unix/Linux** systems (using CUPS).

## Features

- **Cross-Platform Support**: Works on Windows (GDI), Linux, Unix, and macOS (CUPS)
- **PHP 8.4+ Compatible**: Fully refactored to use modern PHP 8.4+ APIs
- **Simple Printing**: Direct RAW printing to any printer
- **Advanced Graphics** (Windows only): Device Context (DC), pens, brushes, fonts, and drawing functions
- **Printer Enumeration**: List all available printers on the system
- **Flexible Options**: Configure copies, orientation, paper format, and more

## Version Information

- **Current Version**: 1.0.0
- **PHP Requirement**: PHP 8.4 or later
- **License**: PHP License 3.01

## Platform Support

### Windows
- Full support for all functions
- GDI-based graphics and drawing functions
- Device Context (DC) support for advanced printing
- Comprehensive printer configuration options

### Linux/Unix/macOS (CUPS)
- Basic printing functions (printer_open, printer_close, printer_write, printer_list)
- CUPS-based printer management
- Option configuration through CUPS
- Drawing functions (DC, pens, brushes, fonts) are not supported on CUPS

## Installation

### Prerequisites

#### Windows
- PHP 8.4 development files
- Microsoft Visual C++ Build Tools
- Windows SDK

#### Linux/Unix/macOS
- PHP 8.4 development files (`php-dev` or `php-devel` package)
- CUPS development files (`libcups2-dev` on Debian/Ubuntu, `cups-devel` on RHEL/CentOS)
- Standard build tools (`gcc`, `make`, `autoconf`)

### Building from Source

#### On Linux/Unix/macOS:

```bash
# Install prerequisites (Ubuntu/Debian)
sudo apt-get install php-dev libcups2-dev build-essential

# Install prerequisites (RHEL/CentOS/Fedora)
sudo dnf install php-devel cups-devel gcc make autoconf

# Build the extension
phpize
./configure --with-printer
make
make test
sudo make install
```

#### On Windows:

```cmd
rem Set up PHP SDK and build environment first
rem See: https://wiki.php.net/internals/windows/stepbystepbuild_sdk_2

phpize
configure --with-printer
nmake
nmake test
nmake install
```

### Enabling the Extension

Add to your `php.ini`:

```ini
extension=printer

; Optional: Set default printer
printer.default_printer="Your Printer Name"
```

Verify installation:

```bash
php -m | grep printer
php --ri printer
```

## Usage Examples

### Basic Printing

```php
<?php
// Open the default printer
$printer = printer_open();
if (!$printer) {
    die("Failed to open printer\n");
}

// Set options
printer_set_option($printer, PRINTER_COPIES, 1);
printer_set_option($printer, PRINTER_TITLE, "My Document");

// Print text
$content = "Hello, World!\n";
$content .= "This is a test print job.\n";

printer_write($printer, $content);

// Close printer
printer_close($printer);
?>
```

### List Available Printers

```php
<?php
// Get list of all local printers
$printers = printer_list(PRINTER_ENUM_LOCAL);

foreach ($printers as $printer) {
    echo "Printer: " . $printer['NAME'] . "\n";
    if (isset($printer['LOCATION'])) {
        echo "  Location: " . $printer['LOCATION'] . "\n";
    }
}
?>
```

### Advanced Printing (Windows Only)

```php
<?php
// Open printer and create device context
$printer = printer_open();
printer_create_dc($printer);

// Create drawing objects
$pen = printer_create_pen(PRINTER_PEN_SOLID, 2, "000000");
$brush = printer_create_brush(PRINTER_BRUSH_SOLID, "0000FF");
$font = printer_create_font("Arial",
    printer_logical_fontheight($printer, 14),
    0, PRINTER_FW_NORMAL, false, false, false, 0);

// Start document
printer_start_doc($printer, "Drawing Example");
printer_start_page($printer);

// Select objects and draw
printer_select_pen($printer, $pen);
printer_select_brush($printer, $brush);
printer_select_font($printer, $font);

printer_draw_text($printer, "Hello from PHP!", 100, 100);
printer_draw_rectangle($printer, 100, 150, 400, 250);
printer_draw_elipse($printer, 100, 300, 400, 450);

// End document
printer_end_page($printer);
printer_end_doc($printer);

// Cleanup
printer_delete_font($font);
printer_delete_brush($brush);
printer_delete_pen($pen);
printer_delete_dc($printer);
printer_close($printer);
?>
```

## API Reference

### Core Functions

#### `printer_open(?string $printername = null): resource|false`
Opens a connection to the specified printer. Returns a printer handle or `false` on failure.

#### `printer_close(resource $handle): bool`
Closes the printer connection.

#### `printer_write(resource $handle, string $content): bool`
Writes raw data directly to the printer.

#### `printer_list(int $enumtype, ?string $name = null, int $level = 1): array|false`
Returns an array of available printers.

#### `printer_set_option(resource $handle, int $option, mixed $value): bool`
Sets a printer option (copies, orientation, paper size, etc.).

#### `printer_get_option(resource $handle, int $option): mixed`
Gets a printer option value.

### Device Context Functions (Windows Only)

#### `printer_create_dc(resource $handle): bool`
Creates a device context for graphics operations.

#### `printer_delete_dc(resource $handle): bool`
Deletes the device context.

#### `printer_start_doc(resource $handle, ?string $docname = null): bool`
Starts a new document.

#### `printer_end_doc(resource $handle): bool`
Ends the current document.

#### `printer_start_page(resource $handle): bool`
Starts a new page.

#### `printer_end_page(resource $handle): bool`
Ends the current page.

### Drawing Functions (Windows Only)

- `printer_create_pen(int $style, int $width, string $color)`
- `printer_create_brush(int $style, string $color)`
- `printer_create_font(string $face, int $height, int $width, int $weight, bool $italic, bool $underline, bool $strikeout, int $orientation)`
- `printer_draw_text(resource $handle, string $text, int $x, int $y)`
- `printer_draw_line(resource $handle, int $from_x, int $from_y, int $to_x, int $to_y)`
- `printer_draw_rectangle(resource $handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y)`
- `printer_draw_elipse(resource $handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y)`
- `printer_draw_roundrect(resource $handle, int $ul_x, int $ul_y, int $lr_x, int $lr_y, int $width, int $height)`
- `printer_draw_chord(resource $handle, ...)`
- `printer_draw_pie(resource $handle, ...)`
- `printer_draw_bmp(resource $handle, string $filename, int $x, int $y, ?int $width = null, ?int $height = null)`

### Constants

#### Printer Options
- `PRINTER_COPIES` - Number of copies
- `PRINTER_MODE` - Print mode/datatype
- `PRINTER_TITLE` - Document title
- `PRINTER_ORIENTATION` - Page orientation
- `PRINTER_PAPER_FORMAT` - Paper format
- `PRINTER_RESOLUTION_X` - Horizontal resolution
- `PRINTER_RESOLUTION_Y` - Vertical resolution

#### Paper Formats
- `PRINTER_FORMAT_A4`, `PRINTER_FORMAT_A5`, `PRINTER_FORMAT_LETTER`, `PRINTER_FORMAT_LEGAL`, etc.

#### Orientations
- `PRINTER_ORIENTATION_PORTRAIT`
- `PRINTER_ORIENTATION_LANDSCAPE`

#### Pen Styles (Windows)
- `PRINTER_PEN_SOLID`, `PRINTER_PEN_DASH`, `PRINTER_PEN_DOT`, etc.

#### Brush Styles (Windows)
- `PRINTER_BRUSH_SOLID`, `PRINTER_BRUSH_CUSTOM`, etc.

#### Font Weights (Windows)
- `PRINTER_FW_NORMAL`, `PRINTER_FW_BOLD`, `PRINTER_FW_LIGHT`, etc.

## Testing

Run the test suite:

```bash
make test
# or
php run-tests.php tests/
```

## Examples

See the `examples/` directory for complete working examples:
- `simple_print.php` - Basic printing example
- `list_printers.php` - Enumerate printers
- `advanced_printing.php` - Advanced graphics (Windows only)

## Documentation References

### Windows Printing API
- [Microsoft Print Spooler API](https://learn.microsoft.com/en-us/windows/win32/printdocs/printing-and-print-spooler-functions)
- [GDI Functions](https://learn.microsoft.com/en-us/windows/win32/gdi/windows-gdi)
- [Device Contexts](https://learn.microsoft.com/en-us/windows/win32/gdi/device-contexts)

### CUPS Printing API
- [CUPS Programming Manual](https://openprinting.github.io/cups/doc/cupspm.html)
- [CUPS API Reference](https://www.cups.org/doc/api-cups.html)
- [Common UNIX Printing System](https://www.cups.org/)

## Contributing

Contributions are welcome! Please ensure:
- Code follows PHP extension coding standards
- All functions are properly documented
- Tests are included for new features
- Cross-platform compatibility is maintained

## Credits

### Original Authors
- Frank M. Kromann <frank@kromann.info>
- Daniel Beulshausen <daniel@php4win.de>
- Philippe MAES <luckyluke@dlfp.org>

### PHP 8.4+ Refactoring
- Refactored for PHP 8.4+ compatibility with modern Zend API
- Added CUPS support for Linux/Unix/macOS
- Enhanced error handling and memory management
- Comprehensive documentation and examples

## License

This source file is subject to version 3.01 of the PHP license, that is bundled with this package in the file LICENSE, and is available through the world-wide-web at: https://www.php.net/license/3_01.txt

## Changelog

### Version 1.0.0 (2024)
- Complete refactor for PHP 8.4+ compatibility
- Added CUPS support for Linux/Unix/macOS
- Modern PHP 8.4 Zend API implementation
- Cross-platform printer enumeration
- Improved error handling and memory management
- Comprehensive test suite and examples
- Updated documentation

### Previous Versions
- Original Windows-only implementation for PHP 4/5.6

## Support

For issues, questions, or contributions, please visit:
- GitHub Issues: [Project Repository](https://github.com/Yarli/php_printer)
- PHP Manual: [Printer Extension](https://www.php.net/manual/en/extensions.php)

## See Also

- [PHP Manual - Extensions](https://www.php.net/manual/en/extensions.php)
- [PHP Internals Book](https://www.phpinternalsbook.com/)
- [CUPS Documentation](https://www.cups.org/documentation.html)
