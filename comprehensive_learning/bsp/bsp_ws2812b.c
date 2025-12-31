#include <zephyr/drivers/spi.h>

static const struct device *spi = DEVICE_DT_GET(DT_NODELABEL(spi2));
struct spi_config spi_cfg;
typedef struct
{
    uint8_t green;
    uint8_t red;
    uint8_t blue;
} ws2812b_color_t;

int bsp_ws2812b_spi_init(void){
    if (!device_is_ready(spi)){
        printk("SPI device not ready\n");
        return 0;
    }
    spi_cfg = (struct spi_config){
        .frequency = 2400000,
        .operation = SPI_WORD_SET(8) | SPI_TRANSFER_MSB,
        .slave = 0,
        .cs = {
            .gpio = {0},
            .delay = 0,
        },
    };
    return 1;
}

static inline void put3bits(uint8_t *out, int *bit_pos, uint8_t v3){
    /* v3: 0..7, 写入 3bit，MSB-first */
    for (int i = 2; i >= 0; i--){
        int byte_pos = (*bit_pos) >> 3;
        int bit = 7 - ((*bit_pos) & 7);
        if (v3 & (1u << i)){
            out[byte_pos] |= (1u << bit);
        }
        (*bit_pos)++;
    }
}

void bsp_ws2812b_data_format(ws2812b_color_t *color, uint8_t* tx)
{
    uint32_t grb = ((uint32_t)color->green << 16) |
                   ((uint32_t)color->red << 8) |
                   ((uint32_t)color->blue);

    int bit_pos = 0;
    for (int i = 23; i >= 0; i--){
        uint8_t bit = (grb >> i) & 1u;
        uint8_t code = bit ? 0b110 : 0b100;
        put3bits(tx, &bit_pos, code);
    }
}

int bsp_send_ws2812_color(ws2812b_color_t* color)
{
    uint8_t spi_tx[9] = {0};
    bsp_ws2812b_data_format(color, spi_tx);

    struct spi_buf buf = {.buf = spi_tx, .len = sizeof(spi_tx)};
    struct spi_buf_set set = {.buffers = &buf, .count = 1};

    return spi_write(spi, &spi_cfg, &set);
}

void bsp_ws2812b_show_green(void)
{
    ws2812b_color_t color = {.green = 0x10, .red = 0x00, .blue = 0x00};
    if(bsp_send_ws2812_color(&color)){
        printk("Failed to send color data\n");
    }
}

void bsp_ws2812b_show_blue(void)
{
    ws2812b_color_t color = {.green = 0x00, .red = 0x00, .blue = 0x10};
    if(bsp_send_ws2812_color(&color)){
        printk("Failed to send color data\n");
    }
}
void bsp_ws2812b_show_red(void)
{
    ws2812b_color_t color = {.green = 0x00, .red = 0x10, .blue = 0x00};
    if(bsp_send_ws2812_color(&color)){
        printk("Failed to send color data\n");
    }
}

void bsp_ws2812b_show_white(void)
{
    ws2812b_color_t color = {.green = 0x10, .red = 0x10, .blue = 0x10};
    if(bsp_send_ws2812_color(&color)){
        printk("Failed to send color data\n");
    }
}

