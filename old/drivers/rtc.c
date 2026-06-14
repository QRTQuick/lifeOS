#include "../include/rtc.h"
#include "../include/ports.h"
#include "../include/libc.h"

#define CMOS_ADDR 0x70
#define CMOS_DATA 0x71

uint8_t get_update_in_progress_flag() {
    port_byte_out(CMOS_ADDR, 0x0A);
    return (port_byte_in(CMOS_DATA) & 0x80);
}

uint8_t get_rtc_register(int reg) {
    port_byte_out(CMOS_ADDR, reg);
    return port_byte_in(CMOS_DATA);
}

void rtc_get_time_str(char *buf) {
    while (get_update_in_progress_flag());
    uint8_t second = get_rtc_register(0x00);
    uint8_t minute = get_rtc_register(0x02);
    uint8_t hour = get_rtc_register(0x04);

    // Convert BCD to binary if necessary
    uint8_t registerB = get_rtc_register(0x0B);
    if (!(registerB & 0x04)) {
        second = (second & 0x0F) + ((second / 16) * 10);
        minute = (minute & 0x0F) + ((minute / 16) * 10);
        hour = ( (hour & 0x0F) + (((hour & 0x70) / 16) * 10) ) | (hour & 0x80);
    }

    char s[3], m[3], h[3];
    itoa(hour, h);
    itoa(minute, m);
    itoa(second, s);

    buf[0] = 0;
    if (hour < 10) strcat(buf, "0");
    strcat(buf, h);
    strcat(buf, ":");
    if (minute < 10) strcat(buf, "0");
    strcat(buf, m);
    strcat(buf, ":");
    if (second < 10) strcat(buf, "0");
    strcat(buf, s);
}

void rtc_get_date_str(char *buf) {
    while (get_update_in_progress_flag());
    uint8_t day = get_rtc_register(0x07);
    uint8_t month = get_rtc_register(0x08);
    uint8_t year = get_rtc_register(0x09);
    uint8_t century = get_rtc_register(0x32);

    uint8_t registerB = get_rtc_register(0x0B);
    if (!(registerB & 0x04)) {
        day = (day & 0x0F) + ((day / 16) * 10);
        month = (month & 0x0F) + ((month / 16) * 10);
        year = (year & 0x0F) + ((year / 16) * 10);
        century = (century & 0x0F) + ((century / 16) * 10);
    }

    char d[3], mo[3], y[3], c[3];
    itoa(day, d);
    itoa(month, mo);
    itoa(year, y);
    itoa(century ? century : 20, c);

    buf[0] = 0;
    strcat(buf, c);
    strcat(buf, y);
    strcat(buf, "-");
    if (month < 10) strcat(buf, "0");
    strcat(buf, mo);
    strcat(buf, "-");
    if (day < 10) strcat(buf, "0");
    strcat(buf, d);
}
