dnl FIND_JAVA_HOME(VAR): use $JAVA_HOME if set, otherwise derive it from the
dnl javac found on PATH. Warns and leaves VAR empty if there is no JDK.
AC_DEFUN([FIND_JAVA_HOME],
[AC_ARG_VAR([JAVA_HOME], [root of the JDK used to build the JNI bindings])
AC_MSG_CHECKING([for JAVA_HOME])
$1="$JAVA_HOME"
if test -z "$$1"; then
  _qk_javac=$(command -v javac 2>/dev/null)
  if test -n "$_qk_javac"; then
    $1=$(dirname $(dirname $(readlink -f "$_qk_javac")))
  fi
fi
if test -z "$$1" || test ! -d "$$1"; then
  AC_MSG_RESULT([no])
  AC_MSG_WARN([no JDK found; the Java bindings will not build. Set JAVA_HOME or put javac on PATH.])
  $1=
else
  AC_MSG_RESULT([$$1])
fi])

dnl FIND_HEADER_DIR(ROOT, HEADER, VAR): set VAR to the directory under ROOT
dnl containing HEADER. Warns and leaves VAR empty if it is not found.
AC_DEFUN([FIND_HEADER_DIR],
[AC_MSG_CHECKING([for $2 under $1])
_qk_hdr=
if test -n "$1"; then
  _qk_hdr=$(find "$1" -name "$2" 2>/dev/null | head -n 1)
fi
if test -z "$_qk_hdr"; then
  AC_MSG_RESULT([no])
  AC_MSG_WARN([$2 not found; the bindings that need it will not build])
  $3=
else
  $3=$(dirname "$_qk_hdr")
  AC_MSG_RESULT([$$3])
fi])

AC_DEFUN([FIND_JNI], [FIND_HEADER_DIR([$1], [jni.h], [$2])])

AC_DEFUN([FIND_JNI_MD], [FIND_HEADER_DIR([$1], [jni_md.h], [$2])])

dnl FIND_PYTHON_H(VAR): set VAR to the directory holding Python.h for the
dnl python3 on PATH (override with PYTHON=/path/to/python3). Warns and leaves
dnl VAR empty if there is none.
AC_DEFUN([FIND_PYTHON_H],
[AC_ARG_VAR([PYTHON], [python3 interpreter whose headers the bindings use])
AC_PATH_PROGS([PYTHON], [python3 python], [])
if test -n "$PYTHON"; then
  _qk_pyinc=$($PYTHON -c "import sysconfig; print(sysconfig.get_paths()[['include']])")
  FIND_HEADER_DIR([$_qk_pyinc], [Python.h], [$1])
else
  AC_MSG_WARN([python3 not found; the Python bindings will not build])
  $1=
fi])
