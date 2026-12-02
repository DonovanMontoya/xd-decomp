#include <game/pxdvs/GSAPI/GSmovie/moviePrivate.hpp>
#include <libc/string.h>

static u32 GetAudioSample(__GSmovieStreaming*, s16*, s16*, u32, s32*);
static void _movieStreamPrepareGetDataCallback(s32, void*, s32);
static u32 _VideoDecode(__GSmovieStreaming*, THPReadBuffer*, THPTextureSet*);

static u32 StreamUpdateCallback(void*, u32, void*, u32, u32);
struct SND_ADPCMSTREAM_INFO;
extern "C" u32 sndStreamAllocEx(u8 priority, void* buffer, u32 samples, u32 frequency, u8 volume,
                                u8 pan, u8 span, u8 auxA, u8 auxB, u8 studio, u32 flags,
                                u32 (*update)(void*, u32, void*, u32, u32), u32 user,
                                SND_ADPCMSTREAM_INFO* adpcmInfo);

extern "C" u32 GSfsysStreamGetCacheSize();
static void _movieStreamPrepareGetDataCallback_Exec(__GSmovieStreaming*, u32, u32);
extern "C" s32 THPVideoDecode(void*,void*,void*,void*,void*);


extern "C" void DCFlushRange(void*,u32);
extern "C" void sndStreamARAMUpdate(u32,u32,u32,u32,u32);
static inline void _StreamFillBuffer(__GSmovieStreaming *stream, s16 *leftBuffer, s16 *rightBuffer, u32 sampleCount)
{
    u64 position;
    u32 remaining;
    s16 *left;
    s16 *right;
    MovieDecoder *player = stream->decoder;
    remaining = sampleCount;
    left = leftBuffer;
    right = rightBuffer;
    position = player->samplesWritten;

    while (true) {
        s32 status;
        u32 samplesRead = GetAudioSample(stream, left, right, remaining, &status);
        position += samplesRead;
        if (status == 0) {
            break;
        }
        if (status == 1) {
            remaining -= samplesRead;
            left += samplesRead;
            if (right != 0) {
                right += samplesRead;
            }
            MovieDecoder *ring = stream->decoder;
            ring->audioFrameEnds[ring->markWrite] = position;
            ring->markWrite = ring->markWrite + 1;
            if ((s32)ring->markWrite >= 5) {
                ring->markWrite = 0;
            }
            continue;
        }
        memset(left, 0, remaining * 2);
        if (right != 0) {
            memset(right, 0, remaining * 2);
        }
        break;
    }
    player->samplesWritten += sampleCount;
}

extern "C" u8 GSfsysStreamGetData(u32,u32,void*,u32,u32,void(*)(s32,void*,s32),void*,s32);
enum GSmovieStreamState {
    GSMOVIE_STREAM_FREE = 0,
    GSMOVIE_STREAM_WAIT_OPEN = 1,
    GSMOVIE_STREAM_PREPARE_PLAYBACK = 2,
    GSMOVIE_STREAM_SETUP_BUFFERS = 3,
    GSMOVIE_STREAM_UNKNOWN_4 = 4,
    GSMOVIE_STREAM_WAIT_PRELOAD = 5,
    GSMOVIE_STREAM_REQUEST_PRELOAD = 6,
    GSMOVIE_STREAM_PRIME_DECODERS = 7,
    GSMOVIE_STREAM_PLAYING = 9,
    GSMOVIE_STREAM_STOP_REQUESTED = 10,
    GSMOVIE_STREAM_STOPPING = 11
};

enum THPStreamReadState {
    THP_STREAM_NEED_READ = 1,
    THP_STREAM_READ_PENDING = 2,
    THP_STREAM_COPY_PENDING = 3
};

