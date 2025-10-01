#include "bluetooth_i2s.h"
#include <board_i2s.h>
#include <btstack.h>
#include <math.h>

#include <stdio.h>

#define BLUETOOTH_I2S_TASK_INTERVAL_MS 5
#define BLUETOOTH_I2S_VOLUME_MAX 127 // Max value according to AVRCP spec

#define BLUETOOTH_I2S_CLAMP(val, min, max) MIN(max, MAX(val, min))

typedef void (*bluetooth_i2s_samples_callback_t)(int16_t *buffer, uint16_t samples_count);

typedef struct 
{
    bluetooth_i2s_samples_callback_t samples_callback;
    float volume;
    btstack_timer_source_t task_timer;
} bluetooth_i2s_ctx_t;

static bluetooth_i2s_ctx_t ctx;

static void bluetooth_i2s_scale_volume(int16_t *buffer, size_t frames_count)
{
    for (size_t i = 0; i < frames_count; ++i) {
        buffer[2 * i] *= ctx.volume;
        buffer[2 * i + 1] *= ctx.volume;
    }
}

static void bluetooth_i2s_try_fill_next_buffer(void)
{
    int16_t *buffer = board_i2s_get_next_buffer();
    if (buffer != NULL) {
        ctx.samples_callback(buffer, BOARD_I2S_BLOCK_SIZE_SAMPLES);
        bluetooth_i2s_scale_volume(buffer, BOARD_I2S_BLOCK_SIZE_SAMPLES);
    }
}

static void bluetooth_i2s_task(btstack_timer_source_t *ts)
{
    bluetooth_i2s_try_fill_next_buffer();

    /* Restart timer */
    btstack_run_loop_set_timer(ts, BLUETOOTH_I2S_TASK_INTERVAL_MS);
    btstack_run_loop_add_timer(ts);
}

static int bluetooth_i2s_audio_init(uint8_t channels, uint32_t sample_rate, bluetooth_i2s_samples_callback_t samples_callback)
{
    printf("%s\n", __PRETTY_FUNCTION__);
    ctx.samples_callback = samples_callback;

    // TODO use sample rate, duplicate channels for mono

    board_i2s_init();

    return 0;
}

static void bluetooth_i2s_start_stream(void)
{
    printf("%s\n", __PRETTY_FUNCTION__);

    bluetooth_i2s_try_fill_next_buffer();

    /* Create timer that will repeatedly call I2S task function */
    btstack_run_loop_set_timer_handler(&ctx.task_timer, bluetooth_i2s_task);
    btstack_run_loop_set_timer(&ctx.task_timer, BLUETOOTH_I2S_TASK_INTERVAL_MS);
    btstack_run_loop_add_timer(&ctx.task_timer);

    /* Start playback */
    board_i2s_start();
}

static void bluetooth_i2s_stop_stream(void)
{
    printf("%s\n", __PRETTY_FUNCTION__);

    board_i2s_stop();
    btstack_run_loop_remove_timer(&ctx.task_timer);
}

static void bluetooth_i2s_close(void)
{
    printf("%s\n", __PRETTY_FUNCTION__);

    bluetooth_i2s_stop_stream();
}

static void bluetooth_i2s_audio_set_volume(uint8_t volume)
{
    printf("%s\n", __PRETTY_FUNCTION__);

    if (volume == 0) {
        ctx.volume = 0.0f;
        return;
    }

    const float volume_normalized = volume / (float)BLUETOOTH_I2S_VOLUME_MAX;
    const float a = 1e-3f;
    const float b = 6.908f;
    ctx.volume = a * expf(b * volume_normalized);
	ctx.volume = BLUETOOTH_I2S_CLAMP(ctx.volume, 0.0f, 1.0f);
}

static const btstack_audio_sink_t bluetooth_i2s_sink =
{
    .init = bluetooth_i2s_audio_init,
    .start_stream = bluetooth_i2s_start_stream,
    .stop_stream = bluetooth_i2s_stop_stream,
    .close = bluetooth_i2s_close,
    .set_volume = bluetooth_i2s_audio_set_volume
};

const btstack_audio_sink_t *bluetooth_i2s_get_instance(void)
{
    return &bluetooth_i2s_sink;
}
