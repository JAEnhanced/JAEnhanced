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

#include "../server/exe_headers.h"

#include "client.h"
#include "snd_local.h"
#include "cl_cin_theora.h"

#include <theora/theoradec.h>
#include <vorbis/codec.h>

#define THEORA_READ_SIZE		16384
#define THEORA_PCM_FRAMES		(1 << 17)	// queued stereo audio, about 3 seconds at 44.1kHz, must be a power of 2
#define THEORA_RAW_MARGIN		1024		// keep away from the end of the mixer's raw sample ring

extern int s_soundtime;
extern qboolean s_soundStarted, s_soundMuted;

struct cinTheora_s {
	fileHandle_t		f;
	int					fileLeft;

	ogg_sync_state		oy;
	ogg_stream_state	to;
	ogg_stream_state	vo;
	qboolean			hasTheora;
	qboolean			hasVorbis;

	th_info				ti;
	th_comment			comment;
	th_setup_info		*setup;
	th_dec_ctx			*td;
	int					frame;			// video packets decoded so far

	vorbis_info			vi;
	vorbis_comment		vc;
	vorbis_dsp_state	vd;
	vorbis_block		vb;
	qboolean			audio;			// vorbis_dsp_state and vorbis_block are set up

	short				*pcm;			// ring of decoded interleaved stereo frames
	int					pcmRead, pcmWrite;

	byte				*rgba;
	int					width, height;
};

static qboolean CIN_TheoraReadPage( cinTheora_t *tc, ogg_page *og ) {
	int		result;
	int		len;
	char	*buf;

	while ( (result = ogg_sync_pageout( &tc->oy, og )) != 1 ) {
		if ( result < 0 ) {
			continue;	// skipped bytes to resync
		}
		if ( tc->fileLeft <= 0 ) {
			return qfalse;
		}

		len = Q_min( tc->fileLeft, THEORA_READ_SIZE );
		buf = ogg_sync_buffer( &tc->oy, len );
		len = FS_Read( buf, len, tc->f );
		if ( len <= 0 ) {
			tc->fileLeft = 0;
			return qfalse;
		}
		tc->fileLeft -= len;
		ogg_sync_wrote( &tc->oy, len );
	}

	return qtrue;
}

static void CIN_TheoraQueuePage( cinTheora_t *tc, ogg_page *og ) {
	// pages of other streams are refused
	if ( tc->hasTheora ) {
		ogg_stream_pagein( &tc->to, og );
	}
	if ( tc->hasVorbis ) {
		ogg_stream_pagein( &tc->vo, og );
	}
}

static int CIN_TheoraQueuedAudio( const cinTheora_t *tc ) {
	return tc->pcmWrite - tc->pcmRead;
}

static void CIN_TheoraDecodeAudio( cinTheora_t *tc, qboolean silent ) {
	ogg_packet	op;
	float		**pcm;
	int			frames, i, dst;

	if ( !tc->hasVorbis ) {
		return;
	}

	while ( ogg_stream_packetout( &tc->vo, &op ) > 0 ) {
		if ( silent || !tc->audio ) {
			continue;
		}
		if ( vorbis_synthesis( &tc->vb, &op ) == 0 ) {
			vorbis_synthesis_blockin( &tc->vd, &tc->vb );
		}

		while ( (frames = vorbis_synthesis_pcmout( &tc->vd, &pcm )) > 0 ) {
			for ( i = 0 ; i < frames && CIN_TheoraQueuedAudio( tc ) < THEORA_PCM_FRAMES ; i++ ) {
				const float left = pcm[0][i];
				const float right = pcm[tc->vi.channels - 1][i];

				dst = (tc->pcmWrite++ & (THEORA_PCM_FRAMES - 1)) * 2;
				tc->pcm[dst + 0] = (short)Com_Clamp( -32768.0f, 32767.0f, left * 32767.0f );
				tc->pcm[dst + 1] = (short)Com_Clamp( -32768.0f, 32767.0f, right * 32767.0f );
			}
			vorbis_synthesis_read( &tc->vd, frames );
		}
	}
}