static inline void _movieStreamReadBlock(__GSmovieStreaming *stream, s32 state, u32 frameSize)
{
    MovieDecoder *player = stream->decoder;

    switch (state) {
    case THP_STREAM_NEED_READ:
        player->fetchState = THP_STREAM_READ_PENDING;
        u8 *staging = player->streamBuffer;
        u32 readIndex = player->streamOffset;
        if ((player->loop & 1) == 0 && player->fetchPos + player->currentFrame >= player->frames) {
            memset(staging, 0, 0x8000);
            _movieStreamPrepareGetDataCallback(0, (void *)frameSize, (s32)stream);
            return;
        }
        if (player->preload != 0) {
            memcpy(staging, (u8 *)player->preloadBuffer + readIndex, 0x8000);
            _movieStreamPrepareGetDataCallback(0, (void *)frameSize, (s32)stream);
            return;
        }
        {
            u8 ok = GSfsysStreamGetData(stream->handle, 0, staging, 0x8000, readIndex,
                                       _movieStreamPrepareGetDataCallback, (void *)frameSize, (s32)stream);
            if (ok == 0) {
                player->fetchState = state;
            }
        }
        break;
    case THP_STREAM_READ_PENDING:
        return;
    case THP_STREAM_COPY_PENDING:
        _movieStreamPrepareGetDataCallback_Exec(stream, player->fetchArg, frameSize);
        break;
    default:
        return;
    }
}

static inline void _movieStreamRequestBlock(__GSmovieStreaming *stream, MovieDecoder *player, s32 level)
{
    u32 frameSize;
    s32 streamState;

    switch (stream->state) {
    case GSMOVIE_STREAM_FREE:
    case GSMOVIE_STREAM_WAIT_OPEN:
    case GSMOVIE_STREAM_PREPARE_PLAYBACK:
    case GSMOVIE_STREAM_SETUP_BUFFERS:
    case GSMOVIE_STREAM_UNKNOWN_4:
    case GSMOVIE_STREAM_WAIT_PRELOAD:
    case GSMOVIE_STREAM_REQUEST_PRELOAD:
    case GSMOVIE_STREAM_STOP_REQUESTED:
    case GSMOVIE_STREAM_STOPPING:
        goto done;
    }
    if (player->reads[player->readWrite].valid != 0) {
        goto done;
    }
    frameSize = player->fetchSize;
    if (frameSize == 0) {
        goto done;
    }
    streamState = (s32)stream->decoder->fetchState;
    _movieStreamReadBlock(stream, streamState, frameSize);
done:
    OSRestoreInterrupts(level);
}

static inline void releaseMovieRead(__GSmovieStreaming* movie, THPReadBuffer* read) {
    MovieDecoder* decoder = movie->decoder;
    if (read->video && read->audio) {
        read->valid = 0;
        read->video = 0;
        ++decoder->readVideo;
        if (decoder->readVideo >= 10) decoder->readVideo = 0;
        if (decoder->hasAudio) {
            read->audio = 0;
            ++decoder->readAudio;
            if (decoder->readAudio >= 10) decoder->readAudio = 0;
        }
    }
}
extern "C" u32 THPAudioDecode(s16*, u8*, s32);

extern "C" void OSReport(const char*, ...);

void _movieStreamPrepareGetDataCallback_Exec(__GSmovieStreaming* movie, u32 offset, u32 size) {
    s32 count = 0x8000 - offset;
    MovieDecoder* decoder = movie->decoder;
    u32 filled = decoder->reads[decoder->readWrite].size;
    u8* source = offset + (u8*)decoder->streamBuffer;
    u8* destination = decoder->reads[decoder->readWrite].data + filled;
    if (filled + count > size) {
        count = size - filled;
        decoder->fetchArg = offset + count;
        decoder->fetchState = 3;
    } else {
        decoder->fetchArg = 0;
        decoder->fetchState = 1;
    }
    memcpy(destination, source, count);
    decoder->reads[decoder->readWrite].size += count;
    if (decoder->reads[decoder->readWrite].size >= size) {
        decoder->reads[decoder->readWrite].size = 0;
        decoder->reads[decoder->readWrite].valid = 1;
        decoder->reads[decoder->readWrite].frame = decoder->fetchPos;
        decoder->fetchSize = *(u32*)decoder->reads[decoder->readWrite].data;
        ++decoder->readWrite;
        if (decoder->readWrite >= 10) decoder->readWrite = 0;
        ++decoder->fetchPos;
        if (decoder->fetchPos + decoder->currentFrame >= decoder->frames) {
            if (decoder->loop & 1) {
                decoder->fetchPos = 0;
                decoder->fetchArg = 0;
                decoder->fetchState = 1;
                decoder->fetchSize = decoder->currentSize;
            } else decoder->fetchSize = 0;
        }
    } else decoder->reads[decoder->readWrite].valid = 0;
    MovieDecoder* player = movie->decoder;
    _movieStreamRequestBlock(movie, player, OSDisableInterrupts());
}

