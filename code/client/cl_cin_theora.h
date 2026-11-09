/*
===========================================================================
Copyright (C) 2026, JAEnhanced contributors

This file is part of the OpenJK source code.

OpenJK is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License version 2 as
published by the Free Software Foundation.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, see <http://www.gnu.org/licenses/>.
===========================================================================
*/
#pragma once

#include "qcommon/q_shared.h"

// Ogg Theora cinematics, played instead of a RoQ when video/<name>.ogv exists

typedef struct cinTheora_s cinTheora_t;

// reads the stream headers from an opened .ogv, returns NULL if it has no playable Theora stream
cinTheora_t	*CIN_TheoraOpen( const char *fileName, fileHandle_t f, int fileSize, int maxTextureSize );
void		CIN_TheoraClose( cinTheora_t *tc );

// restarts from the beginning of the reopened .ogv, keeping the last frame until the first new one, returns qfalse if it can't
qboolean	CIN_TheoraRewind( cinTheora_t *tc, const char *fileName, fileHandle_t f, int fileSize, int maxTextureSize );

// decodes up to the frame shown msec into the video and queues its audio, returns qfalse once the video has ended
qboolean	CIN_TheoraUpdate( cinTheora_t *tc, int msec, qboolean silent, qboolean *newFrame );

// the last decoded frame as RGBA
byte		*CIN_TheoraFrame( cinTheora_t *tc, int *width, int *height );

// width / height of the picture as it should be shown
float		CIN_TheoraAspect( cinTheora_t *tc );
