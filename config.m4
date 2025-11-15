dnl config.m4 for extension printer
dnl PHP Printer extension for Unix/Linux systems with CUPS support

PHP_ARG_WITH([printer],
  [for printer support],
  [AS_HELP_STRING([--with-printer],
    [Include printer support (requires CUPS on Unix/Linux)])])

if test "$PHP_PRINTER" != "no"; then
  dnl Check for CUPS library on Unix/Linux systems
  AC_MSG_CHECKING([for CUPS library])

  dnl Search for CUPS in common locations
  for i in /usr /usr/local /opt/cups $PHP_PRINTER; do
    if test -f "$i/include/cups/cups.h"; then
      CUPS_DIR=$i
      AC_MSG_RESULT([found in $i])
      break
    fi
  done

  if test -z "$CUPS_DIR"; then
    AC_MSG_ERROR([CUPS library not found. Please install CUPS development files (libcups2-dev on Debian/Ubuntu, cups-devel on RedHat/CentOS)])
  fi

  dnl Add CUPS include and library paths
  PHP_ADD_INCLUDE($CUPS_DIR/include)
  PHP_ADD_LIBRARY_WITH_PATH(cups, $CUPS_DIR/lib, PRINTER_SHARED_LIBADD)

  dnl Check for required CUPS functions
  PHP_CHECK_LIBRARY(cups, cupsGetDests,
  [
    AC_DEFINE(HAVE_CUPS, 1, [Whether you have CUPS support])
  ], [
    AC_MSG_ERROR([CUPS library is too old. Please upgrade to CUPS 1.2 or later])
  ], [
    -L$CUPS_DIR/lib
  ])

  dnl Define the extension
  AC_DEFINE(HAVE_PRINTER, 1, [Whether you have printer support])

  PHP_NEW_EXTENSION(printer, printer.c printer_arginfo.c, $ext_shared)
  PHP_SUBST(PRINTER_SHARED_LIBADD)
fi
