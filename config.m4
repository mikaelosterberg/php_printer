dnl config.m4 for extension printer

PHP_ARG_WITH(printer, for printer support,
[  --with-printer          Include printer support])

if test "$PHP_PRINTER" != "no"; then
  dnl Check for CUPS on Linux/Unix systems
  if test "$PHP_WIN32" = "no"; then
    AC_MSG_CHECKING([for CUPS library])

    dnl Try to find cups-config
    AC_PATH_PROG(CUPS_CONFIG, cups-config, no)

    if test "$CUPS_CONFIG" = "no"; then
      AC_MSG_ERROR([cups-config not found. Please install CUPS development files (libcups2-dev on Debian/Ubuntu)])
    fi

    dnl Get CUPS compilation flags
    CUPS_CFLAGS=`$CUPS_CONFIG --cflags`
    CUPS_LIBS=`$CUPS_CONFIG --libs`

    AC_MSG_RESULT([found])

    PHP_EVAL_LIBLINE($CUPS_LIBS, PRINTER_SHARED_LIBADD)
    PHP_EVAL_INCLINE($CUPS_CFLAGS)

    AC_DEFINE(HAVE_PRINTER, 1, [Whether you have printer support])
    AC_DEFINE(HAVE_CUPS, 1, [Whether you have CUPS support])
  else
    dnl Windows support
    AC_DEFINE(HAVE_PRINTER, 1, [Whether you have printer support])
  fi

  PHP_NEW_EXTENSION(printer, printer.c, $ext_shared)
  PHP_SUBST(PRINTER_SHARED_LIBADD)
fi
