# Process this file with autoconf to produce a configure script.
AC_INIT(lxrad_SDL3, 0.7, lcgamboa@yahoo.com)
AC_PREREQ([2.50])
AC_CONFIG_SRCDIR([lib/capplication.cpp])
AC_CONFIG_HEADER([config.h])
#AC_PREFIX_DEFAULT (/usr/local)

# Checks for programs.
AC_PROG_CC()
AC_PROG_CXX()

AC_MSG_CHECKING([whether the compiler targets Emscripten])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[
#ifndef __EMSCRIPTEN__
#error not Emscripten
#endif
]], [[]])],
  [emscripten=yes],
  [emscripten=no])
AC_MSG_RESULT([$emscripten])

if test "x$emscripten" = "xyes"; then
  AC_MSG_NOTICE([Emscripten target detected; using SDL3 and SDL3_ttf ports])
  CFLAGS="-Wall -D_LX_SDL3 -sUSE_SDL=3 -sUSE_SDL_TTF=3"
  LIBS="-lSDL3_ttf -lSDL3"
else
  AC_PATH_PROG([PKG_CONFIG], [pkg-config], [no])
  if test "x$PKG_CONFIG" = "xno"; then
    AC_MSG_ERROR([pkg-config Not Found!])
  fi

  SDL3_PACKAGES="sdl3 sdl3-image sdl3-ttf"
  CFLAGS="-Wall -D_LX_SDL3 `$PKG_CONFIG --cflags $SDL3_PACKAGES`"
  LIBS="`$PKG_CONFIG --libs $SDL3_PACKAGES`"
  if test -z "$LIBS"; then
    AC_MSG_ERROR([SDL3 development files Not Found! Install libsdl3-dev, libsdl3-image-dev and libsdl3-ttf-dev.])
  fi
fi

# Checks for libraries.
AC_CHECK_LIB([SDL3], [SDL_CreateWindow],
cat >>confdefs.h <<_ACEOF
#define HAVE_LIBSDL3 1
_ACEOF
,
AC_MSG_ERROR([SDL3 Not Found!]))

if test "x$emscripten" != "xyes"; then
AC_CHECK_LIB([SDL3_image], [IMG_Load],
cat >>confdefs.h <<_ACEOF
#define HAVE_LIBSDL3_IMAGE 1
_ACEOF
,
AC_MSG_ERROR([SDL3 image Not Found!]))
fi

AC_CHECK_LIB([SDL3_ttf], [TTF_Init],
cat >>confdefs.h <<_ACEOF
#define HAVE_LIBSDL3_TTF 1
_ACEOF
,
AC_MSG_ERROR([SDL3 ttf Not Found!]))

if test "x$emscripten" = "xyes"; then
  AC_MSG_NOTICE([Skipping SDL3_image, minizip, pthread and OpenAL checks for Emscripten])
else
AC_CHECK_LIB([minizip], [zipOpen],
cat >>confdefs.h <<_ACEOF
#define HAVE_LIBMINIZIP 1
_ACEOF
LIBS=" -lminizip $LIBS",
AC_MSG_ERROR([minizip Not Found!]))

AC_CHECK_LIB([pthread], [pthread_create],
cat >>confdefs.h <<_ACEOF
#define HAVE_LIBPTHREAD 1
_ACEOF
LIBS="-lpthread $LIBS"
CFLAGS="$CFLAGS -D_REENTRANT",
AC_MSG_WARN([libpthread Not Found!]))

# Checks for libraries.
AC_CHECK_LIB([openal], [alGenSources],
cat >>confdefs.h <<_ACEOF
#define HAVE_OPENAL 1
_ACEOF
LIBS="-lopenal $LIBS",
AC_MSG_WARN([libopenal Not Found!]))
fi

# Checks for header files.
AC_PATH_X
AC_HEADER_DIRENT
AC_HEADER_STDC
AC_CHECK_HEADERS([locale.h stdlib.h string.h unistd.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_C_CONST
AC_C_INLINE
AC_TYPE_SIZE_T
AC_HEADER_TIME

# Checks for library functions.
AC_FUNC_MALLOC
AC_FUNC_STAT
AC_CHECK_FUNCS([mkdir setlocale strerror strrchr strstr])


AC_SUBST(PACKAGE,`sed -ne 's/PACKAGE=//p' VERSION`)
AC_SUBST(VERSION,`sed -ne 's/VERSION=//p' VERSION`)
AC_SUBST(MAINVER,`sed -ne 's/MAINVER=//p' VERSION`)
AC_SUBST(MINORVER,`sed -ne 's/MINORVER=//p' VERSION`)
AC_SUBST(HOSTOS,`uname -sr || echo unknown`)
AC_SUBST(HOSTCPU,`uname -m || echo unknown`)

AC_SUBST(LIBS)

AC_SUBST(PREFIX)
AC_SUBST(BINDIR)
AC_SUBST(LIBDIR)

AC_OUTPUT([Makefile
           Makefile.Conf
           docs/Makefile
           include/Makefile
           layout/Makefile
           lib/Makefile
           share/Makefile
           utils/Makefile
           utils/lxrad_SDL3-config])