// hands queued audio to the mixer, as much as fits in its raw sample ring
static void CIN_TheoraPushAudio( cinTheora_t *tc ) {
	int queued, room, frames, start, chunk;

	if ( !tc->audio || !s_soundStarted || s_soundMuted || !dma.speed ) {
		tc->pcmRead = tc->pcmWrite;
		return;
	}

	if ( s_rawend < s_soundtime ) {
		s_rawend = s_soundtime;
	}
	queued = s_rawend - s_soundtime;
	room = MAX_RAW_SAMPLES - THEORA_RAW_MARGIN - queued;
	if ( room <= 0 ) {
		return;
	}

	// the mixer resamples to its own rate
	frames = Q_min( (int)((int64_t)room * tc->vi.rate / S_RawSampleRate()), CIN_TheoraQueuedAudio( tc ) );
	while ( frames > 0 ) {
		start = tc->pcmRead & (THEORA_PCM_FRAMES - 1);
		chunk = Q_min( frames, THEORA_PCM_FRAMES - start );
		S_RawSamples( chunk, tc->vi.rate, 2, 2, (byte *)&tc->pcm[start * 2], s_volume->value, qtrue );
		tc->pcmRead += chunk;
		frames -= chunk;
	}
}

static void CIN_TheoraConvertFrame( cinTheora_t *tc ) {
	th_ycbcr_buffer	ycbcr;
	const int		xdec = !(tc->ti.pixel_fmt & 1);
	const int		ydec = !(tc->ti.pixel_fmt & 2);
	int				x, y;

	th_decode_ycbcr_out( tc->td, ycbcr );

	// BT.601 with video range, as Theora defines no other matrix
	for ( y = 0 ; y < tc->height ; y++ ) {
		const int		frameY = tc->ti.pic_y + y;
		const byte		*py = ycbcr[0].data + frameY * ycbcr[0].stride + tc->ti.pic_x;
		const byte		*pu = ycbcr[1].data + (frameY >> ydec) * ycbcr[1].stride;
		const byte		*pv = ycbcr[2].data + (frameY >> ydec) * ycbcr[2].stride;
		byte			*out = tc->rgba + y * tc->width * 4;

		for ( x = 0 ; x < tc->width ; x++, out += 4 ) {
			const int	frameX = (tc->ti.pic_x + x) >> xdec;
			const int	lum = (py[x] - 16) * 76309;
			const int	u = pu[frameX] - 128;
			const int	v = pv[frameX] - 128;

			out[0] = (byte)Com_Clampi( 0, 255, (lum + 104597 * v) >> 16 );
			out[1] = (byte)Com_Clampi( 0, 255, (lum - 25675 * u - 53279 * v) >> 16 );
			out[2] = (byte)Com_Clampi( 0, 255, (lum + 132201 * u) >> 16 );
			out[3] = 255;
		}
	}
}

// frees the decoder state but keeps the frame and audio buffers
static void CIN_TheoraClear( cinTheora_t *tc ) {
	if ( tc->audio ) {
		vorbis_block_clear( &tc->vb );
		vorbis_dsp_clear( &tc->vd );
	}
	if ( tc->hasVorbis ) {
		ogg_stream_clear( &tc->vo );
	}
	vorbis_comment_clear( &tc->vc );
	vorbis_info_clear( &tc->vi );

	if ( tc->td ) {
		th_decode_free( tc->td );
	}
	th_setup_free( tc->setup );
	if ( tc->hasTheora ) {
		ogg_stream_clear( &tc->to );
	}
	th_comment_clear( &tc->comment );
	th_info_clear( &tc->ti );

	ogg_sync_clear( &tc->oy );

	tc->hasTheora = tc->hasVorbis = tc->audio = qfalse;
	tc->setup = NULL;
	tc->td = NULL;
	tc->frame = 0;
	tc->pcmRead = tc->pcmWrite = 0;
}

