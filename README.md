# php_printer

Cross-platform PHP printer extension for Windows and Linux systems.

## Platform Support

### Windows
- Pre-built php_printer.dll library for Windows builds of PHP
- Currently supports PHP 5.6.35
- Uses Windows printing API (Winspool)

### Linux
- **NEW:** CUPS (Common UNIX Printing System) support added
- Build from source for PHP 5.6+ and PHP 7+
- Uses CUPS API for native Linux printing

## Features

### Common Features (Both Platforms)
- Open/close printer connections
- List available printers
- Submit print jobs
- Set printer options (copies, orientation, paper format, etc.)
- Get printer configuration

### Windows-Specific Features
- Device context (DC) manipulation
- Direct graphics rendering (pens, brushes, fonts)
- Advanced drawing functions (rectangles, lines, ellipses, etc.)
- Bitmap printing

### Linux/CUPS Features
- Native CUPS integration
- Support for all CUPS-configured printers
- IPP (Internet Printing Protocol) support
- Network printer support

## Installation

### Linux Installation (CUPS)

#### Prerequisites

First, install CUPS development files:

```bash
# Debian/Ubuntu
sudo apt-get install libcups2-dev php-dev

# RedHat/CentOS/Fedora
sudo yum install cups-devel php-devel

# Arch Linux
sudo pacman -S cups libcups php
```

#### Building from Source

1. Clone or download this repository:
```bash
git clone https://github.com/mikaelosterberg/php_printer.git
cd php_printer
```

2. Run phpize and configure:
```bash
phpize
./configure --with-printer
```

3. Build the extension:
```bash
make
```

4. Install the extension:
```bash
sudo make install
```

5. Enable the extension in php.ini:
```bash
echo "extension=printer.so" | sudo tee -a /etc/php/$(php -r 'echo PHP_MAJOR_VERSION.".".PHP_MINOR_VERSION;')/cli/php.ini
```

Or add this line to your php.ini file:
```ini
extension=printer.so
```

6. Verify installation:
```bash
php -m | grep printer
```

#### Quick Start (Linux/CUPS)

```php
<?php
// List all available printers
$printers = printer_list(PRINTER_ENUM_LOCAL);
foreach ($printers as $printer) {
    echo $printer['NAME'] . "\n";
}

// Open default printer
$handle = printer_open();

// Set options
printer_set_option($handle, PRINTER_TITLE, "My Document");
printer_set_option($handle, PRINTER_COPIES, 1);

// Print simple text
$content = "Hello from PHP!\n";
printer_write($handle, $content);

// Close connection
printer_close($handle);
?>
```

See `examples/cups_example.php` for more detailed usage examples.

### Windows Installation

Download the appropriate DLL for your PHP version from the releases section.

Currently pre-built for PHP 5.6.35 (32-bit):
- `php_printer - php 5.6.35_nts 32bit.zip` (Non-thread-safe)
- `php_printer - php 5.6.35_ts 32bit.zip` (Thread-safe)

1. Extract the DLL file to your PHP extensions directory
2. Add `extension=php_printer.dll` to your php.ini
3. Restart your web server

Build guide: https://community.apachefriends.org/viewtopic.php?f=16&t=70797

## Configuration

### php.ini Settings

```ini
; Default printer name (optional)
printer.default_printer = ""
```

If not set, the system default printer will be used.

## API Reference

### Common Functions

#### printer_open([string $printername])
Open a connection to a printer. Returns a printer resource handle.

#### printer_close(resource $handle)
Close the printer connection.

#### printer_write(resource $handle, string $content)
Write raw data directly to the printer.

#### printer_list(int $enumtype)
List available printers. Returns an array of printer information.

#### printer_set_option(resource $handle, int $option, mixed $value)
Set printer options. Available options:
- `PRINTER_COPIES` - Number of copies
- `PRINTER_TITLE` - Document title
- `PRINTER_ORIENTATION` - Portrait/Landscape
- `PRINTER_PAPER_FORMAT` - Paper size (A4, Letter, etc.)
- `PRINTER_MODE` - Data type/mode

#### printer_get_option(resource $handle, int $option)
Get current printer option value.

#### printer_start_doc(resource $handle [, string $title])
Start a new print document.

#### printer_end_doc(resource $handle)
End the document and submit to printer.

#### printer_start_page(resource $handle)
Start a new page.

#### printer_end_page(resource $handle)
End the current page.

#### printer_abort(resource $handle)
Abort the current print job.

### Windows-Only Functions

See source code documentation for Windows-specific drawing functions:
- `printer_create_dc()`, `printer_delete_dc()`
- `printer_create_pen()`, `printer_select_pen()`, etc.
- `printer_draw_*()` functions for graphics

## Troubleshooting

### Linux/CUPS

**Problem:** "cups-config not found"
```bash
# Install CUPS development files
sudo apt-get install libcups2-dev  # Debian/Ubuntu
```

**Problem:** "couldn't connect to the printer"
```bash
# Check if CUPS is running
sudo systemctl status cups

# List configured printers
lpstat -p -d

# Test with command line
lp -d printer_name testfile.txt
```

**Problem:** Permission denied
```bash
# Add user to lp group
sudo usermod -a -G lp $USER
```

## Development Status

- ✅ Windows support (PHP 5.6)
- ✅ Linux CUPS support (PHP 5.6+)
- ⏳ PHP 7+ Windows support (community contributions welcome)
- ⏳ PHP 8+ support (in progress)

## Contributing

Contributions are welcome! Areas where help is needed:
- PHP 7+ / PHP 8+ compatibility
- Windows builds for newer PHP versions
- Additional CUPS features
- PostScript/PDF generation support
- Unit tests

## License

This extension is subject to version 2.02 of the PHP license.

## Disclaimer

Use these libraries at your own risk. No warranties or guarantees are provided, but the code has been tested in production environments.

## Credits

- Original Authors: Frank M. Kromann, Daniel Beulshausen
- Contributors: Philippe MAES
- CUPS support: Added for Linux compatibility
