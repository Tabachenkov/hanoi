lib_LTLIBRARIES = libhanoi.la
libhanoi_la_SOURCES = hanoi.c hanoi.h

bin_PROGRAMS = hanoi
hanoi_SOURCES = main.c
hanoi_CPPFLAGS = -DLOCALEDIR='"$(localedir)"'
hanoi_LDADD = libhanoi.la

check_PROGRAMS = tests
tests_SOURCES = tests.c
tests_CPPFLAGS = $(CHECK_CFLAGS)
tests_LDADD = libhanoi.la $(CHECK_LIBS)
TESTS = tests

rudir = $(localedir)/ru/LC_MESSAGES
nodist_ru_DATA = hanoi.mo
hanoi.mo: $(srcdir)/ru.po
	msgfmt --check-format -o $@ $<

nodist_man_MANS = hanoi.1
hanoi.1: hanoi
	LC_ALL=C help2man --no-info --name='solve the Hanoi problem' -o $@ ./hanoi

html-local:
	doxygen Doxyfile

EXTRA_DIST = ru.po README.md hanoi.spec .gear/rules
CLEANFILES = hanoi.mo hanoi.1
clean-local:
	rm -rf html
