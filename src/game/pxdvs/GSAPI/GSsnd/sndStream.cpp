#include <game/pxdvs/GSAPI/GSsnd/GSsnd.hpp>
#include <dolphin/os.h>
#include <libc/string.h>

extern "C" {

u32 GSfsysStreamGetCacheSize();
u8 GSfsysStreamGetData(u32, u32, void*, u32, u32, void (*)(u8, u8, GSsndStream*), u8, GSsndStream*);
void sndStreamARAMUpdate(u32, u32, u32, u32, u32);
void sndStreamActivate(u32);
void sndStreamFrq(u32, u32);
void sndStreamADPCMParameter(u32, void*);
void sndStreamMixParameterEx(u32, u8, u32, u8, u8, u8);
#pragma dont_inline on
static void _sndStreamPrepareGetData_Exec(GSsndStream*, GSsndStream*, u32);
static void _sndStreamPrepareGetData_GetOldData(GSsndStream*, GSsndStream*, u32);
static void _sndStreamPrepareGetData_GetNewData(GSsndStream*, GSsndStream*, u32);
static void _sndStreamPrepareGetDataCallback(u8, u32, void*);
static void _sndStreamPrepareGetDataCallback_Exec(GSsndStream*, GSsndStream*, GSsndStreamBufferState*, u32, u32);
static void _sndStreamARAMUpdate(GSsndStream*, GSsndStreamBufferState*);

extern GSsndDescriptor* snd_data;
void sndStreamDeactivate(u32);
void sndStreamMixParameterVolume(u32, u8, u8, u8);

static u32 _sndStreamNibble_GetHeaderPos(u32);
u32 _sndStreamNibble_HeaderOFF2ON(u32);
u32 _sndStreamNibble_HeaderON2OFF(u32);
void _sndStreamCtrl(GSsndStream*, u8);
static void _sndStreamFadePostProcess(GSsndStream*);

void _sndStreamPrepareGetData(GSsndStream* stream) {
    BOOL interrupts = OSDisableInterrupts();
    GSsndStream* first;
    if (stream->first) first = stream->first; else first = stream;
    if (!first->buffers[stream->channel].halfReady[stream->initialized])
        _sndStreamPrepareGetData_Exec(stream, first, stream->initialized);
    OSRestoreInterrupts(interrupts);
}

static void _sndStreamPrepareGetData_Exec(GSsndStream* stream, GSsndStream* first, u32 half) {
    switch (first->buffers[stream->channel].state) {
    case 1: _sndStreamPrepareGetData_GetNewData(stream, first, half); return;
    case 3: _sndStreamPrepareGetData_GetOldData(stream, first, half); return;
    case 2: return;
    }
}

static void _sndStreamPrepareGetData_GetOldData(GSsndStream* stream, GSsndStream* first, u32 half) {
    GSsndStreamBufferState* state = &first->buffers[stream->channel];
    state->state = 4;
    _sndStreamPrepareGetDataCallback_Exec(stream, first, state, state->length, half);
}

static void _sndStreamPrepareGetData_GetNewData(GSsndStream* stream, GSsndStream* first, u32 half) {
    GSsndStreamBufferState* state = &first->buffers[stream->channel];
    u32 oldState = state->state;
    state->state = 2;
    void* destination = (u8*)stream->buffer + 0x10000;
    u32 offset;
    if (stream->first) offset = first->pendingBytes + (stream->bufferSize >> 1);
    else offset = first->pendingBytes;
    if (!first->header.loop && stream->readOffset >= first->header.reserved[3]) {
        memset(destination, 0, 0x8000);
        ((void (*)(u8, u8, GSsndStream*))_sndStreamPrepareGetDataCallback)(0, half, stream);
        return;
    }
    if (!GSfsysStreamGetData(first->identifier, first->resource, destination, 0x8000, offset,
        (void (*)(u8, u8, GSsndStream*))_sndStreamPrepareGetDataCallback, half, stream)) state->state = oldState;
}

static void _sndStreamPrepareGetDataCallback(u8 result, u32 halfArg, void* arg) {
    GSsndStream* s = (GSsndStream*)arg;
    GSsndStream* master;
    GSsndStream* other;
    GSsndStreamBufferState* ch;
    u32 headerPos;
    u8 half;
    u32 pos;
    u32 header;
    u32 end;

    half = halfArg;

    if (s->first != NULL) {
        master = s->first;
        other = s;
    } else {
        master = s;
        other = s->second;
    }
    ch = &master->buffers[s->channel];
    pos = _sndStreamNibble_HeaderOFF2ON(s->readOffset);
    end = pos + 0x10000;
    if (master->header.loop == 1 && master->header.reserved31 == 1 && (header = master->header.loopStart - 2, pos <= header) && header < end) {
        headerPos = _sndStreamNibble_GetHeaderPos((u16)header);
    } else {
        headerPos = 0;
    }
    s->readOffset += s->sampleCount / 2;
    if (master->header.loop == 1 && s->readOffset >= master->header.loopEndSamples) {
        s->readOffset = master->header.loopStartSamples;
        master->header.reserved31 = 1;
    }
    s->active = 1;
    if (master->active && other->active) {
        master->pendingBytes += master->bufferSize;
        if (master->pendingBytes >= (master->header.reserved[4] & 0x3FFFFFFE)) {
            master->pendingBytes = 0;
        } else if (master->pendingBytes >= GSfsysStreamGetCacheSize()) {
            master->pendingBytes = 0;
        }
        other->active = 0;
        master->active = 0;
    }
    _sndStreamPrepareGetDataCallback_Exec(s, master, ch, headerPos, half);
}

static void _sndStreamPrepareGetDataCallback_Exec(GSsndStream* stream, GSsndStream* first, GSsndStreamBufferState* state, u32 offset, u32 half) {
    GSsndStreamBufferState* selected;
    u8 bufferHalf = half;
    selected = (GSsndStreamBufferState*)((u8*)state + bufferHalf * 4);
    u32 length = 0x8000 - offset;
    u32 position = selected->readOffset;
    void* source = (u8*)stream->buffer + 0x10000;
    source = (u8*)source + offset;
    void* destination;
    if (bufferHalf) destination = (u8*)stream->buffer + (stream->bufferSize >> 1) + position;
    else destination = (u8*)stream->buffer + position;
    if (position + length > 0x8000) {
        length = 0x8000 - position;
        state->length = offset + length; state->state = 3;
    } else { state->length = 0; state->state = 1; }
    memcpy(destination, source, length);
    selected->readOffset += length;
    if (selected->readOffset >= 0x8000) {
        selected->readOffset = 0; state->halfReady[bufferHalf] = 1;
    } else state->halfReady[bufferHalf] = 0;
}

static u32 _sndStreamNibble_GetHeaderPos(u32 nibbles) { f64 value = nibbles; value *= 0.5; return (u32)value & ~7U; }

u32 _sndStreamNibble_HeaderOFF2ON(u32 samples) { f64 value = samples; value *= 8.0 / 7.0; return (u32)value; }

u32 _sndStreamNibble_HeaderON2OFF(u32 nibbles) { f64 value = nibbles; value *= 0.875; return (u32)value; }

u32 _sndStreamCallback(void* buffer1, u32 length1, void* buffer2, u32 length2, u32 user) {
    GSsndStream* stream = (GSsndStream*)user;
    GSsndStream* master;
    GSsndStream* other;
    f32 fadeVolume;

    if (stream->first != NULL) {
        master = stream->first;
        other = stream;
    } else {
        master = stream;
        other = stream->second;
    }
    if (buffer1 == NULL && buffer2 == NULL && length1 == 0 && length2 == 0) {
        OSReport("--- Drop Stream Voice!! ---\n");
        master->inUse = 0xD;
        other->inUse = 0xD;
        return 0;
    }
    if (stream->currentVolume != stream->targetVolume) {
        if (stream->fadeTime == 0) {
            stream->currentVolume = stream->targetVolume;
            _sndStreamFadePostProcess(stream);
        } else {
            f32 target;
            f32 step;
            fadeVolume = stream->previousVolume;
            target = stream->targetVolume;
            step = (target - fadeVolume) / stream->fadeTime;
            step *= (stream->fadeStep * 20);
            stream->fadeStep++;
            fadeVolume += step;
            if (step > 0.0f && fadeVolume >= target) {
                fadeVolume = target;
                _sndStreamFadePostProcess(stream);
            } else if (step < 0.0f && fadeVolume <= target) {
                fadeVolume = target;
                _sndStreamFadePostProcess(stream);
            }
            stream->currentVolume = fadeVolume;
        }
    }
    if (stream->paused == 1 || stream->stopped == 1) {
        sndStreamMixParameterVolume(stream->voice, 0, 0, 0);
    } else {
        f32 streamVolume = stream->currentVolume;
        f32 soundVolume = snd_data[stream->soundID].volume;
        soundVolume /= 128.0f;
        streamVolume *= soundVolume;
        sndStreamMixParameterVolume(stream->voice, streamVolume, 0, 0);
    }
    if (stream->inUse != 9) {
        return 0;
    }
    if (master->header.loop == 0 && master->buffers[0].halfReady[master->initialized] == 1 &&
        master->buffers[1].halfReady[other->initialized] == 1 &&
        length1 + length2 + stream->writeOffset >= master->header.sampleCount) {
        sndStreamDeactivate(master->voice);
        master->inUse = 0xA;
        sndStreamDeactivate(other->voice);
        other->inUse = 0xA;
        return 0;
    }
    if (length1 + length2 < stream->sampleCount / 2) {
        return 0;
    }
    if (master->buffers[0].halfReady[master->initialized] == 1 &&
        master->buffers[1].halfReady[other->initialized] == 1) {
        DCFlushRange(master->initialized ? (u8*)master->buffer + master->bufferSize / 2 : master->buffer, master->bufferSize / 2);
        _sndStreamARAMUpdate(master, &master->buffers[master->channel]);
        master->header.channelUpdated[master->channel] = 1;
        master->writeOffset += stream->sampleCount / 2;
        if (master->header.loop == 1 && master->writeOffset >= master->header.loopEndSamples) {
            master->writeOffset = master->header.loopStartSamples;
        }
        DCFlushRange(other->initialized ? (u8*)other->buffer + other->bufferSize / 2 : other->buffer, other->bufferSize / 2);
        _sndStreamARAMUpdate(other, &master->buffers[other->channel]);
        master->header.channelUpdated[other->channel] = 1;
        other->writeOffset += stream->sampleCount / 2;
        if (master->header.loop == 1 && other->writeOffset >= master->header.loopEndSamples) {
            other->writeOffset = master->header.loopStartSamples;
        }
    }
    if (master->header.channelUpdated[stream->channel] == 1) {
        master->header.channelUpdated[stream->channel] = 0;
        return stream->sampleCount / 2;
    }
    return 0;
}

static void _sndStreamFadePostProcess(GSsndStream* stream) { _sndStreamCtrl(stream, stream->fadeAction); }

void _sndStreamCtrl(GSsndStream* stream, u8 action) {
    switch (action) {
    case 1: stream->inUse = 10; return;
    case 2: stream->paused = 1; return;
    case 3: stream->paused = 1; return;
    case 0: default: stream->paused = 0; return;
    }
}

s32 _sndStreamGetData(GSsndStream* stream, void (*callback)(u8, u8, GSsndStream*)) {
    BOOL interrupts = OSDisableInterrupts();
    GSsndStream* first;
    if (stream->first) first = stream->first; else first = stream;
    if (!first->buffers[stream->channel].halfReady[stream->initialized]) {
        OSRestoreInterrupts(interrupts); return 0;
    }
    void* buffer;
    if (stream->initialized) buffer = (u8*)stream->buffer + (stream->bufferSize >> 1);
    else buffer = stream->buffer;
    DCFlushRange(buffer, stream->bufferSize >> 1);
    if (callback) callback(0, 0, stream);
    OSRestoreInterrupts(interrupts); return 1;
}

#pragma opt_propagation off
void _sndStreamGetDataCallback_ACTIVATE(u8, u8, GSsndStream* stream) {
    GSsndStream *second;
    GSsndStream* activeStream = stream;
    GSsndStream* first;
    switch ((s32)activeStream->inUse) {
    case 6: case 7:
        if (activeStream->first) { first = activeStream->first; second = activeStream; }
        else { first = activeStream; second = activeStream->second; }
        sndStreamMixParameterEx(activeStream->voice, activeStream->currentVolume, activeStream->channel ? 127 : 0, 0, 0, 0);
        sndStreamFrq(activeStream->voice, first->header.reserved[2]);
        sndStreamADPCMParameter(activeStream->voice, &first->buffers[activeStream->channel]);
        activeStream->inUse = 8;
        if (first->inUse == 8 && second->inUse == 8) {
            _sndStreamARAMUpdate(first, &first->buffers[first->channel]);
            sndStreamActivate(first->voice); first->inUse = 9;
            _sndStreamARAMUpdate(second, &first->buffers[second->channel]);
            sndStreamActivate(second->voice); second->inUse = 9;
        }
        break;
    }
}
#pragma opt_propagation reset

void _sndStreamGetDataCallback_START(u8, u8, GSsndStream* stream) {
    GSsndStream *first, *second;
    switch ((s32)stream->inUse) {
    case 3: case 4:
        if (stream->first) { first = stream->first; second = stream; }
        else { first = stream; second = stream->second; }
        stream->inUse = 5;
        if (first->inUse == 5 && second->inUse == 5) {
            _sndStreamARAMUpdate(first, &first->buffers[first->channel]); first->inUse = 6;
            _sndStreamARAMUpdate(second, &first->buffers[second->channel]); second->inUse = 6;
        }
        break;
    }
}

void _sndStreamGetDataCallback_EXEC_UPDATE(u8, u8, GSsndStream* stream) {
    GSsndStream* first;
    if (stream->first) first = stream->first; else first = stream;
    _sndStreamARAMUpdate(stream, &first->buffers[stream->channel]);
}

static void _sndStreamARAMUpdate(GSsndStream* stream, GSsndStreamBufferState* state) {
    u32 offset;
    if (stream->initialized) offset = stream->sampleCount >> 1; else offset = 0;
    sndStreamARAMUpdate(stream->voice, offset, stream->sampleCount >> 1, 0, 0);
    state->halfReady[stream->initialized] = 0;
    stream->initialized ^= 1;
}

#pragma dont_inline reset
}
