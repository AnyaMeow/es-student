#include "stdio-text-protocol/stdio-text-protocol.h"

#include <stdio.h> // for printf()

#include "pico/stdlib.h"

static char line_buffer[STDIO_TEXT_PROTOCOL_LINE_SIZE];
static command_t command;
static bool name_is_filled;
static bool echo_line_open;
static uint line_length;
static uint argument_number;

void stdio_text_protocol_init(void) {
    line_length = 0;
    argument_number = 0;
    name_is_filled = false;
    echo_line_open = false;
    command.argc = 0;
    command.truncated = false;
    line_buffer[0] = '\0';
}

void stdio_text_protocol_end_echo_line(void) {
    if (echo_line_open) {
        putchar('\n');
        echo_line_open = false;
    }
}

const command_t *stdio_text_protocol_handle(void) {
    if (line_length == 0) {
        command.truncated = false;
    }

    // Чтение символа без ожидания; нет символа - возвращаем NULL
    int symbol = getchar_timeout_us(0);
    if (symbol == PICO_ERROR_TIMEOUT) {
        return NULL;
    }
    // конец строки (передан \r, \n или \r\n)
    if (symbol == '\r' || symbol == '\n') {
        putchar('\n');
        echo_line_open = false;
        // пустую строку - пропускаем
        if (line_length == 0) {
            return NULL;
        }
        /* Обработка строки */
        line_buffer[line_length] = '\0';
        // 1. Заменить все пробелы в строке 
        for (int i = 0; i < line_length; ++i) {
            if (line_buffer[i] == ' ') {
                line_buffer[i] = '\0';
            }
        }
        // 2. Разбиение команды на слова
        for (int i = 0; i < line_length; ++i) {
            if (line_buffer[i] != '\0' && (i == 0 || line_buffer[i - 1] == '\0')) {
                if (name_is_filled == false) {
                    command.name = &line_buffer[i];
                    name_is_filled = true;
                } else {
                    if (argument_number < STDIO_TEXT_PROTOCOL_MAX_ARGS) {
                        command.argv[argument_number] = &line_buffer[i];
                        ++argument_number;
                    } else {
                        command.truncated = true;
                    }
                }
            }
        }

        if (name_is_filled == false) {
            line_length = 0;
            name_is_filled = false;
            command.argc = argument_number;
            argument_number = 0;
            return NULL;
        }

        line_length = 0;
        name_is_filled = false;
        command.argc = argument_number;
        argument_number = 0;
        return &command;
    }
    // Получен Backspace: убираем последнй символ и стираем его на экране
    if (symbol == 0x08 || symbol == 0x7f) {
        command.truncated = false;
        if (line_length > 0) {
            line_buffer[line_length - 1] = '\0';
            --line_length;
            printf("%s", "\b \b");
            echo_line_open = true;
            return NULL;
        } else {
            return NULL;
        }
    }
    // Получен валидный печатный символ
    // Кладем в буфер и повторяем в терминал
    if (line_length + 1 < STDIO_TEXT_PROTOCOL_LINE_SIZE) {
        if (symbol >= 0x20 && symbol <= 0x7e) {
            line_buffer[line_length] = (char)symbol;
            ++line_length;
            putchar(symbol);
            echo_line_open = true;
        }
        // ошибка в api: введен неправильный символ
        return NULL;
    }
    // Буфер полон: печатаем строку как переполненую
    if (line_length + 1 >= STDIO_TEXT_PROTOCOL_LINE_SIZE && line_length == 63 && (symbol >= 0x20 && symbol <= 0x7e)) {
        command.truncated = true;
        // ошибка в api: строка переполнена
        return NULL;
    } else {
        return NULL;
    }
}