static qboolean CIN_TheoraInit( cinTheora_t *tc, const char *fileName, fileHandle_t f, int fileSize, int maxTextureSize ) {
	ogg_page	og;
	ogg_packet	op;
	int			theoraHeaders = 0, vorbisHeaders = 0;

	tc->f = f;
	tc->fileLeft = fileSize;
	ogg_sync_init( &tc->oy );
	th_info_init( &tc->ti );
	th_comment_init( &tc->comment );
	vorbis_info_init( &tc->vi );
	vorbis_comment_init( &tc->vc );

	// the first page of every stream comes before any other page
	while ( CIN_TheoraReadPage( tc, &og ) ) {
		ogg_stream_state	test;

		if ( !ogg_page_bos( &og ) ) {
			CIN_TheoraQueuePage( tc, &og );
			break;
		}

		ogg_stream_init( &test, ogg_page_serialno( &og ) );
		ogg_stream_pagein( &test, &og );
		if ( ogg_stream_packetout( &test, &op ) == 1 ) {
			if ( !tc->hasTheora && th_decode_headerin( &tc->ti, &tc->comment, &tc->setup, &op ) > 0 ) {
				tc->to = test;
				tc->hasTheora = qtrue;
				theoraHeaders = 1;
				continue;
			}
			if ( !tc->hasVorbis && vorbis_synthesis_headerin( &tc->vi, &tc->vc, &op ) == 0 ) {
				tc->vo = test;
				tc->hasVorbis = qtrue;
				vorbisHeaders = 1;
				continue;
			}
		}
		ogg_stream_clear( &test );
	}

	if ( !tc->hasTheora ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: %s has no Theora video\n", fileName );
		return qfalse;
	}

	// the rest of the headers
	while ( theoraHeaders < 3 || (tc->hasVorbis && vorbisHeaders < 3) ) {
		while ( theoraHeaders < 3 && ogg_stream_packetout( &tc->to, &op ) > 0 ) {
			if ( th_decode_headerin( &tc->ti, &tc->comment, &tc->setup, &op ) <= 0 ) {
				Com_Printf( S_COLOR_YELLOW "WARNING: %s has bad Theora headers\n", fileName );
				return qfalse;
			}
			theoraHeaders++;
		}
		while ( tc->hasVorbis && vorbisHeaders < 3 && ogg_stream_packetout( &tc->vo, &op ) > 0 ) {
			if ( vorbis_synthesis_headerin( &tc->vi, &tc->vc, &op ) != 0 ) {
				Com_Printf( S_COLOR_YELLOW "WARNING: %s has bad Vorbis headers, playing it without sound\n", fileName );
				ogg_stream_clear( &tc->vo );
				tc->hasVorbis = qfalse;
				break;
			}
			vorbisHeaders++;
		}
		if ( theoraHeaders == 3 && (!tc->hasVorbis || vorbisHeaders == 3) ) {
			break;
		}

		if ( !CIN_TheoraReadPage( tc, &og ) ) {
			Com_Printf( S_COLOR_YELLOW "WARNING: %s ends in its headers\n", fileName );
			return qfalse;
		}
		CIN_TheoraQueuePage( tc, &og );
	}

	if ( !tc->ti.pic_width || !tc->ti.pic_height
		|| tc->ti.pic_width > (unsigned)maxTextureSize || tc->ti.pic_height > (unsigned)maxTextureSize
		|| !tc->ti.fps_numerator || !tc->ti.fps_denominator ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: can't play %s, its %ux%u frames are empty or bigger than %ix%i\n", fileName,
			tc->ti.pic_width, tc->ti.pic_height, maxTextureSize, maxTextureSize );
		return qfalse;
	}

	tc->td = th_decode_alloc( &tc->ti, tc->setup );
	if ( !tc->td ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: can't decode %s\n", fileName );
		return qfalse;
	}

	if ( tc->rgba && (tc->width != (int)tc->ti.pic_width || tc->height != (int)tc->ti.pic_height) ) {
		Z_Free( tc->rgba );
		tc->rgba = NULL;
	}
	tc->width = tc->ti.pic_width;
	tc->height = tc->ti.pic_height;
	if ( !tc->rgba ) {
		tc->rgba = (byte *)Z_Malloc( tc->width * tc->height * 4, TAG_TEMP_WORKSPACE, qtrue );
	}

	if ( tc->hasVorbis && tc->vi.channels >= 1 && tc->vi.channels <= 2 ) {
		vorbis_synthesis_init( &tc->vd, &tc->vi );
		vorbis_block_init( &tc->vd, &tc->vb );
		if ( !tc->pcm ) {
			tc->pcm = (short *)Z_Malloc( THEORA_PCM_FRAMES * 2 * sizeof( short ), TAG_TEMP_WORKSPACE, qfalse );
		}
		tc->audio = qtrue;
	} else if ( tc->hasVorbis ) {
		Com_Printf( S_COLOR_YELLOW "WARNING: %s has %i audio channels, playing it without sound\n", fileName, tc->vi.channels );
	}

	Com_DPrintf( "%s: %ix%i Theora at %.2f fps, %s\n", fileName, tc->width, tc->height,
		(float)tc->ti.fps_numerator / tc->ti.fps_denominator, tc->audio ? va( "%i Hz Vorbis", tc->vi.rate ) : "no audio" );

	return qtrue;
}