#pragma force_active on
static void _movieStreamPrepareGetDataCallback(s32,void* result,s32 context) {
    __GSmovieStreaming* movie=(__GSmovieStreaming*)context;
    u32 bytes=(u32)result;
    MovieDecoder* decoder=movie->decoder;
    decoder->streamOffset+=0x8000;
    if(decoder->preload) {
        if(decoder->streamOffset>=decoder->movieBytes) decoder->streamOffset=0;
    } else if(decoder->streamOffset>=decoder->movieBytes) decoder->streamOffset=0;
    else if(decoder->streamOffset>=GSfsysStreamGetCacheSize()) decoder->streamOffset=0;
    _movieStreamPrepareGetDataCallback_Exec(movie,0,bytes);
}
#pragma force_active reset

extern "C" void _movieStreamPrepareGetData(__GSmovieStreaming* movie) {
    MovieDecoder* player = movie->decoder;
    s32 level = OSDisableInterrupts();
    _movieStreamRequestBlock(movie, player, level);
}

#pragma force_active on
static u32 _VideoDecode(__GSmovieStreaming* s, THPReadBuffer* rb, THPTextureSet* ts) {
    u32 i;
    s32* sizes;
    u8* data;
    MovieDecoder* p = s->decoder;
    u32 result = 0;
    sizes = (s32*)(rb->data + 8);
    data = rb->data + 8 + p->componentCount * 4;
    for (i = 0; i < p->componentCount; i++) {
        switch (p->componentTypes[i]) {
        case 0:
                s32 err = THPVideoDecode(data, ts->y, ts->u, ts->v, p->videoWork);
                p->audioError = err;
                if (err != 0) {
                    if (s->reading == 1) {
                        s->ready = 0;
                        s->reading = 0;
                    }
                    p->state = 5;
                }
                ts->frame = rb->frame;
                ts->valid = 1;
                p->texWrite++;
                if (p->texWrite >= 3) {
                    p->texWrite = 0;
                }
                {
                    s32 old = p->framesDecoded;
                    s32 cur = p->lastAudioFrame + 1;
                    result = cur > old ? cur - old : 0;
                    p->framesDecoded = old + 1;
                }
            break;
        }
        data += *sizes;
        sizes++;
    }
    if (s->reading == 1) {
        s->ready = 1;
        s->reading = 0;
    }
    return result;
}
#pragma force_active reset

extern "C" void _movieStreamDecode(__GSmovieStreaming* movie) {
    u32* sizes;
    u32 component;
    u32 payloadAddress;
    u32 frameAddress;
    THPTextureSet* texture;
    THPAudioBuffer* audio;
    THPReadBuffer* audioRead;
    MovieDecoder* audioDecoder = movie->decoder;
    if (audioDecoder->hasAudio) {
        audio = &audioDecoder->audio[audioDecoder->audioWrite];
        if (audio->state[0] != 1) {
            audioRead = &audioDecoder->reads[audioDecoder->readAudio];
            if (audioRead->valid && audioRead->audio != 1) {
                component = 0;
                frameAddress = (u32)audioRead->data;
                sizes = (u32*)(frameAddress + 8);
                payloadAddress = frameAddress + audioDecoder->componentCount * 4 + 8;
                for (; component < audioDecoder->componentCount; ++sizes, ++component) {
                    switch (audioDecoder->componentTypes[component]) {
                    case 1:
                        audio->samples = THPAudioDecode(audio->buffer, (u8*)(payloadAddress + *sizes * audioDecoder->audioTrack), 0);
                        audio->current = audio->buffer;
                        audio->state[0] = 1;
                        ++audioDecoder->audioWrite;
                        if (audioDecoder->audioWrite >= 6) audioDecoder->audioWrite = 0;
                        goto audioDecoded;
                    default: break;
                    }
                    payloadAddress += *sizes;
                }
audioDecoded:
                if (audioDecoder->token2 < 2 && !(audioDecoder->loop & 1)) {
                    u32 lastFrame = audioDecoder->frames - 1;
                    u32 currentFrame = audioRead->frame + audioDecoder->currentFrame;
                    if (currentFrame == lastFrame) movie->ready = 1;
                }
                if (audioDecoder->token2 == 2) movie->ready = 1;
                audioRead->audio = 1;
                releaseMovieRead(movie, audioRead);
                ++audioDecoder->token2;
            }
        }
    }
    THPReadBuffer* videoRead;
    MovieDecoder* decoder = movie->decoder;
    if (decoder->hasAudio) {
        while (decoder->token1) {
            texture = &decoder->textures[decoder->texWrite];
            if (texture->valid == 1) goto decodeDone;
            videoRead = &decoder->reads[decoder->readVideo];
            if (!videoRead->valid || videoRead->video == 1) goto decodeDone;
            u32 frameIndex = (videoRead->frame + decoder->currentFrame) % decoder->frames;
            if (frameIndex == decoder->frames - 1 && !(decoder->loop & 1)) _VideoDecode(movie, videoRead, texture);
            videoRead->video = 1;
            releaseMovieRead(movie, videoRead);
            --decoder->token1;
            ++decoder->framesDecoded;
        }
    }
    texture = &decoder->textures[decoder->texWrite];
    if (texture->valid != 1) {
        THPReadBuffer* finalRead = &decoder->reads[decoder->readVideo];
        if (finalRead->valid && finalRead->video != 1) {
            decoder->token1 = _VideoDecode(movie, finalRead, texture);
            finalRead->video = 1;
            releaseMovieRead(movie, finalRead);
        }
    }
decodeDone:
    ;
}

