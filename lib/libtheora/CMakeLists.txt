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

# Bundled libtheora 1.2.0, for Theora cinematics. Only the sources of the
# decoder are kept, without the optional x86 and ARM assembly.

if(MSVC)
	add_definitions(-D_CRT_SECURE_NO_WARNINGS)
	add_definitions(/wd4244 /wd4267)
endif(MSVC)

add_library(bundled_libtheora STATIC include/theora/codec.h
                                     include/theora/theora.h
                                     include/theora/theoradec.h
                                     lib/bitpack.c
                                     lib/bitpack.h
                                     lib/dct.h
                                     lib/decinfo.c
                                     lib/decint.h
                                     lib/decode.c
                                     lib/dequant.c
                                     lib/dequant.h
                                     lib/fragment.c
                                     lib/huffdec.c
                                     lib/huffdec.h
                                     lib/huffman.h
                                     lib/idct.c
                                     lib/info.c
                                     lib/internal.c
                                     lib/internal.h
                                     lib/ocintrin.h
                                     lib/quant.c
                                     lib/quant.h
                                     lib/state.c
                                     lib/state.h)
target_include_directories(bundled_libtheora PUBLIC include/)
target_link_libraries(bundled_libtheora PUBLIC bundled_libogg)

set(THEORA_LIBRARIES bundled_libtheora PARENT_SCOPE)
set(THEORA_INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/lib/libtheora/include/ PARENT_SCOPE)

mark_as_advanced(THEORA_LIBRARIES THEORA_INCLUDE_DIRS)

set_property(TARGET bundled_libtheora PROPERTY POSITION_INDEPENDENT_CODE True)