cinTheora_t *CIN_TheoraOpen( const char *fileName, fileHandle_t f, int fileSize, int maxTextureSize ) {
	cinTheora_t *tc = (cinTheora_t *)Z_Malloc( sizeof( *tc ), TAG_TEMP_WORKSPACE, qtrue );

	if ( !CIN_TheoraInit( tc, fileName, f, fileSize, maxTextureSize ) ) {
		CIN_TheoraClose( tc );
		return NULL;
	}
	return tc;
}

qboolean CIN_TheoraRewind( cinTheora_t *tc, const char *fileName, fileHandle_t f, int fileSize, int maxTextureSize ) {
	CIN_TheoraClear( tc );
	return CIN_TheoraInit( tc, fileName, f, fileSize, maxTextureSize );
}

void CIN_TheoraClose( cinTheora_t *tc ) {
	if ( !tc ) {
		return;
	}

	CIN_TheoraClear( tc );
	if ( tc->pcm ) {
		Z_Free( tc->pcm );
	}
	if ( tc->rgba ) {
		Z_Free( tc->rgba );
	}
	Z_Free( tc );
}

qboolean CIN_TheoraUpdate( cinTheora_t *tc, int msec, qboolean silent, qboolean *newFrame ) {
	const int	target = (int)((int64_t)msec * tc->ti.fps_numerator / ((int64_t)tc->ti.fps_denominator * 1000));
	ogg_page	og;
	ogg_packet	op;
	ogg_int64_t	granulePos;
	qboolean	ended = qfalse;

	*newFrame = qfalse;

	// frames that are already late are decoded but never converted
	while ( tc->frame <= target ) {
		if ( ogg_stream_packetout( &tc->to, &op ) > 0 ) {
			if ( th_decode_packetin( tc->td, &op, &granulePos ) == 0 ) {
				*newFrame = qtrue;
			}
			tc->frame++;
			continue;
		}

		if ( !CIN_TheoraReadPage( tc, &og ) ) {
			ended = qtrue;
			break;
		}
		CIN_TheoraQueuePage( tc, &og );
		CIN_TheoraDecodeAudio( tc, silent );
	}

	// muxers can put audio well after the video it goes with, so read ahead to keep some queued
	while ( tc->audio && !silent && !ended && CIN_TheoraQueuedAudio( tc ) < (int)tc->vi.rate / 2 ) {
		if ( !CIN_TheoraReadPage( tc, &og ) ) {
			break;
		}
		CIN_TheoraQueuePage( tc, &og );
		CIN_TheoraDecodeAudio( tc, silent );
	}

	if ( *newFrame ) {
		CIN_TheoraConvertFrame( tc );
	}
	if ( !silent ) {
		CIN_TheoraPushAudio( tc );
	}

	return (qboolean)!ended;
}

byte *CIN_TheoraFrame( cinTheora_t *tc, int *width, int *height ) {
	*width = tc->width;
	*height = tc->height;
	return tc->rgba;
}

float CIN_TheoraAspect( cinTheora_t *tc ) {
	float aspect = (float)tc->ti.pic_width / (float)tc->ti.pic_height;

	if ( tc->ti.aspect_numerator && tc->ti.aspect_denominator ) {
		aspect *= (float)tc->ti.aspect_numerator / (float)tc->ti.aspect_denominator;
	}
	return aspect;
}