#pragma force_active on
static u32 GetAudioSample(__GSmovieStreaming* movie,s16* left,s16* right,u32 requested,s32* status) {
    u32 result=(u32)movie;
    MovieDecoder* decoder=movie->decoder;
    if(!decoder->currentAudio) {
        if(!decoder->audio[decoder->audioRead].state[0]) { *status=2; return 0; }
        decoder->currentAudio=&decoder->audio[decoder->audioRead];
    }
    THPAudioBuffer* audio=decoder->currentAudio;
    u32 count=audio->samples;
    if(count) {
        if(count>=requested) count=requested;
        s16* input=audio->current;
        result=count;
        if(!right) {
            for(count=0;count<result;++count) { *left++=input[1]; input+=2; }
        } else {
            for(count=0;count<result;++count) { *right++=input[0]; *left++=input[1]; input+=2; }
        }
        decoder->currentAudio->samples-=result;
        decoder->currentAudio->current=input;
        if(!decoder->currentAudio->samples) {
            decoder->currentAudio->state[0]=0;
            ++decoder->audioRead;
            if(decoder->audioRead>=6) decoder->audioRead=0;
            decoder->currentAudio=0;
            *status=1;
            return result;
        }
        *status=0;
        return result;
    }
    // The release build returns the incoming descriptor when its current buffer is empty.
    return result;
}
#pragma force_active reset

u32 StreamUpdateCallback(void *buffer1, u32 len1, void *buffer2, u32 len2, u32 user)
{
    __GSmovieStreaming *stream = (__GSmovieStreaming *)user;
    u32 chunk;
    MovieDecoder *player;

    if (stream == 0) {
        return 0;
    }
    player = stream->decoder;
    if (buffer1 == 0 && buffer2 == 0 && len1 == 0 && len2 == 0) {
        OSReport("--- Drop Stream Voice!! ---\n");
        player->startAudio = 1;
        return 0;
    }

    chunk = (((u32)((float)(player->sampleRate * 60) / 1000.0f + 0.5f) + 31) & ~31u) / 2;
    player->playbackPosition = player->samplesSubmitted + (u64)len1 + len2;
    {
        MovieDecoder *dropPlayer = stream->decoder;
        u64 position = player->playbackPosition;
        while ((s32)dropPlayer->markRead != (s32)dropPlayer->markWrite) {
            if (position < dropPlayer->audioFrameEnds[dropPlayer->markRead]) {
                break;
            }
            dropPlayer->markRead++;
            if ((s32)dropPlayer->markRead >= 5) {
                dropPlayer->markRead = 0;
            }
            dropPlayer->playedAudioFrame++;
        }
    }
    if (len1 + len2 >= chunk) {
        if (buffer1 == player->leftBuffer) {
            if (player->channels == 2) {
                _StreamFillBuffer(stream, (s16 *)player->leftBuffer,
                                 (s16 *)player->rightBuffer, chunk);
            } else {
                _StreamFillBuffer(stream, (s16 *)player->leftBuffer, 0, chunk);
            }
            DCFlushRange(player->leftBuffer, chunk * 2);
            sndStreamARAMUpdate(player->leftStream, 0, chunk, 0, 0);
            if (player->channels == 2) {
                DCFlushRange(player->rightBuffer, chunk * 2);
                sndStreamARAMUpdate(player->rightStream, 0, chunk, 0, 0);
            }
        } else {
            if (player->channels == 2) {
                _StreamFillBuffer(stream, (s16 *)player->leftBuffer + chunk,
                                 (s16 *)player->rightBuffer + chunk, chunk);
            } else {
                _StreamFillBuffer(stream, (s16 *)player->leftBuffer + chunk, 0,
                                 chunk);
            }
            DCFlushRange((u8 *)player->leftBuffer + chunk * 2, chunk * 2);
            sndStreamARAMUpdate(player->leftStream, chunk, chunk, 0, 0);
            if (player->channels == 2) {
                DCFlushRange((u8 *)player->rightBuffer + chunk * 2, chunk * 2);
                sndStreamARAMUpdate(player->rightStream, chunk, chunk, 0, 0);
            }
        }
        player->samplesSubmitted += chunk;
        return chunk;
    }
    return 0;
}

