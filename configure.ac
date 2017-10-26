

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

# don't forget to add netclip later
AC_CONFIG_FILES([
    Makefile
    src/Makefile
    src/netclipd/Makefile
    doc/Makefile
    include/Makefile
    lib/Makefile
])

AC_OUTPUT
