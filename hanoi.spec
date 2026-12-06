Name: hanoi
Version: 1.0
Release: alt1
Summary: Tower of Hanoi solver with terminal animation
Group: Games/Puzzles
License: Unspecified
Source: %name-%version.tar.gz
BuildRequires: gcc make autoconf automake libtool pkg-config libcheck-devel
BuildRequires: gettext-tools doxygen help2man

%description
Find a shortest solution from any arrangement of disks on three rods.
Print the moves or animate them in the terminal.

%prep
%setup

%build
autoreconf -fi
%configure
%make_build
make html

%install
%makeinstall_std
rm -f %buildroot%_libdir/libhanoi.la %buildroot%_libdir/libhanoi.so

%check
make check

%files
%_bindir/hanoi
%_libdir/libhanoi.so.*
%_datadir/locale/ru/LC_MESSAGES/hanoi.mo
%_mandir/man1/hanoi.1*
%doc html