extern "C" u8 _StreamInit(__GSmovieStreaming* movie) {
    u32 samples;
    MovieDecoder* decoder = movie->decoder;
    u32 rate = decoder->sampleRate;
    samples = ((u32)(0.5f + (f32)(rate * 60) / 1000.0f) + 31) & ~31;
    decoder->leftStream = sndStreamAllocEx(
        255, decoder->leftBuffer, samples, rate, 127, decoder->channels == 2 ? (u8)0 : (u8)64,
        0, 0, 0, 0, 0x30000, StreamUpdateCallback, (u32)movie, 0);
    if (decoder->leftStream == -1U) return 0;
    if (decoder->channels == 2) {
        decoder->rightStream = sndStreamAllocEx(
            255, decoder->rightBuffer, samples, decoder->sampleRate, 127, 127,
            0, 0, 0, 0, 0x30000, StreamUpdateCallback, 0, 0);
        if (decoder->rightStream == -1U) {
            sndStreamFree(decoder->leftStream);
            return 0;
        }
    }
    decoder->markRead = 0;
    decoder->markWrite = 0;
    decoder->samplesSubmitted = 0;
    decoder->playbackPosition = 0;
    decoder->samplesWritten = 0;
    return 1;
}

extern "C" u8 _StreamInitFillStreamBuffer(__GSmovieStreaming* movie) {
    MovieDecoder* decoder=movie->decoder;
    u32 samples=((u32)(0.5f+(f32)(decoder->sampleRate*60)/1000.0f)+31)&~31;
    if(decoder->channels==2) {
        _StreamFillBuffer(movie, decoder->leftBuffer, decoder->rightBuffer, samples);
    } else {
        _StreamFillBuffer(movie, decoder->leftBuffer, 0, samples);
    }
    u32 bytes=samples*2;
    DCFlushRange(decoder->leftBuffer,bytes);
    sndStreamARAMUpdate(decoder->leftStream,0,samples,0,0);
    if(decoder->channels==2) {
        DCFlushRange(decoder->rightBuffer,bytes);
        sndStreamARAMUpdate(decoder->rightStream,0,samples,0,0);
    }
    *(u8*)&movie->reserved1a=1;
    return 1;
}

extern "C" u8 _StreamPlay(__GSmovieStreaming* movie) {
    MovieDecoder* decoder=movie->decoder;
    if(decoder->leftStream!=-1U && sndStreamActivate(decoder->leftStream)) {
        if(decoder->rightStream!=-1U) {
            if(sndStreamActivate(decoder->rightStream)) return 1;
            sndStreamDeactivate(decoder->leftStream);
        } else return 1;
    }
    return 0;
}

extern "C" void _StreamQuit(__GSmovieStreaming* movie) {
    MovieDecoder* decoder=movie->decoder;
    sndStreamFree(decoder->leftStream);
    decoder->leftStream=-1;
    if(decoder->rightStream!=-1U) { sndStreamFree(decoder->rightStream); decoder->rightStream=-1; }
}
