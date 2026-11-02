#============================================================================
# Copyright (C) 2013 - 2018, OpenJK contributors
#
# This file is part of the OpenJK source code.
#
# OpenJK is free software; you can redistribute it and/or modify it
# under the terms of the GNU General Public License version 2 as
# published by the Free Software Foundation.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, see <http://www.gnu.org/licenses/>.
#============================================================================

# Bundled libogg 1.3.6, for the Ogg container of Theora cinematics. Only the
# library sources are kept, and include/ogg/config_types.h is pre-generated
# for platforms with <stdint.h>.

if(MSVC)
	add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif(MSVC)

add_library(bundled_libogg STATIC include/ogg/config_types.h
                                  include/ogg/ogg.h
                                  include/ogg/os_types.h
                                  src/bitwise.c
                                  src/crctable.h
                                  src/framing.c)
target_include_directories(bundled_libogg PUBLIC include/)

set(OGG_LIBRARIES bundled_libogg PARENT_SCOPE)
set(OGG_INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/lib/libogg/include/ PARENT_SCOPE)

mark_as_advanced(OGG_LIBRARIES OGG_INCLUDE_DIRS)

set_property(TARGET bundled_libogg PROPERTY POSITION_INDEPENDENT_CODE True)
