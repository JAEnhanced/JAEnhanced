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

# Bundled libvorbis 1.3.7, for the audio of Theora cinematics. Only the
# sources of the core library are kept; vorbisfile and vorbisenc are not used.

if(MSVC)
	add_definitions(-D_CRT_SECURE_NO_WARNINGS)
	add_definitions(/wd4244 /wd4267 /wd4305)
endif(MSVC)

add_library(bundled_libvorbis STATIC include/vorbis/codec.h
                                     lib/analysis.c
                                     lib/backends.h
                                     lib/bitrate.c
                                     lib/bitrate.h
                                     lib/block.c
                                     lib/codebook.c
                                     lib/codebook.h
                                     lib/codec_internal.h
                                     lib/envelope.c
                                     lib/envelope.h
                                     lib/floor0.c
                                     lib/floor1.c
                                     lib/highlevel.h
                                     lib/info.c
                                     lib/lookup_data.h
                                     lib/lookup.c
                                     lib/lookup.h
                                     lib/lpc.c
                                     lib/lpc.h
                                     lib/lsp.c
                                     lib/lsp.h
                                     lib/mapping0.c
                                     lib/masking.h
                                     lib/mdct.c
                                     lib/mdct.h
                                     lib/misc.h
                                     lib/os.h
                                     lib/psy.c
                                     lib/psy.h
                                     lib/registry.c
                                     lib/registry.h
                                     lib/res0.c
                                     lib/scales.h
                                     lib/sharedbook.c
                                     lib/smallft.c
                                     lib/smallft.h
                                     lib/synthesis.c
                                     lib/window.c
                                     lib/window.h)
target_include_directories(bundled_libvorbis PUBLIC include/)
target_link_libraries(bundled_libvorbis PUBLIC bundled_libogg)

set(VORBIS_LIBRARIES bundled_libvorbis PARENT_SCOPE)
set(VORBIS_INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/lib/libvorbis/include/ PARENT_SCOPE)

mark_as_advanced(VORBIS_LIBRARIES VORBIS_INCLUDE_DIRS)

set_property(TARGET bundled_libvorbis PROPERTY POSITION_INDEPENDENT_CODE True)
