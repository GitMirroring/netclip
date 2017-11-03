

# Configure file
# Copyright (C) 2017  Charlie Sale

# This file is part of netclip

# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.

# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.

# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.


AC_INIT([netclip], [0.0], [chucks.8090@gmail.com])
AM_INIT_AUTOMAKE([gnu -Wall -Werror])

AC_PROG_CC([gcc])
AM_PROG_AR
LT_INIT

# Macros definition
AC_ARG_WITH([systemd], [Enable systemd support],
                       [AC_DEFINE([WITH_SYSTEMD],[1], [Systemd is supported])],
                       [AC_DEFINE(WITH_SYSTEMD, [0], [Systemd is not supported])])

AC_ARG_WITH([openrc],  [Enable OpenRC support],
                       [AC_DEFINE(WITH_OPENRC, [1], [OpenRC is supported])],
                       [AC_DEFINE(WITH_OPENRC, [0], [OpenRC is not supported])])

AC_ARG_WITH([sysv],    [Enable systemv init support],
                       [AC_DEFINE(WITH_SYSV, [1], [SysV is supported])],
                       [AC_DEFINE(WITH_SYSV, [0], [SysV is not supported])])

AC_ARG_ENABLE([offline], [If set, will not run server connection code],
			 [AC_DEFINE(OFFLINE_ENABLED, [1], [Offline is enabled])],
			 [AC_DEFINE(OFFLINE_ENABLED, [0], [Offline is disabled])])

AC_ARG_ENABLE([debug],   [If set, will enable some features for debugging],
			 [AC_DEFINE(DEBUG, [1], [Debug mode is on])],
			 [AC_DEFINE(DEBUG, [0], [Debug mode is off])])

# Add start system configuration

AC_CONFIG_MACRO_DIR([m4])

# add config header
AC_CONFIG_HEADERS([include/config.h])

# don't forget to add netclip later
AC_CONFIG_FILES([
    Makefile
    src/Makefile
    src/netclip/Makefile
    src/netclipd/Makefile
    doc/Makefile
    include/Makefile
    lib/Makefile
])

AC_OUTPUT
